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
#include "molten_core.h"

class boss_golemagg : public CreatureScript
{
    public:
        boss_golemagg() : CreatureScript("boss_golemagg") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_GOLEMAGG_THE_INCINERATOR) { }

            enum
            {
                EVENT_PYROBLAST         = 1,
                EVENT_EARTHQUAKE        = 2,
                EVENT_GOLEMAGG_TRUST    = 3,

                SPELL_MAGMASPLASH       = 13879,
                SPELL_PYROBLAST         = 20228,
                SPELL_EARTHQUAKE        = 19798,
                SPELL_ENRAGE            = 19953,
                SPELL_GOLEMAGG_TRUST    = 20553,
            };

            bool enrage;

            void Reset() override
            {
                _Reset();
                enrage = false;
                DoCast(me, SPELL_MAGMASPLASH, true);
            }

            void EnterCombat(Unit* victim) override
            {
                _EnterCombat();
                me->CallForHelp(50.0f);
                events.ScheduleEvent(EVENT_GOLEMAGG_TRUST, 0);
                events.ScheduleEvent(EVENT_PYROBLAST, 7000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(10, damage) && !enrage)
                {
                    enrage = true;
                    DoCast(me, SPELL_ENRAGE, true);
                    events.ScheduleEvent(EVENT_EARTHQUAKE, 3000);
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
                        case EVENT_GOLEMAGG_TRUST:
                            DoCast(SPELL_GOLEMAGG_TRUST);
                            events.ScheduleEvent(EVENT_GOLEMAGG_TRUST, 1000);
                            break;
                        case EVENT_PYROBLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_PYROBLAST);

                                events.ScheduleEvent(EVENT_PYROBLAST, 7000);
                            }
                            break;
                        case EVENT_EARTHQUAKE:
                            DoCastVictim(SPELL_EARTHQUAKE);
                            events.ScheduleEvent(EVENT_EARTHQUAKE, 3000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_core_rager : public CreatureScript
{
    public:
        npc_core_rager() : CreatureScript("npc_core_rager") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum 
            {
                EMOTE_LOWHP = 0,

                SPELL_MANGLE    = 19820
            };

            InstanceScript* instance;
            uint32 mangleTimer;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset() override
            {
                mangleTimer = urand(3500, 7000);
            }

            void EnterCombat(Unit* victim) override
            {
                me->CallForHelp(50.0f);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->HealthBelowPctDamaged(50, damage))
                {
                    if (Creature* golemagg = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_GOLEMAGG_THE_INCINERATOR)))
                    {
                        if (golemagg->IsAlive())
                        {
                            Talk(EMOTE_LOWHP);
                            me->SetFullHealth();
                            damage = 0;
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (mangleTimer <= diff)
                {
                    DoCastVictim(SPELL_MANGLE);
                    mangleTimer = urand(5000, 10000);
                }
                else
                    mangleTimer -= diff;

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_golemagg()
{
    new boss_golemagg();
    new npc_core_rager();
}
