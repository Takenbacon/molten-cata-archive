/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "baradin_hold.h"

enum Spells
{
    SPELL_METEOR_SLASH          = 88942,
    SPELL_CONSUMING_DARKNESS    = 88954,
    SPELL_FEL_FIRESTORM         = 88972,
    SPELL_FEL_FIRESTORM_TAR     = 88973,
    SPELL_BERSERK               = 47008
};

enum Events
{
    EVENT_METEOR_SLASH          = 1,
    EVENT_CONSUMING_DARKNESS,
    EVENT_RESUME_COMBAT,
    EVENT_BERSERK
};

enum Misc
{
    NPC_FEL_FIRESTORM           = 47829
};

class boss_pit_lord_argaloth : public CreatureScript
{
    public:
        boss_pit_lord_argaloth() : CreatureScript("boss_pit_lord_argaloth") { }

        struct boss_pit_lord_argalothAI : public BossAI
        {
            boss_pit_lord_argalothAI(Creature* creature) : BossAI(creature, DATA_ARGALOTH) { }

            void Reset()
            {
                phase = 0;
                SetCombatMovement(true);
                _Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_METEOR_SLASH, 10 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_CONSUMING_DARKNESS, 5 * IN_MILLISECONDS);
                events.ScheduleEvent(EVENT_BERSERK, 5 * MINUTE * IN_MILLISECONDS);
            }

            void EnterEvadeMode() override
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                BossAI::EnterEvadeMode();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (phase >= 2)
                    return;
                if (me->HealthBelowPctDamaged(phase ? 33 : 66, damage))
                {
                    ++phase;
                    SetCombatMovement(false);
                    me->GetMotionMaster()->Clear();
                    me->GetMotionMaster()->MoveIdle();

                    events.CancelEvent(EVENT_METEOR_SLASH);
                    events.CancelEvent(EVENT_CONSUMING_DARKNESS);
                    DoCastAOE(SPELL_FEL_FIRESTORM);
                    me->SetTarget(ObjectGuid::Empty);
                    events.ScheduleEvent(EVENT_RESUME_COMBAT, 21000);
                }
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

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_METEOR_SLASH:
                            DoCastAOE(SPELL_METEOR_SLASH);
                            events.ScheduleEvent(EVENT_METEOR_SLASH, urand(15 * IN_MILLISECONDS, 20 * IN_MILLISECONDS));
                            break;
                        case EVENT_CONSUMING_DARKNESS:
                            DoCastAOE(SPELL_CONSUMING_DARKNESS, true);
                            events.ScheduleEvent(EVENT_CONSUMING_DARKNESS, urand(20 * IN_MILLISECONDS, 25 * IN_MILLISECONDS));
                            break;
                        case EVENT_RESUME_COMBAT:
                            {
                                std::list<Creature *> cList;
                                me->GetCreatureListWithEntryInGrid(cList, NPC_FEL_FIRESTORM, 200.0f);
                                for (std::list<Creature *>::const_iterator itr = cList.begin(); itr != cList.end(); ++itr)
                                    (*itr)->DespawnOrUnsummon();

                                events.ScheduleEvent(EVENT_METEOR_SLASH, 10 * IN_MILLISECONDS);
                                events.ScheduleEvent(EVENT_CONSUMING_DARKNESS, 5 * IN_MILLISECONDS);
                                SetCombatMovement(true);
                                if (Unit* victim = me->GetVictim())
                                {
                                    DoStartMovement(victim);
                                    me->SetTarget(victim->GetGUID());
                                }
                                break;
                            }
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK, true);
                            break;
                        default:
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        private:
            uint8 phase;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetBaradinHoldAI<boss_pit_lord_argalothAI>(creature);
        }
};

// 88954 / 95173 - Consuming Darkness
class spell_argaloth_consuming_darkness : public SpellScriptLoader
{
    public:
        spell_argaloth_consuming_darkness() : SpellScriptLoader("spell_argaloth_consuming_darkness") { }

        class spell_argaloth_consuming_darkness_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_argaloth_consuming_darkness_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                Trinity::Containers::RandomResizeList(targets, GetCaster()->GetMap()->Is25ManRaid() ? 8 : 3);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_argaloth_consuming_darkness_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        class aura_impl : public AuraScript
        {
            PrepareAuraScript(aura_impl)

            void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
            {
                if (aurEff->GetTickNumber() > 1)
                    aurEff->SetAmount(aurEff->GetAmount() * 1.1f);
            }

            void Register()
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_impl::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_impl();
        }

        SpellScript* GetSpellScript() const override
        {
            return new spell_argaloth_consuming_darkness_SpellScript();
        }
};

// 88942 / 95172 - Meteor Slash
class spell_argaloth_meteor_slash : public SpellScriptLoader
{
    public:
        spell_argaloth_meteor_slash() : SpellScriptLoader("spell_argaloth_meteor_slash") { }

        class spell_argaloth_meteor_slash_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_argaloth_meteor_slash_SpellScript);

            bool Load() override
            {
                _targetCount = 0;
                return true;
            }

            void CountTargets(WorldObjectList& targets)
            {
                _targetCount = targets.size();
            }

            void SplitDamage()
            {
                if (!_targetCount)
                    return;

                SetHitDamage(GetHitDamage() / _targetCount);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_argaloth_meteor_slash_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_CONE_ENEMY_104);
                OnHit += SpellHitFn(spell_argaloth_meteor_slash_SpellScript::SplitDamage);
            }

        private:
            uint32 _targetCount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_argaloth_meteor_slash_SpellScript();
        }
};

//  88977
class spell_fel_firestorm_eff : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        Position pos;

        PrepareSpellScript(spell_impl);

        bool Load()
        {
            GetCaster()->GetPosition(&pos);
            GetCaster()->MovePosition(pos, frand(0.0f, 50.0f), float(rand_norm())*static_cast<float>(2 * M_PI));
            return true;
        }

        void ModDestHeight(SpellEffIndex /*effIndex*/)
        {
            const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(pos);
            GetHitDest()->Relocate(pos);
        }

        void Register()
        {
            OnEffectLaunch += SpellEffectFn(spell_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            OnEffectLaunch += SpellEffectFn(spell_impl::ModDestHeight, EFFECT_1, SPELL_EFFECT_DUMMY);
        }
    };
public:
    spell_fel_firestorm_eff() : SpellScriptLoader("spell_fel_firestorm_eff") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class spell_fel_firestorm_targeted : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            if (Unit* caster = GetCaster())
            {
                int32 cnt = (caster->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL) ? 3 : 5;
                int32 tick = 1;

                if (Aura * aur = caster->GetAura(SPELL_FEL_FIRESTORM_TAR))
                    tick = aur->GetEffect(EFFECT_0)->GetTickNumber();

                Trinity::Containers::RandomResizeList(targets, std::min(tick, cnt));
            }
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
        }
    };

public:
    spell_fel_firestorm_targeted() : SpellScriptLoader("spell_fel_firestorm_targeted") { }

    SpellScript* GetSpellScript() const override
    {
        return new spell_impl();
    }
};

void AddSC_boss_pit_lord_argaloth()
{
    new boss_pit_lord_argaloth();
    new spell_argaloth_consuming_darkness();
    new spell_argaloth_meteor_slash();
    new spell_fel_firestorm_eff();
    new spell_fel_firestorm_targeted();
}
