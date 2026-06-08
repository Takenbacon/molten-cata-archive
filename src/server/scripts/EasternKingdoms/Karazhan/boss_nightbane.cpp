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

#include "ScriptMgr.h"
#include "CreatureTextMgr.h"
#include "karazhan.h"

class boss_nightbane : public CreatureScript
{
    public:
        boss_nightbane() : CreatureScript("boss_nightbane") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_NIGHTBANE) { }

            enum
            {
                EVENT_BELLOWING_ROAR        = 1,
                EVENT_CHARRED_EARTH         = 2,
                EVENT_DISTRACTING_ASH       = 3,
                EVENT_SMOLDERING_BREATH     = 4,
                EVENT_TAIL_SWEEP            = 5,
                EVENT_RAIN_OF_BONES         = 6,
                EVENT_SMOKING_BLAST         = 7,
                EVENT_FIREBALL_BARRAGE      = 8,
                EVENT_SEARING_CINDERS       = 9,
                EVENT_START_FLIGHT_PHASE    = 10,
                EVENT_FINISH_FLIGHT_PHASE   = 11,
                EVENT_START_GROUND_PHASE    = 12,

                // phase 1
                SPELL_BELLOWING_ROAR        = 39427,
                SPELL_CHARRED_EARTH         = 30129,
                SPELL_DISTRACTING_ASH       = 30130,
                SPELL_SMOLDERING_BREATH     = 30210,
                SPELL_TAIL_SWEEP            = 25653,
                // phase 2
                SPELL_RAIN_OF_BONES         = 37098,
                SPELL_SMOKING_BLAST         = 37057,
                SPELL_FIREBALL_BARRAGE      = 30282,
                SPELL_SEARING_CINDERS       = 30127,
                SPELL_SUMMON_SKELETON       = 30170,

                EMOTE_SUMMON                = 0,
                YELL_AGGRO                  = 1,
                YELL_FLY_PHASE              = 2,
                YELL_LAND_PHASE             = 3,
                EMOTE_BREATH                = 4,

                ACTION_FLY_TO_PLATFORM      = 1,
                ACTION_INTO_LANDING         = 2,
            };

            uint8 eventHealthPct;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetStandState(UNIT_STAND_STATE_SLEEP);
            }

            void Reset() override
            {
                _Reset();
                eventHealthPct = 75;
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                me->SetDisableGravity(false);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        sCreatureTextMgr->SendChat(me, EMOTE_SUMMON, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 33554432);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->SetDisableGravity(true);
                        me->SendMovementUpdate();
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                        me->GetMotionMaster()->MoveSplinePoint(-11018.86f, -1797.269f, 172.8525f, 15.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_TO_PLATFORM), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                        break;
                    case ACTION_FLY_TO_PLATFORM:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTO_LANDING), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_INTO_LANDING:
                        me->SetHomePosition(*me);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                        me->SetDisableGravity(false);
                        me->SendMovementUpdate();
                        me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                }
            }

            void StartFlightPhase()
            {
                Talk(YELL_FLY_PHASE);
                me->HandleEmoteCommand(EMOTE_ONESHOT_LIFTOFF);
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->SetDisableGravity(true);
                me->GetMotionMaster()->MoveSplinePoint(-11187.28f, -1890.23f, 125.00f, 15.f, false, true);
                events.Reset();
                events.ScheduleEvent(EVENT_START_FLIGHT_PHASE, me->GetSplineDuration() + 250);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(YELL_AGGRO);
                events.ScheduleEvent(EVENT_SMOLDERING_BREATH, 10000);
                events.ScheduleEvent(EVENT_TAIL_SWEEP, 12000);
                events.ScheduleEvent(EVENT_SEARING_CINDERS, 14000);
                events.ScheduleEvent(EVENT_CHARRED_EARTH, 15000);
                events.ScheduleEvent(EVENT_BELLOWING_ROAR, 30000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (eventHealthPct && me->HealthBelowPct(eventHealthPct))
                {
                    switch (eventHealthPct)
                    {
                        case 75:
                            StartFlightPhase();
                            eventHealthPct = 50;
                            break;
                        case 50:
                            StartFlightPhase();
                            eventHealthPct = 25;
                            break;
                        case 25:
                            StartFlightPhase();
                            eventHealthPct = 0;
                            break;
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SMOLDERING_BREATH:
                            DoCastVictim(SPELL_SMOLDERING_BREATH);
                            events.ScheduleEvent(EVENT_SMOLDERING_BREATH, 20000);
                            break;
                        case EVENT_TAIL_SWEEP:
                            {
                                DoublePredicateSelector<BehindTargetSelector, DefaultTargetSelector> checker(BehindTargetSelector(me), DefaultTargetSelector(me, 30.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                    DoCast(target, SPELL_TAIL_SWEEP);

                                events.ScheduleEvent(EVENT_TAIL_SWEEP, 15000);
                            }
                            break;
                        case EVENT_SEARING_CINDERS:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_SEARING_CINDERS);

                                events.ScheduleEvent(EVENT_SEARING_CINDERS, 10000);
                            }
                            break;
                        case EVENT_CHARRED_EARTH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_CHARRED_EARTH);

                                events.ScheduleEvent(EVENT_CHARRED_EARTH, 20000);
                            }
                            break;
                        case EVENT_BELLOWING_ROAR:
                            DoCastVictim(SPELL_BELLOWING_ROAR);
                            events.ScheduleEvent(EVENT_BELLOWING_ROAR, urand(30000, 40000));
                            break;
                        case EVENT_START_FLIGHT_PHASE:
                            {
                                Talk(EMOTE_BREATH);
                                me->SetFacingTo(0.18f);

                                for (uint8 i = 0; i <= 3; ++i)
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                                        DoCast(target, SPELL_SUMMON_SKELETON);

                                events.ScheduleEvent(EVENT_RAIN_OF_BONES, 5000);
                                events.ScheduleEvent(EVENT_FIREBALL_BARRAGE, 13000);
                                events.ScheduleEvent(EVENT_DISTRACTING_ASH, 20000);
                                events.ScheduleEvent(EVENT_SMOKING_BLAST, 21000);
                                events.ScheduleEvent(EVENT_FINISH_FLIGHT_PHASE, urand(45000, 60000));
                            }
                            break;
                        case EVENT_RAIN_OF_BONES:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0))
                                    DoCast(target, SPELL_RAIN_OF_BONES);
                            }
                            break;
                        case EVENT_DISTRACTING_ASH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0))
                                    DoCast(target, SPELL_DISTRACTING_ASH);
                            }
                            break;
                        case EVENT_SMOKING_BLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                                    DoCast(target, SPELL_SMOKING_BLAST);

                                events.ScheduleEvent(EVENT_SMOKING_BLAST, 1500);
                            }
                            break;
                        case EVENT_FIREBALL_BARRAGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0))
                                    DoCast(target, SPELL_FIREBALL_BARRAGE);

                                events.ScheduleEvent(EVENT_FIREBALL_BARRAGE, 20000);
                            }
                            break;
                        case EVENT_FINISH_FLIGHT_PHASE:
                            Talk(YELL_LAND_PHASE);
                            me->GetMotionMaster()->Clear(false);
                            me->GetMotionMaster()->MoveSplinePoint(-11131.40f, -1884.11f, 91.472f, 15.f, false, true);
                            events.Reset();
                            events.ScheduleEvent(EVENT_START_GROUND_PHASE, me->GetSplineDuration());
                            break;
                        case EVENT_START_GROUND_PHASE:
                            me->SetDisableGravity(false);
                            me->HandleEmoteCommand(EMOTE_ONESHOT_LAND);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_SMOLDERING_BREATH, 10000);
                            events.ScheduleEvent(EVENT_TAIL_SWEEP, 12000);
                            events.ScheduleEvent(EVENT_SEARING_CINDERS, 14000);
                            events.ScheduleEvent(EVENT_CHARRED_EARTH, 15000);
                            events.ScheduleEvent(EVENT_BELLOWING_ROAR, 30000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_nightbane_blackened_urn : public GameObjectScript
{
    public:
        go_nightbane_blackened_urn() : GameObjectScript("go_nightbane_blackened_urn") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                if (Creature* nightbane = ObjectAccessor::GetCreature(*go, instance->GetGuidData(BOSS_NIGHTBANE)))
                    nightbane->AI()->DoAction(ACTION_START_ENCOUNTER);

            go->SetGoState(GO_STATE_ACTIVE);
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return true;
        }
};

void AddSC_boss_nightbane()
{
    new boss_nightbane();

    new go_nightbane_blackened_urn();
}
