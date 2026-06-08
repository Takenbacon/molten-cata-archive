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

#include "ScriptedCreature.h"
#include "violet_hold.h"

enum Spells
{
    SPELL_CORROSIVE_SALIVA                     = 54527,
    SPELL_OPTIC_LINK                           = 54396,
    SPELL_RAY_OF_PAIN                          = 54416,
    H_SPELL_RAY_OF_PAIN                        = 59525,
    SPELL_RAY_OF_SUFFERING                     = 54417,

    EVENT_CORROSIVE_SALIVA                     = 1,
    EVENT_OPTIC_LINK,
    EVENT_RAY_OF_PAIN,
    EVENT_RAY_OF_SUFFERING,

    // Visual
    SPELL_OPTIC_LINK_LEVEL_1                   = 54393,
    SPELL_OPTIC_LINK_LEVEL_2                   = 54394,
    SPELL_OPTIC_LINK_LEVEL_3                   = 54395
};

class boss_moragg : public CreatureScript
{
    public:
        boss_moragg() : CreatureScript("boss_moragg") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_MORAGG) { }

            void JustReachedHome() override
            {
                BossAI::JustReachedHome();
                instance->SetData(DATA_HANDLE_CELLS, DATA_MORAGG);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();

                events.ScheduleEvent(EVENT_CORROSIVE_SALIVA, 10000);
                events.ScheduleEvent(EVENT_OPTIC_LINK, 14000);
                events.ScheduleEvent(EVENT_RAY_OF_PAIN, 6500);
                events.ScheduleEvent(EVENT_RAY_OF_SUFFERING, 5000);
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                    case EVENT_CORROSIVE_SALIVA:
                        DoCastVictim(SPELL_CORROSIVE_SALIVA);
                        events.ScheduleEvent(EVENT_CORROSIVE_SALIVA, 10000);
                        break;
                    case EVENT_OPTIC_LINK:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f), SPELL_OPTIC_LINK);
                        events.ScheduleEvent(EVENT_OPTIC_LINK, 25000);
                        break;
                    case EVENT_RAY_OF_PAIN:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f), IsHeroic() ? H_SPELL_RAY_OF_PAIN : SPELL_RAY_OF_PAIN);
                        events.ScheduleEvent(EVENT_RAY_OF_PAIN, IsHeroic() ? 4500 : 6500);
                        break;
                    case EVENT_RAY_OF_SUFFERING:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f), SPELL_RAY_OF_SUFFERING);
                        events.ScheduleEvent(EVENT_RAY_OF_SUFFERING, 5000);
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class spell_moragg_ray : public SpellScriptLoader
{
    public:
        spell_moragg_ray() : SpellScriptLoader("spell_moragg_ray") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (!GetTarget()->IsAIEnabled())
                    return;

                if (Unit* target = GetTarget()->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                {
                    uint32 triggerSpell = GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell;
                    GetTarget()->CastSpell(target, triggerSpell, TRIGGERED_FULL_MASK, nullptr, aurEff);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_moragg_optic_link : public SpellScriptLoader
{
    public:
        spell_moragg_optic_link() : SpellScriptLoader("spell_moragg_optic_link") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* caster = GetCaster())
                {
                    if (aurEff->GetTickNumber() >= 8)
                        caster->CastSpell(GetTarget(), SPELL_OPTIC_LINK_LEVEL_3, TRIGGERED_FULL_MASK, nullptr, aurEff);

                    if (aurEff->GetTickNumber() >= 4)
                        caster->CastSpell(GetTarget(), SPELL_OPTIC_LINK_LEVEL_2, TRIGGERED_FULL_MASK, nullptr, aurEff);

                    caster->CastSpell(GetTarget(), SPELL_OPTIC_LINK_LEVEL_1, TRIGGERED_FULL_MASK, nullptr, aurEff);
                }
            }

            void OnUpdate(AuraEffect* aurEff)
            {
                switch (aurEff->GetTickNumber())
                {
                    case 1:
                        aurEff->SetAmount(aurEff->GetAmount() + 250); // base amount is 500
                        break;
                    case 4:
                        aurEff->SetAmount(aurEff->GetAmount() * 2); // goes to 1500
                        break;
                    case 8:
                        aurEff->SetAmount(aurEff->GetAmount() * 2); // goes to 3000
                        break;
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::OnUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_moragg()
{
    new boss_moragg();

    new spell_moragg_ray();
    new spell_moragg_optic_link();
}
