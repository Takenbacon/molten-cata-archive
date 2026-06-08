/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptMgr.h"
#include "ulduar.h"

enum
{
    ACTION_GROUND_PHASE         = -1,
    ACTION_COMMANDER_RESET      = -2,
    ACTION_FLAMED_REBUILD       = -3,
    ACTION_FLAMED               = -4,
    ACTION_ENCOUNTER_DONE       = -5,

    TYPE_ATTACKER_GUID          = 1,

    DATA_QUICK_SHAVE            = 29192921, // 2919, 2921 are achievement IDs
    DATA_IRON_DWARF_MEDIUM_RARE = 29232924
};

const Position EngineerSP[3] =
{
    { 592.502991f, -98.5520020f, 391.600006f, 5.74213f },
    { 589.533020f, -95.3228000f, 391.600006f, 5.51524f },
    { 594.302002f, -94.3817980f, 391.600006f, 4.81711f },
};

const Position DefenderSP[6] =
{
    { 570.411011f, -108.793999f, 391.600006f, 4.13643f },
    { 588.760986f, -114.865997f, 391.600006f, 4.85202f },
    { 566.473999f, -103.634003f, 391.600006f, 4.36332f },
    { 596.380005f, -110.264000f, 391.600006f, 4.85202f },
    { 600.747986f, -104.848000f, 391.608002f, 4.85202f },
    { 576.578979f, -113.111000f, 391.600006f, 4.29351f },
};

const GOPosition BrokenHarpoonSP[4] =
{
    { 571.94650f, -136.0118f, 391.5171f, 2.286379f, 0.f, 0.f, 0.90996070f, 0.41469440f },
    { 589.92330f, -133.6223f, 391.8968f, 3.298687f, 0.f, 0.f, -0.9969168f, 0.07846643f },
    { 559.11990f, -140.5058f, 391.1803f, 4.049168f, 0.f, 0.f, -0.8987932f, 0.43837280f },
    { 606.22970f, -136.7212f, 391.1803f, 5.131269f, 0.f, 0.f, -0.5446386f, 0.83867080f },
};

const GOPosition HarpoonSP[4] =
{
    { 571.9012f, -136.5541f, 391.5171f, 4.921829f, 0.f, 0.f, -0.6293201f, 0.7771462f },
    { 589.4504f, -134.8878f, 391.5171f, 4.817110f, 0.f, 0.f, -0.6691303f, 0.7431450f },
    { 559.119f, -140.505f, 391.517f, 5.382f, 0, 0, 0, 0 },
    { 606.229f, -136.721f, 391.517f, 4.266f, 0, 0, 0, 0 },
};

const Position ControllersSP[5] =
{
    { 572.411011f, -138.656006f, 393.903992f, 0.f },
    { 589.729004f, -137.115005f, 393.901001f, 0.f },
    { 560.132996f, -143.035004f, 393.822998f, 0.f },
    { 605.927979f, -140.108994f, 393.796997f, 0.f },
    { 585.927979f, -146.587997f, 391.600006f, 0.f },
};

const Position FlightFightPos = { 588.050f, -251.191f, 470.536f, 1.498f };

const Position RazorGround = { 586.966f, -175.534f, 391.517f, 4.682f };

class boss_razorscale : public CreatureScript
{
    public:
        boss_razorscale() : CreatureScript("boss_razorscale") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_RAZORSCALE) { }

            enum
            {
                EVENT_FLIGHT_TO_FLIGHT              = 1,
                EVENT_FLIGHT_FIREBALL               = 2,
                EVENT_FLIGHT_DEVOURING              = 3,
                EVENT_FLIGHT_SUMMON_MOLE_MACHINE    = 4,

                EVENT_HARPOONED_TO_LAND             = 5,
                EVENT_HARPOONED_BREATH              = 6,
                EVENT_HARPOONED_BUFFET              = 7,
                EVENT_HARPOONED_TO_FLIGHT           = 8,

                EVENT_GROUND_FLAME                  = 9,
                EVENT_GROUND_BUFFET                 = 10,
                EVENT_GROUND_GROUND                 = 11,
                EVENT_GROUND_FUSE                   = 12,
                EVENT_GROUND_FIREBALL               = 13,
                EVENT_GROUND_DEVOURING              = 14,
                EVENT_GROUND_BREATH                 = 15,
                EVENT_START_GROUND_FIGHT            = 16,

                SPELL_FLAMEBUFFET                   = 64016,
                SPELL_FIREBALL                      = 62796,
                SPELL_WINGBUFFET                    = 62666,
                SPELL_FLAMEBREATH                   = 63317,
                SPELL_FUSEARMOR                     = 64771,
                SPELL_STUN                          = 62794,
                SPELL_BERSERK                       = 47008,
                SPELL_DEVOURING_FLAME               = 63236,
                SPELL_BATTLE_SHOUT                  = 46763,

                EMOTE_PERMA                         = 0,
                EMOTE_BREATH                        = 1,

                NPC_MOLE_MACHINE_TRIGGER            = 33245,

                ACTION_BERSERK                      = 1,
            };

            uint8 flyCount;
            uint8 harpoonCounter;
            bool permaGround;
            bool landed;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_ID, (SPELL_BATTLE_SHOUT), true);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                me->SetCanFly(true);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                flyCount = 0;
                harpoonCounter = 0;
                permaGround = false;
                landed = false;

                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                    if (commander->IsAIEnabled())
                        commander->AI()->DoAction(ACTION_COMMANDER_RESET);
            }

            void JustReachedHome() override
            {
                me->GetMotionMaster()->MoveTakeoff(0, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 2.5f);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_QUICK_SHAVE && flyCount <= 2)
                    return 1;

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_BERSERK:
                        DoCast(me, SPELL_BERSERK);
                        break;
                    case ACTION_HARPOON_SHOT:
                        {
                            ++harpoonCounter;

                            if (harpoonCounter == RAID_MODE(2, 4))
                            {
                                harpoonCounter = 0;
                                me->GetMotionMaster()->MoveLand(1, RazorGround, 20.f);
                                events.Reset();
                                events.ScheduleEvent(EVENT_HARPOONED_TO_LAND, me->GetSplineDuration());
                            }
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (!me->IsInCombat())
                {
                    summoned->DespawnOrUnsummon();
                    return;
                }

                summons.Summon(summoned);
                summoned->SetInCombatWithZone();

                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                    if (commander->IsAIEnabled())
                        commander->AI()->SetGUID(summoned->GetGUID(), TYPE_ATTACKER_GUID);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                me->StopMovingAndDisableMovementGenerators();
                me->GetMotionMaster()->MoveSplinePoint(FlightFightPos, 20.f, false, true);
                events.ScheduleEvent(EVENT_FLIGHT_TO_FLIGHT, me->GetSplineDuration() + 250);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                    if (commander->IsAIEnabled())
                        commander->AI()->DoAction(ACTION_ENCOUNTER_DONE);
            }

            void UpdateAI(uint32 Diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(Diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (landed && !permaGround && HealthBelowPct(50))
                {
                    permaGround = true;
                    Talk(EMOTE_PERMA);
                    me->RemoveAura(SPELL_STUN);
                    DoCastAOE(SPELL_FLAMEBREATH);
                    events.Reset();
                    events.ScheduleEvent(EVENT_START_GROUND_FIGHT, 3000);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLIGHT_TO_FLIGHT:
                            me->SetFacingTo(FlightFightPos.GetOrientation());
                            events.ScheduleEvent(EVENT_FLIGHT_SUMMON_MOLE_MACHINE, 5000);
                            events.ScheduleEvent(EVENT_FLIGHT_FIREBALL, 7000);
                            events.ScheduleEvent(EVENT_FLIGHT_DEVOURING, 10000);
                            return;
                        case EVENT_FLIGHT_FIREBALL:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
                                    DoCast(target, SPELL_FIREBALL);

                                events.ScheduleEvent(EVENT_FLIGHT_FIREBALL, 3000);
                            }
                            return;
                        case EVENT_FLIGHT_DEVOURING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
                                    DoCast(target, SPELL_DEVOURING_FLAME);

                                events.ScheduleEvent(EVENT_FLIGHT_DEVOURING, 10000);
                            }
                            return;
                        case EVENT_FLIGHT_SUMMON_MOLE_MACHINE:
                            {
                                uint8 count = urand(2, 3);

                                for (uint8 i = 0; i < count; i++)
                                {
                                    float x = float(irand(540.f, 640.f));       // Safe range is between 500 and 650
                                    float y = float(irand(-230.f, -195.f));     // Safe range is between -235 and -145
                                    float z = me->GetMap()->GetHeight(x, y, RazorGround.GetPositionZ() + 25.f);

                                    if (Creature* trigger = me->SummonCreature(NPC_MOLE_MACHINE_TRIGGER, x, y, z, 0, TEMPSUMMON_TIMED_DESPAWN, 15000))
                                        if (trigger->IsAIEnabled())
                                            trigger->GetAI()->DoAction(ACTION_START_ENCOUNTER);
                                }

                                if (urand(0, 1))
                                {
                                    float x = float(irand(585.f, 595.f));       // Safe range for centinels
                                    float y = float(irand(-195.f, -185.f));     // Safe range for centinels
                                    float z = me->GetMap()->GetHeight(x, y, RazorGround.GetPositionZ() + 25.f);

                                    if (Creature* trigger = me->SummonCreature(NPC_MOLE_MACHINE_TRIGGER, x, y, z, 0, TEMPSUMMON_TIMED_DESPAWN, 15000))
                                        if (trigger->IsAIEnabled())
                                            trigger->GetAI()->DoAction(ACTION_START_ENCOUNTER_SPECIAL);
                                }

                                events.ScheduleEvent(EVENT_FLIGHT_SUMMON_MOLE_MACHINE, 45000);
                            }
                            return;

                        case EVENT_HARPOONED_TO_LAND:
                            {
                                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                                    if (commander->IsAIEnabled())
                                        commander->AI()->DoAction(ACTION_GROUND_PHASE);

                                landed = true;
                                me->SetCanFly(false);
                                me->CastSpell(me, SPELL_STUN, false);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.ScheduleEvent(EVENT_HARPOONED_BREATH, 30000);
                            }
                            return;
                        case EVENT_HARPOONED_BREATH:
                            Talk(EMOTE_BREATH);
                            me->RemoveAura(SPELL_STUN);
                            DoCastAOE(SPELL_FLAMEBREATH);
                            events.ScheduleEvent(EVENT_HARPOONED_BUFFET, 3000);
                            return;
                        case EVENT_HARPOONED_BUFFET:
                            {
                                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                                    if (commander->IsAIEnabled())
                                        commander->AI()->DoAction(ACTION_FLAMED_REBUILD);

                                DoCastAOE(SPELL_WINGBUFFET);
                                me->RemoveAllAurasOnEvade();
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.ScheduleEvent(EVENT_HARPOONED_TO_FLIGHT, 2000);
                            }
                            return;
                        case EVENT_HARPOONED_TO_FLIGHT:
                            ++flyCount;
                            landed = false;
                            me->SetCanFly(true);
                            me->GetMotionMaster()->MoveTakeoff(0, FlightFightPos, 20.f);
                            events.ScheduleEvent(EVENT_FLIGHT_TO_FLIGHT, me->GetSplineDuration() + 250);
                            break;
                        case EVENT_START_GROUND_FIGHT:
                            {
                                if (Creature* commander = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_EXPEDITION_COMMANDER)))
                                    if (commander->IsAIEnabled())
                                        commander->AI()->DoAction(ACTION_FLAMED);

                                me->SetReactState(REACT_AGGRESSIVE);
                                events.ScheduleEvent(EVENT_GROUND_BUFFET, 2500);
                                events.ScheduleEvent(EVENT_GROUND_FIREBALL, 3000);
                                events.ScheduleEvent(EVENT_GROUND_FUSE, 5000);
                                events.ScheduleEvent(EVENT_GROUND_DEVOURING, 6000);
                                events.ScheduleEvent(EVENT_GROUND_FLAME, 15000);
                                events.ScheduleEvent(EVENT_GROUND_DEVOURING, 15000);
                                events.ScheduleEvent(EVENT_GROUND_BREATH, 20000);
                            }
                            break;
                        case EVENT_GROUND_FLAME:
                            DoCastAOE(SPELL_FLAMEBUFFET);
                            events.ScheduleEvent(EVENT_GROUND_FLAME, 10000);
                            return;
                        case EVENT_GROUND_BREATH:
                            Talk(EMOTE_BREATH);
                            DoCastAOE(SPELL_FLAMEBREATH);
                            events.ScheduleEvent(EVENT_GROUND_BREATH, 20000);
                            return;
                        case EVENT_GROUND_FIREBALL:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
                                    DoCast(target, SPELL_FIREBALL);

                                events.ScheduleEvent(EVENT_GROUND_FIREBALL, 3000);
                            }
                            return;
                        case EVENT_GROUND_DEVOURING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200.0f, true))
                                    DoCast(target, SPELL_DEVOURING_FLAME);

                                events.ScheduleEvent(EVENT_GROUND_DEVOURING, 10000);
                            }
                            return;
                        case EVENT_GROUND_BUFFET:
                            DoCastAOE(SPELL_WINGBUFFET);
                            return;
                        case EVENT_GROUND_FUSE:
                            DoCastVictim(SPELL_FUSEARMOR);
                            events.ScheduleEvent(EVENT_GROUND_FUSE, 10000);
                            return;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_razorscale_expedition_commander : public CreatureScript
{
    public:
        npc_razorscale_expedition_commander() : CreatureScript("npc_razorscale_expedition_commander") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        enum
        {
            MENU_ID_COMMANDER       = 10314,

            OPTION_START_ENCOUNTER  = 1,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->CLOSE_GOSSIP_MENU();

            if (action == GOSSIP_ACTION_INFO_DEF + OPTION_START_ENCOUNTER && creature->IsAIEnabled())
                creature->AI()->DoAction(ACTION_START_ENCOUNTER);

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            InstanceScript* instance = creature->GetInstanceScript();

            if (instance && instance->GetBossState(BOSS_RAZORSCALE) == NOT_STARTED)
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_COMMANDER, OPTION_START_ENCOUNTER, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_START_ENCOUNTER);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        class SetEmoteStateEvent : public BasicEvent
        {
            public:
                SetEmoteStateEvent(Unit* me, int32 emote)
                    : m_me(me)
                    , m_emote(emote)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    m_me->SetUInt32Value(UNIT_NPC_EMOTESTATE, m_emote);
                    return true;
                }

            private:
                Unit* m_me;
                uint32 m_emote;
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , intro(false)
            { }

            enum
            {
                EVENT_DEFENDERS_MOVE_TO_AREA        = 1,
                EVENT_SAY_ENCOUNTER_BEGINS          = 2,
                EVENT_ENGINEERS_GOING_TO_TURRET_1   = 3,
                EVENT_ENGINEERS_GOING_TO_TURRET_2   = 4,
                EVENT_ENGINEERS_GOING_TO_TURRET_3   = 5,
                EVENT_ENGINEERS_GOING_TO_TURRET_4   = 6,
                EVENT_ENGAGE_RAZORSCALE             = 7,

                EVENT_BUILD_HARPOON_1               = 8,
                EVENT_BUILD_HARPOON_2               = 9,
                EVENT_BUILD_HARPOON_3               = 10,
                EVENT_BUILD_HARPOON_4               = 11,
                EVENT_REBUILD_HARPOON               = 12,
                EVENT_ENGINEERS_MOVE_FROM_HARPOONS  = 13,

                SPELL_FLAMED                        = 62696,

                // Expedition Commander
                SAY_INTRO                           = 0,
                SAY_GROUND_PHASE                    = 1,
                SAY_ENCOUNTER_BEGINS                = 2,

                // Expedition Engineer
                ENGINEER_SAY_MOMENT                 = 0,
                ENGINEER_SAY_READY                  = 1,
                ENGINEER_SAY_REBUILD_TURRETS        = 2,

                // Razorscale Controller
                EMOTE_HARPOON                       = 0,

                NPC_ENGINEER                        = 33287,
                NPC_DEFENDER                        = 33816,
                NPC_RAZORSCALE_CONTROLLER           = 33233,

                GO_RAZOR_HARPOON_1                  = 194542,
                GO_RAZOR_HARPOON_2                  = 194541,
                GO_RAZOR_HARPOON_3                  = 194543,
                GO_RAZOR_HARPOON_4                  = 194519,
                GO_RAZOR_BROKEN_HARPOON             = 194565,

                PATH_ID_HARPOON_1_NORMAL            = 0,
                PATH_ID_HARPOON_2_NORMAL            = 3,
                PATH_ID_HOME_NORMAL                 = 6,
                PATH_ID_HARPOON_1_HEROIC            = 9,
                PATH_ID_HARPOON_2_HEROIC            = 12,
                PATH_ID_HARPOON_3_HEROIC            = 15,
                PATH_ID_HARPOON_4_HEROIC            = 18,
                PATH_ID_HOME_HEROIC                 = 21,

                CONTROLLER_ID_NORMAL_1              = 0,
                CONTROLLER_ID_NORMAL_2              = 1,
                CONTROLLER_ID_HEROIC_1              = 2,
                CONTROLLER_ID_HEROIC_2              = 0,
                CONTROLLER_ID_HEROIC_3              = 1,
                CONTROLLER_ID_HEROIC_4              = 3,
            };

            InstanceScript* instance;
            EventMap events;
            std::array<ObjectGuid, 3> engineerGUID;
            std::array<ObjectGuid, 6> defenderGUID;
            std::array<ObjectGuid, 4> harpoonGUID;
            std::array<ObjectGuid, 5> controllerGUID;
            bool intro;

            void Reset() override
            {
                events.Reset();
                RespawnHarpoons();
                DespawnCreatureContainer(controllerGUID);
                DespawnCreatureContainer(defenderGUID);
                DespawnCreatureContainer(engineerGUID);
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                for (uint8 i = 0; i < 3; ++i)
                    if (Creature* engineer = me->SummonCreature(NPC_ENGINEER, EngineerSP[i]))
                        engineerGUID[i] = engineer->GetGUID();

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* engineer = me->SummonCreature(NPC_DEFENDER, DefenderSP[i]))
                        defenderGUID[i] = engineer->GetGUID();
            }

            void RespawnHarpoons()
            {
                for (uint8 i = 0; i < RAID_MODE(2, 4); i++)
                {
                    if (GameObject* harpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[i]))
                        harpoon->Delete();

                    if (GameObject* go = me->SummonGameObject(GO_RAZOR_BROKEN_HARPOON, BrokenHarpoonSP[i]))
                        harpoonGUID[i] = go->GetGUID();
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!intro && me->IsWithinDistInMap(who, 10.f) && who->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_INTRO);
                    intro = true;
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_GROUND_PHASE:
                        Talk(SAY_GROUND_PHASE);
                        break;
                    case ACTION_COMMANDER_RESET:
                        EnterEvadeMode();
                        break;
                    case ACTION_ENCOUNTER_DONE:
                        {
                            for (uint8 i = 0; i < RAID_MODE(2, 4); i++)
                                if (GameObject* harpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[i]))
                                    harpoon->Delete();

                            events.Reset();
                            DespawnCreatureContainer(controllerGUID);
                            DespawnCreatureContainer(defenderGUID);
                            DespawnCreatureContainer(engineerGUID);
                            me->DespawnOrUnsummon();
                        }
                        break;
                    case ACTION_START_ENCOUNTER:
                        {
                            for (uint8 i = 0; i < RAID_MODE(2, 4); i++)
                                if (Creature* controller = me->SummonCreature(NPC_RAZORSCALE_CONTROLLER, ControllersSP[i]))
                                    controllerGUID[i] = controller->GetGUID();

                            if (Creature* controller = me->SummonCreature(NPC_RAZORSCALE_CONTROLLER, ControllersSP[4]))
                                controllerGUID[4] = controller->GetGUID();

                            me->SetFacingTo(4.688f);
                            instance->SetBossState(BOSS_RAZORSCALE, IN_PROGRESS);
                            events.ScheduleEvent(EVENT_DEFENDERS_MOVE_TO_AREA, 1000);
                        }
                        break;
                    case ACTION_FLAMED_REBUILD:
                        events.ScheduleEvent(EVENT_REBUILD_HARPOON, 15000);
                    case ACTION_FLAMED:
                        {
                            RespawnHarpoons();

                            for (uint8 i = 0; i < RAID_MODE(2, 4); i++)
                            {
                                if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[i]))
                                {
                                    controller->CastStop();
                                    controller->CastSpell(controller, SPELL_FLAMED, false);
                                }
                            }

                            if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[4]))
                                controller->CastSpell(controller, SPELL_FLAMED, false);
                        }
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_ATTACKER_GUID)
                {
                    if (Creature* attacker = ObjectAccessor::GetCreature(*me, guid))
                    {
                        for (uint8 i = 0; i < 3; ++i)
                            if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                if (engineer->IsAlive())
                                    attacker->AddThreat(engineer, std::numeric_limits<float>::max());
                    }
                }
            }

            void UpdateAI(uint32 Diff) override
            {
                events.Update(Diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEFENDERS_MOVE_TO_AREA:
                            {
                                for (uint8 i = 0; i < 6; i++)
                                {
                                    if (Creature* defender = ObjectAccessor::GetCreature(*me, defenderGUID[i]))
                                    {
                                        defender->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                                        defender->GetMotionMaster()->MoveSplinePath(i, false, false, 0.f, false, false);
                                    }
                                }

                                if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[0]))
                                    if (engineer->IsAIEnabled())
                                        engineer->AI()->Talk(ENGINEER_SAY_MOMENT);

                                events.ScheduleEvent(EVENT_SAY_ENCOUNTER_BEGINS, 1000);
                            }
                            break;
                        case EVENT_SAY_ENCOUNTER_BEGINS:
                            Talk(SAY_ENCOUNTER_BEGINS);
                            events.ScheduleEvent(EVENT_ENGAGE_RAZORSCALE, 15000);
                            break;
                        case EVENT_ENGAGE_RAZORSCALE:
                            {
                                if (Creature* razorscale = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_RAZORSCALE)))
                                {
                                    razorscale->AI()->DoAction(ACTION_START_ENCOUNTER);
                                    me->SetInCombatWith(razorscale);
                                }

                                events.ScheduleEvent(EVENT_ENGINEERS_GOING_TO_TURRET_1, 15000);
                            }
                            break;
                        case EVENT_ENGINEERS_GOING_TO_TURRET_1:
                            {
                                uint32 controllerId = Is25ManRaid() ? CONTROLLER_ID_HEROIC_1 : CONTROLLER_ID_NORMAL_1;

                                if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                        {
                                            if (engineer->IsAlive())
                                            {
                                                uint32 pathId = i + (Is25ManRaid() ? PATH_ID_HARPOON_1_HEROIC : PATH_ID_HARPOON_1_NORMAL);
                                                engineer->GetMotionMaster()->MoveSplinePath(pathId, false, false, 0.f, false, false, false, false, 0.f, controller);
                                                engineer->m_Events.AddEvent(new SetEmoteStateEvent(engineer, EMOTE_STATE_USE_STANDING), engineer->m_Events.CalculateTime(engineer->GetSplineDuration()));
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_BUILD_HARPOON_1, 23000);
                            }
                            break;
                        case EVENT_ENGINEERS_GOING_TO_TURRET_2:
                            {
                                uint32 controllerId = Is25ManRaid() ? CONTROLLER_ID_HEROIC_2 : CONTROLLER_ID_NORMAL_2;

                                if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                        {
                                            if (engineer->IsAlive())
                                            {
                                                uint32 pathId = i + (Is25ManRaid() ? PATH_ID_HARPOON_2_HEROIC : PATH_ID_HARPOON_2_NORMAL);
                                                engineer->GetMotionMaster()->MoveSplinePath(pathId, false, false, 0.f, false, false, false, false, 0.f, controller);
                                                engineer->m_Events.AddEvent(new SetEmoteStateEvent(engineer, EMOTE_STATE_USE_STANDING), engineer->m_Events.CalculateTime(engineer->GetSplineDuration()));
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_BUILD_HARPOON_2, 20000);
                            }
                            break;
                        case EVENT_ENGINEERS_GOING_TO_TURRET_3:
                            {
                                if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[CONTROLLER_ID_HEROIC_3]))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                        {
                                            if (engineer->IsAlive())
                                            {
                                                uint32 pathId = i + PATH_ID_HARPOON_3_HEROIC;
                                                engineer->GetMotionMaster()->MoveSplinePath(pathId, false, false, 0.f, false, false, false, false, 0.f, controller);
                                                engineer->m_Events.AddEvent(new SetEmoteStateEvent(engineer, EMOTE_STATE_USE_STANDING), engineer->m_Events.CalculateTime(engineer->GetSplineDuration()));
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_BUILD_HARPOON_3, 20000);
                            }
                            break;
                        case EVENT_ENGINEERS_GOING_TO_TURRET_4:
                            {
                                if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[CONTROLLER_ID_HEROIC_4]))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                        {
                                            if (engineer->IsAlive())
                                            {
                                                uint32 pathId = i + PATH_ID_HARPOON_4_HEROIC;
                                                engineer->GetMotionMaster()->MoveSplinePath(pathId, false, false, 0.f, false, false, false, false, 0.f, controller);
                                                engineer->m_Events.AddEvent(new SetEmoteStateEvent(engineer, EMOTE_STATE_USE_STANDING), engineer->m_Events.CalculateTime(engineer->GetSplineDuration()));
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_BUILD_HARPOON_4, 20000);
                            }
                            break;
                        case EVENT_ENGINEERS_MOVE_FROM_HARPOONS:
                            {
                                if (Creature* razorscale = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_RAZORSCALE)))
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                        {
                                            if (engineer->IsAlive())
                                            {
                                                uint32 pathId = i + (Is25ManRaid() ? PATH_ID_HOME_HEROIC : PATH_ID_HOME_NORMAL);
                                                engineer->GetMotionMaster()->MoveSplinePath(pathId, false, false, 0.f, false, false, false, false, 0.f, razorscale);
                                                engineer->m_Events.AddEvent(new SetEmoteStateEvent(engineer, EMOTE_ONESHOT_READY1H), engineer->m_Events.CalculateTime(engineer->GetSplineDuration()));
                                            }
                                        }
                                    }
                                }
                            }
                            break;
                        case EVENT_REBUILD_HARPOON:
                            {
                                if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[0]))
                                    if (engineer->IsAIEnabled())
                                        engineer->AI()->Talk(ENGINEER_SAY_REBUILD_TURRETS);

                                events.ScheduleEvent(EVENT_ENGINEERS_GOING_TO_TURRET_1, 1000);
                            }
                            break;
                        case EVENT_BUILD_HARPOON_1:
                            {
                                bool engineerAlive = false;

                                for (uint8 i = 0; i < 3; ++i)
                                {
                                    if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                    {
                                        if (engineer->IsAlive())
                                        {
                                            engineer->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                                            if (!engineerAlive)
                                                engineerAlive = true;
                                        }
                                    }
                                }

                                if (engineerAlive)
                                {
                                    uint32 controllerId = Is25ManRaid() ? CONTROLLER_ID_HEROIC_1 : CONTROLLER_ID_NORMAL_1;

                                    if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                        controller->AI()->Talk(EMOTE_HARPOON, ObjectGuid::Empty, false, 350.f);

                                    if (GameObject* harpoon = me->GetMap()->SummonGameObject(GO_RAZOR_HARPOON_1, HarpoonSP[controllerId]))
                                    {
                                        if (GameObject* brokenHarpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[controllerId]))
                                            brokenHarpoon->Delete();

                                        harpoonGUID[controllerId] = harpoon->GetGUID();
                                    }

                                    events.ScheduleEvent(EVENT_ENGINEERS_GOING_TO_TURRET_2, 1000);
                                }
                            }
                            break;
                        case EVENT_BUILD_HARPOON_2:
                            {
                                bool engineerAlive = false;

                                for (uint8 i = 0; i < 3; ++i)
                                {
                                    if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                    {
                                        if (engineer->IsAlive())
                                        {
                                            engineer->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                                            if (!engineerAlive)
                                                engineerAlive = true;
                                        }
                                    }
                                }

                                if (engineerAlive)
                                {
                                    uint32 controllerId = Is25ManRaid() ? CONTROLLER_ID_HEROIC_2 : CONTROLLER_ID_NORMAL_2;

                                    if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                        controller->AI()->Talk(EMOTE_HARPOON, ObjectGuid::Empty, false, 350.f);

                                    if (GameObject* harpoon = me->GetMap()->SummonGameObject(GO_RAZOR_HARPOON_2, HarpoonSP[controllerId]))
                                    {
                                        if (GameObject* brokenHarpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[controllerId]))
                                            brokenHarpoon->Delete();

                                        harpoonGUID[controllerId] = harpoon->GetGUID();
                                    }

                                    events.ScheduleEvent(Is25ManRaid() ? EVENT_ENGINEERS_GOING_TO_TURRET_3 : EVENT_ENGINEERS_MOVE_FROM_HARPOONS, 1000);
                                }
                            }
                            break;
                        case EVENT_BUILD_HARPOON_3:
                            {
                                bool engineerAlive = false;

                                for (uint8 i = 0; i < 3; ++i)
                                {
                                    if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                    {
                                        if (engineer->IsAlive())
                                        {
                                            engineer->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                                            if (!engineerAlive)
                                                engineerAlive = true;
                                        }
                                    }
                                }

                                if (engineerAlive)
                                {
                                    uint32 controllerId = CONTROLLER_ID_HEROIC_3;

                                    if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                        controller->AI()->Talk(EMOTE_HARPOON, ObjectGuid::Empty, false, 350.f);

                                    if (GameObject* harpoon = me->GetMap()->SummonGameObject(GO_RAZOR_HARPOON_2, HarpoonSP[controllerId]))
                                    {
                                        if (GameObject* brokenHarpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[controllerId]))
                                            brokenHarpoon->Delete();

                                        harpoonGUID[controllerId] = harpoon->GetGUID();
                                    }

                                    events.ScheduleEvent(EVENT_ENGINEERS_GOING_TO_TURRET_4, 1000);
                                }
                            }
                            break;
                        case EVENT_BUILD_HARPOON_4:
                            {
                                bool engineerAlive = false;

                                for (uint8 i = 0; i < 3; ++i)
                                {
                                    if (Creature* engineer = ObjectAccessor::GetCreature(*me, engineerGUID[i]))
                                    {
                                        if (engineer->IsAlive())
                                        {
                                            engineer->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);

                                            if (!engineerAlive)
                                                engineerAlive = true;
                                        }
                                    }
                                }

                                if (engineerAlive)
                                {
                                    uint32 controllerId = CONTROLLER_ID_HEROIC_4;

                                    if (Creature* controller = ObjectAccessor::GetCreature(*me, controllerGUID[controllerId]))
                                        controller->AI()->Talk(EMOTE_HARPOON, ObjectGuid::Empty, false, 350.f);

                                    if (GameObject* harpoon = me->GetMap()->SummonGameObject(GO_RAZOR_HARPOON_2, HarpoonSP[controllerId]))
                                    {
                                        if (GameObject* brokenHarpoon = ObjectAccessor::GetGameObject(*me, harpoonGUID[controllerId]))
                                            brokenHarpoon->Delete();

                                        harpoonGUID[controllerId] = harpoon->GetGUID();
                                    }

                                    events.ScheduleEvent(EVENT_ENGINEERS_MOVE_FROM_HARPOONS, 1000);
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_razorscale_engineer : public CreatureScript
{
    public:
        npc_razorscale_engineer() : CreatureScript("npc_razorscale_engineer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void UpdateAI(uint32 diff) { }
        };
};

class go_razorscale_harpoon : public GameObjectScript
{
    public:
        go_razorscale_harpoon() : GameObjectScript("go_razorscale_harpoon") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return false;
        }
};

class npc_razorscale_mole_machine_trigger : public CreatureScript
{
    public:
        npc_razorscale_mole_machine_trigger() : CreatureScript("npc_razorscale_mole_machine_trigger") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_SUMMON_GO            = 1,
                ACTION_SUMMON_DWARVES       = 2,
                ACTION_SUMMON_VRYKUL        = 3,
                ACTION_DESPAWN              = 4,

                SPELL_SUMMON_MOLE_MACHINE   = 62899,
                SPELL_SUMMON_IRON_DWARVES   = 63114,
                SPELL_SUMMON_IRON_DWARVES_2 = 63115,
                SPELL_SUMMON_IRON_DWARVES_3 = 63116,
            };

            ObjectGuid machineGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GO), me->m_Events.CalculateTime(2000));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_DWARVES), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_START_ENCOUNTER_SPECIAL:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GO), me->m_Events.CalculateTime(2000));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_VRYKUL), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_SUMMON_GO:
                        DoCast(SPELL_SUMMON_MOLE_MACHINE);
                        break;
                    case ACTION_SUMMON_DWARVES:
                        me->CastSpell((Unit*)NULL, RAND(SPELL_SUMMON_IRON_DWARVES, SPELL_SUMMON_IRON_DWARVES_2), false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_SUMMON_VRYKUL:
                        me->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_DWARVES_3, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_DESPAWN:
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == GO_MOLE_MACHINE)
                {
                    machineGUID = go->GetGUID();
                    go->SetGoState(GO_STATE_ACTIVE);
                }
            }

            void OnDespawn() override
            {
                if (GameObject* go = ObjectAccessor::GetGameObject(*me, machineGUID))
                    go->Delete();
            }
        };
};

class npc_razorscale_darkrune_watcher : public CreatureScript
{
    public:
        npc_razorscale_darkrune_watcher() : CreatureScript("npc_razorscale_darkrune_watcher") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHAIN_LIGHTNING   = 1,
                EVENT_LIGHTNING_BOLT    = 2,

                SPELL_CHAIN_LIGHTNING   = 64758,
                SPELL_LIGHTNING_BOLT    = 63809,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(1000, 3000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 Diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(Diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHAIN_LIGHTNING:
                            DoCastVictim(SPELL_CHAIN_LIGHTNING);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(10000, 15000));
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            DoCastVictim(SPELL_LIGHTNING_BOLT);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(5000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_razorscale_darkrune_guardian : public CreatureScript
{
    public:
        npc_razorscale_darkrune_guardian() : CreatureScript("npc_razorscale_darkrune_guardian") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , killedByBreath(false)
            { }

            enum
            {
                EVENT_STORMSTRIKE   = 1,

                SPELL_STORMSTRIKE   = 64757,
            };

            EventMap events;
            bool killedByBreath;

            void Reset() override
            {
                events.Reset();
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_IRON_DWARF_MEDIUM_RARE)
                    return uint32(killedByBreath);

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_STORMSTRIKE, urand(3000, 6000));
            }

            void JustDied(Unit* killer) override
            {
                if (killer->GetEntry() == 33186)
                    killedByBreath = true;

                events.Reset();
            }

            void UpdateAI(uint32 Diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(Diff);

                if (events.ExecuteEvent() == EVENT_STORMSTRIKE)
                {
                    DoCastVictim(SPELL_STORMSTRIKE);
                    events.ScheduleEvent(EVENT_STORMSTRIKE, urand(4000, 8000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_razorscale_darkrune_sentinel : public CreatureScript
{
    public:
        npc_razorscale_darkrune_sentinel() : CreatureScript("npc_razorscale_darkrune_sentinel") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BATTLE_SHOUT  = 1,
                EVENT_HEROIC_STRIKE = 2,
                EVENT_WHIRLWIND     = 3,

                SPELL_BATTLE_SHOUT  = 46763,
                SPELL_HEROIC_STRIKE = 45026,
                SPELL_WHIRLWIND     = 63807,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(4000, 8000));
                events.ScheduleEvent(EVENT_BATTLE_SHOUT, urand(15000, 30000));
                events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 25000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 Diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(Diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEROIC_STRIKE:
                            DoCastVictim(SPELL_HEROIC_STRIKE);
                            events.ScheduleEvent(EVENT_HEROIC_STRIKE, urand(4000, 6000));
                            break;
                        case EVENT_BATTLE_SHOUT:
                            DoCast(me, SPELL_BATTLE_SHOUT);
                            events.ScheduleEvent(EVENT_BATTLE_SHOUT, urand(30000, 40000));
                            break;
                        case EVENT_WHIRLWIND:
                            DoCastVictim(SPELL_WHIRLWIND);
                            events.ScheduleEvent(EVENT_WHIRLWIND, urand(20000, 25000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_razorscale_summon_iron_dwarves : public SpellScriptLoader
{
    public:
        spell_razorscale_summon_iron_dwarves() : SpellScriptLoader("spell_razorscale_summon_iron_dwarves") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_IRON_DWARVE_GUARDIAN   = 62926,
                SPELL_SUMMON_IRON_DWARVE_WATCHER    = 63135,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                {
                    caster->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_DWARVE_WATCHER, false, NULL, NULL, originalCaster->GetGUID());
                    caster->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_DWARVE_GUARDIAN, false, NULL, NULL, originalCaster->GetGUID());
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_razorscale_summon_iron_dwarves_extra : public SpellScriptLoader
{
    public:
        spell_razorscale_summon_iron_dwarves_extra() : SpellScriptLoader("spell_razorscale_summon_iron_dwarves_extra") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_IRON_DWARVE_GUARDIAN   = 62926,
                SPELL_SUMMON_IRON_DWARVE_WATCHER    = 63135,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                {
                    caster->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_DWARVE_WATCHER, false, NULL, NULL, originalCaster->GetGUID());

                    for (uint8 i = 0; i < 2; ++i)
                        caster->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_DWARVE_GUARDIAN, false, NULL, NULL, originalCaster->GetGUID());
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_razorscale_summon_iron_vrykul : public SpellScriptLoader
{
    public:
        spell_razorscale_summon_iron_vrykul() : SpellScriptLoader("spell_razorscale_summon_iron_vrykul") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_IRON_VRYKUL = 63798,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                    caster->CastSpell((Unit*)NULL, SPELL_SUMMON_IRON_VRYKUL, false, NULL, NULL, originalCaster->GetGUID());
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_iron_dwarf_medium_rare : public AchievementCriteriaScript
{
    public:
        achievement_iron_dwarf_medium_rare() : AchievementCriteriaScript("achievement_iron_dwarf_medium_rare") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_IRON_DWARF_MEDIUM_RARE);
        }
};

class achievement_quick_shave : public AchievementCriteriaScript
{
    public:
        achievement_quick_shave() : AchievementCriteriaScript("achievement_quick_shave") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return target && target->IsAIEnabled() && target->GetAI()->GetData(DATA_QUICK_SHAVE);
        }
};

void AddSC_boss_razorscale()
{
    new boss_razorscale();
    new npc_razorscale_expedition_commander();
    new npc_razorscale_engineer();
    new npc_razorscale_mole_machine_trigger();
    new npc_razorscale_darkrune_watcher();
    new npc_razorscale_darkrune_guardian();
    new npc_razorscale_darkrune_sentinel();

    new go_razorscale_harpoon();

    new spell_razorscale_summon_iron_dwarves();
    new spell_razorscale_summon_iron_dwarves_extra();
    new spell_razorscale_summon_iron_vrykul();

    new achievement_iron_dwarf_medium_rare();
    new achievement_quick_shave();
}
