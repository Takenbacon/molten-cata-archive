/*
 * Copyright (C) 2011-2012 Project SkyFire <http://www.projectskyfire.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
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

#include "ScriptPCH.h"
#include "throne_of_the_tides.h"
#include "Vehicle.h"

enum encounterSpells
{
    SPELL_ENTANGLING_GRASP  = 83463,
    SPELL_GRIP_STUN         = 74653,
    SPELL_BLIGHT_OF_OZUMAT  = 83672
};

static const Position sapperSpawnPos[3] =
{
    {-168.227f, 963.314f, 306.5663f, 0.4886922f,},
    {-125.307f, 1004.49f, 306.7143f, 3.892084f, },
    {-166.064f, 1005.38f, 307.2493f, 5.393067f, }
};

enum NeptulonMisc
{
    POINT_SAPPER_FALL       = 2000,
    ACTION_START_P3         = 2,
};

class npc_neptulon : public CreatureScript
{
    enum
    {
        NPC_OZUMAT_SUMMON           = 44566,
        NPC_OZUMAT_VEHICLE          = 44581,
        SPELL_GLOBE_IMPACT          = 83126,
        SPELL_RIDE_VEHICLE          = 83119,
        SPELL_PURIFY                = 76952,
        SPELL_PURE_WATER            = 84037,
        SPELL_SAPPER_FALL           = 83479, // Visual
        SPELL_BLIGHT_P2             = 83506,

        // Periodic summon auras
        SPELL_MURLOC_ADD_PERIODIC   = 83357, // 60 sec duration 2 ticks
        SPELL_LT_ADD_PERIODIC       = 83436, // 30 sec duration 1 tick
        SPELL_CASTER_ADD_PERIODIC   = 83440, // 70 sec duration 3 ticks
        SPELL_KITE_ADD_PERIODIC     = 83649, // infinite ticks every 20 secs

        SPELL_CHARGE_LEFT           = 83240,
        SPELL_CHARGE_RIGHT          = 83653,

        NPC_MURLOC_ADD              = 44658,
        NPC_BEHEMOTH_ADD            = 44648,
        NPC_MINDLASHER_ADD          = 44715,
        NPC_KITE_ADD                = 44841,
        NPC_SAPPER_ADD              = 44752,
        NPC_BLIGHT                  = 44801,

        WMO_AREA_CORAL_GARDEN       = 51655,
        ACTION_START_EVENT          = 1,
        SPELL_OZUMAT_CREDIT         = 95673,

        EVENT_INTRO_1               = 1,
        EVENT_INTRO_2,
        EVENT_NEARLY_CLEANSED,
        EVENT_SPAWN_MURLOC,
        EVENT_SPAWN_LT,
        EVENT_SPAWN_CASTER,
        EVENT_SAPPER_PHASE,
        EVENT_SAPPER_TALK,
        EVENT_SUMMON_OZUMAT,
        EVENT_PURE_WATER,
        EVENT_PLAYER_CHECK,
        EVENT_OZUMAT_BLIGHT_P2,
        EVENT_SUMMON_KITE_ADD
    };

    enum Texts
    {
        SAY_INTRO_1,
        SAY_INTRO_2,
        SAY_INTRO_3,
        SAY_NEARLY_CLEANSED,
        SAY_OZUMAT_SPAWNED,
        SAY_SAPPER,
        SAY_DRINK,
        SAY_PURE_WATER,
        EMOTE_OZUMAT_VULNERABLE,
    };

    enum Phases
    {
        PHASE_ADDS                      = 1,
        PHASE_SAPPERS,
        PHASE_OZUMAT,
    };

    enum Misc
    {
        EVENT_GROUP_ADDS
    };

    class EnterCombatEvent : public BasicEvent
    {
    public:
        EnterCombatEvent(Creature* me, Creature* neptulon) :
            _me(me), _neptulon(neptulon) { }

        bool Execute(uint64, uint32)
        {
            if (_me->Attack(_neptulon, true))
            {
                _me->SetReactState(REACT_AGGRESSIVE);
                _me->AddThreat(_neptulon, 1.0f);
                _me->SetInCombatWith(_neptulon);
                _neptulon->SetInCombatWith(_me);
                _me->GetMotionMaster()->MoveChase(_neptulon);

                _me->SetInCombatWithZone();
            }
            return true;
        }

    private:
        Creature* _me;
        Creature* _neptulon;
    };

    struct npc_neptulonAI : public BossAI
    {
        npc_neptulonAI(Creature *c) : BossAI(c, DATA_OZUMAT_EVENT)
        {
            intro = -1;
            SetCombatMovement(false);
        }

        void Reset()
        {
            ozumatGUID.Clear();
            me->SetRespawnDelay(10);
            me->SetCorpseDelay(5);
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            princeOfTidesEligible = false;
            encounterInProgress = false;
            addSummonCnt = 0;
            pureWaterTalk = false;
            _Reset();

            CreatureList cList;
            me->GetCreatureListWithEntryInGrid(cList, NPC_BLIGHT, 300.0f);
            if (!cList.empty())
                for (CreatureList::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                    (*itr)->DespawnOrUnsummon();

            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TIDAL_SURGE);
        }

        void MoveInLineOfSight(Unit* who)
        {
            if (intro == -1 && who->GetTypeId() == TYPEID_PLAYER && who->IsWithinDist(me, 40.0f))
            {
                ++intro;
                events.ScheduleEvent(EVENT_INTRO_1, 1000);
                me->SetReactState(REACT_PASSIVE);
            }
        }

        void SummonedCreatureDies(Creature* creature, Unit* /*killer*/)
        {
            switch (creature->GetEntry())
            {
            case NPC_SAPPER_ADD:
                --sapperCnt;
                if (!sapperCnt)
                {
                    // phase 3
                    events.Reset();
                    events.SetPhase(PHASE_OZUMAT);
                    events.CancelEventGroup(EVENT_GROUP_ADDS);
                    me->RemoveAurasDueToSpell(SPELL_MURLOC_ADD_PERIODIC);
                    me->RemoveAurasDueToSpell(SPELL_LT_ADD_PERIODIC);
                    me->RemoveAurasDueToSpell(SPELL_CASTER_ADD_PERIODIC);
                    me->RemoveAurasDueToSpell(SPELL_KITE_ADD_PERIODIC);

                    if (Creature* ozumat = me->GetCreature(*me, ozumatGUID))
                        ozumat->AI()->DoAction(ACTION_START_P3);

                    events.ScheduleEvent(EVENT_PURE_WATER, 9000, 0, PHASE_OZUMAT);
                    events.ScheduleEvent(EVENT_PLAYER_CHECK, 10000);
                    Talk(SAY_DRINK);
                    Talk(EMOTE_OZUMAT_VULNERABLE);
                    DoCast(me, SPELL_TIDAL_SURGE, true);
                }
                break;
            case NPC_OZUMAT_SUMMON:
                instance->UpdateEncounterState(ENCOUNTER_CREDIT_KILL_CREATURE, BOSS_OZUMAT, NULL);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TIDAL_SURGE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->DoUpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BE_SPELL_TARGET, SPELL_OZUMAT_CREDIT);

                me->SetRespawnDelay(DAY);
                _JustDied();
                me->DespawnOrUnsummon();
                break;
            }
        }

        void JustDied(Unit* /*killer*/)
        {
            instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_TIDAL_SURGE);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            summons.DespawnAll();
            //_JustDied();
        }

        void DoAction(int32 action)
        {
            if (action != ACTION_START_EVENT || encounterInProgress)
                return;

            intro = 0;

            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

            encounterInProgress = true;
            me->SetFacingTo(me->GetOrientation() - M_PI);
            DoCast(me, SPELL_PURIFY, false);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

            Talk(SAY_INTRO_3);
            events.SetPhase(PHASE_ADDS);
            events.ScheduleEvent(EVENT_PLAYER_CHECK, 2000);
            events.ScheduleEvent(EVENT_NEARLY_CLEANSED, 70000);
            events.ScheduleEvent(EVENT_SPAWN_MURLOC, 3000);
            events.ScheduleEvent(EVENT_SPAWN_CASTER, 8000);
            events.ScheduleEvent(EVENT_SPAWN_LT, 23000);
            events.ScheduleEvent(EVENT_SAPPER_PHASE, 98000);
        }

        void JustSummoned(Creature* summon)
        {
            summon->setActive(true);

            switch (summon->GetEntry())
            {
            case NPC_MURLOC_ADD:
            case NPC_BEHEMOTH_ADD:
            case NPC_MINDLASHER_ADD:
            case NPC_KITE_ADD:
                {
                    uint32 chargeId = (summon->GetPositionY() < 981.0f) ? SPELL_CHARGE_RIGHT : SPELL_CHARGE_LEFT;
                    summon->SetHomePosition(me->GetHomePosition());
                    summon->CastSpell(summon, chargeId, true);
                    summon->m_Events.AddEvent(new EnterCombatEvent(summon, me), summon->m_Events.CalculateTime(3000));
                    ++addSummonCnt;
                    summons.Summon(summon);
                }
                return;
            }

            BossAI::JustSummoned(summon);
        }

        void UpdateAI(uint32 diff)
        {
            if (!encounterInProgress && intro != 0)
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_INTRO_1:
                    Talk(SAY_INTRO_1);
                    events.ScheduleEvent(EVENT_INTRO_2, 5000);
                    break;
                case EVENT_INTRO_2:
                    Talk(SAY_INTRO_2);
                    me->SetReactState(REACT_PASSIVE);
                    ++intro;
                    break;
                case EVENT_NEARLY_CLEANSED:
                    Talk(SAY_NEARLY_CLEANSED);
                    break;
                case EVENT_PURE_WATER:
                    if (!pureWaterTalk)
                    {
                        Talk(SAY_PURE_WATER);
                        pureWaterTalk = true;
                    }
                    DoCast(me, SPELL_PURE_WATER, false);
                    events.ScheduleEvent(EVENT_PURE_WATER, 3000, 0, PHASE_OZUMAT);
                    break;
                case EVENT_SPAWN_MURLOC: // 6 at once
                    DoCast(me, SPELL_MURLOC_ADD_PERIODIC, true);
                    DoCast(me, SPELL_MURLOC_ADD_PERIODIC, true);
                    //events.ScheduleEvent(EVENT_SPAWN_MURLOC, 90000, EVENT_GROUP_ADDS, PHASE_ADDS);
                    break;
                case EVENT_SPAWN_LT:
                    DoCast(me, SPELL_LT_ADD_PERIODIC, true);
                    //events.ScheduleEvent(EVENT_SPAWN_LT, 30000, EVENT_GROUP_ADDS, PHASE_ADDS);
                    break;
                case EVENT_SPAWN_CASTER:
                    DoCast(me, SPELL_CASTER_ADD_PERIODIC, true);
                    //events.ScheduleEvent(EVENT_SPAWN_CASTER, 105000, EVENT_GROUP_ADDS, PHASE_ADDS);
                    break;
                case EVENT_SAPPER_PHASE:
                    events.SetPhase(PHASE_SAPPERS);
                    me->RemoveAurasDueToSpell(SPELL_MURLOC_ADD_PERIODIC);
                    me->RemoveAurasDueToSpell(SPELL_LT_ADD_PERIODIC);
                    me->RemoveAurasDueToSpell(SPELL_CASTER_ADD_PERIODIC);
                    events.CancelEventGroup(EVENT_GROUP_ADDS);
                    events.ScheduleEvent(EVENT_SUMMON_OZUMAT, 500, 0, PHASE_SAPPERS);
                    events.ScheduleEvent(EVENT_SUMMON_KITE_ADD, 8000, 0, PHASE_SAPPERS);
                    events.ScheduleEvent(EVENT_OZUMAT_BLIGHT_P2, 10000, 0, PHASE_SAPPERS);
                    Talk(SAY_OZUMAT_SPAWNED);
                    for (int i=0; i<3; ++i)
                        if (Creature* creature = me->SummonCreature(NPC_SAPPER_ADD, sapperSpawnPos[i], TEMPSUMMON_DEAD_DESPAWN, 0))
                        {
                            creature->GetMotionMaster()->MoveFall(POINT_SAPPER_FALL);
                            creature->CastSpell(creature, SPELL_SAPPER_FALL, true);
                        }
                    sapperCnt = 3;
                    events.ScheduleEvent(EVENT_SAPPER_TALK, 3000);
                    break;
                case EVENT_SUMMON_KITE_ADD:
                    DoCast(me, SPELL_KITE_ADD_PERIODIC, true);
                    break;
                case EVENT_OZUMAT_BLIGHT_P2:
                {
                        const Map::PlayerList &players = me->GetMap()->GetPlayers();

                        if (!players.isEmpty())
                        {
                            int num = urand(0, players.getSize() - 1);
                            int i = 0;
                            for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr, ++i)
                                if (i == num)
                                    if (Creature* ozumat = me->GetCreature(*me, ozumatGUID))
                                    {
                                        Player * player = itr->GetSource();
                                        ozumat->CastSpell(player, SPELL_BLIGHT_P2, false);
                                    }
                        }
                        events.ScheduleEvent(EVENT_OZUMAT_BLIGHT_P2, 10000, 0, PHASE_SAPPERS);
                }
                    break;
                case EVENT_SAPPER_TALK:
                    Talk(SAY_SAPPER);
                    me->RemoveAurasDueToSpell(SPELL_PURIFY);
                    break;
                case EVENT_SUMMON_OZUMAT:
                    {
                        if (Creature* ozumat = me->SummonCreature(NPC_OZUMAT_SUMMON, -64.0677f, 845.455f, 310.6913f, 2.181662f))
                        {
                            ozumatGUID = ozumat->GetGUID();
                            if (Creature* vehicle = me->FindNearestCreature(NPC_OZUMAT_VEHICLE, 200.0f))
                            {
                                me->SetTarget(ozumat->GetGUID());
                                vehicle->SetDisplayId(25204); // hack for the visual
                                ozumat->CastSpell(ozumat, SPELL_GLOBE_IMPACT, true);
                                ozumat->CastSpell(vehicle, SPELL_RIDE_VEHICLE, true);
                            }
                        }
                    }
                    break;
                case EVENT_PLAYER_CHECK:
                    {
                        const Map::PlayerList &players = me->GetMap()->GetPlayers();
                        const uint32 totalCnt = me->GetMap()->GetPlayersCountExceptGMs();

                        uint32 inRoomCnt = totalCnt;

                        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        {
                            Player * player = itr->GetSource();
                            if (!player->IsGameMaster() && (player->GetWMOAreaId() != 51655 || !player->IsAlive()))
                                --inRoomCnt;
                        }

                        if (!totalCnt || totalCnt != inRoomCnt)
                            EnterEvadeMode();
                        else
                            events.ScheduleEvent(EVENT_PLAYER_CHECK, 5000);
                    }
                    break;
                }
            }
        }
    private:
        bool pureWaterTalk;
        bool princeOfTidesEligible;
        bool encounterInProgress;
        int8 intro;
        ObjectGuid ozumatGUID;
        uint32 addSummonCnt;
        uint32 sapperCnt;
    };

public:
    npc_neptulon() : CreatureScript("npc_neptulon") { }

    CreatureAI* GetAI(Creature* pCreature) const
    {
        return new npc_neptulonAI (pCreature);
    }

    bool OnGossipSelect(Player* pPlayer, Creature* pCreature, uint32 /*uiSender*/, uint32 uiAction)
    {
        pPlayer->PlayerTalkClass->ClearMenus();
        if (uiAction == 1000) //Start battle
            pCreature->AI()->DoAction(ACTION_START_EVENT);
         pPlayer->CLOSE_GOSSIP_MENU();
        return true;
    }

    bool OnGossipHello(Player* pPlayer, Creature* pCreature)
    {
        if (pPlayer->GetInstanceScript()->IsEncounterInProgress())
            return false;

        pPlayer->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "We are ready!", GOSSIP_SENDER_MAIN, 1000);
        pPlayer->SEND_GOSSIP_MENU(pPlayer->GetGossipTextId(pCreature), pCreature->GetGUID());
        return true;
    }
};

class npc_faceless_sapper : public CreatureScript
{
    struct npc_faceless_sapperAI : public ScriptedAI
    {
        npc_faceless_sapperAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type == EFFECT_MOTION_TYPE && id == POINT_SAPPER_FALL)
            {
                DoCast(me, SPELL_ENTANGLING_GRASP, false);
            }
        }
    };
public:
    npc_faceless_sapper() : CreatureScript("npc_faceless_sapper") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_faceless_sapperAI(creature);
    }
};

class npc_ozumat_neptulon : public CreatureScript
{
    enum
    {
        //SPELL_SUMMON_BLIGHT         = 83606
        NPC_BLIGHT      = 44834
    };

    struct npc_ozumat_neptulonAI : public ScriptedAI
    {
        npc_ozumat_neptulonAI(Creature* creature) : ScriptedAI(creature)
        {
            creature->SetReactState(REACT_PASSIVE);
            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
        }

        void JustSummoned(Creature* summon)
        {
            summon->DespawnOrUnsummon(30000);
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_START_P3)
            {
                displayTimer = 500;
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void Reset()
        {
            displayTimer = 0;
        }

        void UpdateAI(uint32 diff)
        {
            if (displayTimer)
            {
                if (displayTimer <= diff)
                {
                    DoCast(me, SPELL_BLIGHT_OF_OZUMAT, false); // visual
                    //DoCast(me, SPELL_SUMMON_BLIGHT, true);

                    if (Vehicle * veh = me->GetVehicle())
                        if (Unit* base = veh->GetBase())
                        {
                            base->SetDisplayId(11682); // hack to prevent ozumat from disappearing

                            base->SetFloatValue(UNIT_FIELD_COMBATREACH, 50.0f);
                            base->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.5f);
                            base->SetUInt32Value(UNIT_FIELD_BYTES_1, 50331648);
                        }

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            summoner->SummonCreature(NPC_BLIGHT, *summoner);

                        //me->SetFloatValue(UNIT_FIELD_COMBATREACH, 50.0f);
                        //me->SetFloatValue(UNIT_FIELD_BOUNDINGRADIUS, 0.5f);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 50331648);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_2, 1);
                        displayTimer = 0;
                }else displayTimer -= diff;
            }
        }

    private:
        uint32 displayTimer;
    };
public:
    npc_ozumat_neptulon() : CreatureScript("npc_ozumat_neptulon") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_ozumat_neptulonAI(creature);
    }
};
void AddSC_boss_ozumat()
{
    new npc_neptulon();
    new npc_faceless_sapper();
    new npc_ozumat_neptulon();
}
