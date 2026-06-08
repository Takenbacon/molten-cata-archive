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

class boss_grobbulus : public CreatureScript
{
    public:
        boss_grobbulus() : CreatureScript("boss_grobbulus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_GROBBULUS) { }

            enum
            {
                EVENT_BERSERK               = 1,
                EVENT_CLOUD                 = 2,
                EVENT_INJECT                = 3,
                EVENT_SPRAY                 = 4,

                SPELL_BOMBARD_SLIME         = 28280,
                SPELL_SLIME_SPRAY           = 28157,
                SPELL_MUTATING_INJECTION    = 28169,
                SPELL_BERSERK               = 26662,
                SPELL_POISON_CLOUD          = 28240,
                SPELL_POISON_CLOUD_PASSIVE  = 28158,

                NPC_GIANT                   = 16025,
                NPC_GROBBULUS_CLOUD         = 16363,

                WARNING_SLIME               = 1,
                WARNING_MUTAGEN             = 2,
            };

            void Reset() override
            {
                _Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_GROBBULUS_CLOUD)
                    summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_POISON_CLOUD_PASSIVE), summoned->m_Events.CalculateTime(50));

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_CLOUD, 15000);
                events.ScheduleEvent(EVENT_INJECT, 20000);
                events.ScheduleEvent(EVENT_SPRAY, urand(15000, 30000));
                events.ScheduleEvent(EVENT_BERSERK, 720000);

                std::list<Creature*> giants;
                me->GetCreatureListWithEntryInGrid(giants, NPC_GIANT, 200.f);

                for (auto giant : giants)
                    if (giant->IsAlive())
                        giant->SetInCombatWithZone();

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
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
                        case EVENT_CLOUD:
                            DoCast(SPELL_POISON_CLOUD);
                            events.ScheduleEvent(EVENT_CLOUD, 15000);
                            break;
                        case EVENT_BERSERK:
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_SPRAY:
                            Talk(WARNING_SLIME);
                            DoCastAOE(SPELL_SLIME_SPRAY);
                            events.ScheduleEvent(EVENT_SPRAY, urand(10000, 20000));
                            break;
                        case EVENT_INJECT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 0.0f, true, -SPELL_MUTATING_INJECTION))
                                {
                                    Talk(WARNING_MUTAGEN, target->GetGUID(), true);
                                    DoCast(target, SPELL_MUTATING_INJECTION);
                                }

                                events.ScheduleEvent(EVENT_INJECT, 8000 + uint32(120 * me->GetHealthPct()));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

// 28169 - Mutating Injection
class spell_grobbulus_mutating_injection : public SpellScriptLoader
{
    public:
        spell_grobbulus_mutating_injection() : SpellScriptLoader("spell_grobbulus_mutating_injection") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_MUTATING_EXPLOSION    = 28206,
                SPELL_POISON_CLOUD          = 28240,
            };

            void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                AuraRemoveMode removeMode = GetTargetApplication()->GetRemoveMode();

                if (removeMode != AURA_REMOVE_BY_ENEMY_SPELL && removeMode != AURA_REMOVE_BY_EXPIRE)
                    return;

                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                {
                    caster->CastSpell(target, SPELL_MUTATING_EXPLOSION, true);
                    target->CastSpell((Unit*)NULL, SPELL_POISON_CLOUD, true, NULL, aurEff, GetCasterGUID());
                }
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 28158, 54362 - Poison (Grobbulus)
class spell_grobbulus_poison_cloud : public SpellScriptLoader
{
    public:
        spell_grobbulus_poison_cloud() : SpellScriptLoader("spell_grobbulus_poison_cloud") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                uint32 triggerSpell = GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell;
                int32 mod = int32(((float(aurEff->GetTickNumber()) / aurEff->GetTotalTicks()) * 0.9f + 0.1f) * 10000 * 2 / 3);
                GetTarget()->CastCustomSpell(triggerSpell, SPELLVALUE_RADIUS_MOD, mod, (Unit*)NULL, TRIGGERED_FULL_MASK, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_grobbulus_slime_spray : public SpellScriptLoader
{
    public:
        spell_grobbulus_slime_spray() : SpellScriptLoader("spell_grobbulus_slime_spray") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                NPC_FALLOUT_SLIME = 16290,
            };

            void HandleScript()
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->SummonCreature(NPC_FALLOUT_SLIME, *target);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleScript);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};


void AddSC_boss_grobbulus()
{
    new boss_grobbulus();

    new spell_grobbulus_mutating_injection();
    new spell_grobbulus_poison_cloud();
    new spell_grobbulus_slime_spray();
}
