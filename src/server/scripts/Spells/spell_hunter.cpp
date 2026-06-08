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

/*
 * Scripts for spells with SPELLFAMILY_HUNTER, SPELLFAMILY_PET and SPELLFAMILY_GENERIC spells used by hunter players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_hun_".
 */

#include "Pet.h"
#include "ScriptMgr.h"
#include "Cell.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "MapVisitors.hpp"

enum HunterSpells
{
    SPELL_HUNTER_ASPECT_OF_THE_BEAST_PET            = 61669,
    SPELL_HUNTER_ASPECT_OF_THE_VIPER_ENERGIZE       = 34075,
    SPELL_HUNTER_BESTIAL_WRATH                      = 19574,
    SPELL_HUNTER_CHIMERA_SHOT_SERPENT               = 53353,
    SPELL_HUNTER_CHIMERA_SHOT_VIPER                 = 53358,
    SPELL_HUNTER_CHIMERA_SHOT_SCORPID               = 53359,
    SPELL_HUNTER_ENERGIZE_FOCUS                     = 82716,
    SPELL_HUNTER_GLYPH_OF_ASPECT_OF_THE_VIPER       = 56851,
    SPELL_HUNTER_IMPROVED_MEND_PET                  = 24406,
    SPELL_HUNTER_IMPROVED_STEADY_SHOT               = 53220,
    SPELL_HUNTER_MASTERS_CALL_TRIGGERED             = 62305,
    SPELL_HUNTER_MISDIRECTION_PROC                  = 35079,
    SPELL_HUNTER_ONE_WITH_NATURE                    = 82682,
    SPELL_HUNTER_PET_LAST_STAND_TRIGGERED           = 53479,
    SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX           = 55709,
    SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED = 54114,
    SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF    = 55711,
    SPELL_HUNTER_PET_CARRION_FEEDER_TRIGGERED       = 54045,
    SPELL_HUNTER_READINESS                          = 23989,
    SPELL_HUNTER_SNIPER_TRAINING_R1                 = 53302,
    SPELL_HUNTER_SNIPER_TRAINING_BUFF_R1            = 64418,
    SPELL_HUNTER_STEADY_SHOT                        = 56641,
    SPELL_HUNTER_THRILL_OF_THE_HUNT                 = 34720,
    SPELL_HUNTER_WILD_QUIVER                        = 76663,
    SPELL_DRAENEI_GIFT_OF_THE_NAARU                 = 59543,
};

enum HunterPetCalculate
{
    SPELL_TAMED_PET_PASSIVE_06  = 19591,
    SPELL_TAMED_PET_PASSIVE_07  = 20784,
    SPELL_TAMED_PET_PASSIVE_08  = 34666,
    SPELL_TAMED_PET_PASSIVE_09  = 34667,
    SPELL_TAMED_PET_PASSIVE_10  = 34675,
    SPELL_HUNTER_PET_SCALING_01 = 34902,
    SPELL_HUNTER_PET_SCALING_02 = 34903,
    SPELL_HUNTER_PET_SCALING_03 = 34904,
    SPELL_HUNTER_PET_SCALING_04 = 61017,
    SPELL_HUNTER_PET_SCALING_05 = 89446
};

enum HunterPetTreeSpecializationMarker
{
    SPELL_HUNTER_PET_FEROCITY_MARKER = 87887,
    SPELL_HUNTER_PET_TENACITY_MARKER = 87891,
    SPELL_HUNTER_PET_CUNNING_MARKER = 87884
};

// 82661 - Aspect of the Fox
class spell_hun_aspect_of_the_fox : public SpellScriptLoader
{
    public:
        spell_hun_aspect_of_the_fox() : SpellScriptLoader("spell_hun_aspect_of_the_fox") { }

        class spell_hun_aspect_of_the_fox_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_aspect_of_the_fox_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_ONE_WITH_NATURE))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                int32 amount = aurEff->GetAmount();
                // One With Nature focus bonus
                if (AuraEffect const* const oneWithNature = GetTarget()->GetAuraEffectOfRankedSpell(SPELL_HUNTER_ONE_WITH_NATURE, EFFECT_1))
                    amount += oneWithNature->GetAmount();
                GetTarget()->CastCustomSpell(GetTarget(), SPELL_HUNTER_ENERGIZE_FOCUS, &amount, NULL, NULL, true);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_hun_aspect_of_the_fox_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_hun_aspect_of_the_fox_AuraScript();
        }
};

// 80326 - Camouflage (periodic)
class spell_camouflage_periodic : public SpellScriptLoader
{
    enum
    {
        SPELL_CAMOUFLAGE_PERIODIC           = 80326,
        SPELL_CAMOUFLAGE_STEALTH            = 80325
    };

    class spell_camouflage_periodic_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_camouflage_periodic_AuraScript)

        void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            if (!target || target->GetTypeId() != TYPEID_PLAYER /*GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_STACK*/)
                return;
            if (Pet * pet = target->ToPlayer()->GetPet())
            {
                pet->RemoveAurasDueToSpell(SPELL_CAMOUFLAGE_PERIODIC);
                pet->RemoveAurasDueToSpell(SPELL_CAMOUFLAGE_STEALTH);
            }
        }

        void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            if (!target || target->GetTypeId() != TYPEID_PLAYER)
                return;
            if (Pet * pet = target->ToPlayer()->GetPet())
                pet->CastSpell(pet, SPELL_CAMOUFLAGE_PERIODIC, true);
        }

        void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* target = GetTarget();
            if(!target || target->isMoving())
                PreventDefaultAction();
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_camouflage_periodic_AuraScript::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            OnEffectApply += AuraEffectApplyFn(spell_camouflage_periodic_AuraScript::HandleEffectApply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_camouflage_periodic_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };
public:
    spell_camouflage_periodic() : SpellScriptLoader("spell_camouflage_periodic") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_camouflage_periodic_AuraScript();
    }
};

// 53209 - Chimera Shot
class spell_hun_chimera_shot : public SpellScriptLoader
{
    enum
    {
        SPELL_CHIMERA_SHOT_FOCUS        = 53353,
        SPELL_SERPENT_STING             = 1978
    };

    class spell_hun_chimera_shot_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_hun_chimera_shot_SpellScript);

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_CHIMERA_SHOT_FOCUS) || !sSpellMgr->GetSpellInfo(SPELL_SERPENT_STING))
                return false;
            return true;
        }

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            if (Unit* unitTarget = GetHitUnit())
            {
                caster->CastSpell(caster, SPELL_CHIMERA_SHOT_FOCUS, true);
                int32 stings[3] = { 1978, 88453, 88466 };
                // add 6 seconds to Serpent Sting (max 15 seconds)
                for (uint8 i = 0; i < 3; i++)
                    if (Aura * const aura = unitTarget->GetAura(stings[i], caster->GetGUID()))
                    {
                        aura->RefreshDuration();
                        aura->RecalculateAmountOfEffects();
                    }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_hun_chimera_shot_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_hun_chimera_shot() : SpellScriptLoader("spell_hun_chimera_shot") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_hun_chimera_shot_SpellScript();
    }
};


// 781 - Disengage
class spell_hun_disengage : public SpellScriptLoader
{
    public:
        spell_hun_disengage() : SpellScriptLoader("spell_hun_disengage") { }

        class spell_hun_disengage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_disengage_SpellScript);

            enum
            {
                POSTHASTE_TALENT_R1 = 83558,
                POSTHASTE_TRIGGERED = 83559
            };

            int32 m_amount;

            bool Load()
            {
                m_amount = 0;
                Unit const * const caster = GetCaster();
                if (!caster)
                    return false;
                AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(POSTHASTE_TALENT_R1, EFFECT_1);
                if (eff)
                    m_amount = eff->GetAmount();
                return true;
            }

            void HandleAfterHit()
            {
                if (Unit* const caster = GetCaster())
                    if (m_amount)
                        caster->CastCustomSpell(caster, POSTHASTE_TRIGGERED, &m_amount, NULL, NULL, true);
            }

            SpellCastResult CheckCast()
            {
                Unit* caster = GetCaster();
                if (caster->GetTypeId() == TYPEID_PLAYER && !caster->IsInCombat())
                    return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

                return SPELL_CAST_OK;
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_hun_disengage_SpellScript::CheckCast);
                AfterHit += SpellHitFn(spell_hun_disengage_SpellScript::HandleAfterHit);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_disengage_SpellScript();
        }
};

// 82692 - Focus Fire
class spell_hun_focus_fire : public SpellScriptLoader
{
    enum
    {
        SPELL_FOCUS_FIRE    = 83468,
        SPELL_FRENZY_EFFECT = 19615,
    };

    class script_impl_ss : public SpellScript
    {
        PrepareSpellScript(script_impl_ss)

        SpellCastResult CheckCast()
        {
            Unit* const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return SPELL_FAILED_DONT_REPORT;

            Pet* const pet = caster->ToPlayer()->GetPet();
            if (!pet)
                return SPELL_FAILED_NO_PET;

            if (!pet->HasAura(SPELL_FRENZY_EFFECT))
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl_ss::CheckCast);
        }
    };

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return false;

            Pet const * const pet = caster->ToPlayer()->GetPet();
            if (!pet || !pet->HasAura(SPELL_FRENZY_EFFECT))
                return false;

            return true;
        }

        void CalculateAmount(AuraEffect const*, int32& amount, bool&)
        {
            // Pointers are checked in CheckCast() and Load()
            Pet const * const pet = GetCaster()->ToPlayer()->GetPet();

            // Pet will have this aura otherwise spell is not casted at all
            Aura const * const aur = pet->GetAura(SPELL_FRENZY_EFFECT);
            amount *= aur->GetStackAmount();
        }

        void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes)
        {
            // Pointers are checked in CheckCast() and Load()
            Unit* const caster = GetCaster();
            Pet * const pet = caster->ToPlayer()->GetPet();

            Aura const * const aura = pet->GetAura(SPELL_FRENZY_EFFECT);

            int32 const amount = aurEff->GetAmount() * aura->GetStackAmount();
            caster->CastCustomSpell(pet, SPELL_FOCUS_FIRE, &amount, NULL, NULL, true);
            pet->RemoveAurasDueToSpell(SPELL_FRENZY_EFFECT, pet->GetGUID());
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_RANGED_HASTE);
            AfterEffectApply += AuraEffectApplyFn(script_impl::OnApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_hun_focus_fire()
        : SpellScriptLoader("spell_hun_focus_fire")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }

    SpellScript* GetSpellScript() const
    {
        return new script_impl_ss;
    }
};

// -19572 - Improved Mend Pet
class spell_hun_improved_mend_pet : public SpellScriptLoader
{
    public:
        spell_hun_improved_mend_pet() : SpellScriptLoader("spell_hun_improved_mend_pet") { }

        class spell_hun_improved_mend_pet_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_improved_mend_pet_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_IMPROVED_MEND_PET))
                    return false;
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_IMPROVED_MEND_PET, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_hun_improved_mend_pet_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_hun_improved_mend_pet_AuraScript();
        }
};

// -53221 - Improved Steady Shot
class spell_hun_improved_steady_shot : public SpellScriptLoader
{
    public:
        spell_hun_improved_steady_shot() : SpellScriptLoader("spell_hun_improved_steady_shot") { }

        class spell_hun_improved_steady_shot_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_improved_steady_shot_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_IMPROVED_STEADY_SHOT))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                if (eventInfo.GetSpellInfo()->Id != SPELL_HUNTER_STEADY_SHOT)
                {
                    // Wild Quiver and misc spells should not reset counter
                    if (eventInfo.GetSpellInfo()->Id != SPELL_HUNTER_WILD_QUIVER && eventInfo.GetSpellInfo()->SpellFamilyName != SPELLFAMILY_GENERIC)
                        GetEffect(EFFECT_0)->setUserData(0);
                    return false;
                }

                uint32 const counter = GetEffect(EFFECT_0)->userData() + 1;
                if (counter != 2)
                {
                    GetEffect(EFFECT_0)->setUserData(counter);
                    return false;
                }

                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                int32 const amount = aurEff->GetAmount();
                GetTarget()->CastCustomSpell(GetTarget(), SPELL_HUNTER_IMPROVED_STEADY_SHOT, &amount, NULL, NULL, true);
                const_cast<AuraEffect*>(aurEff)->setUserData(0);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_hun_improved_steady_shot_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_hun_improved_steady_shot_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_hun_improved_steady_shot_AuraScript();
        }
};

// 53412 - Invigoration
class spell_hun_invigoration : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            INVIGORATION_TALENT_R1 = 53252,
            INVIGORATION_TRIGGERED = 53398
        };

        bool Validate(SpellInfo const *)
        {
            if (!sSpellMgr->GetSpellInfo(INVIGORATION_TRIGGERED))
                return false;
            return true;
        }

        void HandleScriptEffect(SpellEffIndex)
        {
            Unit* const target = GetHitUnit();
            if (!target)
                return;

            AuraEffect const * const eff = target->GetAuraEffectOfRankedSpell(INVIGORATION_TALENT_R1, EFFECT_0);
            if (!eff)
                return;

            int32 const amount = eff->GetAmount();
            target->CastCustomSpell(target, INVIGORATION_TRIGGERED, &amount, NULL, NULL, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_hun_invigoration()
        : SpellScriptLoader("spell_hun_invigoration")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

// 53478 - Last Stand Pet
class spell_hun_last_stand_pet : public SpellScriptLoader
{
    public:
        spell_hun_last_stand_pet() : SpellScriptLoader("spell_hun_last_stand_pet") { }

        class spell_hun_last_stand_pet_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_last_stand_pet_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_PET_LAST_STAND_TRIGGERED))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                int32 healthModSpellBasePoints0 = int32(caster->CountPctFromMaxHealth(30));
                caster->CastCustomSpell(caster, SPELL_HUNTER_PET_LAST_STAND_TRIGGERED, &healthModSpellBasePoints0, NULL, NULL, true, NULL);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hun_last_stand_pet_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_last_stand_pet_SpellScript();
        }
};

class spell_hun_kill_command : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        SpellCastResult CheckCast()
        {
            Unit const * const caster = GetCaster();

            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return SPELL_FAILED_ERROR;

            Pet const * const pet = caster->ToPlayer()->GetPet();
            if (!pet)
                return SPELL_FAILED_NO_PET;

            if (pet->HasUnitState(UNIT_STATE_CONTROLLED))
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

            Unit const * const victim = pet->GetVictim();
            if (!victim || !pet->IsWithinCombatRange(victim, 5.0f))
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

            return SPELL_CAST_OK;
        }

        void HandleDummy(SpellEffIndex)
        {
            Unit* const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            Pet * const pet = caster->ToPlayer()->GetPet();
            if (!pet)
                return;

            if (Unit* const victim = pet->GetVictim())
                pet->CastSpell(victim, GetSpellInfo()->Effects[EFFECT_1].BasePoints, true);
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_hun_kill_command()
        : SpellScriptLoader("spell_hun_kill_command")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 83381 - Kill Command to trigger Killing Streak
class spell_hun_killing_streak : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleDummy(SpellEffIndex)
        {
            Unit* const owner = GetCaster()->GetOwner();
            if (!owner)
                return;

            if (AuraEffect * eff = owner->GetAuraEffectOfRankedSpell(82748, EFFECT_0))
            {
                // Only from critical
                if (GetSpell()->getUniqueTargetInfo().begin()->crit)
                {
                    eff->setUserData(eff->userData() + 1);
                    if (eff->userData() == 2)
                    {
                        owner->CastSpell(owner, 94006 + eff->GetSpellInfo()->GetRank() - 1, true);
                        eff->setUserData(0);
                    }
                }
                else
                    eff->setUserData(0);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_hun_killing_streak()
        : SpellScriptLoader("spell_hun_killing_streak")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 53271 - Masters Call
class spell_hun_masters_call : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        bool Validate(SpellInfo const* spellInfo)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_MASTERS_CALL_TRIGGERED)
                    || !sSpellMgr->GetSpellInfo(spellInfo->Effects[EFFECT_0].CalcValue()))
            {
                return false;
            }
            return true;
        }

        SpellCastResult CheckCast()
        {
            if (Player const * caster = GetCaster()->ToPlayer())
            {
                Pet const * target = caster->GetPet();

                if (target && !target->IsWithinLOSInMap(caster))
                    return SPELL_FAILED_LINE_OF_SIGHT;

                if (target && target->IsAlive())
                    return SPELL_CAST_OK;
            }

            return SPELL_FAILED_NO_PET;
        }

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* target = GetHitUnit())
            {
                target->CastSpell(target, SPELL_HUNTER_MASTERS_CALL_TRIGGERED, true);
                if (Unit* ally = GetExplTargetUnit())
                    target->CastSpell(ally, GetSpellInfo()->Effects[EFFECT_0].CalcValue(), true);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_hun_masters_call()
        : SpellScriptLoader("spell_hun_masters_call")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl();
    }
};

// 34477 - Misdirection
class spell_hun_misdirection : public SpellScriptLoader
{
    public:
        spell_hun_misdirection() : SpellScriptLoader("spell_hun_misdirection") { }

        class spell_hun_misdirection_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_misdirection_AuraScript);

            bool proc;

            bool Load()
            {
                proc = false;
                return true;
            }

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_MISDIRECTION_PROC))
                    return false;
                return true;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                // Glyph of Misdirection
                if (GetTarget()->GetTypeId() == TYPEID_PLAYER && GetTarget()->GetRedirectThreatTarget()
                    && GetTarget()->GetRedirectThreatTarget()->GetGUID() == GetTarget()->GetPetGUID()
                    && GetTarget()->HasAura(56829))
                    {
                        GetTarget()->ToPlayer()->RemoveSpellCooldown(34477, true);
                    }
                if (!proc)
                    GetTarget()->ResetRedirectThreat();
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetTarget()->GetRedirectThreatTarget();
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                proc = true;
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_HUNTER_MISDIRECTION_PROC, true, NULL, aurEff);
            }

            void Register()
            {
                AfterEffectRemove += AuraEffectRemoveFn(spell_hun_misdirection_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                DoCheckProc += AuraCheckProcFn(spell_hun_misdirection_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_hun_misdirection_AuraScript::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_hun_misdirection_AuraScript();
        }
};

// 35079 - Misdirection (Proc)
class spell_hun_misdirection_proc : public SpellScriptLoader
{
    public:
        spell_hun_misdirection_proc() : SpellScriptLoader("spell_hun_misdirection_proc") { }

        class spell_hun_misdirection_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_misdirection_proc_AuraScript);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->ResetRedirectThreat();
            }

            void Register()
            {
                AfterEffectRemove += AuraEffectRemoveFn(spell_hun_misdirection_proc_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_hun_misdirection_proc_AuraScript();
        }
};

// 54044 - Pet Carrion Feeder
class spell_hun_pet_carrion_feeder : public SpellScriptLoader
{
    public:
        spell_hun_pet_carrion_feeder() : SpellScriptLoader("spell_hun_pet_carrion_feeder") { }

        class spell_hun_pet_carrion_feeder_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_pet_carrion_feeder_SpellScript);

            bool Load()
            {
                if (!GetCaster()->IsPet())
                    return false;
                return true;
            }

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_PET_CARRION_FEEDER_TRIGGERED))
                    return false;
                return true;
            }

            SpellCastResult CheckIfCorpseNear()
            {
                Unit* caster = GetCaster();
                float max_range = GetSpellInfo()->GetMaxRange(false);
                WorldObject* result = NULL;
                // search for nearby enemy corpse in range
                Trinity::AnyDeadUnitSpellTargetInRangeCheck check(caster, max_range, GetSpellInfo(), TARGET_CHECK_ENEMY);
                Trinity::WorldObjectSearcher<Trinity::AnyDeadUnitSpellTargetInRangeCheck> searcher(caster, result, check);
                Trinity::VisitFirstFoundObjectsInMap(caster->GetMap(), caster->m_positionX, caster->m_positionY, max_range, searcher);
                if (!result)
                    return SPELL_FAILED_NO_EDIBLE_CORPSES;
                return SPELL_CAST_OK;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                caster->CastSpell(caster, SPELL_HUNTER_PET_CARRION_FEEDER_TRIGGERED, false);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_hun_pet_carrion_feeder_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
                OnCheckCast += SpellCheckCastFn(spell_hun_pet_carrion_feeder_SpellScript::CheckIfCorpseNear);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_pet_carrion_feeder_SpellScript();
        }
};

// 1742 - Pet Cower
class spell_hun_pet_cower : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { IMPROVED_COWER_R1 = 53180 };

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(IMPROVED_COWER_R1, EFFECT_0))
            {
                AddPct(amount, eff->GetAmount());
                canBeRecalculated = false;
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_DECREASE_SPEED);
        }
    };

public:
    spell_hun_pet_cower()
        : SpellScriptLoader("spell_hun_pet_cower")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 55709 - Pet Heart of the Phoenix
class spell_hun_pet_heart_of_the_phoenix : public SpellScriptLoader
{
    public:
        spell_hun_pet_heart_of_the_phoenix() : SpellScriptLoader("spell_hun_pet_heart_of_the_phoenix") { }

        class spell_hun_pet_heart_of_the_phoenix_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_pet_heart_of_the_phoenix_SpellScript);

            bool Load()
            {
                if (!GetCaster()->IsPet())
                    return false;
                return true;
            }

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED) || !sSpellMgr->GetSpellInfo(SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF))
                    return false;
                return true;
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Unit* owner = caster->GetOwner())
                    if (!caster->HasAura(SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF))
                    {
                        owner->CastCustomSpell(SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_TRIGGERED, SPELLVALUE_BASE_POINT0, 100, caster, true);
                        caster->CastSpell(caster, SPELL_HUNTER_PET_HEART_OF_THE_PHOENIX_DEBUFF, true);
                    }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hun_pet_heart_of_the_phoenix_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_pet_heart_of_the_phoenix_SpellScript();
        }
};

// 23989 - Readiness
class spell_hun_readiness : public SpellScriptLoader
{
    public:
        spell_hun_readiness() : SpellScriptLoader("spell_hun_readiness") { }

        class spell_hun_readiness_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_readiness_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player* caster = GetCaster()->ToPlayer();
                // immediately finishes the cooldown on your other Hunter abilities except Bestial Wrath
                const SpellCooldowns& cm = caster->ToPlayer()->GetSpellCooldownMap();
                for (SpellCooldowns::const_iterator itr = cm.begin(); itr != cm.end();)
                {
                    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(itr->first);

                    ///! If spellId in cooldown map isn't valid, the above will return a null pointer.
                    if (spellInfo
                            && spellInfo->SpellFamilyName == SPELLFAMILY_HUNTER
                            && spellInfo->Id != SPELL_HUNTER_READINESS
                            && spellInfo->Id != SPELL_HUNTER_BESTIAL_WRATH
                            && spellInfo->Id != SPELL_DRAENEI_GIFT_OF_THE_NAARU
                            && spellInfo->GetRecoveryTime() > 0)
                    {
                        caster->RemoveSpellCooldown((itr++)->first, true);
                    }
                    else
                        ++itr;
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hun_readiness_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_readiness_SpellScript();
        }
};

// 37506 - Scatter Shot
class spell_hun_scatter_shot : public SpellScriptLoader
{
    public:
        spell_hun_scatter_shot() : SpellScriptLoader("spell_hun_scatter_shot") { }

        class spell_hun_scatter_shot_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_scatter_shot_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player* caster = GetCaster()->ToPlayer();
                // break Auto Shot and autohit
                caster->InterruptSpell(CURRENT_AUTOREPEAT_SPELL);
                caster->AttackStop();
                caster->SendAttackSwingCancelAttack();
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hun_scatter_shot_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_hun_scatter_shot_SpellScript();
        }
};

// -53302 - Sniper Training
class spell_hun_sniper_training : public SpellScriptLoader
{
    public:
        spell_hun_sniper_training() : SpellScriptLoader("spell_hun_sniper_training") { }

        class spell_hun_sniper_training_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_sniper_training_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_SNIPER_TRAINING_R1) || !sSpellMgr->GetSpellInfo(SPELL_HUNTER_SNIPER_TRAINING_BUFF_R1))
                    return false;
                return true;
            }

            void HandlePeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                if (aurEff->GetAmount() <= 0)
                {
                    uint32 spellId = SPELL_HUNTER_SNIPER_TRAINING_BUFF_R1 + GetId() - SPELL_HUNTER_SNIPER_TRAINING_R1;
                    if (Unit* target = GetTarget())
                    {
                        if (AuraEffect * const eff = target->GetAuraEffect(spellId, EFFECT_0))
                        {
                            if(eff->userData() > 3)
                            {
                                eff->setUserData(0);
                                target->CastSpell(target, spellId, true, NULL, aurEff);
                            }
                            else
                                eff->setUserData(eff->userData() + 1);
                        }
                        else
                            target->CastSpell(target, spellId, true, NULL, aurEff);
                    }
                }
            }

            void HandleUpdatePeriodic(AuraEffect* aurEff)
            {
                if (Player* playerTarget = GetUnitOwner()->ToPlayer())
                {
                    int32 baseAmount = aurEff->GetBaseAmount();
                    int32 amount = playerTarget->isMoving() ?
                    playerTarget->CalculateSpellDamage(playerTarget, GetSpellInfo(), aurEff->GetEffIndex(), &baseAmount) :
                    aurEff->GetAmount() - 1;
                    aurEff->SetAmount(amount);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_hun_sniper_training_AuraScript::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(spell_hun_sniper_training_AuraScript::HandleUpdatePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_hun_sniper_training_AuraScript();
        }
};

// 1515 - Tame Beast
class spell_hun_tame_beast : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void SendPetTameError(Player* player, PetTameError error)
        {
            WorldPacket data(SMSG_PET_TAME_FAILURE, 1);
            data << uint8(error);
            player->SendDirectMessage(&data);
        }

        SpellCastResult CheckCast()
        {
            Player* caster = GetCaster()->ToPlayer();
            if (!caster)
                return SPELL_FAILED_DONT_REPORT;

            if (!GetExplTargetUnit())
                return SPELL_FAILED_BAD_IMPLICIT_TARGETS;

            Creature* target = GetExplTargetUnit()->ToCreature();
            if (!target)
                return SPELL_FAILED_BAD_IMPLICIT_TARGETS;

            if (caster->GetSlotForNewPet() == -1)
            {
                SendPetTameError(caster, PET_TAME_ERROR_TOO_MANY_PETS);
                return SPELL_FAILED_DONT_REPORT;
            }

            if (target->getLevel() > caster->getLevel())
            {
                SendPetTameError(caster, PET_TAME_ERROR_TOO_HIGH_LEVEL);
                return SPELL_FAILED_DONT_REPORT;
            }

            if (!target->GetCreatureTemplate()->IsTameable(caster->CanTameExoticPets()))
            {
                if (target->GetCreatureTemplate()->IsExotic())
                    SendPetTameError(caster, PET_TAME_ERROR_CANT_CONTROL_EXOTIC);
                else
                    SendPetTameError(caster, PET_TAME_ERROR_NOT_TAMEABLE);
                return SPELL_FAILED_DONT_REPORT;
            }

            if (caster->GetPetGUID())
            {
                SendPetTameError(caster, PET_TAME_ERROR_ANOTHER_SUMMON_ACTIVE);
                return SPELL_FAILED_DONT_REPORT;
            }

            if (caster->GetCharmGUID())
            {
                SendPetTameError(caster, PET_TAME_ERROR_ANOTHER_SUMMON_ACTIVE);
                return SPELL_FAILED_DONT_REPORT;
            }

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_hun_tame_beast()
        : SpellScriptLoader("spell_hun_tame_beast")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

//  53434 - Call of the Wild
class spell_hun_target_only_pet_and_owner : public SpellScriptLoader
{
    public:
        spell_hun_target_only_pet_and_owner() : SpellScriptLoader("spell_hun_target_only_pet_and_owner") { }

        class spell_hun_target_only_pet_and_owner_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hun_target_only_pet_and_owner_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                targets.clear();
                targets.push_back(GetCaster());
                if (Unit* owner = GetCaster()->GetOwner())
                    targets.push_back(owner);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_target_only_pet_and_owner_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_PARTY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_hun_target_only_pet_and_owner_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_CASTER_AREA_PARTY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_hun_target_only_pet_and_owner_SpellScript();
        }
};

class spell_hun_wolverine_bite : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->IsHunterPet();
        }

        SpellCastResult CheckCast()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return SPELL_FAILED_ERROR;

            Unit const * const target = GetExplTargetUnit();
            if (!target)
                return SPELL_FAILED_BAD_IMPLICIT_TARGETS;

            Pet const * const pet = caster->ToPet();
            if (pet->GetComboPoints() == 0 || pet->GetComboTarget() != target->GetGUID())
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_hun_wolverine_bite()
        : SpellScriptLoader("spell_hun_wolverine_bite")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_hun_steady_cobra_shot : public SpellScriptLoader
{
    enum
    {
        SPELL_ICON_TERMINATION              = 2008,
        SPELL_STEADY_SHOT_ENERGIZE          = 77443,
        SPELL_COBRA_SHOT_ENERGIZE           = 91954,
        SPELL_STEADY_SHOT                   = 56641,
    };

    class spell_hun_steady_cobra_shot_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_hun_steady_cobra_shot_SpellScript)

        void Energize()
        {
            Unit* target = GetExplTargetUnit();
            Unit* caster = GetCaster();
            if (!caster || !target)
                return;

            uint32 spellId = (GetSpellInfo()->Id == SPELL_STEADY_SHOT) ? SPELL_STEADY_SHOT_ENERGIZE : SPELL_COBRA_SHOT_ENERGIZE;
            if (SpellInfo const * const spell = sSpellMgr->GetSpellInfo(spellId))
            {
                int32 energizeValue = spell->Effects[EFFECT_0].BasePoints;

                // Termination
                if (AuraEffect * aurEff = caster->GetDummyAuraEffect(SPELLFAMILY_HUNTER, SPELL_ICON_TERMINATION, EFFECT_0))
                    if (target->HealthBelowPct(26))
                        energizeValue += aurEff->GetAmount();

                // Glyph of Dazzled Prey
                if (AuraEffect* glyph = caster->GetAuraEffect(56856, EFFECT_0))
                    if (target->HasAuraTypeWithIconId(SPELL_AURA_MOD_DECREASE_SPEED, 15))
                        energizeValue += glyph->GetAmount();

                // Hunter T13 2P Bonus
                if (caster->HasAura(105732))
                    energizeValue *= 2;

                caster->CastCustomSpell(caster, spellId, &energizeValue, NULL, NULL, true);
            }
        }

        void Register()
        {
            AfterCast += SpellCastFn(spell_hun_steady_cobra_shot_SpellScript::Energize);
        }
    };

public:
    spell_hun_steady_cobra_shot() : SpellScriptLoader("spell_hun_steady_cobra_shot") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_hun_steady_cobra_shot_SpellScript();
    }
};

class spell_hun_cobra_shot : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum { SERPENT_STING = 1978 };

        void HandleScript(SpellEffIndex)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (!caster || !target)
                return;

            int32 stings[3] = { 1978, 88453, 88466 };
            // add 6 seconds to Serpent Sting (max 15 seconds)
            for (uint8 i = 0; i < 3; i++)
                if (Aura * const aura = target->GetAura(stings[i], caster->GetGUID()))
                {
                    int32 const mod = GetSpellInfo()->Effects[EFFECT_1].BasePoints * IN_MILLISECONDS;
                    int32 const newDuration = std::min(aura->GetDuration() + mod, 15 * IN_MILLISECONDS);
                    if (newDuration > aura->GetMaxDuration())
                        aura->SetMaxDuration(newDuration);
                    aura->SetDuration(newDuration);
                    aura->RecalculateAmountOfEffects();
                }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_hun_cobra_shot()
        : SpellScriptLoader("spell_hun_cobra_shot")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 1978, 88453, 88466 - Serpent Sting
class spell_hun_serpent_sting : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { SPELL_IMPROVED_SERPENT_STING = 83077 };

        void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            if (AuraEffect const* const improvedSting = caster->GetAuraEffectOfRankedSpell(19464, EFFECT_0))
            {
                int32 amount = aurEff->GetAmount();
                amount += caster->GetTotalAttackPowerValue(RANGED_ATTACK) * 0.08f;
                amount = (int32)(improvedSting->GetAmount() * amount * 5 / 100.0f);
                caster->CastCustomSpell(GetTarget(), SPELL_IMPROVED_SERPENT_STING, &amount, NULL, NULL, true);
            }
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_hun_serpent_sting()
        : SpellScriptLoader("spell_hun_serpent_sting")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

// 34497 - Thrill of the Hunt
class spell_hun_thrill_of_the_hunt : public SpellScriptLoader
{
    public:
        spell_hun_thrill_of_the_hunt() : SpellScriptLoader("spell_hun_thrill_of_the_hunt") { }

        class spell_hun_thrill_of_the_hunt_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_hun_thrill_of_the_hunt_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_HUNTER_THRILL_OF_THE_HUNT))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 focus = eventInfo.GetDamageInfo()->GetSpellInfo()->CalcPowerCost(GetTarget(), SpellSchoolMask(eventInfo.GetDamageInfo()->GetSchoolMask()));
                focus = CalculatePct(focus, aurEff->GetAmount());

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_HUNTER_THRILL_OF_THE_HUNT, &focus, NULL, NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_hun_thrill_of_the_hunt_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_hun_thrill_of_the_hunt_AuraScript();
        }
};

// -82898 Crouching Tiger, Hidden Chimera
class spell_hun_crouching_tiger_hidden_chimera : public SpellScriptLoader
{
    public:
        spell_hun_crouching_tiger_hidden_chimera() : SpellScriptLoader("spell_hun_crouching_tiger_hidden_chimera") { }

        class script_impl : public AuraScript
        {
            PrepareAuraScript(script_impl);

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                Player* player = GetUnitOwner()->ToPlayer();
                if (!player)
                    return;

                if (player->HasSpellCooldown(GetId()))
                    return;

                bool const meleeProc = (eventInfo.GetTypeMask() & (PROC_FLAG_TAKEN_MELEE_AUTO_ATTACK | PROC_FLAG_TAKEN_SPELL_MELEE_DMG_CLASS));
                uint32 affectedSpellId;

                switch (aurEff->GetEffIndex())
                {
                    case EFFECT_0:
                        if (!meleeProc)
                            return;
                        affectedSpellId = 781;
                        break;
                    case EFFECT_1:
                        if (meleeProc)
                            return;
                        affectedSpellId = 19263;
                        break;
                    default:
                        return;
                }

                if (!player->HasSpellCooldown(affectedSpellId))
                    return;

                player->ReduceSpellCooldown(affectedSpellId, aurEff->GetAmount());
                player->AddSpellCooldown(GetId(), 0, 2 * IN_MILLISECONDS);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new script_impl();
        }
};

/*PET SCALING*/
class spell_hun_pet_scaling_01 : public SpellScriptLoader
{
public:
    spell_hun_pet_scaling_01() : SpellScriptLoader("spell_hun_pet_scaling_01") { }

    class spell_hun_pet_scaling_01_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_scaling_01_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            _tempHealth = 0;
            return true;
        }

        void CalculateMaxHealthAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float mod = 0.0f;
                        if (pet->HasAura(SPELL_HUNTER_PET_FEROCITY_MARKER))
                            mod = 0.67f;
                        else if (pet->HasAura(SPELL_HUNTER_PET_TENACITY_MARKER))
                            mod = 0.78f;
                        else if (pet->HasAura(SPELL_HUNTER_PET_CUNNING_MARKER))
                            mod = 0.725f;

                        float ownerBonus = owner->GetStat(STAT_STAMINA) * mod * 10.0f; // convert stamina in p
                        amount += ownerBonus;
                    }
        }

        void ApplyEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (_tempHealth)
                    pet->SetHealth(_tempHealth);
                else
                    pet->SetHealth(pet->GetMaxHealth());
            }
        }

        void RemoveEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                _tempHealth = pet->GetHealth();
        }

        void CalculateAttackPowerAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float mod = 0.425f;                                                 //Hunter contribution modifier
                float bonusAP = owner->GetTotalAttackPowerValue(RANGED_ATTACK) * mod;
                amount += bonusAP;
            }
        }

        void CalculateSpellDamageDoneAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float mod = 1.0f;                                                 //Hunter contribution modifier
                float bonusDamage = owner->GetTotalAttackPowerValue(RANGED_ATTACK) * 0.1287f * mod;
                amount += bonusDamage;
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_hun_pet_scaling_01_AuraScript::RemoveEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            AfterEffectApply += AuraEffectApplyFn(spell_hun_pet_scaling_01_AuraScript::ApplyEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_01_AuraScript::CalculateMaxHealthAmount, EFFECT_0, SPELL_AURA_MOD_MAX_HEALTH);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_01_AuraScript::CalculateAttackPowerAmount, EFFECT_1, SPELL_AURA_MOD_ATTACK_POWER);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_01_AuraScript::CalculateSpellDamageDoneAmount, EFFECT_2, SPELL_AURA_MOD_DAMAGE_DONE);
        }

    private:
        uint32 _tempHealth;
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_scaling_01_AuraScript();
    }
};

class spell_hun_pet_scaling_02 : public SpellScriptLoader
{
public:
    spell_hun_pet_scaling_02() : SpellScriptLoader("spell_hun_pet_scaling_02") { }

    class spell_hun_pet_scaling_02_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_scaling_02_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateFrostResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;

                ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_FROST), 40);

                amount += ownerBonus;
            }
        }

        void CalculateFireResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;

                ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_FIRE), 40);

                amount += ownerBonus;
            }
        }

        void CalculateNatureResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;

                ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_NATURE), 40);

                amount += ownerBonus;
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_02_AuraScript::CalculateFireResistanceAmount, EFFECT_0, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_02_AuraScript::CalculateFrostResistanceAmount, EFFECT_1, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_02_AuraScript::CalculateNatureResistanceAmount, EFFECT_2, SPELL_AURA_MOD_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_scaling_02_AuraScript();
    }
};

class spell_hun_pet_scaling_03 : public SpellScriptLoader
{
public:
    spell_hun_pet_scaling_03() : SpellScriptLoader("spell_hun_pet_scaling_03") { }

    class spell_hun_pet_scaling_03_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_scaling_03_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateShadowResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;

                ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_SHADOW), 40);

                amount += ownerBonus;
            }
        }

        void CalculateArcaneResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;

                ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_ARCANE), 40);

                amount += ownerBonus;
            }
        }

        void CalculateArmorAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsPet())
                    return;

                Unit* owner = pet->ToPet()->GetOwner();
                if (!owner)
                    return;

                float ownerBonus = 0.0f;
                float pctMod = 0.0f;

                if (pet->HasAura(SPELL_HUNTER_PET_FEROCITY_MARKER))
                    pctMod = 50.0f;
                else if (pet->HasAura(SPELL_HUNTER_PET_TENACITY_MARKER))
                    pctMod = 60.0f;
                else if (pet->HasAura(SPELL_HUNTER_PET_CUNNING_MARKER))
                    pctMod = 70.0f;

                ownerBonus = CalculatePct(owner->GetArmor(), pctMod);

                amount += ownerBonus;
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_03_AuraScript::CalculateShadowResistanceAmount, EFFECT_0, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_03_AuraScript::CalculateArcaneResistanceAmount, EFFECT_1, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_03_AuraScript::CalculateArmorAmount, EFFECT_2, SPELL_AURA_MOD_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_scaling_03_AuraScript();
    }
};

class spell_hun_pet_scaling_04 : public SpellScriptLoader
{
public:
    spell_hun_pet_scaling_04() : SpellScriptLoader("spell_hun_pet_scaling_04") { }

    class spell_hun_pet_scaling_04_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_scaling_04_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountMeleeHit(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                // For others recalculate it from:
                float HitMelee = 0.0f;
                // Increase hit from SPELL_AURA_MOD_HIT_CHANCE
                HitMelee += owner->GetTotalAuraModifier(SPELL_AURA_MOD_HIT_CHANCE);
                // Increase hit melee from meele hit ratings
                HitMelee += owner->GetRatingBonusValue(CR_HIT_MELEE);

                amount += int32(HitMelee);
            }
        }

        void CalculateAmountSpellHit(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                // For others recalculate it from:
                float HitSpell = 0.0f;
                // Increase hit from SPELL_AURA_MOD_SPELL_HIT_CHANCE
                HitSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_HIT_CHANCE);
                // Increase hit spell from spell hit ratings
                HitSpell += owner->GetRatingBonusValue(CR_HIT_SPELL);

                amount += int32(HitSpell);
            }
        }

        void CalculateAmountExpertise(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                // For others recalculate it from:
                float Expertise = 0.0f;
                // Increase hit from SPELL_AURA_MOD_EXPERTISE
                Expertise += owner->GetTotalAuraModifier(SPELL_AURA_MOD_EXPERTISE);
                // Increase Expertise from Expertise ratings
                Expertise += owner->GetRatingBonusValue(CR_EXPERTISE);

                amount += int32(Expertise);
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_04_AuraScript::CalculateAmountMeleeHit, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_04_AuraScript::CalculateAmountSpellHit, EFFECT_1, SPELL_AURA_MOD_SPELL_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_04_AuraScript::CalculateAmountExpertise, EFFECT_2, SPELL_AURA_MOD_EXPERTISE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_scaling_04_AuraScript();
    }
};

class spell_hun_pet_scaling_05 : public SpellScriptLoader
{
public:
    spell_hun_pet_scaling_05() : SpellScriptLoader("spell_hun_pet_scaling_05") { }

    class spell_hun_pet_scaling_05_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_scaling_05_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountCritPct(AuraEffect const* /* aurEff */, int32& /*amount*/, bool& /*canBeRecalculated*/)
        {
        }

        void CalculateAmountHaste(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float meleeHaste = (1.0f - owner->m_modAttackSpeedPct[BASE_ATTACK]) * 100.0f;
                amount += int32(meleeHaste);
            }
        }

        void CalculateAmountResistance(AuraEffect const* /* aurEff */, int32& /*amount*/, bool& /*canBeRecalculated*/)
        {
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_05_AuraScript::CalculateAmountCritPct, EFFECT_0, SPELL_AURA_MOD_CRIT_PCT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_05_AuraScript::CalculateAmountHaste, EFFECT_1, SPELL_AURA_MELEE_SLOW);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_scaling_05_AuraScript::CalculateAmountResistance, EFFECT_2, SPELL_AURA_MOD_TARGET_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_scaling_05_AuraScript();
    }
};

class spell_hun_pet_passive_crit : public SpellScriptLoader
{
public:
    spell_hun_pet_passive_crit() : SpellScriptLoader("spell_hun_pet_passive_crit") { }

    class spell_hun_pet_passive_crit_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_passive_crit_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountCritSpell(AuraEffect const* /* aurEff */, int32& /*amount*/, bool& /*canBeRecalculated*/)
        {
        }

        void CalculateAmountCritMelee(AuraEffect const* /* aurEff */, int32& /*amount*/, bool& /*canBeRecalculated*/)
        {
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_passive_crit_AuraScript::CalculateAmountCritMelee, EFFECT_0, SPELL_AURA_MOD_WEAPON_CRIT_PERCENT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_passive_crit_AuraScript::CalculateAmountCritSpell, EFFECT_1, SPELL_AURA_MOD_SPELL_CRIT_CHANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_passive_crit_AuraScript();
    }
};

class spell_hun_pet_passive_damage_done : public SpellScriptLoader
{
public:
    spell_hun_pet_passive_damage_done() : SpellScriptLoader("spell_hun_pet_passive_damage_done") { }

    class spell_hun_pet_passive_damage_done_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_passive_damage_done_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountDamageDone(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_passive_damage_done_AuraScript::CalculateAmountDamageDone, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_passive_damage_done_AuraScript();
    }
};

class spell_hun_pet_passive_tree_marker : public SpellScriptLoader
{
public:
    spell_hun_pet_passive_tree_marker() : SpellScriptLoader("spell_hun_pet_passive_tree_marker") { }

    class spell_hun_pet_passive_tree_marker_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_passive_tree_marker_AuraScript);

        void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
            {
                if (caster->HasUnitTypeMask(UNIT_MASK_GUARDIAN))
                {
                    ((Guardian*)caster)->RecalculatePetScalingStats(STAT_STAMINA);
                    ((Guardian*)caster)->RecalculatePetScalingResistance(SPELL_SCHOOL_NORMAL);
                }
            }
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(spell_hun_pet_passive_tree_marker_AuraScript::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_passive_tree_marker_AuraScript();
    }
};
/*END PET SCALING*/

// Concussive shot
class spell_hun_concussive : public SpellScriptLoader
{
public:
    spell_hun_concussive() : SpellScriptLoader("spell_hun_concussive") { }

    class spell_hun_concussive_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_hun_concussive_SpellScript);

        void HandleOnHit()
        {
            AuraEffect* glyph = GetCaster()->GetAuraEffect(56851, EFFECT_0);
            if (Aura* debuff = GetHitAura())
            {
                // Modify normalization based on glyph
                if (AuraEffect* normalization = debuff->GetEffect(EFFECT_1))
                {
                    if (!glyph)
                    {
                        normalization->SetAmount(0);
                        normalization->HandleEffect(GetHitUnit(), AURA_REMOVE_BY_DEFAULT, false);
                    }
                }
            }
        }

        void Register()
        {
            OnHit += SpellHitFn(spell_hun_concussive_SpellScript::HandleOnHit);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_hun_concussive_SpellScript();
    }
};

class spell_hun_pet_froststorm_breath_burrow_attack : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleOnHit()
        {
            if (Unit* owner = GetCaster()->GetOwner())
            {
                float ap = owner->GetTotalAttackPowerValue(RANGED_ATTACK);
                volatile float damage = 205 + (ap * 0.40 * 0.288);
                SetHitDamage(damage);
            }
        }

        void Register()
        {
            OnHit += SpellHitFn(script_impl::HandleOnHit);
        }
    };

public:
    spell_hun_pet_froststorm_breath_burrow_attack()
        : SpellScriptLoader("spell_hun_pet_froststorm_breath_burrow_attack")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_hun_pet_spirit_mend : public SpellScriptLoader
{
public:
    spell_hun_pet_spirit_mend() : SpellScriptLoader("spell_hun_pet_spirit_mend") { }

    class spell_hun_pet_spirit_mend_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_hun_pet_spirit_mend_SpellScript);

        void HandleHeal(SpellEffIndex /*effIndex*/)
        {
            if (!GetCaster())
                return;

            if (Unit* owner = GetCaster()->GetOwner())
            {
                float coeff = 0.35f * 0.5f;
                SetEffectDamage(GetEffectValue() + (coeff * owner->GetTotalAttackPowerValue(RANGED_ATTACK)));
            }
        }

        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_hun_pet_spirit_mend_SpellScript::HandleHeal, EFFECT_0, SPELL_EFFECT_HEAL);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_hun_pet_spirit_mend_SpellScript();
    }

    class spell_hun_pet_spirit_mend_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_hun_pet_spirit_mend_AuraScript);

        void CalculateAmount(AuraEffect const* aurEff, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster())
                return;

            if (Unit* owner = GetCaster()->GetOwner())
            {
                float coeff = 0.35f * 0.335f;
                amount += (coeff * owner->GetTotalAttackPowerValue(RANGED_ATTACK));
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_hun_pet_spirit_mend_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_PERIODIC_HEAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_hun_pet_spirit_mend_AuraScript();
    }
};

void AddSC_hunter_spell_scripts()
{
    new spell_hun_aspect_of_the_fox();
    new spell_camouflage_periodic();
    new spell_hun_chimera_shot();
    new spell_hun_cobra_shot();
    new spell_hun_disengage();
    new spell_hun_focus_fire();
    new spell_hun_improved_mend_pet();
    new spell_hun_improved_steady_shot();
    new spell_hun_invigoration();
    new spell_hun_last_stand_pet();
    new spell_hun_kill_command();
    new spell_hun_killing_streak();
    new spell_hun_masters_call();
    new spell_hun_misdirection();
    new spell_hun_misdirection_proc();
    new spell_hun_pet_carrion_feeder();
    new spell_hun_pet_cower();
    new spell_hun_pet_heart_of_the_phoenix();
    new spell_hun_readiness();
    new spell_hun_scatter_shot();
    new spell_hun_sniper_training();
    new spell_hun_steady_cobra_shot();
    new spell_hun_tame_beast();
    new spell_hun_target_only_pet_and_owner();
    new spell_hun_wolverine_bite();
    new spell_hun_serpent_sting();
    new spell_hun_thrill_of_the_hunt();
    new spell_hun_crouching_tiger_hidden_chimera();
    new spell_hun_pet_scaling_01();
    new spell_hun_pet_scaling_02();
    new spell_hun_pet_scaling_03();
    new spell_hun_pet_scaling_04();
    new spell_hun_pet_scaling_05();
    new spell_hun_pet_passive_crit();
    new spell_hun_pet_passive_damage_done();
    new spell_hun_pet_passive_tree_marker();
    new spell_hun_concussive();
    new spell_hun_pet_froststorm_breath_burrow_attack();
    new spell_hun_pet_spirit_mend();
}
