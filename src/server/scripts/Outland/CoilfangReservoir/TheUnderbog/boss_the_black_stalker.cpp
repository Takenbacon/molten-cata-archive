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

#include "ScriptedCreature.h"
#include "the_underbog.h"

enum Spells
{
    SPELL_LEVITATE              = 31704,
    SPELL_SUSPENSION            = 31719,
    SPELL_LEVITATION_PULSE      = 31701,
    SPELL_MAGNETIC_PULL         = 31705,
    SPELL_CHAIN_LIGHTNING       = 31717,
    SPELL_STATIC_CHARGE         = 31715,
    SPELL_SUMMON_SPORE_STRIDER  = 38755,

    EVENT_CHECK_DEST            = 0,
    EVENT_LEVITATE              = 1,
    EVENT_CHAIN_LIGHTNING       = 2,
    EVENT_STATIC_CHARGE         = 3,
    EVENT_SPORE_STRIDER         = 4,

    ENTRY_SPORE_STRIDER         = 22299
};

class boss_the_black_stalker : public CreatureScript
{
public:
    boss_the_black_stalker() : CreatureScript("boss_the_black_stalker") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_the_black_stalkerAI(creature);
    }

    struct boss_the_black_stalkerAI : public BossAI
    {
        boss_the_black_stalkerAI(Creature* creature) : BossAI(creature, DATA_BLACK_STALKER) { }

        void EnterCombat(Unit* who) override
        {
            events.ScheduleEvent(EVENT_CHECK_DEST, 5000);
            events.ScheduleEvent(EVENT_LEVITATE, 10000);
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 2000);
            events.ScheduleEvent(EVENT_STATIC_CHARGE, 10000);
            if (IsHeroic())
                events.ScheduleEvent(EVENT_SPORE_STRIDER, urand(10000, 15000));

            _EnterCombat();
        }

        void JustSummoned(Creature* summon) override
        {
            if (summon && summon->GetEntry() == ENTRY_SPORE_STRIDER)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                    summon->AI()->AttackStart(target);
                else
                    if (me->GetVictim())
                        summon->AI()->AttackStart(me->GetVictim());
            }

            BossAI::JustSummoned(summon);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_CHECK_DEST:
                    if (me->GetDistance(me->GetHomePosition()) > 60.0f)
                        EnterEvadeMode();
                    else
                        events.ScheduleEvent(EVENT_CHECK_DEST, 3000);
                    break;
                case EVENT_LEVITATE:
                    DoCast(SPELL_LEVITATE);
                    events.ScheduleEvent(EVENT_LEVITATE, urand(12000, 15000));
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 7000);
                    break;
                case EVENT_STATIC_CHARGE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true), SPELL_STATIC_CHARGE);
                    events.ScheduleEvent(EVENT_STATIC_CHARGE, 10000);
                    break;
                case EVENT_SPORE_STRIDER:
                    DoCast(SPELL_SUMMON_SPORE_STRIDER);
                    events.ScheduleEvent(EVENT_SPORE_STRIDER, urand(10000, 15000));
                    break;
            }
        }
    };
};

class spell_black_stalker_levitate : public SpellScriptLoader
{
public:
    spell_black_stalker_levitate() : SpellScriptLoader("spell_black_stalker_levitate") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            PreventDefaultAction();

            if (Unit* target = GetTarget())
            {
                target->KnockbackFrom(target->GetPositionX(), target->GetPositionX(), 1.0f, 30.0f);

                if (target->GetTypeId() == TYPEID_PLAYER)
                    target->ToPlayer()->SetCanFly(true);
                else
                    target->SetCanFly(true);
            }
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            PreventDefaultAction();

            if (Unit* target = GetTarget())
            {
                if (target->GetTypeId() == TYPEID_PLAYER)
                    target->ToPlayer()->SetCanFly(false);
                else
                    target->SetCanFly(false);
            }
        }

        void Register() override
        {
            OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_script_impl();
    }
};

void AddSC_boss_the_black_stalker()
{
    new boss_the_black_stalker();
    new spell_black_stalker_levitate();
}
