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

#ifndef SC_ESCORTAI_H
#define SC_ESCORTAI_H

#include "ScriptSystem.h"

#define DEFAULT_MAX_PLAYER_DISTANCE 50

struct Escort_Waypoint
{
    Escort_Waypoint(uint32 _id, float _x, float _y, float _z, uint32 _w)
    {
        id = _id;
        x = _x;
        y = _y;
        z = _z;
        WaitTimeMs = _w;
    }

    uint32 id;
    float x;
    float y;
    float z;
    uint32 WaitTimeMs;
};

enum eEscortState
{
    STATE_ESCORT_NONE       = 0x000,        // Nothing in progress
    STATE_ESCORT_ESCORTING  = 0x001,        // Escort are in progress
    STATE_ESCORT_PAUSED     = 0x002,        // Will not proceed with waypoints before state is removed
    STATE_ESCORT_RETURNING  = 0x004         // Finished combat and is returning to where he started the combat
};

struct npc_escortAI : public ScriptedAI
{
    public:
        explicit npc_escortAI(Creature* creature);
        ~npc_escortAI() { }

        // CreatureAI functions
        void AttackStart(Unit* who) override;

        void MoveInLineOfSight(Unit* who) override;

        void JustDied(Unit*) override;

        void JustRespawned() override;

        void EnterEvadeMode() override;

        void _EnterEvadeMode();

        void JustReachedHome() override;

        void Talk(uint8 id, Unit* who, bool personal = false, float range = 0.f)
        {
            Talk(id, who->GetGUID(), personal, range);
        }

        void Talk(uint8 id, ObjectGuid WhisperGuid = ObjectGuid::Empty, bool personal = false, float range = 0.f);
        void TalkToParty(Creature* creature, uint8 id, float range = 0.f);

        void JustSummoned(Creature* summoned) override;
        void JustSummonedGO(GameObject* go) override;

        bool IsCustomVisibleFor(WorldObject const* /*object*/) override;

        void UpdateAI(uint32 diff) override;        // the "internal" update, calls UpdateEscortAI()
        virtual void UpdateEscortAI(uint32 diff);   // used when it's needed to add code in update (abilities, scripted events, etc)

        void MovementInform(uint32, uint32) override;

        // EscortAI functions
        void AddWaypoint(uint32 id, float x, float y, float z, uint32 waitTime = 0);    // waitTime is in ms

        //this will set the current position to x/y/z/o, and the current WP to pointId.
        bool SetNextWaypoint(uint32 pointId, float x, float y, float z, float orientation);

        //this will set the current position to WP start position (if setPosition == true),
        //and the current WP to pointId
        bool SetNextWaypoint(uint32 pointId, bool setPosition = true, bool resetWaypointsOnFail = true);

        bool GetWaypointPosition(uint32 pointId, float& x, float& y, float& z);

        virtual void WaypointReached(uint32 pointId) = 0;
        virtual void WaypointStart(uint32 /*pointId*/) { }

        // Creates a copy of the escort NPC and starts the escort with it
        void StartEscortCopy(bool isActiveAttacker = true, bool run = false, ObjectGuid playerGUID = ObjectGuid::Empty, Quest const* quest = NULL);

        // Initializes and starts the escort
        void Start(bool isActiveAttacker = true, bool run = false, ObjectGuid playerGUID = ObjectGuid::Empty, Quest const* quest = NULL);

        // Virtual method, should be used by script to initialize copies
        virtual void OnEscortStart() { }

        void SetEscortState(uint32 state) { m_uiEscortState = state; };
        void AddEscortState(uint32 state) { m_uiEscortState |= state; };

        void SetRun(bool on = true);

        void SetEscortPaused(bool on);

        bool HasEscortState(uint32 escortState) { return (m_uiEscortState & escortState) != 0; }
        virtual bool IsEscorted() override { return (m_uiEscortState & STATE_ESCORT_ESCORTING); }

        void SetMaxPlayerDistance(float newMax) { MaxPlayerDistance = newMax; }
        float GetMaxPlayerDistance() { return MaxPlayerDistance; }

        void SetDespawnAtFar(bool despawn) { DespawnAtFar = despawn; }
        void SetDespawnAtEnd(bool despawn) { DespawnAtEnd = despawn; }
        bool GetAttack() { return m_bIsActiveAttacker; }//used in EnterEvadeMode override
        void SetCanAttack(bool attack) { m_bIsActiveAttacker = attack; }
        ObjectGuid GetEventStarterGUID() { return m_playerGUID; }

        void SetDelay(uint32 delay) { m_uiWPWaitTimer = delay; };

        SummonList summons;

    protected:
        Player* GetPlayerForEscort()
        {
            if (m_playerGUID)
                return ObjectAccessor::GetPlayer(*me, m_playerGUID);
            else
                return NULL;
        }
        Quest const* GetEscortQuest() { return m_pQuestForEscort; }

    private:
        bool CanAttack(Unit* who);
        bool AssistPlayerInCombat(Unit* who);
        bool IsPlayerOrGroupInRange();
        bool FillPointMovementListForCreature();
        void ForceRespawn(uint32 respawnTime = 10);
        void Despawn();

        void RemoveEscortState(uint32 escortState) { m_uiEscortState &= ~escortState; }

        ObjectGuid m_playerGUID;
        ObjectGuid originalGUID;
        GuidList playersAtEscort;
        uint32 m_uiWPWaitTimer;
        uint32 m_uiPlayerCheckTimer;
        uint32 m_uiResetTimer;
        uint32 m_uiUpdateVisTimer;
        uint32 m_uiEscortState;
        float MaxPlayerDistance;

        Quest const* m_pQuestForEscort;                     //generally passed in Start() when regular escort script.

        std::list<Escort_Waypoint> WaypointList;
        std::list<Escort_Waypoint>::iterator CurrentWP;

        bool m_bIsActiveAttacker;                           //obsolete, determined by faction.
        bool m_bIsRunning;                                  //all creatures are walking by default (has flag MOVEMENTFLAG_WALK)
        bool wpEnd;
        bool DespawnAtFar;
        bool DespawnAtEnd;
        bool HasImmuneToNPCFlags;
        bool HasImmuneToPCFlags;
        bool isOriginalEscort;
};
#endif
