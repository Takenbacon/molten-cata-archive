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
#include "karazhan.h"

enum
{
    ACTION_MIDNIGHT_KILL_PLAYER = -1,
};

class boss_midnight : public CreatureScript
{
    public:
        boss_midnight() : CreatureScript("boss_midnight") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ATTUMEN) { }

            enum
            {
                SUMMON_ATTUMEN              = 29714,
                SUMMON_ATTUMEN_MOUNTED      = 29799,

                ATTUMEN_SAY_MOUNTED         = 2,

                SAY_SUMMON_ATTUMEN          = 1,
                SAY_SUMMON_ATTUMEN_MOUNTED  = 2,
            };

            uint8 eventHealthPct;

            void Reset() override
            {
                _Reset();
                eventHealthPct = 95;
            }

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_ATTUMEN, FAIL);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(eventHealthPct, damage) && instance->GetBossState(BOSS_ATTUMEN) != SPECIAL)
                {
                    switch (eventHealthPct)
                    {
                        case 95:
                            eventHealthPct = 25;
                            DoCast(SUMMON_ATTUMEN);
                            Talk(SAY_SUMMON_ATTUMEN);
                            break;
                        case 25:
                            {
                                DoCast(SUMMON_ATTUMEN_MOUNTED);
                                Talk(SAY_SUMMON_ATTUMEN_MOUNTED);

                                if (Creature* attumen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_ATTUMEN)))
                                    if (attumen->IsAIEnabled())
                                        attumen->AI()->Talk(ATTUMEN_SAY_MOUNTED);

                                eventHealthPct = 0;
                                instance->SetBossState(BOSS_ATTUMEN, SPECIAL);
                            }
                            break;
                    }
                }

                if (me->GetHealth() <= damage)
                    damage = 0;
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Creature* attumen = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_ATTUMEN)))
                        if (attumen->IsAIEnabled())
                            attumen->AI()->DoAction(ACTION_MIDNIGHT_KILL_PLAYER);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class boss_attumen : public CreatureScript
{
    public:
        boss_attumen() : CreatureScript("boss_attumen") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_ATTUMEN)
                , slayAntiSpam(false)
            { }

            enum
            {
                EVENT_CLEAVE                = 1,
                EVENT_CURSE                 = 2,
                EVENT_RANDOM_YELL           = 3,
                EVENT_RESET_ANTISPAM        = 4,

                SPELL_SHADOWCLEAVE          = 29832,
                SPELL_INTANGIBLE_PRESENCE   = 29833,
                SUMMON_ATTUMEN_MOUNTED      = 29799,
                SPELL_SPAWN_SMOKE           = 29802,

                SAY_MIDNIGHT_KILL           = 0,
                SAY_APPEAR                  = 1,
                SAY_MOUNT                   = 2,
                SAY_KILL                    = 3,
                SAY_DISARMED                = 4,
                SAY_RANDOM                  = 6,

                MIDNIGHT_SAY_MOUNTED        = 2,
            };

            bool slayAntiSpam;

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_ATTUMEN, FAIL);
            }

            void DoAction(int32 action)
            {
                if (!slayAntiSpam && action == ACTION_MIDNIGHT_KILL_PLAYER)
                {
                    Talk(SAY_MIDNIGHT_KILL);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                Talk(SAY_APPEAR);
                DoCast(SPELL_SPAWN_SMOKE);
                me->SetInCombatWithZone();
            }

            void SpellHit(Unit* /*source*/, const SpellInfo* spell) override
            {
                if (spell->Mechanic == MECHANIC_DISARM)
                    Talk(SAY_DISARMED);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                events.ScheduleEvent(EVENT_CURSE, 30000);
                events.ScheduleEvent(EVENT_RANDOM_YELL, urand(30000, 60000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(25, damage) && instance->GetBossState(BOSS_ATTUMEN) != SPECIAL)
                {
                    DoCast(SUMMON_ATTUMEN_MOUNTED);
                    Talk(SAY_MOUNT);

                    if (Creature* midnight = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_MIDNIGHT)))
                        if (midnight->IsAIEnabled())
                            midnight->AI()->Talk(MIDNIGHT_SAY_MOUNTED);

                    instance->SetBossState(BOSS_ATTUMEN, SPECIAL);
                }

                if (me->GetHealth() <= damage)
                    damage = 0;
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_KILL);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_SHADOWCLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                            break;
                        case EVENT_CURSE:
                            DoCastVictim(SPELL_INTANGIBLE_PRESENCE);
                            events.ScheduleEvent(EVENT_CURSE, 30000);
                            break;
                        case EVENT_RANDOM_YELL:
                            Talk(SAY_RANDOM);
                            events.ScheduleEvent(EVENT_RANDOM_YELL, urand(30000, 60000));
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_attumen_mounted : public CreatureScript
{
    public:
        boss_attumen_mounted() : CreatureScript("boss_attumen_mounted") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ATTUMEN) { }

            enum
            {
                EVENT_CLEAVE                = 1,
                EVENT_CURSE                 = 2,
                EVENT_RANDOM_YELL           = 3,
                EVENT_CHARGE                = 4,

                SPELL_SHADOWCLEAVE          = 29832,
                SPELL_INTANGIBLE_PRESENCE   = 29833,
                SPELL_BERSERKER_CHARGE      = 26561,
                SPELL_SPAWN_SMOKE           = 10389,

                SAY_KILL                    = 3,
                SAY_DISARMED                = 4,
                SAY_DEATH                   = 5,
                SAY_RANDOM                  = 6,
            };

            void EnterEvadeMode() override
            {
                instance->SetBossState(BOSS_ATTUMEN, FAIL);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                DoCast(SPELL_SPAWN_SMOKE);
                me->SetInCombatWithZone();
            }

            void SpellHit(Unit* /*source*/, const SpellInfo* spell) override
            {
                if (spell->Mechanic == MECHANIC_DISARM)
                    Talk(SAY_DISARMED);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                events.ScheduleEvent(EVENT_CURSE, 30000);
                events.ScheduleEvent(EVENT_CHARGE, 20000);
                events.ScheduleEvent(EVENT_RANDOM_YELL, urand(30000, 60000));
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_SHADOWCLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(4000, 8000));
                            break;
                        case EVENT_CURSE:
                            DoCastVictim(SPELL_INTANGIBLE_PRESENCE);
                            events.ScheduleEvent(EVENT_CURSE, 30000);
                            break;
                        case EVENT_RANDOM_YELL:
                            Talk(SAY_RANDOM);
                            events.ScheduleEvent(EVENT_RANDOM_YELL, urand(30000, 60000));
                            break;
                        case EVENT_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.f, true, 0, -5.f))
                                    DoCast(target, SPELL_BERSERKER_CHARGE);

                                events.ScheduleEvent(EVENT_CHARGE, 20000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_attumen()
{
    new boss_midnight();
    new boss_attumen();
    new boss_attumen_mounted();
}
