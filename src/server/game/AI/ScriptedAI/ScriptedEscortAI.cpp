/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "CreatureTextMgr.h"
#include "Group.h"

enum Points
{
    POINT_HOME          = 0xFFFFFE
};

npc_escortAI::npc_escortAI(Creature* creature) : ScriptedAI(creature),
    m_uiWPWaitTimer(2500),
    m_uiPlayerCheckTimer(1000),
    m_uiResetTimer(60000),
    m_uiUpdateVisTimer(0),
    m_uiEscortState(STATE_ESCORT_NONE),
    MaxPlayerDistance(DEFAULT_MAX_PLAYER_DISTANCE),
    m_pQuestForEscort(NULL),
    m_bIsActiveAttacker(true),
    m_bIsRunning(false),
    wpEnd(false),
    DespawnAtFar(true),
    DespawnAtEnd(true),
    HasImmuneToNPCFlags(false),
    HasImmuneToPCFlags(false),
    isOriginalEscort(true),
    summons(me)
{
    me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, ObjectGuid::Empty);
}

void npc_escortAI::ForceRespawn(uint32 respawnTime)
{
    if (me->IsAlive())
        me->setDeathState(JUST_DIED);
    else if (me->getDeathState() != CORPSE)
        me->setDeathState(CORPSE);

    summons.DespawnAll();
    me->setActive(false);
    me->RemoveCorpse(false);
    me->SetRespawnTime(respawnTime);
}

void npc_escortAI::Despawn()
{
    if (Creature* original = ObjectAccessor::GetCreature(*me, originalGUID))
    {
        if (m_playerGUID)
            if (auto ai = ENSURE_AI(npc_escortAI, original->AI()))
                ai->playersAtEscort.remove(m_playerGUID);

        original->UpdateObjectVisibility();
    }

    summons.DespawnAll();
    me->DespawnOrUnsummon(5000);
}

void npc_escortAI::Talk(uint8 id, ObjectGuid whisperTarget, bool personal, float range)
{
    if (!isOriginalEscort && m_playerGUID)
    {
        TalkToParty(me, id, range);
        return;
    }

    CreatureAI::Talk(id, whisperTarget, personal, range);
}

void npc_escortAI::TalkToParty(Creature* creature, uint8 id, float range)
{
    if (Player* player = GetPlayerForEscort())
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* ref = group->GetFirstMember(); ref != NULL; ref = ref->next())
                if (Player* member = ref->GetSource())
                    sCreatureTextMgr->SendChat(creature, id, member->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, range ? TEXT_RANGE_CUSTOM : TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, range);
        }
        else
            sCreatureTextMgr->SendChat(creature, id, player->GetGUID(), CHAT_MSG_ADDON, LANG_ADDON, range ? TEXT_RANGE_CUSTOM : TEXT_RANGE_NORMAL, 0, TEAM_OTHER, false, NULL, true, range);
    }
}

void npc_escortAI::AttackStart(Unit* who)
{
    if (!who)
        return;

    if (me->Attack(who, true))
    {
        if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == POINT_MOTION_TYPE)
            me->GetMotionMaster()->MovementExpired();

        if (IsCombatMovementAllowed())
            me->GetMotionMaster()->MoveChase(who);
    }
}

bool npc_escortAI::CanAttack(Unit* who)
{
    if (!who)
        return false;

    // Return false if Passive or has Immune to NPC flag.
    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC) || me->GetReactState() == REACT_PASSIVE)
        return false;

    if (me->HasUnitState(UNIT_STATE_STUNNED) || !who->isTargetableForAttack() || !who->isInAccessiblePlaceFor(me))
        return false;

    // Return false if can't reach flying unit.
    if (!me->CanFly() && me->GetDistanceZ(who) > CREATURE_Z_ATTACK_RANGE)
        return false;

    // Not a player
    if (!who->EnsureVictim()->GetCharmerOrOwnerPlayerOrPlayerItself())
        return false;

    // Never attack friendly
    if (me->IsFriendlyTo(who))
        return false;

    if (!me->IsHostileTo(who))
        return false;

    return true;
}

// See FollowerAI
bool npc_escortAI::AssistPlayerInCombat(Unit* who)
{
    if (!CanAttack(who))
        return false;

    // Only assist Escort or his party members
    bool playerIsEscortGroup = false;

    if (Player* player = GetPlayerForEscort())
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* groupRef = group->GetFirstMember(); groupRef != NULL; groupRef = groupRef->next())
                if (Player* member = groupRef->GetSource())
                    if (member->GetGUID() == who->GetVictim()->GetGUID())
                        playerIsEscortGroup = true;
        }
        else
        {
                if (player->GetGUID() == who->GetVictim()->GetGUID())
                    playerIsEscortGroup = true;
        }
    }

    if (!playerIsEscortGroup)
        return false;

    // Too far away and not in LoS?
    if (me->IsWithinDistInMap(who, GetMaxPlayerDistance()) && me->IsWithinLOSInMap(who))
    {
        // Already fighting someone?
        if (!me->GetVictim())
        {
            AttackStart(who);
            return true;
        }
        else
        {
            who->SetInCombatWith(me);
            me->AddThreat(who, 0.0f);
            return true;
        }
    }

    return false;
}

void npc_escortAI::MoveInLineOfSight(Unit* who)
{
    if (HasEscortState(STATE_ESCORT_ESCORTING) && who->GetVictim() && AssistPlayerInCombat(who))
        return;

    ScriptedAI::MoveInLineOfSight(who);
}

void npc_escortAI::JustDied(Unit* /*killer*/)
{
    if (!HasEscortState(STATE_ESCORT_ESCORTING) || !m_playerGUID)
        return;

    if (isOriginalEscort)
        ForceRespawn();
    else
        Despawn();

    if (!m_pQuestForEscort)
        return;

    if (Player* player = GetPlayerForEscort())
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* groupRef = group->GetFirstMember(); groupRef != NULL; groupRef = groupRef->next())
                if (Player* member = groupRef->GetSource())
                    if (member->GetQuestStatus(m_pQuestForEscort->GetQuestId()) == QUEST_STATUS_INCOMPLETE)
                        member->FailQuest(m_pQuestForEscort->GetQuestId());
        }
        else
        {
            if (player->GetQuestStatus(m_pQuestForEscort->GetQuestId()) == QUEST_STATUS_INCOMPLETE)
                player->FailQuest(m_pQuestForEscort->GetQuestId());
        }
    }
}

void npc_escortAI::JustRespawned()
{
    m_uiEscortState = STATE_ESCORT_NONE;

    if (!IsCombatMovementAllowed())
        SetCombatMovement(true);

    //add a small delay before going to first waypoint, normal in near all cases
    m_uiWPWaitTimer = 2500;

    if (me->getFaction() != me->GetCreatureTemplate()->faction)
        me->RestoreFaction();

    if (!me->HasFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP))
        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

    if (HasImmuneToNPCFlags)
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

    if (HasImmuneToPCFlags)
        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);

    Reset();
    playersAtEscort.clear();
}

void npc_escortAI::EnterEvadeMode()
{
    if (HasEscortState(STATE_ESCORT_ESCORTING))
    {
        me->RemoveAllAurasOnEvade();
        me->DeleteThreatList();
        me->CombatStop(true);
        me->SetLootRecipient(NULL);
        _EnterEvadeMode();
        return;
    }

    CreatureAI::EnterEvadeMode();
}

void npc_escortAI::_EnterEvadeMode()
{
    AddEscortState(STATE_ESCORT_RETURNING);
    me->GetMotionMaster()->MoveTargetedHome();
    TC_LOG_DEBUG("scripts", "EscortAI has left combat and is now returning to combat start position");
}

void npc_escortAI::JustReachedHome()
{
    if (HasEscortState(STATE_ESCORT_RETURNING))
    {
        if (me->IsRegeneratingHealth())
            me->SetHealth(me->GetMaxHealth());
        me->SetWalk(!m_bIsRunning);
        RemoveEscortState(STATE_ESCORT_RETURNING);

        if (!m_uiWPWaitTimer)
            m_uiWPWaitTimer = 1000;
    }
}

bool npc_escortAI::IsPlayerOrGroupInRange()
{
    if (Player* player = GetPlayerForEscort())
    {
        if (Group* group = player->GetGroup())
        {
            for (GroupReference* groupRef = group->GetFirstMember(); groupRef != NULL; groupRef = groupRef->next())
                if (Player* member = groupRef->GetSource())
                    if (me->IsWithinDistInMap(member, GetMaxPlayerDistance()))
                        return true;
        }
        else if (me->IsWithinDistInMap(player, GetMaxPlayerDistance()))
            return true;
    }

    return false;
}

void npc_escortAI::UpdateAI(uint32 diff)
{
    // Will check if the escortee has been standing in place for too long doing nothing, stuck for any reason.
    if (!m_uiWPWaitTimer && !me->GetVictim() && !me->isMoving() && !HasEscortState(STATE_ESCORT_PAUSED) && !HasEscortState(STATE_ESCORT_PAUSED) && HasEscortState(STATE_ESCORT_ESCORTING))
    {
        if (m_uiResetTimer <= diff)
        {
            // If so, will force respawn.
            ForceRespawn();
            m_uiResetTimer = 60000;
            return;
        }
        else
            m_uiResetTimer -= diff;
    }
    else if (m_uiResetTimer < 60000)
        m_uiResetTimer = 60000; // If not, reset the timer.

    // Periodically update visibility to ensure that Custom Visibility is accurate for party members leaving/joining
    if (m_uiUpdateVisTimer)
    {
        if (m_uiUpdateVisTimer <= diff)
        {
            me->UpdateObjectVisibility(false);

            if (!summons.empty())
                for (auto summon : summons)
                    if (Creature* summoned = ObjectAccessor::GetCreature(*me, summon))
                        summoned->UpdateObjectVisibility(false);

            m_uiUpdateVisTimer = 2100;
        }
        else
            m_uiUpdateVisTimer -= diff;
    }

    //Waypoint Updating
    if (HasEscortState(STATE_ESCORT_ESCORTING) && !HasEscortState(STATE_ESCORT_PAUSED) && !HasEscortState(STATE_ESCORT_RETURNING) && !me->GetVictim() && m_uiWPWaitTimer)
    {
        if (m_uiWPWaitTimer <= diff)
        {
            //End of the line
            if (wpEnd)
            {
                TC_LOG_DEBUG("scripts", "EscortAI reached end of waypoints");

                if (isOriginalEscort)
                {
                    if (DespawnAtEnd)
                        ForceRespawn();
                }
                else
                    Despawn();

                return;
            }

            me->GetMotionMaster()->Clear();

            me->GetMotionMaster()->MovePoint(CurrentWP->id, CurrentWP->x, CurrentWP->y, CurrentWP->z);
            TC_LOG_DEBUG("scripts", "EscortAI start waypoint %u (%f, %f, %f).", CurrentWP->id, CurrentWP->x, CurrentWP->y, CurrentWP->z);

            WaypointStart(CurrentWP->id);

            m_uiWPWaitTimer = 0;
        }
        else
            m_uiWPWaitTimer -= diff;
    }

    //Check if player or any member of his group is within range
    if (HasEscortState(STATE_ESCORT_ESCORTING) && m_playerGUID)
    {
        if (m_uiPlayerCheckTimer <= diff)
        {
            if (DespawnAtFar && !IsPlayerOrGroupInRange())
            {
                TC_LOG_DEBUG("scripts", "EscortAI failed because player/group was to far away or not found");

                if (isOriginalEscort)
                    ForceRespawn();
                else
                    Despawn();

                return;
            }

            m_uiPlayerCheckTimer = 1000;
        }
        else
            m_uiPlayerCheckTimer -= diff;
    }

    UpdateEscortAI(diff);
}

void npc_escortAI::UpdateEscortAI(uint32 /*diff*/)
{
    if (!UpdateVictim())
        return;

    DoMeleeAttackIfReady();
}

void npc_escortAI::MovementInform(uint32 moveType, uint32 pointId)
{
    if (moveType != POINT_MOTION_TYPE || !HasEscortState(STATE_ESCORT_ESCORTING))
        return;

    if (pointId == POINT_HOME)
    {
        TC_LOG_DEBUG("scripts", "EscortAI has returned to original home location and will continue from beginning of waypoint list.");

        CurrentWP = WaypointList.begin();
        m_uiWPWaitTimer = 1;
    }
    else
    {
        //Make sure that we are still on the right waypoint
        if (CurrentWP->id != pointId)
        {
            TC_LOG_ERROR("misc", "TSCR ERROR: EscortAI reached waypoint out of order %u, expected %u, creature entry %u", pointId, CurrentWP->id, me->GetEntry());
            return;
        }

        TC_LOG_DEBUG("scripts", "EscortAI Waypoint %u reached", CurrentWP->id);

        //Call WP function
        WaypointReached(CurrentWP->id);

        m_uiWPWaitTimer = CurrentWP->WaitTimeMs + 1;

        if (CurrentWP != WaypointList.end() && ++CurrentWP == WaypointList.end())
            wpEnd = true;
    }
}

bool npc_escortAI::FillPointMovementListForCreature()
{
    ScriptPointVector const& movePoints = sScriptSystemMgr->GetPointMoveList(me->GetEntry());

    if (movePoints.empty())
        return false;

    WaypointList.clear();

    for (ScriptPointVector::const_iterator itr = movePoints.begin(); itr != movePoints.end(); itr++)
    {
        Escort_Waypoint point(itr->uiPointId, itr->fX, itr->fY, itr->fZ, itr->uiWaitTime);
        WaypointList.push_back(point);
    }

    return true;
}

void npc_escortAI::SetRun(bool on)
{
    if (on)
    {
        if (!m_bIsRunning)
            me->SetWalk(false);
        else
            TC_LOG_DEBUG("scripts", "EscortAI attempt to set run mode, but is already running.");
    }
    else
    {
        if (m_bIsRunning)
            me->SetWalk(true);
        else
            TC_LOG_DEBUG("scripts", "EscortAI attempt to set walk mode, but is already walking.");
    }

    m_bIsRunning = on;
}

void npc_escortAI::StartEscortCopy(bool isActiveAttacker /* = true*/, bool run /* = false */, ObjectGuid playerGUID, Quest const* quest /* = NULL */)
{
    if (playerGUID)
    {
        Player* player = ObjectAccessor::GetPlayer(*me, playerGUID);

        if (!player)
            return;

        if (Creature* escortee = player->SummonCreature(me->GetEntry(), me->GetPosition()))
        {
            playersAtEscort.push_back(playerGUID);

            escortee->SetFlag(UNIT_FIELD_FLAGS, me->GetUInt32Value(UNIT_FIELD_FLAGS));
            escortee->SetFlag(UNIT_NPC_FLAGS, me->GetUInt32Value(UNIT_NPC_FLAGS));
            escortee->SetFlag(UNIT_NPC_EMOTESTATE, me->GetUInt32Value(UNIT_NPC_EMOTESTATE));

            if (auto ai = ENSURE_AI(npc_escortAI, escortee->AI()))
            {
                ai->isOriginalEscort = false;
                ai->originalGUID = me->GetGUID();
                ai->DespawnAtFar = DespawnAtFar;
                ai->DespawnAtEnd = DespawnAtEnd;
                ai->MaxPlayerDistance = MaxPlayerDistance;
                ai->Start(isActiveAttacker, run, playerGUID, quest);
                ai->OnEscortStart();
                m_uiUpdateVisTimer = 3000;
            }

            me->UpdateObjectVisibility();
            escortee->UpdateObjectVisibility();
        }
    }
    else
        Start(isActiveAttacker, run, playerGUID, quest);
}

void npc_escortAI::Start(bool isActiveAttacker /* = true*/, bool run /* = false */, ObjectGuid playerGUID /* = 0 */, Quest const* quest /* = NULL */)
{
    if (me->GetVictim())
    {
        TC_LOG_ERROR("misc", "TSCR ERROR: EscortAI (script: %s, creature entry: %u) attempts to Start while in combat", me->GetScriptName().c_str(), me->GetEntry());

        if (!isOriginalEscort)
            Despawn();

        return;
    }

    if (HasEscortState(STATE_ESCORT_ESCORTING))
    {
        TC_LOG_ERROR("scripts", "EscortAI (script: %s, creature entry: %u) attempts to Start while already escorting", me->GetScriptName().c_str(), me->GetEntry());

        if (!isOriginalEscort)
            Despawn();

        return;
    }

    if (WaypointList.empty() && !FillPointMovementListForCreature())
    {
        TC_LOG_ERROR("scripts", "EscortAI (script: %s, creature entry: %u) starts with 0 waypoints (possible missing entry in script_waypoint. Quest: %u).",
            me->GetScriptName().c_str(), me->GetEntry(), quest ? quest->GetQuestId() : 0);

        if (!isOriginalEscort)
            Despawn();

        return;
    }

    //set variables
    m_bIsActiveAttacker = isActiveAttacker;
    m_bIsRunning = run;

    m_playerGUID = playerGUID;
    m_pQuestForEscort = quest;

    if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == WAYPOINT_MOTION_TYPE)
    {
        me->GetMotionMaster()->MovementExpired();
        me->GetMotionMaster()->MoveIdle();
        TC_LOG_DEBUG("scripts", "EscortAI start with WAYPOINT_MOTION_TYPE, changed to MoveIdle.");
    }

    if (me->GetMotionMaster()->GetCurrentMovementGeneratorType() == DISTRACT_MOTION_TYPE)
        me->GetMotionMaster()->Clear();

    //disable npcflags
    me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC))
    {
        HasImmuneToNPCFlags = true;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
    }
    if (me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC))
    {
        HasImmuneToPCFlags = true;
        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
    }

    TC_LOG_DEBUG("scripts", "EscortAI started with " UI64FMTD " waypoints. ActiveAttacker = %d, Run = %d, %s", uint64(WaypointList.size()), m_bIsActiveAttacker, m_bIsRunning, m_playerGUID.ToString().c_str());

    CurrentWP = WaypointList.begin();

    //Set initial speed
    if (m_bIsRunning)
        me->SetWalk(false);
    else
        me->SetWalk(true);

    wpEnd = false;

    m_uiResetTimer = 0;

    me->setActive(true);
    AddEscortState(STATE_ESCORT_ESCORTING);
}

void npc_escortAI::SetEscortPaused(bool on)
{
    if (!HasEscortState(STATE_ESCORT_ESCORTING))
        return;

    if (on)
        AddEscortState(STATE_ESCORT_PAUSED);
    else
        RemoveEscortState(STATE_ESCORT_PAUSED);
}

void npc_escortAI::AddWaypoint(uint32 id, float x, float y, float z, uint32 waitTime)
{
    Escort_Waypoint t(id, x, y, z, waitTime);
    WaypointList.push_back(t);
}

bool npc_escortAI::SetNextWaypoint(uint32 pointId, float x, float y, float z, float orientation)
{
    me->UpdatePosition(x, y, z, orientation);
    return SetNextWaypoint(pointId, false, true);
}

bool npc_escortAI::SetNextWaypoint(uint32 pointId, bool setPosition, bool resetWaypointsOnFail)
{
    if (!WaypointList.empty())
        WaypointList.clear();

    FillPointMovementListForCreature();

    if (WaypointList.empty())
        return false;

    size_t const size = WaypointList.size();
    Escort_Waypoint waypoint(0, 0, 0, 0, 0);
    do
    {
        waypoint = WaypointList.front();
        WaypointList.pop_front();
        if (waypoint.id == pointId)
        {
            if (setPosition)
                me->UpdatePosition(waypoint.x, waypoint.y, waypoint.z, me->GetOrientation());

            CurrentWP = WaypointList.begin();
            m_uiWPWaitTimer = CurrentWP->WaitTimeMs + 1;
            return true;
        }
    }
    while (!WaypointList.empty());

    // we failed.
    // we reset the waypoints in the start; if we pulled any, reset it again
    if (resetWaypointsOnFail && size != WaypointList.size())
    {
        if (!WaypointList.empty())
            WaypointList.clear();

        FillPointMovementListForCreature();
    }

    return false;
}

bool npc_escortAI::GetWaypointPosition(uint32 pointId, float& x, float& y, float& z)
{
    ScriptPointVector const& waypoints = sScriptSystemMgr->GetPointMoveList(me->GetEntry());
    if (waypoints.empty())
        return false;

    for (ScriptPointVector::const_iterator itr = waypoints.begin(); itr != waypoints.end(); ++itr)
    {
        if (itr->uiPointId == pointId)
        {
            x = itr->fX;
            y = itr->fY;
            z = itr->fZ;
            return true;
        }
    }

    return false;
}

void npc_escortAI::JustSummoned(Creature* summoned)
{
    if (!isOriginalEscort && m_playerGUID)
        summoned->SetCustomVisibility(CUSTOM_VISIBILITY_SEER_GROUP, m_playerGUID);

    summons.Summon(summoned);
}

void npc_escortAI::JustSummonedGO(GameObject* go)
{
    if (!isOriginalEscort && m_playerGUID)
        go->SetCustomVisibility(CUSTOM_VISIBILITY_SEER_GROUP, m_playerGUID);
}

bool npc_escortAI::IsCustomVisibleFor(WorldObject const* object)
{
    if (isOriginalEscort && playersAtEscort.empty())
        return true;

    if (object->GetTypeId() == TYPEID_PLAYER)
    {
        if (isOriginalEscort)
        {
            for (auto& guid : playersAtEscort)
            {
                if (object->GetGUID() == guid)
                    return !isOriginalEscort;
                else if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                    if (Group* group = player->GetGroup())
                        return group->IsMember(object->GetGUID()) != isOriginalEscort;
            }
        }
        else
        {
            if (object->GetGUID() == m_playerGUID)
                return true;
            else if (Player* player = GetPlayerForEscort())
                if (Group* group = player->GetGroup())
                    return group->IsMember(object->GetGUID());
        }
    }

    if (object->GetTypeId() == TYPEID_UNIT)
        if (!isOriginalEscort)
            if (Player* player = GetPlayerForEscort())
                return object->ToCreature()->IsCustomVisibleFor(player);

    return true;
}