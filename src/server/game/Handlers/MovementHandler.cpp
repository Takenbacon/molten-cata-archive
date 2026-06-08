/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Common.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include "Opcodes.h"
#include "Log.h"
#include "Corpse.h"
#include "Player.h"
#include "SpellAuras.h"
#include "MapManager.h"
#include "Transport.h"
#include "Battleground.h"
#include "WaypointMovementGenerator.h"
#include "InstanceSaveMgr.h"
#include "ObjectMgr.h"
#include "InstanceScript.h"
#include "TransportMgr.h"
#include "MovementStructures.h"

#define MOVEMENT_PACKET_TIME_DELAY 0

void WorldSession::HandleMoveWorldportAckOpcode(WorldPacket & /*recvData*/)
{
    TC_LOG_DEBUG("network", "WORLD: got MSG_MOVE_WORLDPORT_ACK.");
    HandleMoveWorldportAckOpcode();
}

void WorldSession::HandleMoveWorldportAckOpcode()
{
    // ignore unexpected far teleports
    if (!GetPlayer()->IsBeingTeleportedFar())
        return;

    GetPlayer()->SetSemaphoreTeleportFar(false);

    // get the teleport destination
    WorldLocation const& loc = GetPlayer()->GetTeleportDest();

    // possible errors in the coordinate validity check
    if (!MapManager::IsValidMapCoord(loc.GetMapId(), loc.GetPositionX(), loc.GetPositionY(), loc.GetPositionZ(), loc.GetOrientation()))
    {
        LogoutPlayer(false);
        return;
    }

    // get the destination map entry, not the current one, this will fix homebind and reset greeting
    MapEntry const* mapEntry = sMapStore.LookupEntry(loc.GetMapId());
    InstanceTemplate const* instanceTemplate = sObjectMgr->GetInstanceTemplate(loc.GetMapId());

    // reset instance validity, except if going to an instance inside an instance
    if (GetPlayer()->m_InstanceValid == false && !instanceTemplate)
        GetPlayer()->m_InstanceValid = true;

    Map* oldMap = GetPlayer()->GetMap();
    Map* newMap = sMapMgr->CreateMap(loc.GetMapId(), GetPlayer());

    if (GetPlayer()->IsInWorld())
    {
        TC_LOG_ERROR("network", "%s %s is still in world when teleported from map %s (%u) to new map %s (%u)", GetPlayer()->GetGUID().ToString().c_str(), GetPlayer()->GetName().c_str(), oldMap->GetMapName(), oldMap->GetId(), newMap ? newMap->GetMapName() : "Unknown", loc.GetMapId());
        oldMap->RemovePlayerFromMap(GetPlayer(), false);
    }

    // relocate the player to the teleport destination
    // the CanEnter checks are done in TeleporTo but conditions may change
    // while the player is in transit, for example the map may get full
    if (!newMap || !newMap->CanEnter(GetPlayer()))
    {
        TC_LOG_ERROR("network", "Map %d (%s) could not be created for player %d (%s), porting player to homebind", loc.GetMapId(), newMap ? newMap->GetMapName() : "Unknown", GetPlayer()->GetGUID().GetCounter(), GetPlayer()->GetName().c_str());
        GetPlayer()->TeleportTo(GetPlayer()->m_homebindMapId, GetPlayer()->m_homebindX, GetPlayer()->m_homebindY, GetPlayer()->m_homebindZ, GetPlayer()->GetOrientation());
        return;
    }

    GetPlayer()->Relocate(&loc);
    GetPlayer()->m_movementInfo.pos.Relocate(GetPlayer());

    GetPlayer()->ResetMap();
    GetPlayer()->SetMap(newMap);

    GetPlayer()->SendInitialPacketsBeforeAddToMap();
    if (!GetPlayer()->GetMap()->AddPlayerToMap(GetPlayer()))
    {
        TC_LOG_ERROR("network", "WORLD: failed to teleport player %s (%d) to map %d (%s) because of unknown reason!",
            GetPlayer()->GetName().c_str(), GetPlayer()->GetGUID().GetCounter(), loc.GetMapId(), newMap ? newMap->GetMapName() : "Unknown");
        GetPlayer()->ResetMap();
        GetPlayer()->SetMap(oldMap);
        GetPlayer()->TeleportTo(GetPlayer()->m_homebindMapId, GetPlayer()->m_homebindX, GetPlayer()->m_homebindY, GetPlayer()->m_homebindZ, GetPlayer()->GetOrientation());
        return;
    }

    // battleground state prepare (in case join to BG), at relogin/tele player not invited
    // only add to bg group and object, if the player was invited (else he entered through command)
    if (_player->InBattleground())
    {
        // cleanup setting if outdated
        if (!mapEntry->IsBattlegroundOrArena())
        {
            // We're not in BG
            _player->SetBattlegroundId(0, BATTLEGROUND_TYPE_NONE);
            // reset destination bg team
            _player->SetBGTeam(0);
        }
        // join to bg case
        else if (Battleground* bg = _player->GetBattleground())
        {
            if (_player->IsInvitedForBattlegroundInstance(_player->GetBattlegroundId()))
                bg->AddPlayer(_player);
        }
    }

    GetPlayer()->SendInitialPacketsAfterAddToMap();

    // flight fast teleport case
    if (GetPlayer()->GetMotionMaster()->GetCurrentMovementGeneratorType() == FLIGHT_MOTION_TYPE)
    {
        if (!_player->InBattleground())
        {
            // short preparations to continue flight
            FlightPathMovementGenerator* flight = (FlightPathMovementGenerator*)(GetPlayer()->GetMotionMaster()->top());
            flight->Initialize(GetPlayer());
            return;
        }

        // battleground state prepare, stop flight
        GetPlayer()->GetMotionMaster()->MovementExpired();
        GetPlayer()->CleanupAfterTaxiFlight();
    }

    // resurrect character at enter into instance where his corpse exist after add to map
    Corpse* corpse = GetPlayer()->GetCorpse();
    if (corpse && corpse->GetType() != CORPSE_BONES && corpse->GetMapId() == GetPlayer()->GetMapId())
    {
        if (mapEntry->IsDungeon())
        {
            GetPlayer()->ResurrectPlayer(0.5f, false);
            GetPlayer()->SpawnCorpseBones();
        }
    }

    if (instanceTemplate)
    {
        Difficulty diff = GetPlayer()->GetDifficulty(mapEntry->IsRaid());
        MapDifficulty const* mapDiff = GetMapDifficultyData(mapEntry->MapID, diff);
        if (mapDiff && mapDiff->resetTime)
        {
            if (time_t timeReset = sInstanceSaveMgr->GetResetTimeFor(mapEntry->MapID, diff))
            {
                uint32 timeleft = uint32(timeReset - time(NULL));
                GetPlayer()->SendInstanceResetWarning(mapEntry->MapID, diff, timeleft);
            }
        }
    }

    // remove mounts at entering instance, fixes exploits, even if not Blizzlike
    if (mapEntry->Instanceable())
    {
        _player->RemoveAurasByType(SPELL_AURA_MOUNTED);
        if (_player->getClass() == CLASS_DRUID)
            _player->RemoveAurasWithFamily(SPELLFAMILY_DRUID, 0, 0x8000, 0, ObjectGuid::Empty);
    }

    // update zone immediately, otherwise leave channel will cause crash in mtmap
    uint32 newzone, newarea;
    GetPlayer()->GetZoneAndAreaId(newzone, newarea);
    GetPlayer()->UpdateZone(newzone, newarea);

    _player->m_lastClientMoveTime = 0;

    // honorless target
    if (GetPlayer()->pvpInfo.IsHostile)
        GetPlayer()->CastSpell(GetPlayer(), 2479, true);

    // in friendly area
    else if (GetPlayer()->IsPvP() && !GetPlayer()->HasFlag(PLAYER_FLAGS, PLAYER_FLAGS_IN_PVP))
        GetPlayer()->UpdatePvP(false, false);

    // resummon pet
    GetPlayer()->ResummonPetTemporaryUnSummonedIfAny();

    //lets process all delayed operations on successful teleport
    GetPlayer()->ProcessDelayedOperations();
}

void WorldSession::HandleMoveTeleportAck(WorldPacket& recvPacket)
{
    TC_LOG_DEBUG("network", "MSG_MOVE_TELEPORT_ACK");

    ObjectGuid guid;
    uint32 flags, time;
    recvPacket >> flags >> time;

    guid.bit(5, recvPacket.ReadBit());
    guid.bit(0, recvPacket.ReadBit());
    guid.bit(1, recvPacket.ReadBit());
    guid.bit(6, recvPacket.ReadBit());
    guid.bit(3, recvPacket.ReadBit());
    guid.bit(7, recvPacket.ReadBit());
    guid.bit(2, recvPacket.ReadBit());
    guid.bit(4, recvPacket.ReadBit());

    recvPacket.ReadByteSeq(guid.bit(4));
    recvPacket.ReadByteSeq(guid.bit(2));
    recvPacket.ReadByteSeq(guid.bit(7));
    recvPacket.ReadByteSeq(guid.bit(6));
    recvPacket.ReadByteSeq(guid.bit(5));
    recvPacket.ReadByteSeq(guid.bit(1));
    recvPacket.ReadByteSeq(guid.bit(3));
    recvPacket.ReadByteSeq(guid.bit(0));

    Player* plMover = _player->m_mover->ToPlayer();

    if (!plMover || !plMover->IsBeingTeleportedNear())
        return;

    if (guid != plMover->GetGUID())
        return;

    plMover->SetSemaphoreTeleportNear(false);
    plMover->m_lastClientMoveTime = 0;

    uint32 old_zone = plMover->GetZoneId();

    WorldLocation const& dest = plMover->GetTeleportDest();

    plMover->UpdatePosition(dest, true);

    uint32 newzone, newarea;
    plMover->GetZoneAndAreaId(newzone, newarea);
    plMover->UpdateZone(newzone, newarea);

    // new zone
    if (old_zone != newzone)
    {
        // honorless target
        if (plMover->pvpInfo.IsHostile)
            plMover->CastSpell(plMover, 2479, true);

        // in friendly area
        else if (plMover->IsPvP() && !plMover->HasFlag(PLAYER_FLAGS, PLAYER_FLAGS_IN_PVP))
            plMover->UpdatePvP(false, false);
    }

    // resummon pet
    GetPlayer()->ResummonPetTemporaryUnSummonedIfAny();

    //lets process all delayed operations on successful teleport
    GetPlayer()->ProcessDelayedOperations();
}

bool WorldSession::CanMovementBeProcessed(uint16 opcode)
{
    switch (opcode)
    {
        case CMSG_MOVE_NOT_ACTIVE_MOVER:
        case CMSG_FORCE_MOVE_ROOT_ACK:
        case MSG_MOVE_STOP:
            return true;
    }

    return false;
}

void WorldSession::HandleMovementOpcodes(WorldPacket& recvPacket)
{
    uint16 opcode = recvPacket.GetOpcode();

    Unit* mover = _player->m_mover;

    ASSERT(mover != NULL);                      // there must always be a mover

    Player* plrMover = mover->ToPlayer();

    // ignore, waiting processing in WorldSession::HandleMoveWorldportAckOpcode and WorldSession::HandleMoveTeleportAck
    if (plrMover && plrMover->IsBeingTeleported())
    {
        recvPacket.rfinish();                     // prevent warnings spam
        return;
    }

    if (plrMover && plrMover->HasUnitState(UNIT_STATE_CONTROLLED_BY_SERVER) && !CanMovementBeProcessed(opcode))
        return;

    /* extract packet */
    MovementInfo movementInfo;
    GetPlayer()->ReadMovementInfo(recvPacket, movementInfo);

    // prevent tampered movement data
    if (movementInfo.guid != mover->GetGUID())
    {
        TC_LOG_ERROR("network", "HandleMovementOpcodes: player %" PRIu64 ", mover %" PRIu64 " is invalid. Expected %" PRIu64,
                     GetPlayer()->GetGUID(), movementInfo.guid, mover->GetGUID());
        return;
    }

    if (!movementInfo.pos.IsPositionValid())
    {
        TC_LOG_ERROR("network", "HandleMovementOpcodes: player %" PRIu64 ", mover %" PRIu64 ". Position (%f, %f, %f, %f) is invalid",
                     GetPlayer()->GetGUID(), mover->GetGUID(), movementInfo.pos.GetPositionX(), movementInfo.pos.GetPositionY(),
                     movementInfo.pos.GetPositionZ(), movementInfo.pos.GetOrientation());
        return;
    }

    uint32 msTime = recvPacket.GetReceiveTime();

    if (!plrMover && mover->HasUnitState(UNIT_STATE_ROOT) && !mover->HasUnitTypeMask(UNIT_MASK_ACCESSORY))
    {
        // this unit(vehicle or mind controled unit) may not move, ignore movement
        // this fixes players moving static vehicles around
        mover->GetPosition(movementInfo.pos.m_positionX, movementInfo.pos.m_positionY, movementInfo.pos.m_positionZ);
        if (mover->GetTransport())
        {
            // should still be on transport(same location)
            movementInfo.transport.pos.Relocate(mover->GetTransOffsetX(), mover->GetTransOffsetY(), mover->GetTransOffsetZ());
        }
        else
        {
            // should still not be on transport
            movementInfo.transport.Reset();
        }
        movementInfo.RemoveMovementFlag(MOVEMENTFLAG_MASK_MOVING);
    }

    if (plrMover && plrMover->IsSitState() && movementInfo.flags)
        plrMover->SetStandState(UNIT_STAND_STATE_STAND);

    if (_player && _player->GetSession()->GetSecurity() < SEC_GAMEMASTER)
    {
        bool skipChecks = _player->m_hackCheckSkip;
        if (skipChecks) // skip a couple hack checks in some situations
        {
            if (msTime > _player->m_hackCheckSkip)
                _player->m_hackCheckSkip = 0;
        }

        // Anti Freeze Z (player cannot add MOVEMENTFLAG_DISABLE_GRAVITY)
        if (movementInfo.flags & MOVEMENTFLAG_DISABLE_GRAVITY && !mover->HasUnitMovementFlag(MOVEMENTFLAG_DISABLE_GRAVITY))
        {
            _player->InterruptMovement();
            return;
        }

        // Anti waterwalk hack
        if (!skipChecks && movementInfo.flags & (MOVEMENTFLAG_WATERWALKING) &&
            !mover->HasAuraType(SPELL_AURA_WATER_WALK) &&
            !mover->HasAuraType(SPELL_AURA_GHOST))
        {
            _player->InterruptMovement();
            return;
        }

        // Anti flyhack
        if (!skipChecks && plrMover && movementInfo.flags & (MOVEMENTFLAG_FLYING | MOVEMENTFLAG_CAN_FLY) &&
            !(mover->HasAuraType(SPELL_AURA_FLY) || mover->HasAuraType(SPELL_AURA_MOD_INCREASE_MOUNTED_FLIGHT_SPEED) || mover->HasAuraType(SPELL_AURA_MOD_INCREASE_FLIGHT_SPEED)))
        {
            _player->InterruptMovement();
            return;
        }

        // anti double jump
        if (opcode == MSG_MOVE_JUMP && mover->HasUnitMovementFlag(MOVEMENTFLAG_FALLING))
        {
            _player->InterruptMovement();
            return;
        }

        // anti anti-root/stun hack
        if (!skipChecks && mover->HasUnitState(UNIT_STATE_ROOT | UNIT_STATE_STUNNED)) // rooted or stunned
        {
            if (!(movementInfo.flags & MOVEMENTFLAG_FALLING)) // non-falling
            {
                // cant change position while rooted/stunned
                movementInfo.pos.m_positionX = mover->GetPositionX(); movementInfo.pos.m_positionY = mover->GetPositionY(); movementInfo.pos.m_positionZ = mover->GetPositionZ();
                movementInfo.flags &= ~MOVEMENTFLAG_MASK_MOVING;
            }
            else if (!mover->HasUnitMovementFlag(MOVEMENTFLAG_FALLING))
                return; // dont allow adding this flag while rooted
        }

        float distance2D; // distance moved between now and last check
        // anti teleport hack
        {
            float distanceZ;

            if (movementInfo.transport.guid && mover->m_movementInfo.transport.guid) // was on transport and is on transport
            {
                distance2D = movementInfo.transport.pos.GetExactDist2d(&mover->m_movementInfo.transport.pos);
                distanceZ = std::abs(movementInfo.transport.pos.GetPositionZ() - mover->m_movementInfo.transport.pos.GetPositionZ());
            }
            else
            {
                distance2D = movementInfo.pos.GetExactDist2d(&mover->GetPosition());
                distanceZ = std::abs(movementInfo.pos.GetPositionZ() - mover->GetPositionZ());
            }

            if (distance2D > 100.0f || distanceZ > 50.0f) // extremely fast movement, teleport hack or extreme speedhack. take immediate action
            {
                _player->InterruptMovement();
                return;
            }
        }

        // anti speedhack
        {
            if (!skipChecks && sWorld->getBoolConfig(CONFIG_ANTISPEEDHACK))
            {
                // calculate how much the player is allowed to move in 1 second.
                float allowed_delta;
                if (!plrMover)
                    allowed_delta = mover->GetCurrentSpeed(); // basic support for mind controlled units
                else if (plrMover->HasUnitMovementFlag(MOVEMENTFLAG_FALLING))
                {
                    // falling case
                    allowed_delta = plrMover->m_lastSpeed; // use speed from start of the fall/jump  
                    float maxAngleFallSpeed = std::abs(plrMover->m_positionZ - movementInfo.pos.m_positionZ) * 2.0f; // max speed while falling and sliding off a slope 
                    allowed_delta = std::max(allowed_delta, maxAngleFallSpeed); // use the bigger value 
                }
                else // not falling
                {
                    // get the current movement type speed
                    float curSpeed = plrMover->GetCurrentSpeed();

                    if (plrMover->m_lastSpeedChangeTime && plrMover->m_lastSpeed > curSpeed)
                    {
                        // recent speed change case
                        // lag compensation > allow the last (faster) speed to be used for a while longer
                        allowed_delta = plrMover->m_lastSpeed;

                        if (getMSTimeDiff(plrMover->m_lastSpeedChangeTime, msTime) > 2500) // 2500ms lag compensation
                        {
                            // use new speed after 2500ms
                            plrMover->m_lastSpeedChangeTime = 0;
                            plrMover->m_lastSpeed = curSpeed;
                        }
                    }
                    else
                    {
                        // normal case (no recent movement speed change, no jumping/falling..)
                        allowed_delta = curSpeed;
                        plrMover->m_lastSpeed = curSpeed;  // track current speed for next update(s)
                    }
                }

                // client movement time not yet set
                if (!_player->m_lastClientMoveTime)
                    _player->m_lastClientMoveTime = movementInfo.time;
                // now we've got the allowed movement for 1 second of movement. calculate how much time there was since the last movement
                uint32 client_time_delta = getMSTimeDiff(_player->m_lastClientMoveTime, movementInfo.time);
                uint32 server_time_delta = getMSTimeDiff(_player->m_lastServerMoveTime, msTime);

                uint32 time_delta;

                // if the server and the client both have a different time between movement
                if (client_time_delta != server_time_delta)
                {
                    _player->m_timeDisagreement += client_time_delta - server_time_delta;;

                    // if there is too much differences beteween server/client time. use server time instead
                    if ((abs(_player->m_timeDisagreement) >= 3000))
                        time_delta = server_time_delta;
                    else
                        time_delta = client_time_delta;
                }
                else
                    time_delta = client_time_delta;
               
                _player->m_lastClientMoveTime = movementInfo.time; // update client move time

                if (!time_delta)
                    time_delta = 1; // avoid divide by 0

                allowed_delta *= (time_delta / 1000.0f); // convert 1 second of movement to the time since last movement.
                allowed_delta *= 1.1f; // allow a slight margin for overspeed
                if (distance2D > allowed_delta) // real distance traveled > allowed distance traveled?
                {
                    // too fast movement detected
                    _player->m_speedhackOverspeedAmount += distance2D - allowed_delta; // add to the detectionrate
                    _player->m_speedhackRecentDetected = true;
                }
            }
        }
    }

    /* handle special cases */
    if (movementInfo.transport.guid)
    {
        // transports size limited
        // this also received at zeppelin leave by some reason with t_* as absolute in continent coordinates, can be safely skipped. Likely a client bug.
        if ((std::abs(movementInfo.transport.pos.GetPositionX()) > 100 || std::abs(movementInfo.transport.pos.GetPositionY()) > 100 || std::abs(movementInfo.transport.pos.GetPositionZ()) > 100))
        {
            recvPacket.rfinish();                 // prevent warnings spam
            return;
        }

        if (!Trinity::IsValidMapCoord(movementInfo.pos.GetPositionX() + movementInfo.transport.pos.GetPositionX(), movementInfo.pos.GetPositionY() + movementInfo.transport.pos.GetPositionY(),
            movementInfo.pos.GetPositionZ() + movementInfo.transport.pos.GetPositionZ(), movementInfo.pos.GetOrientation() + movementInfo.transport.pos.GetOrientation()))
        {
            recvPacket.rfinish();                 // prevent warnings spam
            return;
        }

        // if we boarded a transport, add us to it
        if (plrMover)
        {
            if (!plrMover->GetTransport())
            {
                if (Transport* transport = plrMover->GetMap()->GetTransport(movementInfo.transport.guid))
                {
                    plrMover->m_transport = transport;
                    transport->AddPassenger(plrMover);
                }
            }
            else if (plrMover->GetTransport()->GetGUID() != movementInfo.transport.guid)
            {
                bool foundNewTransport = false;
                plrMover->m_transport->RemovePassenger(plrMover);
                if (Transport* transport = plrMover->GetMap()->GetTransport(movementInfo.transport.guid))
                {
                    foundNewTransport = true;
                    plrMover->m_transport = transport;
                    transport->AddPassenger(plrMover);
                }

                if (!foundNewTransport)
                {
                    plrMover->m_transport = NULL;
                    movementInfo.ResetTransport();
                }
            }
        }

        if (!mover->GetTransport() && !mover->GetVehicle())
        {
            GameObject* go = mover->GetMap()->GetGameObject(movementInfo.transport.guid);
            if (!go || go->GetGoType() != GAMEOBJECT_TYPE_SIMPLE_TRANSPORT)
                movementInfo.transport.guid.Clear();
        }
    }
    else if (plrMover && plrMover->GetTransport())                // if we were on a transport, leave
        plrMover->ExitTransport();

    // fall damage generation (ignore in flight case that can be triggered also at lags in moment teleportation to another map).
    if (opcode == MSG_MOVE_FALL_LAND && plrMover && !plrMover->IsInFlight())
        plrMover->HandleFall(movementInfo);

    if (plrMover && ((movementInfo.flags & MOVEMENTFLAG_SWIMMING) != 0) != plrMover->IsInWater())
    {
        // now client not include swimming flag in case jumping under water
        plrMover->SetInWater(!plrMover->IsInWater() || plrMover->GetBaseMap()->IsUnderWater(movementInfo.pos.GetPositionX(), movementInfo.pos.GetPositionY(), movementInfo.pos.GetPositionZ()));
    }

    movementInfo.guid = mover->GetGUID();

    // Prevent to change movement info for rooted creatures like vehicles
    if (mover->GetTypeId() == TYPEID_PLAYER || !mover->HasUnitState(UNIT_STATE_ROOT))
        mover->m_movementInfo = movementInfo;

    /*----------------------*/
    if (m_clientTimeDelay == 0)
        m_clientTimeDelay = msTime - movementInfo.time;
    movementInfo.time += m_clientTimeDelay + MOVEMENT_PACKET_TIME_DELAY;

    /*----------------------*/
    /* process position-change */
    // this is almost never true (not sure why it is sometimes, but it is), normally use mover->IsVehicle()
    if (mover->GetVehicle())
    {
        mover->SetOrientation(movementInfo.pos.GetOrientation());
        return;
    }

    // Remove pet when starting to fly
    if (plrMover && plrMover->IsFlying())
        plrMover->UnsummonPetTemporaryIfAny();

    mover->UpdatePosition(movementInfo.pos);
    _player->m_lastServerMoveTime = msTime;

    WorldPacket data(SMSG_MOVE_UPDATE, recvPacket.size());
    mover->WriteMovementInfo(data);
    mover->SendMessageToSet(&data, _player);

    if (plrMover)                                            // nothing is charmed, or player charmed
    {
        plrMover->UpdateFallInformationIfNeed(movementInfo, opcode);

        AreaTableEntry const* zone = GetAreaEntryByAreaID(plrMover->GetAreaId());
        float depth = -500.0f;

        // Depth Hack for certain maps
        switch (plrMover->GetMapId())
        {
            case 617: // Dalaran Sewers
                depth = 3.0f;
                break;
            case 618: // Ring of Valor
                depth = 28.0f;
                break;
            case 726: // Twin Peaks
                depth = -120.0f;
                break;
            case 657: // instance the vortex pinnacle
                depth = 500.0f;
                break;
            default:
                if (zone)
                    depth = zone->MaxDepth;
                break;
        }

        if (movementInfo.pos.GetPositionZ() < depth)
        {
            if (InstanceScript* instance = plrMover->GetInstanceScript())
                if (instance->OnPlayerFalling(plrMover))
                    return;

            if (plrMover->InArena()) // in arena, dont kill the player but recover his position
                plrMover->NearTeleportTo(plrMover->GetLastFallPos());
            else if (plrMover->IsAlive()) // alive and undermap, kill!
            {
                plrMover->EnvironmentalDamage(DAMAGE_FALL_TO_VOID, GetPlayer()->GetMaxHealth());
                plrMover->KillPlayer();
                plrMover->SetFlag(PLAYER_FLAGS, PLAYER_FLAGS_IS_OUT_OF_BOUNDS);
            }
            else if (plrMover->HasFlag(PLAYER_FLAGS, PLAYER_FLAGS_GHOST)) // Teleport under map ghost to graveyard
                plrMover->RepopAtGraveyard();
        }
    }
}

void WorldSession::HandleForceSpeedChangeAck(WorldPacket &recvData)
{
    uint32 opcode = recvData.GetOpcode();

    /* extract packet */
    MovementInfo movementInfo;
    static MovementStatusElements const speedElement = MSEExtraFloat;
    Movement::ExtraMovementStatusElement extras(&speedElement);
    GetPlayer()->ReadMovementInfo(recvData, movementInfo, &extras);

    // now can skip not our packet
    if (_player->GetGUID() != movementInfo.guid)
    {
        recvData.rfinish();                   // prevent warnings spam
        return;
    }

    float newspeed = extras.Data.floatData;
    /*----------------*/

    // client ACK send one packet for mounted/run case and need skip all except last from its
    // in other cases anti-cheat check can be fail in false case
    UnitMoveType move_type;

    static char const* const move_type_name[MAX_MOVE_TYPE] =
    {
        "Walk",
        "Run",
        "RunBack",
        "Swim",
        "SwimBack",
        "TurnRate",
        "Flight",
        "FlightBack",
        "PitchRate"
    };

    switch (recvData.GetOpcode())
    {
        case CMSG_MOVE_FORCE_WALK_SPEED_CHANGE_ACK:        move_type = MOVE_WALK;        break;
        case CMSG_MOVE_FORCE_RUN_SPEED_CHANGE_ACK:         move_type = MOVE_RUN;         break;
        case CMSG_MOVE_FORCE_RUN_BACK_SPEED_CHANGE_ACK:    move_type = MOVE_RUN_BACK;    break;
        case CMSG_MOVE_FORCE_SWIM_SPEED_CHANGE_ACK:        move_type = MOVE_SWIM;        break;
        case CMSG_MOVE_FORCE_SWIM_BACK_SPEED_CHANGE_ACK:   move_type = MOVE_SWIM_BACK;   break;
        case CMSG_MOVE_FORCE_TURN_RATE_CHANGE_ACK:         move_type = MOVE_TURN_RATE;   break;
        case CMSG_MOVE_FORCE_FLIGHT_SPEED_CHANGE_ACK:      move_type = MOVE_FLIGHT;      break;
        case CMSG_MOVE_FORCE_FLIGHT_BACK_SPEED_CHANGE_ACK: move_type = MOVE_FLIGHT_BACK; break;
        case CMSG_MOVE_FORCE_PITCH_RATE_CHANGE_ACK:        move_type = MOVE_PITCH_RATE;  break;
        default:
            TC_LOG_ERROR("network", "WorldSession::HandleForceSpeedChangeAck: Unknown move type opcode: %u", recvData.GetOpcode());
            return;
    }

    // skip all forced speed changes except last and unexpected
    // in run/mounted case used one ACK and it must be skipped. m_forced_speed_changes[MOVE_RUN] store both.
    if (_player->m_forced_speed_changes[move_type] > 0)
    {
        --_player->m_forced_speed_changes[move_type];
        if (_player->m_forced_speed_changes[move_type] > 0)
            return;
    }

    if (!_player->GetTransport() && fabs(_player->GetSpeed(move_type) - newspeed) > 0.01f)
    {
        if (_player->GetSpeed(move_type) > newspeed)         // must be greater - just correct
        {
            TC_LOG_ERROR("network", "%sSpeedChange player %s is NOT correct (must be %f instead %f), force set to correct value",
                move_type_name[move_type], _player->GetName().c_str(), _player->GetSpeed(move_type), newspeed);
            _player->SetSpeed(move_type, _player->GetSpeedRate(move_type), true);
        }
        else                                                // must be lesser - cheating
        {
            TC_LOG_DEBUG("misc", "Player %s from account id %u kicked for incorrect speed (must be %f instead %f)",
                _player->GetName().c_str(), _player->GetSession()->GetAccountId(), _player->GetSpeed(move_type), newspeed);
            _player->GetSession()->KickPlayer();
        }
    }
}

void WorldSession::HandleSetActiveMoverOpcode(WorldPacket& recvPacket)
{
    TC_LOG_DEBUG("network", "WORLD: Recvd CMSG_SET_ACTIVE_MOVER");

    ObjectGuid guid;

    guid.bit(7, recvPacket.ReadBit());
    guid.bit(2, recvPacket.ReadBit());
    guid.bit(1, recvPacket.ReadBit());
    guid.bit(0, recvPacket.ReadBit());
    guid.bit(4, recvPacket.ReadBit());
    guid.bit(5, recvPacket.ReadBit());
    guid.bit(6, recvPacket.ReadBit());
    guid.bit(3, recvPacket.ReadBit());

    recvPacket.ReadByteSeq(guid.bit(3));
    recvPacket.ReadByteSeq(guid.bit(2));
    recvPacket.ReadByteSeq(guid.bit(4));
    recvPacket.ReadByteSeq(guid.bit(0));
    recvPacket.ReadByteSeq(guid.bit(5));
    recvPacket.ReadByteSeq(guid.bit(1));
    recvPacket.ReadByteSeq(guid.bit(6));
    recvPacket.ReadByteSeq(guid.bit(7));

    if (GetPlayer()->IsInWorld())
    {
        if (_player->m_mover->GetGUID() != guid)
            TC_LOG_DEBUG("network", "HandleSetActiveMoverOpcode: incorrect mover guid: mover is %s and should be %s", guid.ToString().c_str(), _player->m_mover->GetGUID().ToString().c_str());
    }
}

void WorldSession::HandleMoveNotActiveMover(WorldPacket &recvData)
{
    TC_LOG_DEBUG("network", "WORLD: Recvd CMSG_MOVE_NOT_ACTIVE_MOVER");

    MovementInfo mi;
    GetPlayer()->ReadMovementInfo(recvData, mi);
    _player->m_movementInfo = mi;
}

void WorldSession::HandleMountSpecialAnimOpcode(WorldPacket& /*recvData*/)
{
    WorldPacket data(SMSG_MOUNTSPECIAL_ANIM, 8);
    data << uint64(GetPlayer()->GetGUID());

    GetPlayer()->SendMessageToSet(&data, false);
}

void WorldSession::HandleMoveKnockBackAck(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "CMSG_MOVE_KNOCK_BACK_ACK");

    Player* plMover = _player->m_mover->ToPlayer();
    if (plMover && plMover->IsBeingTeleported())
    {
        recvData.rfinish();
        return;
    }

    MovementInfo movementInfo;
    GetPlayer()->ReadMovementInfo(recvData, movementInfo);

    if (_player->m_mover->GetGUID() != movementInfo.guid)
        return;

    _player->m_movementInfo = movementInfo;

    WorldPacket data(SMSG_MOVE_UPDATE_KNOCK_BACK, 66);
    _player->WriteMovementInfo(data);
    _player->SendMessageToSet(&data, false);
    _player->m_lastSpeed = _player->m_lastKnockBackSpeed * 1.5f;
}

void WorldSession::HandleMoveHoverAck(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "CMSG_MOVE_HOVER_ACK");

    ObjectGuid guid;                                            // guid - unused
    recvData >> guid.ReadAsPacked();

    recvData.read_skip<uint32>();                          // unk

    MovementInfo movementInfo;
    GetPlayer()->ReadMovementInfo(recvData, movementInfo);

    recvData.read_skip<uint32>();                          // unk2
}

void WorldSession::HandleMoveWaterWalkAck(WorldPacket& recvData)
{
    TC_LOG_DEBUG("network", "CMSG_MOVE_WATER_WALK_ACK");

    recvData.rfinish();
}

void WorldSession::HandleSummonResponseOpcode(WorldPacket& recvData)
{
    if (!_player->IsAlive() || _player->IsInCombat())
        return;

    ObjectGuid summonerGuid;
    bool agree;
    recvData >> summonerGuid;
    recvData >> agree;

    _player->SummonIfPossible(agree);
}

void WorldSession::HandleSetCollisionHeightAck(WorldPacket& recvPacket)
{
    TC_LOG_DEBUG("network", "CMSG_MOVE_SET_COLLISION_HEIGHT_ACK");

    static MovementStatusElements const heightElement = MSEExtraFloat;
    Movement::ExtraMovementStatusElement extra(&heightElement);
    MovementInfo movementInfo;
    GetPlayer()->ReadMovementInfo(recvPacket, movementInfo, &extra);
}
