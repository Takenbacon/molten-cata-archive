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
#include "naxxramas.h"

class boss_four_horsemen_thane_korthazz : public CreatureScript
{
    public:
        boss_four_horsemen_thane_korthazz() : CreatureScript("boss_four_horsemen_thane_korthazz") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HORSEMEN) { }

            enum
            {
                EVENT_RESET_ANTISPAM        = 1,
                EVENT_MARK                  = 2,
                EVENT_METEOR                = 3,
                EVENT_BERSERK               = 4,
                EVENT_TAUNT                 = 5,

                SPELL_MARK                  = 28832,
                SPELL_METEOR                = 28884,
                SPELL_BERSERK               = 47008,
                SPELL_ACHIEVEMENT_CREDIT    = 59450,

                SAY_AGGRO                   = 0,
                SAY_TAUNT                   = 1,
                SAY_SPECIAL                 = 2,
                SAY_SLAY                    = 3,
                SAY_DEATH                   = 4,

                ACTION_ON_FIGHT_POSITION    = 1,
            };

            bool slayAntiSpam;
            bool intro;

            void Reset()
            {
                _Reset();
                intro = true;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_FIGHT_POSITION)
                {
                    Talk(SAY_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void AttackStart(Unit* target) override
            {
                if (intro)
                {
                    intro = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                    return;
                }

                ScriptedAI::AttackStart(target);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->GetMotionMaster()->MoveSplinePath(1);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_FIGHT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_MARK, 15000);
                events.ScheduleEvent(EVENT_METEOR, urand(15000, 20000));
                events.ScheduleEvent(EVENT_TAUNT, urand(15000, 20000));
                events.ScheduleEvent(EVENT_BERSERK, 1500000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SetData(DATA_HORSEMEN, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (instance->GetBossState(BOSS_HORSEMEN) == DONE)
                    DoCastAOE(SPELL_ACHIEVEMENT_CREDIT);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                        case EVENT_MARK:
                            DoCastAOE(SPELL_MARK);
                            events.ScheduleEvent(EVENT_MARK, 15000);
                            break;
                        case EVENT_METEOR:
                            DoCastAOE(SPELL_METEOR);
                            events.ScheduleEvent(EVENT_METEOR, urand(14000, 16000));
                            break;
                        case EVENT_BERSERK:
                            Talk(SAY_SPECIAL);
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_TAUNT:
                            Talk(SAY_TAUNT);
                            events.ScheduleEvent(EVENT_TAUNT, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_four_horsemen_baron_rivendare : public CreatureScript
{
    public:
        boss_four_horsemen_baron_rivendare() : CreatureScript("boss_four_horsemen_baron_rivendare") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HORSEMEN) { }

            enum
            {
                EVENT_RESET_ANTISPAM        = 1,
                EVENT_MARK                  = 2,
                EVENT_UNHOLY_SHADOW         = 3,
                EVENT_BERSERK               = 4,
                EVENT_TAUNT                 = 5,

                SPELL_MARK                  = 28834,
                SPELL_UNHOLY_SHADOW         = 28882,
                SPELL_BERSERK               = 47008,
                SPELL_ACHIEVEMENT_CREDIT    = 59450,

                SAY_AGGRO                   = 0,
                SAY_TAUNT                   = 1,
                SAY_SPECIAL                 = 2,
                SAY_SLAY                    = 3,
                SAY_DEATH                   = 4,

                ACTION_ON_FIGHT_POSITION    = 1,
            };

            bool slayAntiSpam;
            bool intro;

            void Reset()
            {
                _Reset();
                intro = true;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_FIGHT_POSITION)
                {
                    Talk(SAY_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void AttackStart(Unit* target) override
            {
                if (intro)
                {
                    intro = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                    return;
                }

                ScriptedAI::AttackStart(target);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->GetMotionMaster()->MoveSplinePath(1);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_FIGHT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_MARK, 15000);
                events.ScheduleEvent(EVENT_TAUNT, urand(15000, 20000));
                events.ScheduleEvent(EVENT_UNHOLY_SHADOW, urand(15000, 20000));
                events.ScheduleEvent(EVENT_BERSERK, 1500000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SetData(DATA_HORSEMEN, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (instance->GetBossState(BOSS_HORSEMEN) == DONE)
                    DoCastAOE(SPELL_ACHIEVEMENT_CREDIT);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                        case EVENT_MARK:
                            DoCastAOE(SPELL_MARK);
                            events.ScheduleEvent(EVENT_MARK, 15000);
                            break;
                        case EVENT_UNHOLY_SHADOW:
                            DoCastAOE(SPELL_UNHOLY_SHADOW);
                            events.ScheduleEvent(EVENT_UNHOLY_SHADOW, 15000);
                            break;
                        case EVENT_BERSERK:
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_TAUNT:
                            Talk(SAY_TAUNT);
                            events.ScheduleEvent(EVENT_TAUNT, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_four_horsemen_lady_blaumeux : public CreatureScript
{
    public:
        boss_four_horsemen_lady_blaumeux() : CreatureScript("boss_four_horsemen_lady_blaumeux") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HORSEMEN) { }

            enum
            {
                EVENT_RESET_ANTISPAM        = 1,
                EVENT_MARK                  = 2,
                EVENT_VOID_ZONE             = 3,
                EVENT_SHADOW_BOLT           = 4,
                EVENT_UNYIELDING_PAIN       = 5,
                EVENT_BERSERK               = 6,
                EVENT_TAUNT                 = 7,

                SPELL_MARK                  = 28833,
                SPELL_VOID_ZONE             = 28863,
                SPELL_SHADOW_BOLT           = 57374,
                SPELL_UNYIELDING_PAIN       = 57381,
                SPELL_BERSERK               = 47008,
                SPELL_ACHIEVEMENT_CREDIT    = 59450,

                SAY_AGGRO                   = 0,
                SAY_TAUNT                   = 1,
                SAY_SPECIAL                 = 2,
                SAY_SLAY                    = 3,
                SAY_DEATH                   = 4,
                WARNING_UNYIELDING_PAIN     = 7,

                ACTION_ON_FIGHT_POSITION    = 1,
            };

            bool slayAntiSpam;
            bool intro;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                _Reset();
                intro = true;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_FIGHT_POSITION)
                {
                    Talk(SAY_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void AttackStart(Unit* target) override
            {
                if (intro)
                {
                    intro = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                    return;
                }

                ScriptedAI::AttackStart(target);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->GetMotionMaster()->MoveSplinePath(1);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_FIGHT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_UNYIELDING_PAIN, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_MARK, 15000);
                events.ScheduleEvent(EVENT_VOID_ZONE, 15000);
                events.ScheduleEvent(EVENT_TAUNT, urand(15000, 20000));
                events.ScheduleEvent(EVENT_BERSERK, 1500000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SetData(DATA_HORSEMEN, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (instance->GetBossState(BOSS_HORSEMEN) == DONE)
                    DoCastAOE(SPELL_ACHIEVEMENT_CREDIT);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                        case EVENT_SHADOW_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 55.f, true))
                                    DoCast(target, SPELL_SHADOW_BOLT);

                                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(2000, 3000));
                            }
                            break;
                        case EVENT_MARK:
                            DoCastAOE(SPELL_MARK);
                            events.ScheduleEvent(EVENT_MARK, 15000);
                            break;
                        case EVENT_VOID_ZONE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.f, true))
                                    DoCast(target, SPELL_VOID_ZONE);

                                events.ScheduleEvent(EVENT_VOID_ZONE, 15000);
                            }
                            break;
                        case EVENT_BERSERK:
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_UNYIELDING_PAIN:
                            {
                                if (!SelectTarget(SELECT_TARGET_NEAREST, 0, 45.f, true))
                                {
                                    Talk(WARNING_UNYIELDING_PAIN, ObjectGuid::Empty, false, 350.f);
                                    DoCastAOE(SPELL_UNYIELDING_PAIN);
                                }

                                events.ScheduleEvent(EVENT_UNYIELDING_PAIN, 2000);
                            }
                            break;
                        case EVENT_TAUNT:
                            Talk(SAY_TAUNT);
                            events.ScheduleEvent(EVENT_TAUNT, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_four_horsemen_sir_zeliek : public CreatureScript
{
    public:
        boss_four_horsemen_sir_zeliek() : CreatureScript("boss_four_horsemen_sir_zeliek") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_HORSEMEN) { }

            enum
            {
                EVENT_RESET_ANTISPAM        = 1,
                EVENT_MARK                  = 2,
                EVENT_HOLY_BOLT             = 3,
                EVENT_HOLY_WRATH            = 4,
                EVENT_CONDEMNATION          = 5,
                EVENT_BERSERK               = 6,
                EVENT_TAUNT                 = 7,

                SPELL_MARK                  = 28835,
                SPELL_HOLY_BOLT             = 57376,
                SPELL_HOLY_WRATH            = 28883,
                SPELL_CONDEMNATION          = 57377,
                SPELL_BERSERK               = 47008,
                SPELL_ACHIEVEMENT_CREDIT    = 59450,

                SAY_AGGRO                   = 0,
                SAY_TAUNT                   = 1,
                SAY_SPECIAL                 = 2,
                SAY_SLAY                    = 3,
                SAY_DEATH                   = 4,
                WARNING_CONDEMNATION        = 7,

                ACTION_ON_FIGHT_POSITION    = 1,
            };

            bool slayAntiSpam;
            bool intro;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                _Reset();
                intro = true;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_FIGHT_POSITION)
                {
                    Talk(SAY_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void AttackStart(Unit* target) override
            {
                if (intro)
                {
                    intro = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->SetInCombatWithZone();
                    return;
                }

                ScriptedAI::AttackStart(target);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->GetMotionMaster()->MoveSplinePath(1);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_FIGHT_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_CONDEMNATION, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_HOLY_BOLT, me->GetSplineDuration() + 1000);
                events.ScheduleEvent(EVENT_MARK, 15000);
                events.ScheduleEvent(EVENT_HOLY_WRATH, 15000);
                events.ScheduleEvent(EVENT_TAUNT, urand(15000, 20000));
                events.ScheduleEvent(EVENT_BERSERK, 1500000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SetData(DATA_HORSEMEN, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (instance->GetBossState(BOSS_HORSEMEN) == DONE)
                    DoCastAOE(SPELL_ACHIEVEMENT_CREDIT);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                        case EVENT_HOLY_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 55.f, true))
                                    DoCast(target, SPELL_HOLY_BOLT);

                                events.ScheduleEvent(EVENT_HOLY_BOLT, urand(2000, 3000));
                            }
                            break;
                        case EVENT_MARK:
                            DoCastAOE(SPELL_MARK);
                            events.ScheduleEvent(EVENT_MARK, 15000);
                            break;
                        case EVENT_HOLY_WRATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.f, true))
                                    DoCast(target, SPELL_HOLY_WRATH);

                                events.ScheduleEvent(EVENT_HOLY_WRATH, 15000);
                            }
                            break;
                        case EVENT_BERSERK:
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_CONDEMNATION:
                            {
                                if (!SelectTarget(SELECT_TARGET_NEAREST, 0, 45.f, true))
                                {
                                    Talk(WARNING_CONDEMNATION, ObjectGuid::Empty, false, 350.f);
                                    DoCastAOE(SPELL_CONDEMNATION);
                                }

                                events.ScheduleEvent(EVENT_CONDEMNATION, 2000);
                            }
                            break;
                        case EVENT_TAUNT:
                            Talk(SAY_TAUNT);
                            events.ScheduleEvent(EVENT_TAUNT, urand(15000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_four_horsemen_mark : public SpellScriptLoader
{
    public:
        spell_four_horsemen_mark() : SpellScriptLoader("spell_four_horsemen_mark") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_MARK_DAMAGE = 28836,
            };

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                {
                    int32 damage;
                    Map* map = caster->GetMap();

                    switch (GetStackAmount())
                    {
                        case 1:
                            damage = map->Is25ManRaid() ? 1000 : 500;
                            break;
                        case 2:
                            damage = map->Is25ManRaid() ? 2000 : 1000;
                            break;
                        case 3:
                            damage = map->Is25ManRaid() ? 4000 : 2000;
                            break;
                        case 4:
                            damage = map->Is25ManRaid() ? 8000 : 4000;
                            break;
                        case 5:
                            damage = map->Is25ManRaid() ? 16000 : 8000;
                            break;
                        case 6:
                            damage = map->Is25ManRaid() ? 20000 : 16000;
                            break;
                        default:
                            damage = (map->Is25ManRaid() ? 24000 : 20000) + 1000 * (GetStackAmount() - 7);
                            break;
                    }

                    if (damage)
                        caster->CastCustomSpell(SPELL_MARK_DAMAGE, SPELLVALUE_BASE_POINT0, damage, GetTarget());
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_four_horsemen()
{
    new boss_four_horsemen_thane_korthazz();
    new boss_four_horsemen_baron_rivendare();
    new boss_four_horsemen_lady_blaumeux();
    new boss_four_horsemen_sir_zeliek();

    new spell_four_horsemen_mark();
}
