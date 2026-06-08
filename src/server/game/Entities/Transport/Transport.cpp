/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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
#include "Transport.h"
#include "MapManager.h"
#include "ObjectMgr.h"
#include "Path.h"
#include "ScriptMgr.h"
#include "WorldPacket.h"
#include "DBCStores.h"
#include "World.h"
#include "GameObjectAI.h"
#include "Vehicle.h"
#include "MapReference.h"
#include "Player.h"
#include "Cell.h"
#include "Totem.h"

void Transport::UpdatePassengersPositions(PassengerSet& passengers)
{
    for (PassengerSet::iterator itr = passengers.begin(); itr != passengers.end(); ++itr)
    {
        WorldObject* passenger = *itr;

        if (passenger->GetTypeId() != TYPEID_PLAYER && (!passenger->IsInWorld() || passenger->GetTransport() != this))
        {
            TC_LOG_ERROR("developer", "Transport::UpdatePassengersPositions passenger %u is not on transport %u or not in world!", passenger->GetEntry(), GetEntry());
            itr = passengers.erase(itr);
            continue;
        }

        // transport teleported but passenger not yet (can happen for players)
        if (passenger->GetMap() != GetMap())
            continue;

        // if passenger is on vehicle we have to assume the vehicle is also on transport
        // and its the vehicle that will be updating its passengers
        if (Unit* unit = passenger->ToUnit())
            if (unit->GetVehicle())
                continue;

        // Do not use Unit::UpdatePosition here, we don't want to remove auras
        // as if regular movement occurred
        float x, y, z, o;
        passenger->m_movementInfo.transport.pos.GetPosition(x, y, z, o);
        CalculatePassengerPosition(x, y, z, &o);
        switch (passenger->GetTypeId())
        {
            case TYPEID_UNIT:
            {
                Creature* creature = passenger->ToCreature();
                GetMap()->CreatureRelocation(creature, x, y, z, o, false);
                creature->GetTransportHomePosition(x, y, z, o);
                CalculatePassengerPosition(x, y, z, &o);
                creature->SetHomePosition(x, y, z, o);
                break;
            }
            case TYPEID_PLAYER:
                //relocate only passengers in world and skip any player that might be still logging in/teleporting
                if (passenger->IsInWorld())
                    GetMap()->PlayerRelocation(passenger->ToPlayer(), x, y, z, o);
                break;
            case TYPEID_GAMEOBJECT:
                GetMap()->GameObjectRelocation(passenger->ToGameObject(), x, y, z, o, false);
                break;
            case TYPEID_DYNAMICOBJECT:
                GetMap()->DynamicObjectRelocation(passenger->ToDynObject(), x, y, z, o);
                break;
            default:
                break;
        }

        if (Unit* unit = passenger->ToUnit())
            if (Vehicle* vehicle = unit->GetVehicleKit())
                vehicle->RelocatePassengers();
    }
}

void Transport::BuildUpdate(UpdateDataMapType& data_map)
{
    Map::PlayerList const& players = GetMap()->GetPlayers();
    if (players.isEmpty())
        return;

    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
        BuildFieldsUpdate(itr->GetSource(), data_map);

    ClearUpdateMask(true);
}

void Transport::CleanupsBeforeDelete(bool finalCleanup /*= true*/)
{
    UnloadStaticPassengers();
    while (!passengers_.empty())
    {
        WorldObject* obj = *passengers_.begin();
        RemovePassenger(obj);
    }

    GameObject::CleanupsBeforeDelete(finalCleanup);
}

void Transport::AddPassenger(WorldObject* passenger)
{
    if (!IsInWorld())
        return;

    if (passengers_.insert(passenger).second)
    {
        passenger->SetTransport(this);
        passenger->m_movementInfo.transport.guid = GetGUID();
        TC_LOG_DEBUG("entities.transport", "Object %s boarded transport %s.", passenger->GetName().c_str(), GetName().c_str());

        if (Player* plr = passenger->ToPlayer())
            sScriptMgr->OnAddPassenger(this, plr);
    }
}

void Transport::RemovePassenger(WorldObject* passenger)
{
    bool erased = false;
    if (passengerTeleportItr_ != passengers_.end())
    {
        PassengerSet::iterator itr = passengers_.find(passenger);
        if (itr != passengers_.end())
        {
            if (itr == passengerTeleportItr_)
                ++passengerTeleportItr_;

            passengers_.erase(itr);
            erased = true;
        }
    }
    else
        erased = passengers_.erase(passenger) > 0;

    if (erased || staticPassengers_.erase(passenger)) // static passenger can remove itself in case of grid unload
    {
        passenger->SetTransport(NULL);
        passenger->m_movementInfo.transport.Reset();
        TC_LOG_DEBUG("entities.transport", "Object %s removed from transport %s.", passenger->GetName().c_str(), GetName().c_str());

        if (Player* plr = passenger->ToPlayer())
            sScriptMgr->OnRemovePassenger(this, plr);
    }
}

Creature* Transport::CreateNPCPassenger(uint32 guid, CreatureData const* data)
{
    Map* map = GetMap();
    Creature* creature = new Creature();

    if (!creature->LoadCreatureFromDB(guid, map, false))
    {
        delete creature;
        return NULL;
    }

    ASSERT(data);

    float x = data->posX;
    float y = data->posY;
    float z = data->posZ;
    float o = data->orientation;

    creature->SetTransport(this);
    creature->m_movementInfo.transport.guid = GetGUID();
    creature->m_movementInfo.transport.pos.Relocate(x, y, z, o);
    CalculatePassengerPosition(x, y, z, &o);
    creature->Relocate(x, y, z, o);
    creature->SetHomePosition(creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ(), creature->GetOrientation());
    creature->SetTransportHomePosition(creature->m_movementInfo.transport.pos);

    /// @HACK - transport models are not added to map's dynamic LoS calculations
    ///         because the current GameObjectModel cannot be moved without recreating
    creature->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);

    if (!creature->IsPositionValid())
    {
        TC_LOG_ERROR("entities.transport", "Creature (guidlow %d, entry %d) not created. Suggested coordinates aren't valid (X: %f Y: %f)", creature->GetGUID().GetCounter(), creature->GetEntry(), creature->GetPositionX(), creature->GetPositionY());
        delete creature;
        return NULL;
    }

    if (data->phaseMask)
        creature->SetPhaseMask(data->phaseMask, true);
    else
        creature->SetPhaseMask(GetPhaseMask(), true);

    if (!map->AddToMap(creature))
    {
        delete creature;
        return NULL;
    }

    staticPassengers_.insert(creature);
    sScriptMgr->OnAddCreaturePassenger(this, creature);
    return creature;
}

GameObject* Transport::CreateGOPassenger(uint32 guid, GameObjectData const* data)
{
    Map* map = GetMap();
    GameObject* go = new GameObject();

    if (!go->LoadGameObjectFromDB(guid, map, false))
    {
        delete go;
        return NULL;
    }

    ASSERT(data);

    float x = data->posX;
    float y = data->posY;
    float z = data->posZ;
    float o = data->orientation;

    go->SetTransport(this);
    go->m_movementInfo.transport.guid = GetGUID();
    go->m_movementInfo.transport.pos.Relocate(x, y, z, o);
    CalculatePassengerPosition(x, y, z, &o);
    go->Relocate(x, y, z, o);

    if (!go->IsPositionValid())
    {
        TC_LOG_ERROR("entities.transport", "GameObject (guidlow %d, entry %d) not created. Suggested coordinates aren't valid (X: %f Y: %f)", go->GetGUID().GetCounter(), go->GetEntry(), go->GetPositionX(), go->GetPositionY());
        delete go;
        return NULL;
    }

    if (!map->AddToMap(go))
    {
        delete go;
        return NULL;
    }

    staticPassengers_.insert(go);
    return go;
}

TempSummon* Transport::SummonPassenger(uint32 entry, Position const& pos, TempSummonType summonType, SummonPropertiesEntry const* properties /*= NULL*/, uint32 duration /*= 0*/, Unit* summoner /*= NULL*/, uint32 spellId /*= 0*/, uint32 vehId /*= 0*/)
{
    Map* map = FindMap();
    if (!map)
        return NULL;

    uint32 mask = UNIT_MASK_SUMMON;
    if (properties)
    {
        switch (properties->Category)
        {
            case SUMMON_CATEGORY_PET:
                mask = UNIT_MASK_GUARDIAN;
                break;
            case SUMMON_CATEGORY_PUPPET:
                mask = UNIT_MASK_PUPPET;
                break;
            case SUMMON_CATEGORY_VEHICLE:
                mask = UNIT_MASK_MINION;
                break;
            case SUMMON_CATEGORY_WILD:
            case SUMMON_CATEGORY_ALLY:
            case SUMMON_CATEGORY_UNK:
            {
                switch (properties->Type)
                {
                    case SUMMON_TYPE_MINION:
                    case SUMMON_TYPE_GUARDIAN:
                    case SUMMON_TYPE_GUARDIAN2:
                        mask = UNIT_MASK_GUARDIAN;
                        break;
                    case SUMMON_TYPE_TOTEM:
                    case SUMMON_TYPE_LIGHTWELL:
                        mask = UNIT_MASK_TOTEM;
                        break;
                    case SUMMON_TYPE_VEHICLE:
                    case SUMMON_TYPE_VEHICLE2:
                        mask = UNIT_MASK_SUMMON;
                        break;
                    case SUMMON_TYPE_MINIPET:
                        mask = UNIT_MASK_MINION;
                        break;
                    default:
                        if (properties->Flags & 512) // Mirror Image, Summon Gargoyle
                            mask = UNIT_MASK_GUARDIAN;
                        break;
                }
                break;
            }
            default:
                return NULL;
        }
    }

    uint32 phase = PHASEMASK_NORMAL;
    if (summoner)
        phase = summoner->GetPhaseMask();

    TempSummon* summon = NULL;
    switch (mask)
    {
        case UNIT_MASK_SUMMON:
            summon = new TempSummon(properties, summoner, false);
            break;
        case UNIT_MASK_GUARDIAN:
            summon = new Guardian(properties, summoner, false);
            break;
        case UNIT_MASK_PUPPET:
            summon = new Puppet(properties, summoner);
            break;
        case UNIT_MASK_TOTEM:
            summon = new Totem(properties, summoner);
            break;
        case UNIT_MASK_MINION:
            summon = new Minion(properties, summoner, false);
            break;
    }

    float x, y, z, o;
    pos.GetPosition(x, y, z, o);
    CalculatePassengerPosition(x, y, z, &o);

    if (!summon->Create(map->GenerateLowGuid<HighGuid::Unit>(), map, phase, entry, vehId, 0, x, y, z, o))
    {
        delete summon;
        return NULL;
    }

    summon->SetUInt32Value(UNIT_CREATED_BY_SPELL, spellId);

    summon->SetTransport(this);
    summon->m_movementInfo.transport.guid = GetGUID();
    summon->m_movementInfo.transport.pos.Relocate(pos);
    summon->Relocate(x, y, z, o);
    summon->SetHomePosition(x, y, z, o);
    summon->SetTransportHomePosition(pos);

    /// @HACK - transport models are not added to map's dynamic LoS calculations
    ///         because the current GameObjectModel cannot be moved without recreating
    summon->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);

    summon->InitStats(duration);

    if (!map->AddToMap<Creature>(summon))
    {
        delete summon;
        return NULL;
    }

    staticPassengers_.insert(summon);

    summon->InitSummon();
    summon->SetTempSummonType(summonType);

    return summon;
}

GameObject* Transport::SummonGOPassenger(uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, uint32 respawnTime, WorldObject* summoner, uint32 phaseMask, GOState state)
{
    Map* map = FindMap();
    if (!map)
        return NULL;

    GameObjectTemplate const* goinfo = sObjectMgr->GetGameObjectTemplate(entry);
    if (!goinfo)
    {
        TC_LOG_ERROR("entities.transport", "Gameobject template %u not found in database!", entry);
        return NULL;
    }

    GameObject* go = new GameObject();

    go->SetTransport(this);
    go->m_movementInfo.transport.guid = GetGUID();
    go->m_movementInfo.transport.pos.Relocate(x, y, z, ang);
    CalculatePassengerPosition(x, y, z, &ang);
    go->Relocate(x, y, z, ang);

    if (!go->Create(map->GenerateLowGuid<HighGuid::GameObject>(), entry, map, phaseMask, x, y, z, ang, rotation0, rotation1, rotation2, rotation3, 100, state))
    {
        delete go;
        return NULL;
    }

    if (!map->AddToMap(go))
    {
        delete go;
        return NULL;
    }

    go->SetRespawnTime(respawnTime);

    if (summoner && (summoner->GetTypeId() == TYPEID_PLAYER || summoner->GetTypeId() == TYPEID_UNIT))
    {
        summoner->ToUnit()->AddGameObject(go);

        if (Creature* creature = summoner->ToCreature())
        if (creature->IsAIEnabled())
            creature->AI()->JustSummonedGO(go);
    }
    else
        go->SetSpawnedByDefault(false);

    staticPassengers_.insert(go);
    return go;
}

void Transport::UpdatePosition(float x, float y, float z, float o)
{
    bool newActive = GetMap()->IsGridLoaded(x, y);
    Cell oldCell(GetPositionX(), GetPositionY());

    Relocate(x, y, z, o);
    UpdateModelPosition();

    UpdatePassengersPositions(passengers_);

    /* There are four possible scenarios that trigger loading/unloading passengers:
      1. transport moves from inactive to active grid
      2. the grid that transport is currently in becomes active
      3. transport moves from active to inactive grid
      4. the grid that transport is currently in unloads
    */
    if (staticPassengers_.empty() && newActive) // 1.
        LoadStaticPassengers();
    else if (!staticPassengers_.empty() && !newActive && oldCell.DiffGrid(Cell(GetPositionX(), GetPositionY()))) // 3.
        UnloadStaticPassengers();
    else
        UpdatePassengersPositions(staticPassengers_);
    // 4. is handed by grid unload
}

void Transport::LoadStaticPassengers()
{
    if (!ToMOTransport())
        return;

    if (uint32 mapId = GetGOInfo()->moTransport.mapID)
    {
        CellObjectGuidsMap const& cells = sObjectMgr->GetMapObjectGuids(mapId, GetMap()->GetSpawnMode());
        CellGuidSet::const_iterator guidEnd;
        for (CellObjectGuidsMap::const_iterator cellItr = cells.begin(); cellItr != cells.end(); ++cellItr)
        {
            // Creatures on transport
            guidEnd = cellItr->second.creatures.end();
            for (CellGuidSet::const_iterator guidItr = cellItr->second.creatures.begin(); guidItr != guidEnd; ++guidItr)
                CreateNPCPassenger(*guidItr, sObjectMgr->GetCreatureData(*guidItr));

            // GameObjects on transport
            guidEnd = cellItr->second.gameobjects.end();
            for (CellGuidSet::const_iterator guidItr = cellItr->second.gameobjects.begin(); guidItr != guidEnd; ++guidItr)
                CreateGOPassenger(*guidItr, sObjectMgr->GetGOData(*guidItr));
        }
    }
}

void Transport::UnloadStaticPassengers()
{
    while (!staticPassengers_.empty())
    {
        WorldObject* obj = *staticPassengers_.begin();
        obj->AddObjectToRemoveList();   // also removes from staticPassengers_
    }
}

MOTransport::MOTransport()
    : Transport()
    , transportInfo_(NULL)
    , triggeredArrivalEvent_(false)
    , triggeredDepartureEvent_(false)
    , delayedAddModel_(false)
    , delayedTeleport_(false)
{
    m_updateFlag = UPDATEFLAG_TRANSPORT | UPDATEFLAG_LOWGUID | UPDATEFLAG_STATIONARY_POSITION | UPDATEFLAG_ROTATION;
}

MOTransport::~MOTransport()
{
    ASSERT(passengers_.empty());
    UnloadStaticPassengers();
}

bool MOTransport::Create(uint32 guidlow, uint32 entry, uint32 mapid, float x, float y, float z, float ang, uint32 animprogress)
{
    Relocate(x, y, z, ang);

    if (!IsPositionValid())
    {
        TC_LOG_ERROR("entities.transport", "Transport (GUID: %u) not created. Suggested coordinates isn't valid (X: %f Y: %f)",
            guidlow, x, y);
        return false;
    }

    Object::_Create(guidlow, 0, HighGuid::Mo_Transport);

    GameObjectTemplate const* goinfo = sObjectMgr->GetGameObjectTemplate(entry);

    if (!goinfo)
    {
        TC_LOG_ERROR("sql.sql", "Transport not created: entry in `gameobject_template` not found, guidlow: %u map: %u  (X: %f Y: %f Z: %f) ang: %f", guidlow, mapid, x, y, z, ang);
        return false;
    }

    m_goInfo = goinfo;

    MOTransportTemplate const* tInfo = sTransportMgr->GetMOTransportTemplate(entry);
    if (!tInfo)
    {
        TC_LOG_ERROR("sql.sql", "Transport %u (name: %s) will not be created, missing `transport_template` entry.", entry, goinfo->name.c_str());
        return false;
    }

    transportInfo_ = tInfo;

    // initialize waypoints
    nextFrame_ = tInfo->keyFrames.begin();
    currentFrame_ = nextFrame_++;
    triggeredArrivalEvent_ = false;
    triggeredDepartureEvent_ = false;

    m_goValue.Transport.PathProgress = 0;
    SetObjectScale(goinfo->size);
    SetFaction(goinfo->faction);
    SetUInt32Value(GAMEOBJECT_FLAGS, goinfo->flags);
    SetPeriod(tInfo->pathTime);
    SetEntry(goinfo->entry);
    SetDisplayId(goinfo->displayId);
    SetGoState(!goinfo->moTransport.canBeStopped ? GO_STATE_READY : GO_STATE_ACTIVE);
    SetGoType(GAMEOBJECT_TYPE_MO_TRANSPORT);
    SetGoAnimProgress(animprogress);
    SetName(goinfo->name);
    UpdateRotationFields(0.0f, 0.0f, 0.0f, 1.0f);

    m_model = GameObjectModel::Create(*this);
    return true;
}

void MOTransport::Update(uint32 diff)
{
    uint32 const positionUpdateDelay = 200;

    if (AI())
        AI()->UpdateAI(diff);
    else if (!AIM_Initialize())
        TC_LOG_ERROR("entities.transport", "Could not initialize GameObjectAI for MOTransport");

    if (GetKeyFrames().size() <= 1)
        return;

    if (IsMoving() || !pendingStop_)
        m_goValue.Transport.PathProgress += diff;

    uint32 timer = m_goValue.Transport.PathProgress % GetTransportPeriod();

    // Set current waypoint
    // Desired outcome: currentFrame_->DepartureTime < timer < nextFrame_->ArriveTime
    // ... arrive | ... delay ... | departure
    //      event /         event /
    for (;;)
    {
        if (timer >= currentFrame_->ArriveTime)
        {
            if (!triggeredArrivalEvent_)
            {
                DoEventIfAny(*currentFrame_, false);
                triggeredArrivalEvent_ = true;
            }

            if (timer < currentFrame_->DepartureTime)
            {
                SetMoving(false);
                if (pendingStop_ && GetGoState() != GO_STATE_READY)
                {
                    SetGoState(GO_STATE_READY);
                    m_goValue.Transport.PathProgress = (m_goValue.Transport.PathProgress / GetTransportPeriod());
                    m_goValue.Transport.PathProgress *= GetTransportPeriod();
                    m_goValue.Transport.PathProgress += currentFrame_->ArriveTime;
                }
                break;  // its a stop frame and we are waiting
            }
        }

        if (timer >= currentFrame_->DepartureTime && !triggeredDepartureEvent_)
        {
            DoEventIfAny(*currentFrame_, true); // departure event
            triggeredDepartureEvent_ = true;
        }

        // not waiting anymore
        SetMoving(true);

        // Enable movement
        if (GetGOInfo()->moTransport.canBeStopped)
            SetGoState(GO_STATE_ACTIVE);

        if (timer >= currentFrame_->DepartureTime && timer < currentFrame_->NextArriveTime)
            break;  // found current waypoint

        MoveToNextWaypoint();

        sScriptMgr->OnRelocate(this, currentFrame_->Node->index, currentFrame_->Node->mapid, currentFrame_->Node->x, currentFrame_->Node->y, currentFrame_->Node->z);

        //TC_LOG_DEBUG("entities.transport", "Transport %u (%s) moved to node %u %u %f %f %f", GetEntry(), GetName().c_str(), currentFrame_->Node->index, currentFrame_->Node->mapid, currentFrame_->Node->x, currentFrame_->Node->y, currentFrame_->Node->z);

        // Departure event
        if (currentFrame_->IsTeleportFrame())
            if (TeleportTransport(nextFrame_->Node->mapid, nextFrame_->Node->x, nextFrame_->Node->y, nextFrame_->Node->z, nextFrame_->InitialOrientation))
                return; // Update more in new map thread
    }

    // Add model to map after we are fully done with moving maps
    if (delayedAddModel_)
    {
        delayedAddModel_ = false;
        if (m_model)
            GetMap()->InsertGameObjectModel(*m_model);
    }

    // Set position
    positionChangeTimer_.Update(diff);
    if (positionChangeTimer_.Passed())
    {
        positionChangeTimer_.Reset(positionUpdateDelay);
        if (IsMoving())
        {
            float t = CalculateSegmentPos(float(timer) * 0.001f);
            G3D::Vector3 pos, dir;
            currentFrame_->Spline->evaluate_percent(currentFrame_->Index, t, pos);
            currentFrame_->Spline->evaluate_derivative(currentFrame_->Index, t, dir);
            UpdatePosition(pos.x, pos.y, pos.z, std::atan2(dir.y, dir.x) + float(M_PI));
        }
        else
        {
            /* There are four possible scenarios that trigger loading/unloading passengers:
              1. transport moves from inactive to active grid
              2. the grid that transport is currently in becomes active
              3. transport moves from active to inactive grid
              4. the grid that transport is currently in unloads
            */
            bool gridActive = GetMap()->IsGridLoaded(GetPositionX(), GetPositionY());

            if (staticPassengers_.empty() && gridActive) // 2.
                LoadStaticPassengers();
            else if (!staticPassengers_.empty() && !gridActive)
                // 4. - if transports stopped on grid edge, some passengers can remain in active grids
                //      unload all static passengers otherwise passengers won't load correctly when the grid that transport is currently in becomes active
                UnloadStaticPassengers();
        }
    }

    sScriptMgr->OnTransportUpdate(this, diff);
}

void MOTransport::DelayedUpdate(uint32 /*diff*/)
{
    if (GetKeyFrames().size() <= 1)
        return;

    DelayedTeleportTransport();
}

void MOTransport::EnableMovement(bool enabled)
{
    if (!GetGOInfo()->moTransport.canBeStopped)
        return;

    pendingStop_ = !enabled;
}

void MOTransport::MoveToNextWaypoint()
{
    // Clear events flagging
    triggeredArrivalEvent_ = false;
    triggeredDepartureEvent_ = false;

    // Set frames
    currentFrame_ = nextFrame_++;
    if (nextFrame_ == GetKeyFrames().end())
        nextFrame_ = GetKeyFrames().begin();
}

float MOTransport::CalculateSegmentPos(float now)
{
    KeyFrame const& frame = *currentFrame_;
    const float speed = float(m_goInfo->moTransport.moveSpeed);
    const float accel = float(m_goInfo->moTransport.accelRate);
    float timeSinceStop = frame.TimeFrom + (now - (1.0f/IN_MILLISECONDS) * frame.DepartureTime);
    float timeUntilStop = frame.TimeTo - (now - (1.0f/IN_MILLISECONDS) * frame.DepartureTime);
    float segmentPos, dist;
    float accelTime = transportInfo_->accelTime;
    float accelDist = transportInfo_->accelDist;
    // calculate from nearest stop, less confusing calculation...
    if (timeSinceStop < timeUntilStop)
    {
        if (timeSinceStop < accelTime)
            dist = 0.5f * accel * timeSinceStop * timeSinceStop;
        else
            dist = accelDist + (timeSinceStop - accelTime) * speed;
        segmentPos = dist - frame.DistSinceStop;
    }
    else
    {
        if (timeUntilStop < transportInfo_->accelTime)
            dist = 0.5f * accel * timeUntilStop * timeUntilStop;
        else
            dist = accelDist + (timeUntilStop - accelTime) * speed;
        segmentPos = frame.DistUntilStop - dist;
    }

    return segmentPos / frame.NextDistFromPrev;
}

bool MOTransport::TeleportTransport(uint32 newMapid, float x, float y, float z, float o)
{
    Map const* oldMap = GetMap();

    if (oldMap->GetId() != newMapid)
    {
        delayedTeleport_ = true;
        UnloadStaticPassengers();
        return true;
    }
    else
    {
        // Teleport players, they need to know it
        for (PassengerSet::iterator itr = passengers_.begin(), next; itr != passengers_.end(); itr = next)
        {
            next = itr; ++next;

            if ((*itr)->GetTypeId() == TYPEID_PLAYER)
            {
                float destX, destY, destZ, destO;
                (*itr)->m_movementInfo.transport.pos.GetPosition(destX, destY, destZ, destO);
                TransportBase::CalculatePassengerPosition(destX, destY, destZ, &destO, x, y, z, o);

                (*itr)->ToUnit()->NearTeleportTo(destX, destY, destZ, destO);
            }
        }

        UpdatePosition(x, y, z, o);
        return false;
    }
}

void MOTransport::DelayedTeleportTransport()
{
    if (!delayedTeleport_)
        return;

    delayedTeleport_ = false;
    Map* newMap = sMapMgr->CreateBaseMap(nextFrame_->Node->mapid);
    GetMap()->RemoveFromMap<Transport>(this, false);
    SetMap(newMap);

    float x = nextFrame_->Node->x,
          y = nextFrame_->Node->y,
          z = nextFrame_->Node->z,
          o =nextFrame_->InitialOrientation;

    for (passengerTeleportItr_ = passengers_.begin(); passengerTeleportItr_ != passengers_.end();)
    {
        WorldObject* obj = (*passengerTeleportItr_++);

        float destX, destY, destZ, destO;
        obj->m_movementInfo.transport.pos.GetPosition(destX, destY, destZ, destO);
        TransportBase::CalculatePassengerPosition(destX, destY, destZ, &destO, x, y, z, o);

        switch (obj->GetTypeId())
        {
            case TYPEID_PLAYER:
                if (!obj->ToPlayer()->TeleportTo(nextFrame_->Node->mapid, destX, destY, destZ, destO, TELE_TO_NOT_LEAVE_TRANSPORT))
                    RemovePassenger(obj);
                break;
            case TYPEID_DYNAMICOBJECT:
                obj->AddObjectToRemoveList();
                break;
            default:
                RemovePassenger(obj);
                break;
        }
    }

    Relocate(x, y, z, o);
    GetMap()->AddToMap<Transport>(this);
}

void MOTransport::DoEventIfAny(KeyFrame const& node, bool departure)
{
    if (uint32 eventid = departure ? node.Node->departureEventID : node.Node->arrivalEventID)
    {
        //TC_LOG_DEBUG("maps.script", "Taxi %s event %u of node %u of %s path", departure ? "departure" : "arrival", eventid, node.Node->index, GetName().c_str());
        GetMap()->ScriptsStart(sEventScripts, eventid, this, this);
        EventInform(eventid);
    }
}

int32 MOTransport::GetPathProgress() const
{
    if (uint32 transportPeriod = GetTransportPeriod())
    {
        float timer = float(m_goValue.Transport.PathProgress % transportPeriod);
        return int16(timer / float(transportPeriod) * 65535.0f);
    }

    return -1;
}

SimpleTransport::SimpleTransport()
    : Transport()
    , originalGUID_(0)
    , animationInfo_(NULL)
    , stopFrames_(NULL)
    , currentSeg_(0)
    , currRotationSeg_(0)
    , segmentUpdateTimer_(0)
    , rotationUpdateTimer_(0)
    , stageUpdateTimer_(0)
    , timeToNextStage_(0)
    , stageIncrease_(true)
    , autoMove_(true)
    , segmentIncrease_(true)
    , stoppable_(false)
{
    m_updateFlag = UPDATEFLAG_TRANSPORT | UPDATEFLAG_LOWGUID | UPDATEFLAG_STATIONARY_POSITION | UPDATEFLAG_ROTATION;
}

SimpleTransport::~SimpleTransport()
{
    UnloadStaticPassengers();

    while (!passengers_.empty())
    {
        WorldObject* obj = *passengers_.begin();
        RemovePassenger(obj);
    }

    delete stopFrames_;
}

bool SimpleTransport::Create(uint32 originalGUID, uint32 guidlow, uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, bool autoMove)
{
    Relocate(x, y, z, ang);
    m_stationaryPosition.Relocate(x, y, z, ang);

    if (!IsPositionValid())
    {
        TC_LOG_ERROR("entities.transport", "Transport (GUID: %u) not created. Suggested coordinates isn't valid (X: %f Y: %f)", guidlow, x, y);
        return false;
    }

    Object::_Create(guidlow, 0, HighGuid::Mo_Transport);

    GameObjectTemplate const* goinfo = sObjectMgr->GetGameObjectTemplate(entry);

    if (!goinfo)
    {
        TC_LOG_ERROR("sql.sql", "Transport not created: entry in `gameobject_template` not found, guidlow: %u (X: %f Y: %f Z: %f) ang: %f", guidlow, x, y, z, ang);
        return false;
    }

    m_goInfo = goinfo;
    m_goValue.Transport.PathProgress = getMSTime();
    animationInfo_ = sTransportMgr->GetTransportAnimInfo(goinfo->entry);
    currentSeg_ = 0;
    stageUpdateTimer_ = 0;
    segmentUpdateTimer_ = 0;
    autoMove_ = autoMove;
    originalGUID_ = originalGUID;
    stopFrames_ = new std::vector<uint32>();
    timeToNextStage_ = 0;

    if (goinfo->transport.Timeto2ndfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto2ndfloor);

    if (goinfo->transport.Timeto3rdfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto3rdfloor);

    if (goinfo->transport.Timeto4thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto4thfloor);

    if (goinfo->transport.Timeto5thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto5thfloor);

    if (goinfo->transport.Timeto6thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto6thfloor);

    if (goinfo->transport.Timeto7thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto7thfloor);

    if (goinfo->transport.Timeto8thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto8thfloor);

    if (goinfo->transport.Timeto9thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto9thfloor);

    if (goinfo->transport.Timeto10thfloor > 0)
        stopFrames_->push_back(goinfo->transport.Timeto10thfloor);

    SetGoState(GOState(GO_STATE_TRANSPORT_SPECIAL + goinfo->transport.currentLevel));
    SetUInt32Value(GAMEOBJECT_LEVEL, m_goValue.Transport.PathProgress);
    SetObjectScale(goinfo->size);
    SetFaction(goinfo->faction);
    SetUInt32Value(GAMEOBJECT_FLAGS, goinfo->flags);
    SetEntry(goinfo->entry);
    SetDisplayId(goinfo->displayId);
    SetGoType(GAMEOBJECT_TYPE_SIMPLE_TRANSPORT);
    SetName(goinfo->name);
    UpdateRotationFields(rotation0, rotation1, rotation2, rotation3);
    m_model = GameObjectModel::Create(*this);
    stoppable_ = GetTotalStageCount();

    if (autoMove_ && stoppable_)
    {
        SetMoving(false);
        TransportMoveToStage(1);
    }
    else
        SetMoving(autoMove_);

    return true;
}

void SimpleTransport::Update(uint32 diff)
{
    if (AI())
        AI()->UpdateAI(diff);
    else if (!AIM_Initialize())
        TC_LOG_ERROR("entities.transport", "Could not initialize GameObjectAI for SimpleTransport");

    if (!IsMoving() || !animationInfo_)
        return;

    bool updateRotation = false;
    TransportRotationEntry const* nextRotNode = animationInfo_->GetRotationNode(currRotationSeg_);

    if (nextRotNode)
    {
        if (segmentIncrease_)
        {
            rotationUpdateTimer_ += diff;

            if (nextRotNode->TimeSeg <= rotationUpdateTimer_)
            {
                ++currRotationSeg_;
                updateRotation = true;

                if (!stoppable_ && currRotationSeg_ == animationInfo_->GetLastRotationSegmentId())
                {
                    currRotationSeg_ = 0;
                    rotationUpdateTimer_ = 0;
                }
            }
        }
        else
        {
            if (rotationUpdateTimer_ > diff)
                rotationUpdateTimer_ -= diff;
            else
                rotationUpdateTimer_ = 0;

            if (nextRotNode->TimeSeg >= rotationUpdateTimer_)
            {
                if (currRotationSeg_)
                    --currRotationSeg_;

                updateRotation = true;
            }
        }

        // Rotation node reached
        if (updateRotation)
        {
            SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_);

            if (trans)
            {
                float r0, r1, r2, r3;
                r0 = trans->rotation0;
                r1 = trans->rotation1;
                r2 = trans->rotation2;
                r3 = trans->rotation3;

                r0 += nextRotNode->X;
                r1 += nextRotNode->Y;
                r2 += nextRotNode->Z;
                r3 += nextRotNode->W;

                UpdateRotationFields(r0, r1, r2, r3);
            }
        }
    }

    TransportAnimationEntry const* nextAnimNode = animationInfo_->GetAnimNode(currentSeg_);

    if (nextAnimNode)
    {
        bool updatePosition = false;

        if (segmentIncrease_)
        {
            segmentUpdateTimer_ += diff;

            if (nextAnimNode->TimeSeg <= segmentUpdateTimer_)
            {
                ++currentSeg_;
                updatePosition = true;

                if (!stoppable_ && currentSeg_ == animationInfo_->GetLastSegmentId())
                {
                    segmentUpdateTimer_ = 0;
                    currentSeg_ = 0;
                }
            }
        }
        else
        {
            if (segmentUpdateTimer_ > diff)
                segmentUpdateTimer_ -= diff;
            else
                segmentUpdateTimer_ = 0;

            if (nextAnimNode->TimeSeg >= segmentUpdateTimer_)
            {
                if (currentSeg_)
                    --currentSeg_;

                updatePosition = true;
            }
        }

        // Node reached
        if (updatePosition)
        {
            SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_);

            if (trans)
            {
                float x, y, z;
                x = trans->position_x;
                y = trans->position_y;
                z = trans->position_z;

                x += nextAnimNode->X;
                y += nextAnimNode->Y;
                z += nextAnimNode->Z;

                UpdatePosition(x, y, z, GetOrientation());
            }
        }
    }

    // Timer to check when transport would reached selected stage
    stageUpdateTimer_ += diff;

    if (stageUpdateTimer_ >= timeToNextStage_)
    {
        SetMoving(false);
        stageUpdateTimer_ = 0;

        // Reset segment timer to current stage timer, prevent desync
        uint32 currStage = GetCurrentStage();
        segmentUpdateTimer_ = currStage > 0 ? stopFrames_->at(currStage - 1) : 0;

        if (autoMove_ && GetTotalStageCount())
        {
            if (currStage < GetTotalStageCount())
                TransportMoveToStage(currStage + 1);
            else
                TransportMoveToStage(0);
        }
    }
}

void SimpleTransport::TransportMoveToStage(uint32 nextStage)
{
    if (IsMoving())
        return;

    uint32 totalStages = GetTotalStageCount();
    uint32 currStage = GetCurrentStage();

    if (currStage == nextStage || nextStage > totalStages)
        return;

    uint32 timeToCurrStage = currStage > 0 ? stopFrames_->at(currStage - 1) : 0;
    uint32 timeToNextStage = nextStage > 0 ? stopFrames_->at(nextStage - 1) : 0;

    if (nextStage > currStage)
    {
        stageIncrease_ = true;
        segmentIncrease_ = true;
        timeToNextStage -= timeToCurrStage;
    }
    else
    {
        timeToNextStage = timeToCurrStage - timeToNextStage;
        stageIncrease_ = false;
        segmentIncrease_ = false;

        // Transport on last stage and going to first 
        if (totalStages == currStage && nextStage == 0)
        {
            if (TransportAnimationEntry const* currNode = animationInfo_->GetAnimNode(currStage - 1))
            {
                segmentIncrease_ = true;
                timeToNextStage = GetTransportPeriod() - timeToCurrStage;
            }
        }
    }

    SetMoving(true);
    timeToNextStage_ = timeToNextStage;
    stageUpdateTimer_ = 0;
    m_goValue.Transport.PathProgress = getMSTime() + timeToNextStage;
    SetUInt32Value(GAMEOBJECT_LEVEL, m_goValue.Transport.PathProgress);
    SetGoState(GOState(GO_STATE_TRANSPORT_SPECIAL + nextStage));
}

float SimpleTransport::GetStationaryX() const
{
    if (SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_))
        return trans->position_x;

    return GetPositionX();
}

float SimpleTransport::GetStationaryY() const
{
    if (SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_))
        return trans->position_y;

    return GetPositionY();
}

float SimpleTransport::GetStationaryZ() const
{
    if (SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_))
        return trans->position_z;

    return GetPositionZ();
}

float SimpleTransport::GetStationaryO() const
{
    if (SimpleTransportTemplate const* trans = sTransportMgr->GetSimpleTransportTemplate(originalGUID_))
        return trans->orientation;

    return GetOrientation();
}

uint32 SimpleTransport::GetTransportPeriod() const
{
    if (!animationInfo_)
        return 0;

    return animationInfo_->GetTransportPeriod();
}

int32 SimpleTransport::GetPathProgress() const
{
    if (uint32 transportPeriod = GetTransportPeriod())
    {
        int32 pathProgress = stageIncrease_ ? int32(stageUpdateTimer_) : -int32(stageUpdateTimer_);
        float timer = float(pathProgress % transportPeriod);
        return int16(timer / float(transportPeriod) * 65535.0f);
    }

    return -1;
}
