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

const Position ShadowSP[5]=
{
    { -11154.0f, -1903.07f, 232.009f, 3.78069f },
    { -11156.3f, -1922.93f, 232.009f, 2.20990f },
    { -11176.0f, -1920.91f, 232.009f, 0.66658f },
    { -11173.7f, -1901.23f, 232.009f, 5.42375f },
    { -11164.8f, -1912.27f, 232.009f, 2.22326f },
};

class boss_shade_of_aran : public CreatureScript
{
    public:
        boss_shade_of_aran() : CreatureScript("boss_shade_of_aran") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ARAN) { }

            enum
            {
                EVENT_MAIN_SPELL            = 1,
                EVENT_SECONDARY_SPELL       = 2,
                EVENT_FLAME_WREATH          = 3,
                EVENT_BLIZZARD              = 4,
                EVENT_MASSIVE_MAGNETIC_PULL = 5,
                EVENT_CONJURE               = 6,
                EVENT_DRINK                 = 7,
                EVENT_BERSERK               = 8,

                SPELL_FROSTBOLT             = 29954,
                SPELL_FIREBALL              = 29953,
                SPELL_ARCMISSLE             = 29955,
                SPELL_CHAINS_OF_ICE         = 29991,
                SPELL_MASSSLOW              = 30035,
                SPELL_FLAME_WREATH          = 30004,
                SPELL_AOE_COUNTERSPELL      = 29961,
                SPELL_PLAYERPULL            = 29979,
                SPELL_AEXPLOSION            = 29973,
                SPELL_MASS_POLY             = 29963,
                SPELL_BLINK_CENTER          = 29967,
                SPELL_CONJURE               = 29975,
                SPELL_DRINK                 = 30024,
                SPELL_POTION                = 32453,
                SPELL_AOE_PYROBLAST         = 29978,
                SPELL_CIRCULAR_BLIZZARD     = 29969,
                SPELL_WATERBOLT             = 31012,

                SAY_AGGRO                   = 0,
                SAY_FLAMEWREATH             = 1,
                SAY_BLIZZARD                = 2,
                SAY_EXPLOSION               = 3,
                SAY_DRINK                   = 4,
                SAY_ELEMENTALS              = 5,
                SAY_KILL                    = 6,
                SAY_TIMEOVER                = 7,
                SAY_DEATH                   = 8,
                // SAY_ATIESH                  = 9, Unused

                NPC_WATER_ELEMENTAL         = 17167,
                NPC_SHADOW_OF_ARAN          = 18254,
            };

            bool drinking;
            bool drink;
            bool elementals;

            void Reset() override
            {
                _Reset();
                drink = false;
                drinking = false;
                elementals = false;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                me->StopMovingAndDisableMovementGenerators();
                events.ScheduleEvent(EVENT_MAIN_SPELL, 0);
                events.ScheduleEvent(EVENT_SECONDARY_SPELL, 5000);
                events.ScheduleEvent(RAND(EVENT_FLAME_WREATH, EVENT_BLIZZARD, EVENT_MASSIVE_MAGNETIC_PULL), 35000);
                events.ScheduleEvent(EVENT_BERSERK, 720000);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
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

                if (drinking)
                {
                    if (me->HasAura(SPELL_DRINK))
                        return;

                    drinking = false;
                    DoCast(SPELL_POTION);
                    DoCast(29976);
                    DoCast(29977);
                    DoCastAOE(SPELL_AOE_PYROBLAST);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    return;
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!elementals && HealthBelowPct(40))
                {
                    Talk(SAY_ELEMENTALS);
                    elementals = true;

                    static const uint32 SummonElementalsSpell[4]=
                    {
                        37052,
                        29962,
                        37051,
                        37053
                    };

                    for (uint32 i = 0; i < 4; ++i)
                        DoCast(SummonElementalsSpell[i]);
                }

                if (!drink && me->GetPower(POWER_MANA) <= CalculatePct(me->GetMaxPower(POWER_MANA), 20))
                {
                    drink = true;
                    Talk(SAY_DRINK);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    DoCast(me, SPELL_BLINK_CENTER, false);
                    DoCast(me, SPELL_MASS_POLY, false);
                    events.DelayEvents(15000);
                    events.ScheduleEvent(EVENT_CONJURE, 2000);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MAIN_SPELL:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                {
                                    static const uint32 MainSpell[3]=
                                    {
                                        SPELL_FROSTBOLT,
                                        SPELL_FIREBALL,
                                        SPELL_ARCMISSLE,
                                    };

                                    DoCast(target, MainSpell[urand(0, 2)]);
                                }

                                events.ScheduleEvent(EVENT_MAIN_SPELL, 2000);
                            }
                            break;
                        case EVENT_SECONDARY_SPELL:
                            {
                                if (urand(0, 1))
                                    DoCast(me, SPELL_AOE_COUNTERSPELL);
                                else if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_CHAINS_OF_ICE);

                                events.ScheduleEvent(EVENT_SECONDARY_SPELL, urand(8000, 16000));
                            }
                            break;
                        case EVENT_FLAME_WREATH:
                            Talk(SAY_FLAMEWREATH);
                            DoCastAOE(SPELL_FLAME_WREATH);
                            events.ScheduleEvent(RAND(EVENT_BLIZZARD, EVENT_MASSIVE_MAGNETIC_PULL), urand(35000, 40000));
                            break;
                        case EVENT_BLIZZARD:
                            Talk(SAY_BLIZZARD);
                            DoCastAOE(SPELL_CIRCULAR_BLIZZARD);
                            events.ScheduleEvent(RAND(EVENT_FLAME_WREATH, EVENT_MASSIVE_MAGNETIC_PULL), urand(35000, 40000));
                            break;
                        case EVENT_MASSIVE_MAGNETIC_PULL:
                            Talk(SAY_EXPLOSION);
                            DoCast(me, SPELL_BLINK_CENTER, false);
                            DoCast(me, SPELL_PLAYERPULL, false);
                            DoCast(me, SPELL_MASSSLOW, false);
                            DoCast(me, SPELL_AEXPLOSION, false);
                            events.ScheduleEvent(RAND(EVENT_FLAME_WREATH, EVENT_BLIZZARD), urand(35000, 40000));
                            break;
                        case EVENT_BERSERK:
                            {
                                Talk(SAY_TIMEOVER);

                                for (uint32 i = 0; i < 5; ++i)
                                    me->SummonCreature(NPC_SHADOW_OF_ARAN, ShadowSP[i]);
                            }
                            break;
                        case EVENT_CONJURE:
                            DoCast(me, SPELL_CONJURE, false);
                            events.ScheduleEvent(EVENT_DRINK, 2000);
                            break;
                        case EVENT_DRINK:
                            drinking = true;
                            me->SetStandState(UNIT_STAND_STATE_SIT);
                            DoCast(me, SPELL_DRINK, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_aran_flame_wreath_selector : public SpellScriptLoader
{
    public:
        spell_aran_flame_wreath_selector() : SpellScriptLoader("spell_aran_flame_wreath_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, 29946, true);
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

class spell_aran_flame_wreath : public SpellScriptLoader
{
    public:
        spell_aran_flame_wreath() : SpellScriptLoader("spell_aran_flame_wreath") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, 29947, true);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    target->RemoveAura(29947);

                    if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                        return;

                    target->CastSpell((Unit*)NULL, 29949, true);
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_aran_massive_magnetic_pull : public SpellScriptLoader
{
    public:
        spell_aran_massive_magnetic_pull() : SpellScriptLoader("spell_aran_massive_magnetic_pull") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, 30010, true);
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

class spell_aran_circular_blizzard : public SpellScriptLoader
{
    public:
        spell_aran_circular_blizzard() : SpellScriptLoader("spell_aran_circular_blizzard") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(target, 29952, true, NULL, NULL, caster->GetGUID());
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

void AddSC_boss_shade_of_aran()
{
    new boss_shade_of_aran();

    new spell_aran_flame_wreath_selector();
    new spell_aran_flame_wreath();
    new spell_aran_massive_magnetic_pull();
    new spell_aran_circular_blizzard();
}
