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
 * Scripts for spells with SPELLFAMILY_WARLOCK and SPELLFAMILY_GENERIC spells used by warlock players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_warl_".
 */

#include "Player.h"
#include "Pet.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "ArraySize.h"

enum WarlockSpells
{
    SPELL_WARLOCK_BANE_OF_DOOM_EFFECT               = 18662,
    SPELL_WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST         = 62388,
    SPELL_WARLOCK_DEMONIC_CIRCLE_SUMMON             = 48018,
    SPELL_WARLOCK_DEMONIC_CIRCLE_TELEPORT           = 48020,
    SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELGUARD      = 54508,
    SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELHUNTER     = 54509,
    SPELL_WARLOCK_DEMONIC_EMPOWERMENT_IMP           = 54444,
    SPELL_WARLOCK_DEMONIC_EMPOWERMENT_SUCCUBUS      = 54435,
    SPELL_WARLOCK_DEMONIC_EMPOWERMENT_VOIDWALKER    = 54443,
    SPELL_WARLOCK_DEMON_SOUL_IMP                    = 79459,
    SPELL_WARLOCK_DEMON_SOUL_FELHUNTER              = 79460,
    SPELL_WARLOCK_DEMON_SOUL_FELGUARD               = 79462,
    SPELL_WARLOCK_DEMON_SOUL_SUCCUBUS               = 79463,
    SPELL_WARLOCK_DEMON_SOUL_VOIDWALKER             = 79464,
    SPELL_WARLOCK_FEL_SYNERGY_HEAL                  = 54181,
    SPELL_WARLOCK_GLYPH_OF_SHADOWFLAME              = 63311,
    SPELL_WARLOCK_GLYPH_OF_SIPHON_LIFE              = 63106,
    SPELL_WARLOCK_HAUNT                             = 48181,
    SPELL_WARLOCK_HAUNT_HEAL                        = 48210,
    SPELL_WARLOCK_IMMOLATE                          = 348,
    SPELL_WARLOCK_IMPROVED_HEALTHSTONE_R1           = 18692,
    SPELL_WARLOCK_IMPROVED_HEALTHSTONE_R2           = 18693,
    SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R1    = 60955,
    SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R2    = 60956,
    SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_R1         = 18703,
    SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_R2         = 18704,
    SPELL_WARLOCK_IMPROVED_SOUL_FIRE_PCT            = 85383,
    SPELL_WARLOCK_IMPROVED_SOUL_FIRE_STATE          = 85385,
    SPELL_WARLOCK_SHADOW_TRANCE                     = 17941,
    SPELL_WARLOCK_SIPHON_LIFE_HEAL                  = 63106,
    SPELL_WARLOCK_SOULSHATTER                       = 32835,
    SPELL_WARLOCK_UNSTABLE_AFFLICTION               = 30108,
    SPELL_WARLOCK_UNSTABLE_AFFLICTION_DISPEL        = 31117,
    SPELL_WARLOCK_SOULSTONE_RESSURECTION            = 3026
};

enum WarlockPetCalculate
{
    SPELL_PET_PASSIVE_CRIT             = 35695,
    SPELL_PET_PASSIVE_DAMAGE_TAKEN     = 35697,
    SPELL_WARLOCK_PET_SCALING_01       = 34947,
    SPELL_WARLOCK_PET_SCALING_02       = 34956,
    SPELL_WARLOCK_PET_SCALING_03       = 34957,
    SPELL_WARLOCK_PET_SCALING_04       = 34958,
    SPELL_WARLOCK_PET_SCALING_05       = 61013,
    ENTRY_FELGUARD                     = 17252,
    ENTRY_VOIDWALKER                   = 1860,
    ENTRY_FELHUNTER                    = 417,
    ENTRY_SUCCUBUS                     = 1863,
    ENTRY_IMP                          = 416,
    SPELL_WARLOCK_GLYPH_OF_VOIDWALKER  = 56247,
};

// 27243 - Seed of Corruption
class spell_warl_seed_of_corruption_aura : public SpellScriptLoader
{
public:
    spell_warl_seed_of_corruption_aura() : SpellScriptLoader("spell_warl_seed_of_corruption_aura") { }

    class spell_warl_seed_of_corruption_aura_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_seed_of_corruption_aura_AuraScript);

        void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
        {
            canBeRecalculated = false;
            if (Unit* caster = GetCaster())
            {
                amount /= 6;
                // +30% from sp bonus
                float bonus = 0.30f;
                bonus *= caster->SpellBaseDamageBonusDone(GetSpellInfo()->GetSchoolMask());

                amount += int32(bonus);
                amount *= 6;
            }
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_seed_of_corruption_aura_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_DUMMY);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_warl_seed_of_corruption_aura_AuraScript();
    }
};

class spell_warl_soul_link : public SpellScriptLoader
{
public:
    spell_warl_soul_link() : SpellScriptLoader("spell_warl_soul_link") { }

    class spell_warl_soul_link_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_soul_link_AuraScript);

        void CalculateAmount(AuraEffect const* aurEff, int32& amount, bool& canBeRecalculated)
        {
            if (Unit* caster = GetCaster())
                if (Unit* owner = caster->GetOwner())
                    if (AuraEffect* glyph = owner->GetAuraEffect(63312, EFFECT_0))
                        amount += glyph->GetAmount();
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_soul_link_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SPLIT_DAMAGE_PCT);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_soul_link_AuraScript();
    }
};

// -85113 - Aftermath
class spell_warl_aftermath : public SpellScriptLoader
{
    public:
        spell_warl_aftermath() : SpellScriptLoader("spell_warl_aftermath") { }

        class spell_warl_aftermath_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_aftermath_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                if (!eventInfo.GetSpellInfo() || !GetCaster())
                    return false;
                // Not conflagrate
                if (eventInfo.GetSpellInfo()->Id != 17962)
                    return roll_chance_i(GetEffect(EFFECT_0)->GetAmount());
                // If Conflagrate - on rank1 it has 50%
                else if (GetId() == 85113)
                    return roll_chance_i(50);
                return true;
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                // Conflagrate - daze
                if (eventInfo.GetSpellInfo()->Id == 17962)
                    GetCaster()->CastSpell(eventInfo.GetProcTarget(), 18118, true);
                else // Rain of Fire - stun
                    GetCaster()->CastSpell(eventInfo.GetProcTarget(), 85387, true);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_warl_aftermath_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warl_aftermath_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_aftermath_AuraScript();
        }
};

// 603 - Bane of Doom
class spell_warl_bane_of_doom : public SpellScriptLoader
{
    class spell_warl_bane_of_doom_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_bane_of_doom_AuraScript)

        void OnPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* caster = GetCaster();
            Unit* target = GetTarget();
            if(!caster || !target)
                return;

            if(roll_chance_i(GetSpellInfo()->Effects[EFFECT_1].CalcValue(caster)))
                caster->CastSpell(target, SPELL_WARLOCK_BANE_OF_DOOM_EFFECT, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_warl_bane_of_doom_AuraScript::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_warl_bane_of_doom() : SpellScriptLoader("spell_warl_bane_of_doom") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_bane_of_doom_AuraScript();
    }
};

// Bane of Havoc - 80240
class spell_warl_bane_of_havoc : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { BANE_OF_HAVOC_TRACKER = 85466 };

        void OnApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            Unit const * const target = GetTarget();
            if (caster && target)
                caster->CastSpell(caster, BANE_OF_HAVOC_TRACKER, true, NULL, NULL, target->GetGUID());
        }

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            if (Unit* const caster = GetCaster())
                caster->RemoveAurasDueToSpell(BANE_OF_HAVOC_TRACKER);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_bane_of_havoc()
        : SpellScriptLoader("spell_warl_bane_of_havoc")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 710 - Banish
/// Updated 4.3.4
class spell_warl_banish : public SpellScriptLoader
{
    public:
        spell_warl_banish() : SpellScriptLoader("spell_warl_banish") { }

        class spell_warl_banish_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_banish_SpellScript);

            bool Load()
            {
                _removed = false;
                return true;
            }

            void HandleBanish()
            {
                /// Casting Banish on a banished target will cancel the effect
                /// Check if the target already has Banish, if so, do nothing.
                if (Unit* target = GetHitUnit())
                {
                    if (target->GetAuraEffect(SPELL_AURA_SCHOOL_IMMUNITY, SPELLFAMILY_WARLOCK, 0, 0x08000000, 0))
                    {
                        // No need to remove old aura since its removed due to not stack by current Banish aura
                        PreventHitDefaultEffect(EFFECT_0);
                        PreventHitDefaultEffect(EFFECT_1);
                        PreventHitDefaultEffect(EFFECT_2);
                        _removed = true;
                    }
                }
            }

            void RemoveAura()
            {
                if (_removed)
                    PreventHitAura();
            }

            void Register()
            {
                BeforeHit += SpellHitFn(spell_warl_banish_SpellScript::HandleBanish);
                AfterHit += SpellHitFn(spell_warl_banish_SpellScript::RemoveAura);
            }

            bool _removed;
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_banish_SpellScript();
        }
};

// -85106 Burning Embers
class spell_warl_burning_embers : public SpellScriptLoader
{
    public:
        spell_warl_burning_embers() : SpellScriptLoader("spell_warl_burning_embers") { }

        class spell_warl_burning_embers_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_burning_embers_AuraScript);

            enum
            {
                SPELL_BURNING_EMBERS = 85421
            };

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetSpellInfo();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                    SpellSchoolMask mask = eventInfo.GetSpellInfo()->GetSchoolMask();
                    int32 sp = GetUnitOwner()->SpellBaseDamageBonusDone(mask) + eventInfo.GetProcTarget()->SpellBaseDamageBonusTaken(mask);
                    int32 maxBasePoints = (int32)((sp * 1.4f + GetEffect(EFFECT_1)->GetAmount()) / 7);

                    int32 basepoints0 = eventInfo.GetDamageInfo()->GetDamage() * aurEff->GetAmount() / 100 / 7;
                    basepoints0 += eventInfo.GetProcTarget()->GetRemainingPeriodicAmount(GetUnitOwner()->GetGUID(), SPELL_BURNING_EMBERS, SPELL_AURA_PERIODIC_DAMAGE);
                    basepoints0 = std::min(basepoints0, maxBasePoints);

                    GetTarget()->CastCustomSpell(SPELL_BURNING_EMBERS, SPELLVALUE_BASE_POINT0, basepoints0, eventInfo.GetProcTarget(), true, NULL, aurEff); // TARGET_UNIT_PET
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_warl_burning_embers_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warl_burning_embers_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_burning_embers_AuraScript();
        }
};

// 17962 - Conflagrate - Updated to 4.3.4
class spell_warl_conflagrate : public SpellScriptLoader
{
    public:
        spell_warl_conflagrate() : SpellScriptLoader("spell_warl_conflagrate") { }

        class spell_warl_conflagrate_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_conflagrate_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_IMMOLATE))
                    return false;
                return true;
            }

            void HandleHit(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    if (AuraEffect const* aurEff = GetHitUnit()->GetAuraEffect(SPELL_WARLOCK_IMMOLATE, EFFECT_2, GetCaster()->GetGUID()))
                    {
                        uint32 dmg = aurEff->GetTotalTicks() * aurEff->GetAmount();
                        dmg = target->SpellDamageBonusTaken(GetCaster(), aurEff->GetSpellInfo(), aurEff->GetEffIndex(), dmg, DOT);
                        SetHitDamage(CalculatePct(dmg, GetSpellInfo()->Effects[EFFECT_1].CalcValue(GetCaster())));
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_conflagrate_SpellScript::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_conflagrate_SpellScript();
        }
};

// 89603 - Cremation
class spell_warl_cremation : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum { SPELL_IMMOLATE = 348 };

        void HandleScriptEffect(SpellEffIndex)
        {
            Unit* const target = GetHitUnit();
            if (!target)
                return;

            if (Aura * const aur = target->GetAura(SPELL_IMMOLATE, GetCaster()->GetGUID()))
                aur->RefreshDuration();
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_warl_cremation()
        : SpellScriptLoader("spell_warl_cremation")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

// 1490 - Curse of Elements
class spell_warl_curse_of_the_elements : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            JINX_TALENT_R1                = 18179,
            JINX_CURSE_OF_THE_ELEMENTS_R1 = 85547,
            JINX_CURSE_OF_THE_ELEMENTS_R2 = 86105
        };

        uint32 m_curseSpellId;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            Aura const * const aur = caster->GetAuraOfRankedSpell(JINX_TALENT_R1);
            if (!aur)
                return false;

            m_curseSpellId = (aur->GetId() == JINX_TALENT_R1)
                    ? JINX_CURSE_OF_THE_ELEMENTS_R1
                    : JINX_CURSE_OF_THE_ELEMENTS_R2;

            return true;
        }

        void OnPeriodic(AuraEffect const * eff)
        {
            PreventDefaultAction();

            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();

            if (caster && target)
                target->CastSpell(target, m_curseSpellId, true, NULL, eff, caster->GetGUID());
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::OnPeriodic, EFFECT_2, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_warl_curse_of_the_elements()
        : SpellScriptLoader("spell_warl_curse_of_the_elements")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 86000 - Curse of Gul'dan
class spell_warl_curse_of_guldan : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterAreaTargets(WorldObjectList &targets)
        {
            if (Unit* const caster = GetCaster())
                if (Unit* const owner = caster->GetOwner())
                    targets.remove(owner);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterAreaTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };

public:
    spell_warl_curse_of_guldan()
        : SpellScriptLoader("spell_warl_curse_of_guldan")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 702 - Curse of Weakness
class spell_warl_curse_of_weakness : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            JINX_TALENT_R1          = 18179,

            JINX_ENERGY_DEBUFF      = 85540,
            JINX_RAGE_DEBUFF        = 85539,
            JINX_RUNIC_POWER_DEBUFF = 85541,
            JINX_FOCUS_DEBUFF       = 85542
        };

        int32 m_basepoints;
        uint32 m_spellId;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(JINX_TALENT_R1, EFFECT_1);
            if (!eff)
                return false;

            m_basepoints = eff->GetAmount();
            return true;
        }

        void OnApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();
            if (!caster || !target)
                return;

            switch (target->getPowerType())
            {
                case POWER_ENERGY:
                    m_spellId = JINX_ENERGY_DEBUFF;
                    break;
                case POWER_RAGE:
                    m_spellId = JINX_RAGE_DEBUFF;
                    break;
                case POWER_RUNIC_POWER:
                    m_spellId = JINX_RUNIC_POWER_DEBUFF;
                    break;
                case POWER_FOCUS:
                    m_spellId = JINX_FOCUS_DEBUFF;
                    break;
                default:
                    return;
            }

            caster->CastCustomSpell(target, m_spellId, &m_basepoints, NULL, NULL, true);
        }

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit const * const caster = GetCaster();
            Unit* const target = GetTarget();
            if (caster && target)
                target->RemoveAurasDueToSpell(m_spellId, caster->GetGUID());
        }

        void Register()
        {
            OnEffectApply += AuraEffectRemoveFn(script_impl::OnApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_curse_of_weakness()
        : SpellScriptLoader("spell_warl_curse_of_weakness")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 85767 - Dark Intent
class spell_warl_dark_intent : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();

            if (!caster || !target)
                return;

            if (caster != target)
                caster->CastSpell(target, 85768, true);

            if (AuraEffect* auraEff = target->GetAuraEffect(85767, EFFECT_0))
                auraEff->setUserData(1);
        }

        void HandleEffectRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_SPELLSTEAL)
                return;

            Unit* const caster = GetCaster();
            Unit const * const target = GetTarget();
            if (caster && target)
                caster->RemoveAurasDueToSpell(GetId(), target->GetGUID());
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MELEE_SLOW, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            AfterEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MELEE_SLOW, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_warl_dark_intent()
        : SpellScriptLoader("spell_warl_dark_intent")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 48018 - Demonic Circle: Summon
/// Updated 4.3.4
class spell_warl_demonic_circle_summon : public SpellScriptLoader
{
    public:
        spell_warl_demonic_circle_summon() : SpellScriptLoader("spell_warl_demonic_circle_summon") { }

        class spell_warl_demonic_circle_summon_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_demonic_circle_summon_AuraScript);

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes mode)
            {
                // If effect is removed by expire remove the summoned demonic circle too.
                if (!(mode & AURA_EFFECT_HANDLE_REAPPLY))
                    GetTarget()->RemoveGameObject(GetId(), true);

                GetTarget()->RemoveAura(SPELL_WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST);
            }

            void HandleDummyTick(AuraEffect const* /*aurEff*/)
            {
                if (GameObject* circle = GetTarget()->GetGameObject(GetId()))
                {
                    // Here we check if player is in demonic circle teleport range, if so add
                    // WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST; allowing him to cast the WARLOCK_DEMONIC_CIRCLE_TELEPORT.
                    // If not in range remove the WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST.

                    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_CIRCLE_TELEPORT);

                    if (GetTarget()->IsWithinDist(circle, spellInfo->GetMaxRange(true)))
                    {
                        if (!GetTarget()->HasAura(SPELL_WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST))
                            GetTarget()->CastSpell(GetTarget(), SPELL_WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST, true);
                    }
                    else
                        GetTarget()->RemoveAura(SPELL_WARLOCK_DEMONIC_CIRCLE_ALLOW_CAST);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectApplyFn(spell_warl_demonic_circle_summon_AuraScript::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_warl_demonic_circle_summon_AuraScript::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_demonic_circle_summon_AuraScript();
        }
};

// 48020 - Demonic Circle: Teleport
/// Updated 4.3.4
class spell_warl_demonic_circle_teleport : public SpellScriptLoader
{
    public:
        spell_warl_demonic_circle_teleport() : SpellScriptLoader("spell_warl_demonic_circle_teleport") { }

        class spell_warl_demonic_circle_teleport_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_demonic_circle_teleport_AuraScript);

            void HandleTeleport(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* const target = GetTarget();
                if (GameObject const* circle = target->GetGameObject(SPELL_WARLOCK_DEMONIC_CIRCLE_SUMMON))
                {
                    target->NearTeleportTo(circle->GetPositionX(), circle->GetPositionY(),
                        circle->GetPositionZ(), circle->GetOrientation());
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_warl_demonic_circle_teleport_AuraScript::HandleTeleport, EFFECT_0, SPELL_AURA_MECHANIC_IMMUNITY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_demonic_circle_teleport_AuraScript();
        }
};

// 77801 - Demon Soul - Updated to 4.3.4
class spell_warl_demon_soul : public SpellScriptLoader
{
    public:
        spell_warl_demon_soul() : SpellScriptLoader("spell_warl_demon_soul") { }

        class spell_warl_demon_soul_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_demon_soul_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMON_SOUL_IMP))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMON_SOUL_FELHUNTER))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMON_SOUL_FELGUARD))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMON_SOUL_SUCCUBUS))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMON_SOUL_VOIDWALKER))
                    return false;
                return true;
            }

            void OnHitTarget(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Creature* targetCreature = GetHitCreature())
                {
                    if (targetCreature->IsPet())
                    {
                        CreatureTemplate const* ci = sObjectMgr->GetCreatureTemplate(targetCreature->GetEntry());
                        switch (ci->family)
                        {
                            case CREATURE_FAMILY_SUCCUBUS:
                                caster->CastSpell(caster, SPELL_WARLOCK_DEMON_SOUL_SUCCUBUS);
                                break;
                            case CREATURE_FAMILY_VOIDWALKER:
                                caster->CastSpell(caster, SPELL_WARLOCK_DEMON_SOUL_VOIDWALKER);
                                break;
                            case CREATURE_FAMILY_FELGUARD:
                                caster->CastSpell(caster, SPELL_WARLOCK_DEMON_SOUL_FELGUARD);
                                break;
                            case CREATURE_FAMILY_FELHUNTER:
                                caster->CastSpell(caster, SPELL_WARLOCK_DEMON_SOUL_FELHUNTER);
                                break;
                            case CREATURE_FAMILY_IMP:
                                caster->CastSpell(caster, SPELL_WARLOCK_DEMON_SOUL_IMP);
                                break;
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_demon_soul_SpellScript::OnHitTarget, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_demon_soul_SpellScript;
        }
};

// 47193 - Demonic Empowerment
/// Updated 4.3.4
class spell_warl_demonic_empowerment : public SpellScriptLoader
{
    public:
        spell_warl_demonic_empowerment() : SpellScriptLoader("spell_warl_demonic_empowerment") { }

        class spell_warl_demonic_empowerment_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_demonic_empowerment_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_SUCCUBUS) || !sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_VOIDWALKER) || !sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELGUARD) || !sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELHUNTER) || !sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_IMP))
                    return false;
                return true;
            }

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                if (Creature* targetCreature = GetHitCreature())
                {
                    if (targetCreature->IsPet())
                    {
                        CreatureTemplate const* ci = sObjectMgr->GetCreatureTemplate(targetCreature->GetEntry());
                        switch (ci->family)
                        {
                            case CREATURE_FAMILY_SUCCUBUS:
                                targetCreature->CastSpell(targetCreature, SPELL_WARLOCK_DEMONIC_EMPOWERMENT_SUCCUBUS, true);
                                break;
                            case CREATURE_FAMILY_VOIDWALKER:
                            {
                                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARLOCK_DEMONIC_EMPOWERMENT_VOIDWALKER);
                                int32 hp = int32(targetCreature->CountPctFromMaxHealth(GetCaster()->CalculateSpellDamage(targetCreature, spellInfo, 0)));
                                targetCreature->CastCustomSpell(targetCreature, SPELL_WARLOCK_DEMONIC_EMPOWERMENT_VOIDWALKER, &hp, NULL, NULL, true);
                                break;
                            }
                            case CREATURE_FAMILY_FELGUARD:
                                targetCreature->CastSpell(targetCreature, SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELGUARD, true);
                                break;
                            case CREATURE_FAMILY_FELHUNTER:
                                targetCreature->CastSpell(targetCreature, SPELL_WARLOCK_DEMONIC_EMPOWERMENT_FELHUNTER, true);
                                break;
                            case CREATURE_FAMILY_IMP:
                                targetCreature->CastSpell(targetCreature, SPELL_WARLOCK_DEMONIC_EMPOWERMENT_IMP, true);
                                break;
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_demonic_empowerment_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_demonic_empowerment_SpellScript();
        }
};

// 61013 Demonic Rebirth
class spell_warl_demonic_rebirth_checker : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            DEMONIC_REBIRTH_TALENT_R1 = 88446,
            DEMONIC_REBIRTH_MARKER    = 89140,
            DEMONIC_REBIRTH_EFFECT    = 88448
        };

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit const * const caster = GetCaster();
            if (!caster || caster->IsAlive())
                return;

            Unit* const owner = caster->GetOwner();
            if (!owner || owner->HasAura(DEMONIC_REBIRTH_MARKER))
                return;

            if (AuraEffect const * const eff = owner->GetAuraEffectOfRankedSpell(DEMONIC_REBIRTH_TALENT_R1, EFFECT_0))
            {
                owner->CastSpell(owner, DEMONIC_REBIRTH_MARKER, true);
                int32 const bp0 = -eff->GetAmount();
                owner->CastCustomSpell(owner, DEMONIC_REBIRTH_EFFECT, &bp0, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_demonic_rebirth_checker()
        : SpellScriptLoader("spell_warl_demonic_rebirth_checker")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 689, 89420 - Drain Life
class spell_warl_drain_life : public SpellScriptLoader
{
    enum
    {
        SPELL_DRAIN_LIFE_HEAL           = 89653,
        ICON_DEATHS_EMBRACE             = 3223
    };

    class spell_warl_drain_life_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_drain_life_AuraScript)

        void OnPeriodic(AuraEffect const* /*aurEff*/)
        {
            Unit* caster = GetCaster();
            if (!caster)
                return;

            int32 amount = 2;
            if (AuraEffect * eff = caster->GetDummyAuraEffect(SPELLFAMILY_WARLOCK, ICON_DEATHS_EMBRACE, EFFECT_0))
                if (caster->HealthBelowPct(caster->CalculateSpellDamage(caster, eff->GetSpellInfo()->GetFirstRankSpell(), EFFECT_2)))
                    amount += eff->GetAmount();

            caster->CastCustomSpell(caster, SPELL_DRAIN_LIFE_HEAL, &amount, NULL, NULL, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_warl_drain_life_AuraScript::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_warl_drain_life() : SpellScriptLoader("spell_warl_drain_life") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_drain_life_AuraScript();
    }
};

// 1120 - Drain Soul
class spell_warl_drain_soul : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SOUL_SHARD_ENERGIZE = 95810
        };

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        void OnRemove(AuraEffect const *aurEff, AuraEffectHandleModes)
        {
            Unit* const caster = aurEff->GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            Unit const * const target = GetTarget();
            if (target && !target->IsAlive() && caster->ToPlayer()->isHonorOrXPTarget(target))
            {
                caster->CastSpell(caster, SOUL_SHARD_ENERGIZE, true);
                // glyph of drain soul
                if (caster->HasAura(58070))
                    caster->CastSpell(caster, 58068);
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_drain_soul()
        : SpellScriptLoader("spell_warl_drain_soul")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 47422 - Everlasting Affliction
/// Updated 4.3.4
class spell_warl_everlasting_affliction : public SpellScriptLoader
{
    public:
        spell_warl_everlasting_affliction() : SpellScriptLoader("spell_warl_everlasting_affliction") { }

        class spell_warl_everlasting_affliction_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_everlasting_affliction_SpellScript);

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* unitTarget = GetHitUnit())
                    // Refresh corruption on target
                    if (AuraEffect* aur = unitTarget->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_WARLOCK, 0x2, 0, 0, GetCaster()->GetGUID()))
                    {
                        aur->GetBase()->RefreshDuration();
                        aur->GetBase()->RecalculateAmountOfEffects();
                    }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_everlasting_affliction_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_everlasting_affliction_SpellScript();
        }
};

// 5782 - Fear
class spell_warl_fear : public SpellScriptLoader
{
    public:
        spell_warl_fear() : SpellScriptLoader("spell_warl_fear") { }

        class spell_warl_fear_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_fear_AuraScript);

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                {
                    // Glyph of Fear
                    if(caster->HasAura(56244))
                    {
                        if(caster->ToPlayer()) // Add cooldown to fear if its glyphed
                            caster->ToPlayer()->AddSpellCooldown(GetId(), 0, 5000);
                    }
                    else
                        PreventDefaultAction();
                }
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* const caster = GetCaster();
                if (!caster)
                    return;
                // Improved Fear
                if (AuraEffect* aurEff = caster->GetAuraEffectOfRankedSpell(53754, EFFECT_0))
                    caster->CastSpell(GetTarget(), aurEff->GetId() == 53754 ? 60946 : 60947, true);
            }

            void Register()
            {
                AfterEffectRemove += AuraEffectRemoveFn(spell_warl_fear_AuraScript::HandleRemove, EFFECT_0, SPELL_AURA_MOD_FEAR, AURA_EFFECT_HANDLE_REAL);
                OnEffectApply += AuraEffectApplyFn(spell_warl_fear_AuraScript::HandleApply, EFFECT_2, SPELL_AURA_MOD_ROOT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_fear_AuraScript();
        }
};

// 77799 - Fel Flame - Updated to 4.3.4
class spell_warl_fel_flame : public SpellScriptLoader
{
    public:
        spell_warl_fel_flame() : SpellScriptLoader("spell_warl_fel_flame") { }

        class spell_warl_fel_flame_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_fel_flame_SpellScript);

            void OnHitTarget(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                Aura* aura = target->GetAura(SPELL_WARLOCK_UNSTABLE_AFFLICTION, caster->GetGUID());
                if (!aura)
                    aura = target->GetAura(SPELL_WARLOCK_IMMOLATE, caster->GetGUID());

                if (!aura)
                    return;

                int32 newDuration = aura->GetDuration() + GetSpellInfo()->Effects[EFFECT_1].CalcValue() * 1000;
                aura->SetDuration(std::min(newDuration, aura->GetMaxDuration()));
                aura->RecalculateAmountOfEffects();
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_fel_flame_SpellScript::OnHitTarget, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_fel_flame_SpellScript;
        }
};

// -47230 - Fel Synergy
class spell_warl_fel_synergy : public SpellScriptLoader
{
    public:
        spell_warl_fel_synergy() : SpellScriptLoader("spell_warl_fel_synergy") { }

        class spell_warl_fel_synergy_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_fel_synergy_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_FEL_SYNERGY_HEAL))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return GetTarget()->GetGuardianPet() && eventInfo.GetDamageInfo()->GetDamage();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                int32 heal = CalculatePct(int32(eventInfo.GetDamageInfo()->GetDamage()), aurEff->GetAmount());
                GetTarget()->CastCustomSpell(SPELL_WARLOCK_FEL_SYNERGY_HEAL, SPELLVALUE_BASE_POINT0, heal, (Unit*)NULL, true, NULL, aurEff); // TARGET_UNIT_PET
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_warl_fel_synergy_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warl_fel_synergy_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_fel_synergy_AuraScript();
        }
};

// 63310 - Glyph of Shadowflame
class spell_warl_glyph_of_shadowflame : public SpellScriptLoader
{
    public:
        spell_warl_glyph_of_shadowflame() : SpellScriptLoader("spell_warl_glyph_of_shadowflame") { }

        class spell_warl_glyph_of_shadowflame_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_glyph_of_shadowflame_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_GLYPH_OF_SHADOWFLAME))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_WARLOCK_GLYPH_OF_SHADOWFLAME, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warl_glyph_of_shadowflame_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_glyph_of_shadowflame_AuraScript();
        }
};

// 48181 - Haunt
/// Updated 4.3.4
class spell_warl_haunt : public SpellScriptLoader
{
    public:
        spell_warl_haunt() : SpellScriptLoader("spell_warl_haunt") { }

        class spell_warl_haunt_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_haunt_SpellScript);

            void HandleAfterHit()
            {
                if(int32 hitDamage = GetHitDamage())
                {
                    if (Aura* aura = GetHitAura())
                    {
                        if (AuraEffect* aurEff = aura->GetEffect(EFFECT_1))
                        {
                            aurEff->SetAmount(CalculatePct(aurEff->GetAmount(), GetHitDamage()));
                            aurEff->setUserData(1); // Required so base amount is not triggered in case aura was removed before damage was filled
                        }
                    }
                    else // Aura was not applied but damage was (target died due to damage)
                    {
                        if (Unit* caster = GetCaster())
                            GetHitUnit()->CastCustomSpell(caster, SPELL_WARLOCK_HAUNT_HEAL, &hitDamage, NULL, NULL, true, NULL, NULL, caster->GetGUID());
                    }
                }
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_warl_haunt_SpellScript::HandleAfterHit);
            }
        };

        class spell_warl_haunt_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_haunt_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_HAUNT_HEAL))
                    return false;
                return true;
            }

            void HandleRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                {
                    if (aurEff->userData())
                    {
                        int32 amount = aurEff->GetAmount();
                        GetTarget()->CastCustomSpell(caster, SPELL_WARLOCK_HAUNT_HEAL, &amount, NULL, NULL, true, NULL, aurEff, GetCasterGUID());
                    }
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectApplyFn(spell_warl_haunt_AuraScript::HandleRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_haunt_SpellScript();
        }

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_haunt_AuraScript();
        }
};

// 755 - Health Funnel
/// Updated 4.3.4
class spell_warl_health_funnel : public SpellScriptLoader
{
    public:
        spell_warl_health_funnel() : SpellScriptLoader("spell_warl_health_funnel") { }

        class spell_warl_health_funnel_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_health_funnel_AuraScript);

            void ApplyEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetCaster();
                if (!caster)
                    return;

                Unit* target = GetTarget();
                if (caster->HasAura(SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_R2))
                    target->CastSpell(target, SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R2, true);
                else if (caster->HasAura(SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_R1))
                    target->CastSpell(target, SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R1, true);
            }

            void RemoveEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                target->RemoveAurasDueToSpell(SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R1);
                target->RemoveAurasDueToSpell(SPELL_WARLOCK_IMPROVED_HEALTH_FUNNEL_BUFF_R2);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_warl_health_funnel_AuraScript::RemoveEffect, EFFECT_0, SPELL_AURA_OBS_MOD_HEALTH, AURA_EFFECT_HANDLE_REAL);
                OnEffectApply += AuraEffectApplyFn(spell_warl_health_funnel_AuraScript::ApplyEffect, EFFECT_0, SPELL_AURA_OBS_MOD_HEALTH, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_health_funnel_AuraScript();
        }
};

// -85106 Impending Doom
class spell_warl_impending_doom : public SpellScriptLoader
{
    public:
        spell_warl_impending_doom() : SpellScriptLoader("spell_warl_impending_doom") { }

        class spell_warl_impending_doom_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_impending_doom_AuraScript);

            enum
            {
                SPELL_WARLOCK_METAMORPHOSIS = 47241
            };

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetTarget()->GetTypeId() == TYPEID_PLAYER;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                GetTarget()->ToPlayer()->ReduceSpellCooldown(SPELL_WARLOCK_METAMORPHOSIS, aurEff->GetAmount() * IN_MILLISECONDS);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_warl_impending_doom_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warl_impending_doom_AuraScript::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_impending_doom_AuraScript();
        }
};

// 3110 - Imp's Firebolt (Burning Embers)
class spell_warl_imp_firebolt : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_BURNING_EMBERS_R1  = 85112,
            SPELL_BURNING_EMBERS_DOT = 85421
        };

        int32 m_damagePct;
        int32 m_baseDamage;

        bool Load()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return false;

            Unit* const owner = caster->GetOwner();
            if (!owner)
                return false;

            Aura const *aur = owner->GetAuraOfRankedSpell(SPELL_BURNING_EMBERS_R1);
            if (!aur)
                return false;

            m_damagePct = aur->GetEffect(EFFECT_0)->GetAmount();
            m_baseDamage = aur->GetEffect(EFFECT_1)->GetAmount();

            return true;
        }

        void HandleAfterHit()
        {
            Unit *target = GetHitUnit();
            Unit *caster = GetCaster()->GetOwner();
            if (!target || !caster)
                return;

            SpellSchoolMask mask = GetSpellInfo()->GetSchoolMask();
            int32 sp = caster->SpellBaseDamageBonusDone(mask)
                    + target->SpellBaseDamageBonusTaken(mask);
            int32 maxBasePoints = (int32)((sp * 1.4f + m_baseDamage) / 7);

            int32 bp0 = GetHitDamage() * m_damagePct / 100 / 7;
            bp0 += target->GetRemainingPeriodicAmount(caster->GetGUID(), SPELL_BURNING_EMBERS_DOT, SPELL_AURA_PERIODIC_DAMAGE);

            if (bp0 > maxBasePoints)
                bp0 = maxBasePoints;

            caster->CastCustomSpell(target, SPELL_BURNING_EMBERS_DOT, &bp0, NULL, NULL, true);
        }

        void Register()
        {
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_warl_imp_firebolt()
        : SpellScriptLoader("spell_warl_imp_firebolt")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// -18119 - Improved Soul Fire
class spell_warl_improved_soul_fire : public SpellScriptLoader
{
    public:
        spell_warl_improved_soul_fire() : SpellScriptLoader("spell_warl_improved_soul_fire") { }

        class spell_warl_improved_soul_fire_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_improved_soul_fire_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_IMPROVED_SOUL_FIRE_PCT) ||
                    !sSpellMgr->GetSpellInfo(SPELL_WARLOCK_IMPROVED_SOUL_FIRE_STATE))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastCustomSpell(SPELL_WARLOCK_IMPROVED_SOUL_FIRE_PCT, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetTarget(), true, NULL, aurEff);
                GetTarget()->CastSpell(GetTarget(), SPELL_WARLOCK_IMPROVED_SOUL_FIRE_STATE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warl_improved_soul_fire_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_improved_soul_fire_AuraScript();
        }
};

// 1454 - Life Tap
/// Updated 4.3.4
class spell_warl_life_tap : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            IMPROVED_LIFE_TAP_R1 = 18182,
            MANA_FEED_R1 = 30326,
            LIFE_TAP_MANA_SELF = 31818,
            LIFE_TAP_MANA_PET = 32553
        };

        int32 m_manaSelfPct;
        int32 m_manaPetPct;
        int32 m_healthPct;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            m_manaSelfPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue();
            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(IMPROVED_LIFE_TAP_R1, EFFECT_0))
                m_manaSelfPct += eff->GetAmount();

            m_manaPetPct = 0;
            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(MANA_FEED_R1, EFFECT_0))
                m_manaPetPct += eff->GetAmount();

            m_healthPct = GetSpellInfo()->Effects[EFFECT_2].CalcValue();

            return true;
        }

        SpellCastResult CheckCast()
        {
            return GetCaster()->HealthAbovePct(m_healthPct)
                    ? SPELL_CAST_OK
                    : SPELL_FAILED_FIZZLE;
        }

        void HandleDummy(SpellEffIndex)
        {
            Unit* const caster = GetCaster();

            int32 const damage = caster->CountPctFromMaxHealth(m_healthPct);
            caster->ModifyHealth(-damage);

            int32 const manaSelf = damage * m_manaSelfPct / 100;
            caster->CastCustomSpell(caster, LIFE_TAP_MANA_SELF, &manaSelf, NULL, NULL, true);

            if (m_manaPetPct > 0 && caster->GetGuardianPet())
            {
                int32 const manaPet = manaSelf * m_manaPetPct / 100;
                caster->CastCustomSpell(caster, LIFE_TAP_MANA_PET, &manaPet, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_warl_life_tap()
        : SpellScriptLoader("spell_warl_life_tap")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 687, 28176 - Nether Ward (checker)
class spell_warl_nether_ward_checker : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            NETHER_WARD_TALENT   = 91713,
            SHADOW_WARD_ORIGINAL = 6229,
            SHADOW_WARD_OVERRIDE = 91711
        };

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;

            Unit const * const caster = GetCaster();
            amount = (caster && caster->HasAura(NETHER_WARD_TALENT))
                    ? SHADOW_WARD_OVERRIDE
                    : SHADOW_WARD_ORIGINAL;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_2, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS);
        }
    };

public:
    spell_warl_nether_ward_checker()
        : SpellScriptLoader("spell_warl_nether_ward_checker")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// -85099 - Pandemic
class spell_warl_pandemic : public SpellScriptLoader
{
    public:
        spell_warl_pandemic() : SpellScriptLoader("spell_warl_pandemic") { }

        class spell_warl_pandemic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_pandemic_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetActionTarget()->HealthBelowPct(25);
            }

            void HandleProc(ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                if (Aura * const aur = eventInfo.GetActionTarget()->GetAura(30108, eventInfo.GetActor()->GetGUID()))
                    aur->RefreshDuration();
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_warl_pandemic_AuraScript::CheckProc);
                OnProc += AuraProcFn(spell_warl_pandemic_AuraScript::HandleProc);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_pandemic_AuraScript();
        }
};

// 27285 - Seed of Corruption
/// Updated 4.3.4
class spell_warl_seed_of_corruption : public SpellScriptLoader
{
    public:
        spell_warl_seed_of_corruption() : SpellScriptLoader("spell_warl_seed_of_corruption") { }

        class spell_warl_seed_of_corruption_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_seed_of_corruption_SpellScript);

            void FilterTargets(std::list<WorldObject*>& targets)
            {
                if (GetExplTargetUnit())
                    targets.remove(GetExplTargetUnit());
            }

            void HandleOnHit()
            {
                Unit* caster = GetCaster();
                if (!caster)
                    return;

                if (GetSpell()->GetTriggeredBySpellInfo())
                    caster->CastSpell(GetHitUnit(), 172, true);
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_warl_seed_of_corruption_SpellScript::HandleOnHit);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warl_seed_of_corruption_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_seed_of_corruption_SpellScript();
        }
};

// -18094 - Nightfall
// 56218 - Glyph of Corruption
class spell_warl_shadow_trance_proc : public SpellScriptLoader
{
    public:
        spell_warl_shadow_trance_proc() : SpellScriptLoader("spell_warl_shadow_trance_proc") { }

        class spell_warl_shadow_trance_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_shadow_trance_proc_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_SHADOW_TRANCE))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_WARLOCK_SHADOW_TRANCE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warl_shadow_trance_proc_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_shadow_trance_proc_AuraScript();
        }
};

// 6229, 91711- Shadow Ward and Nether Ward
class spell_warl_shadow_nether_ward : public SpellScriptLoader
{
    public:
        spell_warl_shadow_nether_ward() : SpellScriptLoader("spell_warl_shadow_nether_ward") { }

        class spell_warl_shadow_nether_ward_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_shadow_nether_ward_AuraScript);

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                canBeRecalculated = false;
                if (Unit* caster = GetCaster())
                {
                    // +80.7% from sp bonus
                    amount += caster->SpellBaseDamageBonusDone(GetSpellInfo()->GetSchoolMask()) * 0.807f;
                }
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_shadow_nether_ward_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_shadow_nether_ward_AuraScript();
        }
};

// 74434 - Soul Burn
class spell_warl_soulburn : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SEARING_PAIN = 5676,
            SOULBURN_SEARING_PAIN = 79440,

            HEALTHSTONE = 6262,
            SOULBURN_HEALTHSTONE = 79437,

            DEMONIC_CIRCLE_TELEPORT = 48020,
            SOULBURN_DEMONIC_CIRCLE_TELEPORT = 79438
        };

        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            uint32 triggerSpellId;

            switch (eventInfo.GetSpellInfo()->Id)
            {
                case SEARING_PAIN:
                    triggerSpellId = SOULBURN_SEARING_PAIN;
                    break;
                case HEALTHSTONE:
                    triggerSpellId = SOULBURN_HEALTHSTONE;
                    break;
                case DEMONIC_CIRCLE_TELEPORT:
                    triggerSpellId = SOULBURN_DEMONIC_CIRCLE_TELEPORT;
                    break;
                default:
                    return;
            }

            caster->CastSpell(caster, triggerSpellId, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER);
        }
    };

public:
    spell_warl_soulburn()
        : SpellScriptLoader("spell_warl_soulburn")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 6353 - Soul Fire
class spell_warl_soul_fire : public SpellScriptLoader
{
    public:
        spell_warl_soul_fire() : SpellScriptLoader("spell_warl_soul_fire") { }

        class spell_warl_soul_fire_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_soul_fire_SpellScript);

            void HandleAfterCast()
            {
                // Item - Warlock T13 4P Bonus
                if (!GetCaster() || !GetCaster()->GetAura(105787))
                    return;
                Spell::UsedSpellMods const &mods = appliedSpellMods();
                for(std::set<Aura*>::const_iterator itr = mods.begin(); itr != mods.end(); ++itr)
                    if ((*itr)->GetId() == 74434) // Soulburn must be applied
                    {
                        GetCaster()->CastSpell(GetCaster(), 87388, true);
                        break;
                    }
            }

            void Register() override
            {
                AfterCast += SpellCastFn(spell_warl_soul_fire_SpellScript::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_soul_fire_SpellScript();
        }
};

// -30293 Soul Leech
class spell_warl_soul_leech : public SpellScriptLoader
{
    public:
        spell_warl_soul_leech() : SpellScriptLoader("spell_warl_soul_leech") { }

        class spell_warl_soul_leech_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_soul_leech_AuraScript);

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                // Cast Replenishment
                GetTarget()->CastSpell(GetTarget(), 57669, true);
                // Cast trigger spell with proper amount for both effects
                int32 bp = aurEff->GetAmount();
                GetTarget()->CastCustomSpell(GetTarget(), aurEff->GetSpellInfo()->Effects[aurEff->GetEffIndex()].TriggerSpell, &bp, &bp, NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warl_soul_leech_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL_WITH_VALUE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warl_soul_leech_AuraScript();
        }
};

// 86121 - Soul Swap
class spell_warl_soul_swap : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            CORRUPTION          = 172,
            BANE_OF_DOOM        = 603,
            BANE_OF_AGONY       = 980,
            UNSTABLE_AFFLICTION = 30108,

            SOUL_SWAP_OVERRIDE = 86211
        };

        SpellCastResult CheckCast()
        {
            bool canCast = false;
            static uint32 const checkedAuras[] = { CORRUPTION, BANE_OF_DOOM, BANE_OF_AGONY, UNSTABLE_AFFLICTION };

            Unit* const caster = GetCaster();
            Unit const * const target = GetExplTargetUnit();
            if (!caster || !target)
                return SPELL_FAILED_DONT_REPORT;

            for (uint32 i = 0; i < TC_ARRAY_SIZE(checkedAuras); ++i)
            {
                if (target->HasAura(checkedAuras[i], caster->GetGUID()))
                {
                    canCast = true;
                    break;
                }
            }

            if (!canCast)
                return SPELL_FAILED_BAD_TARGETS;
            return SPELL_CAST_OK;
        }

        void HandleAfterHit()
        {
            Unit* caster = GetCaster();
            Unit* target = GetHitUnit();
            if (caster && target)
            {
                target->CastSpell(caster, 92795, true);
                caster->CastSpell(caster, SOUL_SWAP_OVERRIDE, true, NULL, NULL, target->GetGUID());
            }
        }

        void Register()
        {
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_warl_soul_swap()
        : SpellScriptLoader("spell_warl_soul_swap")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 86211 - Soul Swap (Override)
class spell_warl_soul_swap_override : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            CORRUPTION          = 172,
            BANE_OF_DOOM        = 603,
            BANE_OF_AGONY       = 980,
            UNSTABLE_AFFLICTION = 30108,

            GLYPH_OF_SOUL_SWAP = 56226
        };

        void OnApply(AuraEffect const *, AuraEffectHandleModes)
        {
            static uint32 const checkedAuras[] = { CORRUPTION, BANE_OF_DOOM, BANE_OF_AGONY, UNSTABLE_AFFLICTION };

            Unit* const caster = GetCaster();
            Unit const * const target = GetTarget();
            if (!caster || !target)
                return;

            ObjectGuid const guid = target->GetGUID();
            bool const needRemove = !target->HasAura(GLYPH_OF_SOUL_SWAP);
            uint32 auraMask = 0;

            for (uint32 i = 0; i < TC_ARRAY_SIZE(checkedAuras); ++i)
            {
                if (!caster->HasAura(checkedAuras[i], guid))
                    continue;
                auraMask |= (1 << i);
                if (needRemove)
                    caster->RemoveAurasDueToSpell(checkedAuras[i], guid);
            }

            GetEffect(EFFECT_0)->setUserData(auraMask);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_soul_swap_override()
        : SpellScriptLoader("spell_warl_soul_swap_override")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 86213 - Soul Swap (Exhale)
class spell_warl_soul_swap_exhale : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            CORRUPTION          = 172,
            BANE_OF_DOOM        = 603,
            BANE_OF_AGONY       = 980,
            UNSTABLE_AFFLICTION = 30108,

            SOUL_SWAP_OVERRIDE = 86211
        };

        uint32 m_auraMask;

        SpellCastResult CheckCast()
        {
            AuraEffect const * const eff = GetCaster()->GetAuraEffect(SOUL_SWAP_OVERRIDE, EFFECT_0);
            if (!eff)
                return SPELL_FAILED_DONT_REPORT;
            m_auraMask = eff->userData();
            if (eff->GetCaster() == GetExplTargetUnit())
                return SPELL_FAILED_BAD_TARGETS;
            return SPELL_CAST_OK;
        }

        void HandleSoulSwapExhale(SpellEffIndex /*effIndex*/)
        {
            static uint32 const checkedAuras[] = { CORRUPTION, BANE_OF_DOOM, BANE_OF_AGONY, UNSTABLE_AFFLICTION };

            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (!caster || !target)
                return;

            for (uint32 i = 0; i < TC_ARRAY_SIZE(checkedAuras); ++i)
                if ((m_auraMask & (1 << i)) != 0)
                    caster->CastSpell(target, checkedAuras[i], true);
        }

        void HandleOnCast()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            caster->RemoveAurasDueToSpell(SOUL_SWAP_OVERRIDE);

            if (caster->HasAura(56226)) // Glyph of Soul Swap
                caster->CastSpell(caster, 94229, false); // Trigger Soul swap cooldown
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectLaunchTarget += SpellEffectFn(script_impl::HandleSoulSwapExhale, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnCast += SpellCastFn(script_impl::HandleOnCast);
        }
    };

public:
    spell_warl_soul_swap_exhale()
        : SpellScriptLoader("spell_warl_soul_swap_exhale")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 29858 - Soulshatter
/// Updated 4.3.4
class spell_warl_soulshatter : public SpellScriptLoader
{
    public:
        spell_warl_soulshatter() : SpellScriptLoader("spell_warl_soulshatter") { }

        class spell_warl_soulshatter_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_soulshatter_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_SOULSHATTER))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Unit* target = GetHitUnit())
                    if (target->CanHaveThreatList() && target->getThreatManager().getThreat(caster) > 0.0f)
                        caster->CastSpell(target, SPELL_WARLOCK_SOULSHATTER, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_soulshatter_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_soulshatter_SpellScript();
        }
};

// 79268 - Soul Harvest
class spell_warl_soul_harvest : public SpellScriptLoader
{
    enum
    {
        SPELL_SOUL_HARVEST_SHARD        = 101977
    };

    class spell_warl_soul_harvest_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_soul_harvest_AuraScript);

        void HandleDummyTick(AuraEffect const* aurEff)
        {
            if(Unit* caster = GetCaster())
                if (aurEff->GetTickNumber() % 3 == 0) // Every third tick
                    caster->CastSpell(caster, SPELL_SOUL_HARVEST_SHARD, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_warl_soul_harvest_AuraScript::HandleDummyTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_warl_soul_harvest() : SpellScriptLoader("spell_warl_soul_harvest") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_soul_harvest_AuraScript();
    }
};

// 29341 - Shadowburn
class spell_warl_shadowburn : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_SHADOWBURN            = 17877,
            SOUL_SHARD_ENERGIZE         = 95810,
        };

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            Unit const* const target = GetTarget();
            Player* const player = caster->ToPlayer();
            if (player->isHonorOrXPTarget(target))
                player->CastSpell(player, SOUL_SHARD_ENERGIZE, true);
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_warl_shadowburn()
        : SpellScriptLoader("spell_warl_shadowburn")
    {
    }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

// 54049 - Shadow Bite - Updated to 4.3.4
class spell_warl_shadow_bite : public SpellScriptLoader
{
    public:
        spell_warl_shadow_bite() : SpellScriptLoader("spell_warl_shadow_bite") { }

        class spell_warl_shadow_bite_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_shadow_bite_SpellScript);

            void HandleHit(SpellEffIndex /*effIndex*/)
            {
                if (GetCaster()->IsPet() && GetCaster()->GetOwner())
                {
                    int32 damage = GetHitDamage();
                    if (uint32 count = GetHitUnit()->GetDoTsByCaster(GetCaster()->GetOwnerGUID()))
                    {
                        AddPct(damage, GetSpellInfo()->Effects[EFFECT_2].BasePoints * count);
                        SetHitDamage(damage);
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_shadow_bite_SpellScript::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warl_shadow_bite_SpellScript();
        }
};

// 20707 - Soulstone - Updated to 4.3.4
class spell_warl_soulstone : public SpellScriptLoader
{
    public:
        spell_warl_soulstone() : SpellScriptLoader("spell_warl_soulstone") { }

        class spell_warl_soulstone_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warl_soulstone_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_SOULSTONE_RESSURECTION))
                    return false;

                return true;
            }

            void HandleApply(SpellEffIndex /*effIndex*/)
            {
                if (Unit* const target = GetHitUnit())
                {
                    // If target is dead we just ressurect them without applying Soulstone aura
                    if (target->isDead())
                    {
                        target->CastSpell(target, SPELL_WARLOCK_SOULSTONE_RESSURECTION, true, NULL, NULL, GetCaster() ? GetCaster()->GetGUID() : ObjectGuid::Empty);
                        PreventHitAura();
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warl_soulstone_SpellScript::HandleApply, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warl_soulstone_SpellScript();
        }
};

// 30108, 34438, 34439, 35183 - Unstable Affliction
/// Updated 4.3.4
class spell_warl_unstable_affliction : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Validate(SpellInfo const *)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_WARLOCK_UNSTABLE_AFFLICTION_DISPEL))
                return false;
            return true;
        }

        void HandleDispel(DispelInfo* dispelInfo)
        {
            Unit* const caster = GetCaster();
            Unit const * const target = GetUnitOwner();
            if (!caster || !target)
                return;

            if (AuraEffect const* aurEff = GetEffect(EFFECT_1))
            {
                // backfire damage and silence
                int32 damage = aurEff->GetAmount() * 9;
                caster->CastCustomSpell(dispelInfo->GetDispeller(), SPELL_WARLOCK_UNSTABLE_AFFLICTION_DISPEL, &damage, NULL, NULL, true, NULL, aurEff);
            }
        }

        void Register()
        {
            AfterDispel += AuraDispelFn(script_impl::HandleDispel);
        }
    };

    public:
        spell_warl_unstable_affliction()
            : SpellScriptLoader("spell_warl_unstable_affliction")
        { }

        AuraScript* GetAuraScript() const
        {
            return new script_impl;
        }
};

//Dreadsteed - 23161
class spell_warl_summon_dreadsteed : public SpellScriptLoader
{
public:
    spell_warl_summon_dreadsteed() : SpellScriptLoader("spell_warl_summon_dreadsteed") { }

    class spell_warl_summon_dreadsteed_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_warl_summon_dreadsteed_SpellScript);

        void HandleAfterCast()
        {
            enum
            {
                WARLOCK_SUMMON_NIGHMARE_VISUAL  = 31725,
            };

            GetCaster()->CastSpell(GetCaster(), WARLOCK_SUMMON_NIGHMARE_VISUAL, true);
        }

        void Register()
        {
            AfterCast += SpellCastFn(spell_warl_summon_dreadsteed_SpellScript::HandleAfterCast);
        }

    };

    SpellScript* GetSpellScript() const
    {
        return new spell_warl_summon_dreadsteed_SpellScript();
    }
};

class spell_warl_pet_damage_spells : public SpellScriptLoader
{
public:
    spell_warl_pet_damage_spells() : SpellScriptLoader("spell_warl_pet_damage_spells") { }

    class spell_warl_pet_damage_spells_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_warl_pet_damage_spells_SpellScript);

        void HandleHit(SpellEffIndex /*effIndex*/)
        {
            if (Unit* owner = GetCaster()->GetOwner())
            {
                float coeff = 1.0f;
                switch (GetSpellInfo()->Id)
                {
                        // Firebolt
                    case 3110:
                        coeff = 0.657f;
                        break;
                        // Shadow bite
                    case 54049:
                        coeff = 1.228f;
                        break;
                        // Whiplash
                    case 6360:
                        coeff = 0.85f;
                        break;
                        // Lash of pain
                    case 7814:
                        coeff = 0.612f;
                        break;
                        // Torment
                    case 3716:
                        coeff = 0.512f;
                        break;
                }
                int32 baseDamage = GetEffectValue() + (coeff * owner->SpellBaseDamageBonusDone(GetSpellInfo()->GetSchoolMask()) * 0.5f);
                SetEffectValue(baseDamage);
            }
        }

        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_warl_pet_damage_spells_SpellScript::HandleHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_warl_pet_damage_spells_SpellScript();
    }
};

class spell_warl_pet_healing_spells : public SpellScriptLoader
{
public:
    spell_warl_pet_healing_spells() : SpellScriptLoader("spell_warl_pet_healing_spells") { }

    class spell_warl_pet_healing_spells_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_warl_pet_healing_spells_SpellScript);

        void HandleHit(SpellEffIndex /*effIndex*/)
        {
            if (Unit* owner = GetCaster()->GetOwner())
            {
                float coeff = 1.0f;
                switch (GetSpellInfo()->Id)
                {
                    case 19658: // Devour Magic
                        coeff = 0.5;
                        break;
                }
                int32 baseDamage = GetEffectValue() + (coeff * owner->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask()) * 0.3f);
                SetEffectValue(baseDamage);
            }
        }

        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(spell_warl_pet_healing_spells_SpellScript::HandleHit, EFFECT_0, SPELL_EFFECT_HEAL);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_warl_pet_healing_spells_SpellScript();
    }
};

// -7235 - Shadow Ward
// -91711 - Nether Ward
class spell_warl_wards : public SpellScriptLoader
{
    public:
        spell_warl_wards() : SpellScriptLoader("spell_warl_wards") { }

        class spell_warl_wards_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warl_wards_AuraScript);

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                canBeRecalculated = false;
                if (Unit* caster = GetCaster())
                {
                    // +80.70% from sp bonus
                    float bonus = 0.807f;

                    bonus *= caster->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask());
                    bonus *= caster->CalculateLevelPenalty(GetSpellInfo());

                    amount += int32(bonus);
                }
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();
                if (!caster || !target)
                    return;

                if (AuraEffect* talent = caster->GetDummyAuraEffect(SPELLFAMILY_WARLOCK, 1985, EFFECT_0))
                {
                    uint32 spellId = 0;
                    switch (dmgInfo.GetSchoolMask())
                    {
                        case SPELL_SCHOOL_MASK_HOLY:
                            spellId = 54370;
                            break;
                        case SPELL_SCHOOL_MASK_FIRE:
                            spellId = 54371;
                            break;
                        case SPELL_SCHOOL_MASK_FROST:
                            spellId = 54372;
                            break;
                        case SPELL_SCHOOL_MASK_ARCANE:
                            spellId = 54373;
                            break;
                        case SPELL_SCHOOL_MASK_SHADOW:
                            spellId = 54374;
                            break;
                        case SPELL_SCHOOL_MASK_NATURE:
                            spellId = 54375;
                            break;
                    }
                    if (spellId)
                    {
                        int32 bp0 = -talent->GetAmount();
                        target->CastCustomSpell(target, spellId, &bp0, NULL, NULL, true);
                    }
                }
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_wards_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                OnEffectAbsorb += AuraEffectAbsorbFn(spell_warl_wards_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warl_wards_AuraScript();
        }
};

/*PET SCALING*/
class spell_warl_pet_scaling_01 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_01() : SpellScriptLoader("spell_warl_pet_scaling_01") { }

    class spell_warl_pet_scaling_01_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_01_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void ApplyEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                pet->SetHealth(pet->GetMaxHealth());
        }

        void RemoveEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                _tempHealth = pet->GetHealth();
        }

        void CalculateMaxHealthAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                        amount += owner->ToPlayer()->GetHealthBonusFromStamina() * 0.75f;
        }

        void CalculateAttackPowerAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        int32 fire = int32(owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_POS + SPELL_SCHOOL_FIRE))
                            - owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_NEG + SPELL_SCHOOL_FIRE);
                        int32 shadow = int32(owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_POS + SPELL_SCHOOL_SHADOW))
                            - owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_NEG + SPELL_SCHOOL_SHADOW);
                        int32 maximum = (fire > shadow) ? fire : shadow;
                        if (maximum < 0)
                            maximum = 0;
                        float bonusAP = maximum * 0.57f;
                        amount += bonusAP;
                        // Glyph of felguard
                        if (pet->GetEntry() == ENTRY_FELGUARD)
                        {
                            if (AuraEffect* ect = owner->GetAuraEffect(56246, EFFECT_0))
                            {
                                float base_attPower = pet->GetModifierValue(UNIT_MOD_ATTACK_POWER_POS, BASE_VALUE) * pet->GetModifierValue(UNIT_MOD_ATTACK_POWER_POS, BASE_PCT);
                                amount += CalculatePct(amount + base_attPower, ect->GetAmount());
                            }
                        }
                    }
        }

        void CalculateDamageDoneAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        //the damage bonus used for pets is either fire or shadow damage, whatever is higher
                        int32 fire = int32(owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_POS + SPELL_SCHOOL_FIRE))
                            - owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_NEG + SPELL_SCHOOL_FIRE);
                        int32 shadow = int32(owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_POS + SPELL_SCHOOL_SHADOW))
                            - owner->GetUInt32Value(PLAYER_FIELD_MOD_DAMAGE_DONE_NEG + SPELL_SCHOOL_SHADOW);
                        int32 maximum = (fire > shadow) ? fire : shadow;
                        float bonusDamage = 0.0f;
                        if (maximum > 0)
                            bonusDamage = maximum * 0.15f;
                        amount += bonusDamage;
                    }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_warl_pet_scaling_01_AuraScript::RemoveEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            AfterEffectApply += AuraEffectApplyFn(spell_warl_pet_scaling_01_AuraScript::ApplyEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_01_AuraScript::CalculateMaxHealthAmount, EFFECT_0, SPELL_AURA_MOD_MAX_HEALTH);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_01_AuraScript::CalculateAttackPowerAmount, EFFECT_1, SPELL_AURA_MOD_ATTACK_POWER);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_01_AuraScript::CalculateDamageDoneAmount, EFFECT_2, SPELL_AURA_MOD_DAMAGE_DONE);
        }

    private:
        uint32 _tempHealth;
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_01_AuraScript();
    }
};

class spell_warl_pet_scaling_02 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_02() : SpellScriptLoader("spell_warl_pet_scaling_02") { }

    class spell_warl_pet_scaling_02_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_02_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            _tempMana = 0;
            return true;
        }

        void ApplyEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (_tempMana)
                    pet->SetPower(POWER_MANA, _tempMana);
        }

        void RemoveEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                _tempMana = pet->GetPower(POWER_MANA);
        }

        void CalculateEnergyAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        float multiplicator = 15.0f;

                        ownerBonus = CalculatePct(owner->GetStat(STAT_INTELLECT), 30);
                        switch (pet->ToCreature()->GetEntry())
                        {
                        case ENTRY_IMP:
                            multiplicator = 4.95f;
                            break;
                        case ENTRY_VOIDWALKER:
                        case ENTRY_SUCCUBUS:
                        case ENTRY_FELHUNTER:
                        case ENTRY_FELGUARD:
                            multiplicator = 11.5f;
                            break;
                        default:
                            multiplicator = 15.0f;
                            break;
                        }
                        amount += int32(ownerBonus * multiplicator);
                    }
        }

        void CalculateArmorAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetArmor(), 35);
                        amount += ownerBonus;
                    }
        }

        void CalculateFireResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_FIRE), 40);
                        amount += ownerBonus;
                    }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_warl_pet_scaling_02_AuraScript::RemoveEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            AfterEffectApply += AuraEffectApplyFn(spell_warl_pet_scaling_02_AuraScript::ApplyEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_02_AuraScript::CalculateEnergyAmount, EFFECT_0, SPELL_AURA_MOD_INCREASE_ENERGY);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_02_AuraScript::CalculateArmorAmount, EFFECT_1, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_02_AuraScript::CalculateFireResistanceAmount, EFFECT_2, SPELL_AURA_MOD_RESISTANCE);
        }

    private:
        uint32 _tempMana;
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_02_AuraScript();
    }
};


class spell_warl_pet_scaling_03 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_03() : SpellScriptLoader("spell_warl_pet_scaling_03") { }

    class spell_warl_pet_scaling_03_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_03_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateFrostResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_FROST), 40);
                        amount += ownerBonus;
                    }
        }

        void CalculateArcaneResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_ARCANE), 40);
                        amount += ownerBonus;
                    }
        }

        void CalculateNatureResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_NATURE), 40);
                        amount += ownerBonus;
                    }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_03_AuraScript::CalculateFrostResistanceAmount, EFFECT_0, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_03_AuraScript::CalculateArcaneResistanceAmount, EFFECT_1, SPELL_AURA_MOD_RESISTANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_03_AuraScript::CalculateNatureResistanceAmount, EFFECT_2, SPELL_AURA_MOD_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_03_AuraScript();
    }
};



class spell_warl_pet_scaling_04 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_04() : SpellScriptLoader("spell_warl_pet_scaling_04") { }

    class spell_warl_pet_scaling_04_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_04_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateShadowResistanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                    {
                        float ownerBonus = 0.0f;
                        ownerBonus = CalculatePct(owner->GetResistance(SPELL_SCHOOL_SHADOW), 40);
                        amount += ownerBonus;
                    }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_04_AuraScript::CalculateShadowResistanceAmount, EFFECT_0, SPELL_AURA_MOD_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_04_AuraScript();
    }
};

class spell_warl_pet_scaling_05 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_05() : SpellScriptLoader("spell_warl_pet_scaling_05") { }

    class spell_warl_pet_scaling_05_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_05_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountMeleeHit(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float HitMelee = 0.0f;
                HitMelee += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_HIT_CHANCE);
                HitMelee += owner->GetRatingBonusValue(CR_HIT_SPELL);
                amount += int32(HitMelee);
            }
        }

        void CalculateAmountSpellHit(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float HitSpell = 0.0f;
                HitSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_HIT_CHANCE);
                HitSpell += owner->GetRatingBonusValue(CR_HIT_SPELL);
                amount += int32(HitSpell);
            }
        }

        void CalculateAmountExpertise(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float Expertise = 0.0f;
                Expertise += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_HIT_CHANCE);
                Expertise += owner->GetRatingBonusValue(CR_HIT_SPELL);
                amount += int32(Expertise);
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_05_AuraScript::CalculateAmountMeleeHit, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_05_AuraScript::CalculateAmountSpellHit, EFFECT_1, SPELL_AURA_MOD_SPELL_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_05_AuraScript::CalculateAmountExpertise, EFFECT_2, SPELL_AURA_MOD_EXPERTISE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_05_AuraScript();
    }
};

class spell_warl_pet_scaling_06 : public SpellScriptLoader
{
public:
    spell_warl_pet_scaling_06() : SpellScriptLoader("spell_warl_pet_scaling_06") { }

    class spell_warl_pet_scaling_06_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_scaling_06_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateCritAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
                amount = int32(owner->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + SPELL_SCHOOL_SHADOW));
        }

        void CalculateHasteAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
                amount = 100.0f - owner->GetFloatValue(UNIT_MOD_CAST_SPEED) * 100.0f;
        }

        void CalculateSpellpenAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
                amount = owner->GetInt32Value(PLAYER_FIELD_MOD_TARGET_RESISTANCE);
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_06_AuraScript::CalculateCritAmount, EFFECT_0, SPELL_AURA_MOD_CRIT_PCT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_06_AuraScript::CalculateHasteAmount, EFFECT_1, SPELL_AURA_MELEE_SLOW);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_scaling_06_AuraScript::CalculateSpellpenAmount, EFFECT_2, SPELL_AURA_MOD_TARGET_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_scaling_06_AuraScript();
    }
};

class spell_warl_pet_passive : public SpellScriptLoader
{
public:
    spell_warl_pet_passive() : SpellScriptLoader("spell_warl_pet_passive") { }

    class spell_warl_pet_passive_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_passive_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountCritSpell(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float CritSpell = 0.0f;
                CritSpell += owner->GetSpellCritFromIntellect();
                CritSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_CRIT_CHANCE);
                CritSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_CRIT_PCT);
                CritSpell += owner->GetRatingBonusValue(CR_CRIT_SPELL);
                if (AuraApplication* improvedDemonicTacticsApp = owner->GetAuraApplicationOfRankedSpell(54347))
                    if (Aura* improvedDemonicTactics = improvedDemonicTacticsApp->GetBase())
                        if (AuraEffect* improvedDemonicTacticsEffect = improvedDemonicTactics->GetEffect(EFFECT_0))
                            amount += CalculatePct(CritSpell, improvedDemonicTacticsEffect->GetAmount());
            }
        }

        void CalculateAmountCritMelee(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                float CritMelee = 0.0f;
                CritMelee += owner->GetMeleeCritFromAgility();
                CritMelee += owner->GetTotalAuraModifier(SPELL_AURA_MOD_WEAPON_CRIT_PERCENT);
                CritMelee += owner->GetTotalAuraModifier(SPELL_AURA_MOD_CRIT_PCT);
                CritMelee += owner->GetRatingBonusValue(CR_CRIT_MELEE);
                if (AuraApplication* improvedDemonicTacticsApp = owner->GetAuraApplicationOfRankedSpell(54347))
                    if (Aura* improvedDemonicTactics = improvedDemonicTacticsApp->GetBase())
                        if (AuraEffect* improvedDemonicTacticsEffect = improvedDemonicTactics->GetEffect(EFFECT_0))
                            amount += CalculatePct(CritMelee, improvedDemonicTacticsEffect->GetAmount());
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_passive_AuraScript::CalculateAmountCritSpell, EFFECT_0, SPELL_AURA_MOD_SPELL_CRIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_passive_AuraScript::CalculateAmountCritMelee, EFFECT_1, SPELL_AURA_MOD_WEAPON_CRIT_PERCENT);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_passive_AuraScript();
    }
};

class spell_warl_pet_passive_damage_done : public SpellScriptLoader
{
public:
    spell_warl_pet_passive_damage_done() : SpellScriptLoader("spell_warl_pet_passive_damage_done") { }

    class spell_warl_pet_passive_damage_done_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_passive_damage_done_AuraScript);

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
            if (GetCaster()->GetOwner()->ToPlayer())
            {
                switch (GetCaster()->GetEntry())
                {
                case ENTRY_VOIDWALKER:
                    amount += -16;
                    break;
                case ENTRY_SUCCUBUS:
                case ENTRY_FELGUARD:
                    amount += 5;
                    break;
                }
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_passive_damage_done_AuraScript::CalculateAmountDamageDone, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_passive_damage_done_AuraScript::CalculateAmountDamageDone, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_passive_damage_done_AuraScript();
    }
};

class spell_warl_pet_passive_voidwalker : public SpellScriptLoader
{
public:
    spell_warl_pet_passive_voidwalker() : SpellScriptLoader("spell_warl_pet_passive_voidwalker") { }

    class spell_warl_pet_passive_voidwalker_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warl_pet_passive_voidwalker_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (pet->IsPet())
                    if (Unit* owner = pet->ToPet()->GetOwner())
                        if (AuraEffect* ect = owner->GetAuraEffect(SPELL_WARLOCK_GLYPH_OF_VOIDWALKER, EFFECT_0))
                            amount += ect->GetAmount();
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warl_pet_passive_voidwalker_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warl_pet_passive_voidwalker_AuraScript();
    }
};
/*END PET SCALING*/


void AddSC_warlock_spell_scripts()
{
    new spell_warl_aftermath();
    new spell_warl_bane_of_doom();
    new spell_warl_bane_of_havoc();
    new spell_warl_banish();
    new spell_warl_burning_embers();
    new spell_warl_conflagrate();
    new spell_warl_cremation();
    new spell_warl_curse_of_the_elements();
    new spell_warl_curse_of_guldan();
    new spell_warl_curse_of_weakness();
    new spell_warl_dark_intent();
    new spell_warl_demonic_circle_summon();
    new spell_warl_demonic_circle_teleport();
    new spell_warl_demonic_empowerment();
    new spell_warl_demonic_rebirth_checker();
    new spell_warl_demon_soul();
    new spell_warl_drain_soul();
    new spell_warl_drain_life();
    new spell_warl_everlasting_affliction();
    new spell_warl_fear();
    new spell_warl_fel_flame();
    new spell_warl_fel_synergy();
    new spell_warl_glyph_of_shadowflame();
    new spell_warl_haunt();
    new spell_warl_health_funnel();
    new spell_warl_impending_doom();
    new spell_warl_imp_firebolt();
    new spell_warl_improved_soul_fire();
    new spell_warl_life_tap();
    new spell_warl_nether_ward_checker();
    new spell_warl_pandemic();
    new spell_warl_seed_of_corruption();
    new spell_warl_shadow_trance_proc();
    new spell_warl_shadow_nether_ward();
    new spell_warl_soulburn();
    new spell_warl_soul_fire();
    new spell_warl_soul_leech();
    new spell_warl_soul_swap();
    new spell_warl_soul_swap_override();
    new spell_warl_soul_swap_exhale();
    new spell_warl_soulshatter();
    new spell_warl_soul_harvest();
    new spell_warl_shadowburn();
    new spell_warl_shadow_bite();
    new spell_warl_soulstone();
    new spell_warl_unstable_affliction();
    new spell_warl_summon_dreadsteed();
    new spell_warl_pet_damage_spells();
    new spell_warl_wards();
    new spell_warl_pet_scaling_01();
    new spell_warl_pet_scaling_02();
    new spell_warl_pet_scaling_03();
    new spell_warl_pet_scaling_04();
    new spell_warl_pet_scaling_05();
    new spell_warl_pet_scaling_06();
    new spell_warl_pet_passive();
    new spell_warl_pet_passive_damage_done();
    new spell_warl_pet_passive_voidwalker();
    new spell_warl_soul_link();
    new spell_warl_seed_of_corruption_aura();
    new spell_warl_pet_healing_spells();
}
