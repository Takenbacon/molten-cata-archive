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
#include "violet_hold.h"

class boss_cyanigosa : public CreatureScript
{
    public:
        boss_cyanigosa() : CreatureScript("boss_cyanigosa") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_CYANIGOSA) { }

            enum
            {
                EVENT_ARCANE_VACUUM         = 1,
                EVENT_BLIZZARD              = 2,
                EVENT_TAIL_SWEEP            = 3,
                EVENT_UNCONTROLLABLE_ENERGY = 4,
                EVENT_MANA_DESTRUCTION      = 5,

                SPELL_ARCANE_VACUUM         = 58694,
                SPELL_BLIZZARD              = 58693,
                SPELL_MANA_DESTRUCTION      = 59374,
                SPELL_TAIL_SWEEP            = 58690,
                SPELL_UNCONTROLLABLE_ENERGY = 58688,
                SPELL_TRANSFORM             = 58668,

                SAY_AGGRO                   = 0,
                SAY_SLAY                    = 1,
                SAY_DEATH                   = 2,
                SAY_SPAWN                   = 3,
                SAY_DISRUPTION              = 4,
                SAY_BREATH_ATTACK           = 5,
                SAY_SPECIAL_ATTACK          = 6,
            };

            void InitializeAI() override
            {
                me->SetReactState(REACT_DEFENSIVE);
                Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_ARCANE_VACUUM, 10000);
                events.ScheduleEvent(EVENT_BLIZZARD, 15000);
                events.ScheduleEvent(EVENT_TAIL_SWEEP, 20000);
                events.ScheduleEvent(EVENT_UNCONTROLLABLE_ENERGY, 25000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_MANA_DESTRUCTION, 30000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARCANE_VACUUM:
                            DoCastAOE(SPELL_ARCANE_VACUUM);
                            events.Repeat(10000);
                            break;
                        case EVENT_BLIZZARD:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                                    DoCast(target, SPELL_BLIZZARD);

                                events.Repeat(15000);
                            }
                            break;
                        case EVENT_TAIL_SWEEP:
                            DoCastVictim(SPELL_TAIL_SWEEP);
                            events.Repeat(20000);
                            break;
                        case EVENT_UNCONTROLLABLE_ENERGY:
                            DoCastVictim(SPELL_UNCONTROLLABLE_ENERGY);
                            events.Repeat(25000);
                            break;
                        case EVENT_MANA_DESTRUCTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    DoCast(target, SPELL_MANA_DESTRUCTION);

                                events.Repeat(20000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class achievement_defenseless : public AchievementCriteriaScript
{
    public:
        achievement_defenseless() : AchievementCriteriaScript("achievement_defenseless") { }

    private:
        bool OnCheck(uint32 criteriaId, uint64 miscValue1, Player* source, Unit* target) override
        {
            if (!target)
                return false;

            if (InstanceScript* instance = target->GetInstanceScript())
                return instance->GetData(DATA_DEFENSELESS) != 0;

            return false;
        }
};

class spell_cyanigosa_arcane_vacuum : public SpellScriptLoader
{
    public:
        spell_cyanigosa_arcane_vacuum() : SpellScriptLoader("spell_cyanigosa_arcane_vacuum") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_PLAYER = 21150,
            };

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                GetCaster()->CastSpell(GetHitUnit(), SPELL_SUMMON_PLAYER, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_cyanigosa()
{
    new boss_cyanigosa();

    new achievement_defenseless();

    new spell_cyanigosa_arcane_vacuum();
}
