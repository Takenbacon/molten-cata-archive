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
 * Scripts for spells with SPELLFAMILY_SHAMAN and SPELLFAMILY_GENERIC spells used by shaman players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_sha_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "GridNotifiers.h"
#include "Unit.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "ObjectVisitors.hpp"

enum ShamanSpells
{
    SPELL_HUNTER_INSANITY                       = 95809,
    SPELL_MAGE_TEMPORAL_DISPLACEMENT            = 80354,
    SPELL_SHAMAN_ANCESTRAL_AWAKENING            = 52759,
    SPELL_SHAMAN_ANCESTRAL_AWAKENING_PROC       = 52752,
    SPELL_SHAMAN_BIND_SIGHT                     = 6277,
    SPELL_SHAMAN_EARTH_SHIELD_HEAL              = 379,
    SPELL_SHAMAN_ELEMENTAL_MASTERY              = 16166,
    SPELL_SHAMAN_EXHAUSTION                     = 57723,
    SPELL_SHAMAN_FIRE_ELEMENTAL_TOTEM           = 2894,
    SPELL_SHAMAN_FIRE_NOVA_TRIGGERED_R1         = 8349,
    SPELL_SHAMAN_FLAME_SHOCK                    = 8050,
    SPELL_SHAMAN_FOCUSED_INSIGHT                = 77800,
    SPELL_SHAMAN_GLYPH_OF_EARTH_SHIELD          = 63279,
    SPELL_SHAMAN_GLYPH_OF_HEALING_STREAM_TOTEM  = 55456,
    SPELL_SHAMAN_GLYPH_OF_HEALING_WAVE          = 55533,
    SPELL_SHAMAN_GLYPH_OF_MANA_TIDE             = 55441,
    SPELL_SHAMAN_GLYPH_OF_THUNDERSTORM          = 62132,
    SPELL_SHAMAN_ITEM_T12_ELEMENTAL_4P          = 99206,
    SPELL_SHAMAN_ITEM_T12_ELEMENTAL_4P_BONUS    = 99207,
    SPELL_SHAMAN_LAVA_BURST                     = 51505,
    SPELL_SHAMAN_LAVA_FLOWS_R1                  = 51480,
    SPELL_SHAMAN_LAVA_FLOWS_TRIGGERED_R1        = 65264,
    SPELL_SHAMAN_LAVA_SURGE                     = 77762,
    SPELL_SHAMAN_LIGHTNING_SHIELD               = 324,
    SPELL_SHAMAN_NATURE_GUARDIAN                = 31616,
    SPELL_SHAMAN_SATED                          = 57724,
    SPELL_SHAMAN_STORM_EARTH_AND_FIRE           = 51483,
    SPELL_SHAMAN_TELLURIC_CURRENTS              = 82987,
    SPELL_SHAMAN_TOTEM_EARTHBIND_EARTHGRAB      = 64695,
    SPELL_SHAMAN_TOTEM_EARTHBIND_TOTEM          = 6474,
    SPELL_SHAMAN_TOTEM_EARTHEN_POWER            = 59566,
    SPELL_SHAMAN_TOTEM_HEALING_STREAM_HEAL      = 52042,
    SHAMAN_SPELL_UNLEASH_ELEMENTS               = 73680,
    SPELL_SHAMAN_TIDAL_WAVES                    = 53390
};

enum ShamanSpellIcons
{
    SHAMAN_ICON_ID_SOOTHING_RAIN                = 2011,
    SHAMAN_ICON_ID_SHAMAN_LAVA_FLOW             = 3087
};

// -51556 - Ancestral Awakening
class spell_sha_ancestral_awakening : public SpellScriptLoader
{
    public:
        spell_sha_ancestral_awakening() : SpellScriptLoader("spell_sha_ancestral_awakening") { }

        class spell_sha_ancestral_awakening_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_ancestral_awakening_AuraScript);

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 heal = int32(CalculatePct(eventInfo.GetHealInfo()->GetHeal(), aurEff->GetAmount()));

                GetTarget()->CastCustomSpell(SPELL_SHAMAN_ANCESTRAL_AWAKENING, SPELLVALUE_BASE_POINT0, heal, (Unit*)NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_ancestral_awakening_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_ancestral_awakening_AuraScript();
        }
};

// 52759 - Ancestral Awakening
/// Updated 4.3.4
class spell_sha_ancestral_awakening_proc : public SpellScriptLoader
{
    public:
        spell_sha_ancestral_awakening_proc() : SpellScriptLoader("spell_sha_ancestral_awakening_proc") { }

        class spell_sha_ancestral_awakening_proc_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_ancestral_awakening_proc_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_ANCESTRAL_AWAKENING_PROC))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                int32 damage = GetEffectValue();
                if (GetCaster() && GetHitUnit())
                    GetCaster()->CastCustomSpell(GetHitUnit(), SPELL_SHAMAN_ANCESTRAL_AWAKENING_PROC, &damage, NULL, NULL, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_ancestral_awakening_proc_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_ancestral_awakening_proc_SpellScript();
        }
};

// -77829 - Ancestral Resolve
class spell_sha_ancestral_resolve : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        uint32 absorbPct;

        bool Load()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return false;
            absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue(caster);
            return true;
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            // set absorbtion amount to unlimited
            amount = -1;
        }

        void Absorb(AuraEffect *, DamageInfo &dmgInfo, uint32& absorbAmount)
        {
            // reduces all damage taken while casting spells
            if (GetTarget()->IsNonMeleeSpellCasted(false))
                absorbAmount = CalculatePct(dmgInfo.GetDamage(), absorbPct);
        }

        void Register()
        {
             DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
             OnEffectAbsorb += AuraEffectAbsorbFn(script_impl::Absorb, EFFECT_0);
        }
    };

public:
    spell_sha_ancestral_resolve()
        : SpellScriptLoader("spell_sha_ancestral_resolve")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 2825 - Bloodlust
/// Updated 4.3.4
class spell_sha_bloodlust : public SpellScriptLoader
{
    public:
        spell_sha_bloodlust() : SpellScriptLoader("spell_sha_bloodlust") { }

        class spell_sha_bloodlust_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_bloodlust_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_SATED))
                    return false;
                return true;
            }

            void RemoveInvalidTargets(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_SHAMAN_SATED));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_HUNTER_INSANITY));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_MAGE_TEMPORAL_DISPLACEMENT));
            }

            void ApplyDebuff()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SHAMAN_SATED, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_bloodlust_SpellScript::RemoveInvalidTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_RAID);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_bloodlust_SpellScript::RemoveInvalidTargets, EFFECT_1, TARGET_UNIT_CASTER_AREA_RAID);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_bloodlust_SpellScript::RemoveInvalidTargets, EFFECT_2, TARGET_UNIT_CASTER_AREA_RAID);
                AfterHit += SpellHitFn(spell_sha_bloodlust_SpellScript::ApplyDebuff);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_bloodlust_SpellScript();
        }
};

// 1064 - Chain Heal
/// Updated 4.3.4
class spell_sha_chain_heal : public SpellScriptLoader
{
    public:
        spell_sha_chain_heal() : SpellScriptLoader("spell_sha_chain_heal") { }

        class spell_sha_chain_heal_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_chain_heal_SpellScript);

            bool Load()
            {
                firstHeal = true;
                riptide = false;
                amount = 0;
                return true;
            }

            void HandleHeal(SpellEffIndex /*effIndex*/)
            {
                if (firstHeal)
                {
                    // Check if the target has Riptide
                    if (AuraEffect* aurEff = GetHitUnit()->GetAuraEffect(SPELL_AURA_PERIODIC_HEAL, SPELLFAMILY_SHAMAN, 0, 0, 0x10, GetCaster()->GetGUID()))
                    {
                        riptide = true;
                        amount = aurEff->GetSpellInfo()->Effects[EFFECT_2].CalcValue();
                        // Consume it (Unless caster has Restoration T12 4P)
                        if (!GetCaster()->HasAura(99195))
                            GetHitUnit()->RemoveAura(aurEff->GetBase());
                    }
                    firstHeal = false;
                }
                // Riptide increases the Chain Heal effect by 25%
                if (riptide)
                {
                    uint32 bonus = CalculatePct(GetHitHeal(), amount);
                    SetHitHeal(GetHitHeal() + bonus);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_chain_heal_SpellScript::HandleHeal, EFFECT_0, SPELL_EFFECT_HEAL);
            }

            bool firstHeal;
            bool riptide;
            uint32 amount;
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_chain_heal_SpellScript();
        }
};

// -974 - Earth Shield
class spell_sha_earth_shield : public SpellScriptLoader
{
    public:
        spell_sha_earth_shield() : SpellScriptLoader("spell_sha_earth_shield") { }

        class spell_sha_earth_shield_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_earth_shield_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_EARTH_SHIELD_HEAL))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_GLYPH_OF_EARTH_SHIELD))
                    return false;
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool & /*canBeRecalculated*/)
            {
                if (Unit* caster = GetCaster())
                {
                    amount += floor(0.152f * caster->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask()) + 0.5f);

                    // Glyph of Earth Shield
                    //! WORKAROUND
                    //! this glyph is a proc
                    if (AuraEffect* glyph = caster->GetAuraEffect(SPELL_SHAMAN_GLYPH_OF_EARTH_SHIELD, EFFECT_0))
                        AddPct(amount, glyph->GetAmount());
                }
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                if (Player * player = GetTarget()->ToPlayer())
                {
                    if (player->HasSpellCooldown(SPELL_SHAMAN_EARTH_SHIELD_HEAL))
                        return false;
                }
                else if (GetTarget()->GetTypeId() == TYPEID_UNIT)
                {
                    if (GetTarget()->ToCreature()->HasSpellCooldown(SPELL_SHAMAN_EARTH_SHIELD_HEAL))
                        return false;
                }
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                //! HACK due to currenct proc system implementation
                if (Player* player = GetTarget()->ToPlayer())
                    if (player->HasSpellCooldown(SPELL_SHAMAN_EARTH_SHIELD_HEAL))
                        return;

                GetTarget()->CastCustomSpell(SPELL_SHAMAN_EARTH_SHIELD_HEAL, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetTarget(), true, NULL, aurEff, GetCasterGUID());

                if (Player* player = GetTarget()->ToPlayer())
                    player->AddSpellCooldown(SPELL_SHAMAN_EARTH_SHIELD_HEAL, 0, 3 * IN_MILLISECONDS);
                else if (GetTarget()->GetTypeId() == TYPEID_UNIT)
                    GetTarget()->ToCreature()->_AddCreatureSpellCooldown(SPELL_SHAMAN_EARTH_SHIELD_HEAL, time(NULL) + 3);
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_sha_earth_shield_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectProc += AuraEffectProcFn(spell_sha_earth_shield_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
                DoCheckProc += AuraCheckProcFn(spell_sha_earth_shield_AuraScript::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_sha_earth_shield_AuraScript();
        }
};

// 6474 - Earthbind Totem - Fix Talent:Earthen Power, Earth's Grasp
/// Updated 4.3.4
class spell_sha_earthbind_totem : public SpellScriptLoader
{
    public:
        spell_sha_earthbind_totem() : SpellScriptLoader("spell_sha_earthbind_totem") { }

        class spell_sha_earthbind_totem_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_earthbind_totem_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_TOTEM_EARTHBIND_TOTEM) || !sSpellMgr->GetSpellInfo(SPELL_SHAMAN_TOTEM_EARTHEN_POWER))
                    return false;
                return true;
            }

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (!GetCaster())
                    return;
                if (Player* owner = GetCaster()->GetCharmerOrOwnerPlayerOrPlayerItself())
                    if (AuraEffect* aur = owner->GetDummyAuraEffect(SPELLFAMILY_SHAMAN, 2289, 0))
                        if (roll_chance_i(aur->GetBaseAmount()))
                            GetTarget()->CastSpell((Unit*)NULL, SPELL_SHAMAN_TOTEM_EARTHEN_POWER, true);
            }

            void Apply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (!GetCaster())
                    return;
                Player* owner = GetCaster()->GetCharmerOrOwnerPlayerOrPlayerItself();
                if (!owner)
                    return;
                // Earth's Grasp
                if (AuraEffect* aurEff = owner->GetAuraEffectOfRankedSpell(SPELL_SHAMAN_STORM_EARTH_AND_FIRE, EFFECT_1))
                {
                    if (roll_chance_i(aurEff->GetAmount()))
                        GetCaster()->CastSpell(GetCaster(), SPELL_SHAMAN_TOTEM_EARTHBIND_EARTHGRAB, false);
                }
            }

            void Register()
            {
                 OnEffectPeriodic += AuraEffectPeriodicFn(spell_sha_earthbind_totem_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
                 OnEffectApply += AuraEffectApplyFn(spell_sha_earthbind_totem_AuraScript::Apply, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_sha_earthbind_totem_AuraScript();
        }
};

class EarthenPowerTargetSelector
{
    public:
        EarthenPowerTargetSelector() { }

        bool operator() (WorldObject* target)
        {
            if (!target->ToUnit())
                return true;

            if (!target->ToUnit()->HasAuraWithMechanic(1 << MECHANIC_SNARE))
                return true;

            return false;
        }
};

// 59566 - Earthen Power
class spell_sha_earthen_power : public SpellScriptLoader
{
    public:
        spell_sha_earthen_power() : SpellScriptLoader("spell_sha_earthen_power") { }

        class spell_sha_earthen_power_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_earthen_power_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(EarthenPowerTargetSelector());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_earthen_power_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_earthen_power_SpellScript();
        }
};

// 86185 Feedback
class spell_sha_feedback : public SpellScriptLoader
{
    public:
        spell_sha_feedback() : SpellScriptLoader("spell_sha_feedback") { }

        class spell_sha_feedback_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_feedback_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_ELEMENTAL_MASTERY))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                if (Player* target = GetTarget()->ToPlayer())
                    target->ReduceSpellCooldown(SPELL_SHAMAN_ELEMENTAL_MASTERY, -aurEff->GetBaseAmount());
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_feedback_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_feedback_AuraScript();
        }
};

// 1535 Fire Nova
/// Updated 4.3.4
class spell_sha_fire_nova : public SpellScriptLoader
{
    public:
        spell_sha_fire_nova() : SpellScriptLoader("spell_sha_fire_nova") { }

        class spell_sha_fire_nova_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_fire_nova_SpellScript);

            void FilterTargets(std::list<WorldObject*>& unitList)
            {
                for (std::list<WorldObject*>::const_iterator itr = unitList.begin(); itr != unitList.end();)
                {
                    WorldObject* temp = (*itr);
                    itr++;
                    if (!temp->ToUnit() || !temp->ToUnit()->HasAura(SPELL_SHAMAN_FLAME_SHOCK, GetCaster()->GetGUID()))
                        unitList.remove(temp);
                }
            }

            SpellCastResult CheckCast()
            {
                std::list<Unit*> targets;
                Trinity::AnyUnfriendlyUnitInObjectRangeCheck u_check(GetCaster(), GetCaster(), 100.0f);
                Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(GetCaster(), targets, u_check);
                Trinity::VisitAllNearbyObjects(GetCaster(), 100.0f, searcher);
                for (std::list<Unit*>::const_iterator itr = targets.begin(); itr != targets.end();)
                {
                    Unit* temp = (*itr);
                    itr++;
                    if (!temp->HasAura(SPELL_SHAMAN_FLAME_SHOCK, GetCaster()->GetGUID()))
                        targets.remove(temp);
                }
                if (!targets.size())
                {
                    SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_FLAME_SHOCK_NOT_ACTIVE);
                    return SPELL_FAILED_CUSTOM_ERROR;
                }
                return SPELL_CAST_OK;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Unit* target = GetHitUnit())
                    caster->CastSpell(target, SPELL_SHAMAN_FIRE_NOVA_TRIGGERED_R1, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_fire_nova_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnCheckCast += SpellCheckCastFn(spell_sha_fire_nova_SpellScript::CheckCast);
                OnEffectHitTarget += SpellEffectFn(spell_sha_fire_nova_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_fire_nova_SpellScript();
        }
};

// 8050 -Flame Shock
/// Updated 4.3.4
class spell_sha_flame_shock : public SpellScriptLoader
{
    public:
        spell_sha_flame_shock() : SpellScriptLoader("spell_sha_flame_shock") { }

        class spell_sha_flame_shock_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_flame_shock_AuraScript);

            bool Validate(SpellInfo const* /*spell*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_LAVA_FLOWS_R1))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_LAVA_FLOWS_TRIGGERED_R1))
                    return false;
                return true;
            }

            void HandleDispel(DispelInfo* /*dispelInfo*/)
            {
                if (Unit* caster = GetCaster())
                {
                    // Lava Flows
                    if (AuraEffect const* aurEff = caster->GetDummyAuraEffect(SPELLFAMILY_SHAMAN, SHAMAN_ICON_ID_SHAMAN_LAVA_FLOW, EFFECT_0))
                    {
                        if (sSpellMgr->GetFirstSpellInChain(SPELL_SHAMAN_LAVA_FLOWS_R1) != sSpellMgr->GetFirstSpellInChain(aurEff->GetId()))
                            return;

                        int32 basepoints = aurEff->GetAmount();
                        caster->CastCustomSpell(caster, SPELL_SHAMAN_LAVA_FLOWS_TRIGGERED_R1, &basepoints, NULL, NULL, true);
                    }
                }
            }

            void Register()
            {
                AfterDispel += AuraDispelFn(spell_sha_flame_shock_AuraScript::HandleDispel);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_sha_flame_shock_AuraScript();
        }
};

// 8042 - Fulmination
class spell_sha_fulmination : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleFulmination(SpellEffIndex)
        {
            Unit* caster = GetCaster();
            if (AuraEffect* fulmination = caster->GetDummyAuraEffect(SPELLFAMILY_SHAMAN, 2010, EFFECT_0))
                if (Aura* lShield = caster->GetAura(324, caster->GetGUID()))
                    if (lShield->GetCharges() > fulmination->GetAmount())
                    {
                        uint8 charges = lShield->GetCharges() - fulmination->GetAmount();
                        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(lShield->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell);
                        // Done fixed damage bonus auras
                        int32 bonus = caster->SpellBaseDamageBonusDone(spellInfo->GetSchoolMask()) * 0.267f;
                        // Unsure about the calculation
                        int32 basepoints0 = spellInfo->Effects[EFFECT_0].CalcValue(caster) + bonus;
                        if (Player* modOwner = caster->GetSpellModOwner())
                            modOwner->ApplySpellMod(spellInfo->Id, SPELLMOD_DAMAGE, basepoints0);

                        basepoints0 *= charges;
                        caster->CastCustomSpell(GetHitUnit(), 88767, &basepoints0, NULL, NULL, true);
                        // Remove Glow
                        caster->RemoveAurasDueToSpell(95774);
                        lShield->SetCharges(fulmination->GetAmount());
                    }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleFulmination, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_sha_fulmination()
        : SpellScriptLoader("spell_sha_fulmination")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 61882 - Earthquake
class spell_sha_earthquake : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            EARTHQUAKE_PROC = 77478
        };

        Position m_center;
        bool m_searchDone;

        bool Load()
        {
            m_center.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
            m_searchDone = false;
            return true;
        }

        void HandlePeriodic(AuraEffect const *)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();
            if (caster != target)
                return;

            if (!m_searchDone)
            {
                if (DynamicObject const *obj = caster->GetDynObject(GetId()))
                    m_center.Relocate(obj);
                m_searchDone = true;
            }

            static Position const zero = { 0.0f, 0.0f, 0.0f, 0.0f };

            if (m_center != zero)
                caster->CastSpell(m_center, EARTHQUAKE_PROC, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_sha_earthquake()
        : SpellScriptLoader("spell_sha_earthquake")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 77478 - Earthquake (procced)
class spell_sha_earthquake_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            EARTHQUAKE_STUN = 77505
        };

        void HandleScript(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (!roll_chance_i(GetEffectValue()))
                return;

            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();

            if (caster && target)
                caster->CastSpell(target, EARTHQUAKE_STUN, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_sha_earthquake_proc()
        : SpellScriptLoader("spell_sha_earthquake_proc")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 77222 - Mastery: Elemental Overload
class spell_sha_elemental_overload : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            LIGHTNING_BOLT = 403,
            LIGHTNING_BOLT_75_PCT = 45284,
            CHAIN_LIGHTNING = 421,
            CHAIN_LIGHTNING_75_PCT = 45297,
            LAVA_BURST = 51505,
            LAVA_BURST_75_PCT = 77451
        };

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();
            if (!caster || !target)
                return;
            
            // Please forgive me for the sin i'm about to commit
            int32 chance = aurEff->GetAmount();
            if (Spell* spell = caster->GetCurrentSpell(CURRENT_GENERIC_SPELL))
                if (spell->GetSpellInfo()->Id == CHAIN_LIGHTNING)
                    chance /= std::max((int)spell->getUniqueTargetInfo().size(), 1);

            if (!roll_chance_i(chance))
                return;

            uint32 triggerSpellId = 0;
            switch (eventInfo.GetSpellInfo()->Id)
            {
                case LIGHTNING_BOLT:
                    triggerSpellId = LIGHTNING_BOLT_75_PCT;
                    break;
                case CHAIN_LIGHTNING:
                    triggerSpellId = CHAIN_LIGHTNING_75_PCT;
                    break;
                case LAVA_BURST:
                    triggerSpellId = LAVA_BURST_75_PCT;
                    break;
            }

            caster->CastSpell(target, triggerSpellId, true);
            // Shaman T13 Elemental 4P Bonus
            if (caster->HasAura(105816))
                caster->CastSpell(caster, 105821, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_sha_elemental_overload()
        : SpellScriptLoader("spell_sha_elemental_overload")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 77794 - Focused Insight
class spell_sha_focused_insight : public SpellScriptLoader
{
    public:
        spell_sha_focused_insight() : SpellScriptLoader("spell_sha_focused_insight") { }

        class spell_sha_focused_insight_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_focused_insight_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_FOCUSED_INSIGHT))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                if (!eventInfo.GetSpellInfo())
                    return;

                PreventDefaultAction();
                int32 const spellCost = eventInfo.GetSpellInfo()->CalcPowerCost(GetTarget(), eventInfo.GetSpellInfo()->GetSchoolMask());
                int32 const bp0 = aurEff->GetAmount() * -spellCost / 100;
                int32 const bp1 = aurEff->GetBase()->GetSpellInfo()->Effects[EFFECT_1].BasePoints;

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_SHAMAN_FOCUSED_INSIGHT, &bp0, &bp1, &bp1, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_focused_insight_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_focused_insight_AuraScript();
        }
};

// 55440 - Glyph of Healing Wave
class spell_sha_glyph_of_healing_wave : public SpellScriptLoader
{
    public:
        spell_sha_glyph_of_healing_wave() : SpellScriptLoader("spell_sha_glyph_of_healing_wave") { }

        class spell_sha_glyph_of_healing_wave_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_glyph_of_healing_wave_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_GLYPH_OF_HEALING_WAVE))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                // Not proc from self heals
                return GetTarget() != eventInfo.GetProcTarget();
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 heal = CalculatePct(int32(eventInfo.GetHealInfo()->GetHeal()), aurEff->GetAmount());

                GetTarget()->CastCustomSpell(SPELL_SHAMAN_GLYPH_OF_HEALING_WAVE, SPELLVALUE_BASE_POINT0, heal, (Unit*)NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_sha_glyph_of_healing_wave_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_sha_glyph_of_healing_wave_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_glyph_of_healing_wave_AuraScript();
        }
};

// 73920 - Healing Rain
class spell_sha_healing_rain : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_HEALING_RAIN      = 73920,
            SPELL_HEALING_RAIN_HEAL = 73921
        };

        Position healCastPos;

        bool Load()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return false;

            DynamicObject const* const obj = caster->GetDynObject(SPELL_HEALING_RAIN);
            if (!obj)
                return false;

            obj->GetPosition(&healCastPos);
            return true;
        }

        void HandlePeriodic(AuraEffect const *)
        {
            GetCaster()->CastSpell(healCastPos, SPELL_HEALING_RAIN_HEAL, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_sha_healing_rain()
        : SpellScriptLoader("spell_sha_healing_rain")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 52041 - Healing Stream Totem
/// Updated 4.3.4
class spell_sha_healing_stream_totem : public SpellScriptLoader
{
    public:
        spell_sha_healing_stream_totem() : SpellScriptLoader("spell_sha_healing_stream_totem") { }

        class spell_sha_healing_stream_totem_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_healing_stream_totem_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                return sSpellMgr->GetSpellInfo(SPELL_SHAMAN_TOTEM_HEALING_STREAM_HEAL);
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                int32 damage = GetEffectValue();
                SpellInfo const* triggeringSpell = GetTriggeringSpell();
                if (Unit* target = GetHitUnit())
                    if (Unit* caster = GetCaster())
                    {
                        if (Unit* owner = caster->GetOwner())
                        {
                            if (triggeringSpell)
                                damage = int32(owner->SpellHealingBonusDone(target, triggeringSpell, effIndex, damage, HEAL));

                            // Soothing Rains
                            if (AuraEffect* dummy = owner->GetAuraEffect(SPELL_AURA_DUMMY, SPELLFAMILY_SHAMAN, SHAMAN_ICON_ID_SOOTHING_RAIN, EFFECT_0))
                                AddPct(damage, dummy->GetAmount());

                            damage = int32(target->SpellHealingBonusTaken(owner, triggeringSpell, effIndex, damage, HEAL));
                        }
                        caster->CastCustomSpell(target, SPELL_SHAMAN_TOTEM_HEALING_STREAM_HEAL, &damage, 0, 0, true, 0, 0, GetOriginalCaster()->GetGUID());
                    }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_healing_stream_totem_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_healing_stream_totem_SpellScript();
        }
};

// 32182 - Heroism
/// Updated 4.3.4
class spell_sha_heroism : public SpellScriptLoader
{
    public:
        spell_sha_heroism() : SpellScriptLoader("spell_sha_heroism") { }

        class spell_sha_heroism_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_heroism_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_EXHAUSTION))
                    return false;
                return true;
            }

            void RemoveInvalidTargets(WorldObjectList& targets)
            {
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_SHAMAN_EXHAUSTION));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_HUNTER_INSANITY));
                targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_MAGE_TEMPORAL_DISPLACEMENT));
            }

            void ApplyDebuff()
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SHAMAN_EXHAUSTION, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_heroism_SpellScript::RemoveInvalidTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_RAID);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_heroism_SpellScript::RemoveInvalidTargets, EFFECT_1, TARGET_UNIT_CASTER_AREA_RAID);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_heroism_SpellScript::RemoveInvalidTargets, EFFECT_2, TARGET_UNIT_CASTER_AREA_RAID);
                AfterHit += SpellHitFn(spell_sha_heroism_SpellScript::ApplyDebuff);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_heroism_SpellScript();
        }
};

// 60103 - Lava Lash
/// Updated 4.3.4
class spell_sha_lava_lash : public SpellScriptLoader
{
    public:
        spell_sha_lava_lash() : SpellScriptLoader("spell_sha_lava_lash") { }

        class spell_sha_lava_lash_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_lava_lash_SpellScript)

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Player* caster = GetCaster()->ToPlayer())
                {
                    int32 damage = GetSpellInfo()->Effects[EFFECT_1].BasePoints;
                    int32 hitDamage = GetHitDamage();
                    if (caster->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND))
                    {
                        // Damage is increased by 40% if your off-hand weapon is enchanted with Flametongue.
                        if (caster->GetAuraEffect(SPELL_AURA_DUMMY, SPELLFAMILY_SHAMAN, 0x200000, 0, 0))
                            AddPct(hitDamage, damage);
                    }

                    // Improved Lava Lash
                    if(AuraEffect * aur = caster->GetDummyAuraEffect(SPELLFAMILY_SHAMAN, 4780, EFFECT_1))
                    {
                        if (Unit* const target = GetHitUnit())
                        {
                            if(Aura * searingFlames = target->GetAura(77661, caster->GetGUID()))
                            {
                                uint8 stackAmount = searingFlames->GetStackAmount();
                                target->RemoveAura(searingFlames);
                                uint32 dmg = hitDamage * (aur->GetAmount() * stackAmount) / 100;
                                hitDamage += dmg;
                                // Shaman T12 Enhancement 2P Bonus
                                if (AuraEffect const * const eff = caster->GetAuraEffect(99209, EFFECT_0))
                                    AddPct(hitDamage, eff->GetAmount() * stackAmount);
                            }
                            // Spread Flame Shock to 4 nearby targets
                            if (Aura* aura = target->GetAura(8050, caster->GetGUID()))
                            {
                                // Find all the enemies
                                std::list<Unit*> targets;
                                Trinity::AnyUnfriendlyUnitInObjectRangeCheck u_check(caster, caster, 12.0f);
                                Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(caster, targets, u_check);
                                Trinity::VisitAllNearbyObjects(caster, 12.0f, searcher);
                                // Limit to 4
                                int8 count = 0;
                                for (std::list<Unit*>::const_iterator iter = targets.begin(); iter != targets.end(); ++iter)
                                {
                                    // Do not check unattackable targets or Blistering Tentacle from Madness of Deathwing encounter
                                    if (!(*iter)->isTargetableForAttack() || (*iter)->GetEntry() == 56188)
                                        continue;

                                    // Lava lash flame shock spread cannot affect targets who already have flame shock applied
                                    if ((*iter)->HasAura(8050, caster->GetGUID()))
                                        continue;

                                    if (++count > 4)
                                        return;

                                    // Hack to initiate attack as AddAura does not do that
                                    (*iter)->AddThreat(caster, 1.0f);
                                    caster->AddAuraForTarget(aura, *iter);
                                }
                            }
                        }
                    }
                    else
                    {
                        // Shaman T12 Enhancement 2P Bonus - Add 5% damage per stack of Searing Flames on target
                        if (AuraEffect const * const eff = caster->GetAuraEffect(99209, EFFECT_0))
                            if (Unit* const target = GetHitUnit())
                                if (Aura const * const searing = target->GetAura(77661, caster->GetGUID()))
                                    AddPct(hitDamage, eff->GetAmount() * searing->GetStackAmount());
                    }

                    SetHitDamage(hitDamage);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_lava_lash_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
            }

        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_lava_lash_SpellScript();
        }
};

class spell_sha_lava_surge : public SpellScriptLoader
{
    public:
        spell_sha_lava_surge() : SpellScriptLoader("spell_sha_lava_surge") { }

        class spell_sha_lava_surge_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_lava_surge_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_LAVA_SURGE))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_SHAMAN_LAVA_SURGE, true);

                // Elemental T12 4P Bonus
                if (GetTarget()->HasAura(SPELL_SHAMAN_ITEM_T12_ELEMENTAL_4P))
                    GetTarget()->CastSpell(GetTarget(), SPELL_SHAMAN_ITEM_T12_ELEMENTAL_4P_BONUS, true);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_lava_surge_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_lava_surge_AuraScript();
        }
};

class spell_sha_lava_surge_proc : public SpellScriptLoader
{
    public:
        spell_sha_lava_surge_proc() : SpellScriptLoader("spell_sha_lava_surge_proc") { }

        class spell_sha_lava_surge_proc_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_lava_surge_proc_SpellScript)

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_LAVA_BURST))
                    return false;
                return true;
            }

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                GetCaster()->ToPlayer()->RemoveSpellCooldown(SPELL_SHAMAN_LAVA_BURST, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_lava_surge_proc_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }

        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_lava_surge_proc_SpellScript();
        }
};

// 16191 - Mana Tide
/// Updated 4.3.4
class spell_sha_mana_tide_totem : public SpellScriptLoader
{
    public:
        spell_sha_mana_tide_totem() : SpellScriptLoader("spell_sha_mana_tide_totem") { }

        class spell_sha_mana_tide_totem_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_mana_tide_totem_AuraScript);

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
            {
                if (Unit* caster = GetCaster())
                    if (Player* owner = caster->GetCharmerOrOwnerPlayerOrPlayerItself())
                    {
                        int32 statValue = owner->GetStat(STAT_SPIRIT);
                        Unit::AuraEffectList const& auraList = owner->GetAuraEffectsByType(SPELL_AURA_MOD_STAT);
                        for (Unit::AuraEffectList::const_iterator iter = auraList.begin(); iter != auraList.end(); ++iter)
                            if ((*iter)->GetMiscValue() == UNIT_MOD_STAT_SPIRIT && (*iter)->GetSpellInfo()->IsPositive() && (*iter)->GetBase()->GetMaxDuration() <= 30000)
                                statValue -= (*iter)->GetAmount();
                        amount = CalculatePct(statValue, amount);
                    }
            }

            void Register() override
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_sha_mana_tide_totem_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_STAT);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_mana_tide_totem_AuraScript();
        }
};

// -30881 - Nature's Guardian
class spell_sha_nature_guardian : public SpellScriptLoader
{
    public:
        spell_sha_nature_guardian() : SpellScriptLoader("spell_sha_nature_guardian") { }

        class spell_sha_nature_guardian_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_nature_guardian_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_NATURE_GUARDIAN))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                //! HACK due to currenct proc system implementation
                if (Player* player = GetTarget()->ToPlayer())
                    if (player->HasSpellCooldown(GetSpellInfo()->Id))
                        return false;

                return GetTarget()->HealthBelowPctDamaged(30, eventInfo.GetDamageInfo()->GetDamage());
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 basePoints0 = GetTarget()->CountPctFromMaxHealth(aurEff->GetAmount());

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_SHAMAN_NATURE_GUARDIAN, &basePoints0, NULL, NULL, true);

                if (eventInfo.GetProcTarget() && eventInfo.GetProcTarget()->IsAlive())
                    eventInfo.GetProcTarget()->getThreatManager().modifyThreatPercent(GetTarget(), -10);

                if (Player* player = GetTarget()->ToPlayer())
                    player->AddSpellCooldown(GetSpellInfo()->Id, 0, aurEff->GetSpellInfo()->Effects[EFFECT_1].CalcValue() * IN_MILLISECONDS);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_sha_nature_guardian_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_sha_nature_guardian_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_nature_guardian_AuraScript();
        }
};

// -16180 Resurgence
class spell_sha_resurgence : public SpellScriptLoader
{
    public:
        spell_sha_resurgence() : SpellScriptLoader("spell_sha_resurgence") { }

        class spell_sha_resurgence_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_resurgence_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return (eventInfo.GetSpellInfo() && GetUnitOwner() && GetUnitOwner()->HasAura(52127));
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                SpellInfo const* triggerEntry = sSpellMgr->GetSpellInfo(101033);
                if (!triggerEntry)
                    return;

                int32 manaValue = GetUnitOwner()->CalculateSpellDamage(GetUnitOwner(), triggerEntry, EFFECT_0);

                switch (eventInfo.GetSpellInfo()->Id)
                {
                    case 61295: // Riptide
                    case 8004:  // Healing Surge
                    case 73685: // Unleash Life
                        manaValue = manaValue * 0.6f * aurEff->GetAmount() / 100;
                        break;
                    case 1064:  // Chain Heal
                        manaValue = manaValue * 0.333f * aurEff->GetAmount() / 100;
                        break;
                    default:
                        manaValue = manaValue * aurEff->GetAmount() / 100;
                }

                GetUnitOwner()->CastCustomSpell(GetUnitOwner(), 101033, &manaValue, NULL, NULL, true);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_sha_resurgence_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_sha_resurgence_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_resurgence_AuraScript();
        }
};

// 88756 - Rolling Thunder
class spell_sha_rolling_thunder : public SpellScriptLoader
{
    public:
        spell_sha_rolling_thunder() : SpellScriptLoader("spell_sha_rolling_thunder") { }

        class spell_sha_rolling_thunder_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_rolling_thunder_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_LIGHTNING_SHIELD))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                if (Aura* aura = GetTarget()->GetAura(SPELL_SHAMAN_LIGHTNING_SHIELD))
                {
                    aura->SetCharges(std::min(aura->GetCharges() + 1, aurEff->GetAmount()));

                    // Fulmination alert
                    if (aura->GetCharges() > 3 && GetTarget()->HasAura(88766))
                        GetTarget()->CastSpell(GetTarget(), 95774, true);

                    aura->RefreshDuration();
                }
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_rolling_thunder_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_rolling_thunder_AuraScript();
        }
};

// 82984 - Telluric Currents
class spell_sha_telluric_currents : public SpellScriptLoader
{
    public:
        spell_sha_telluric_currents() : SpellScriptLoader("spell_sha_telluric_currents") { }

        class spell_sha_telluric_currents_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_telluric_currents_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_TELLURIC_CURRENTS))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 basePoints0 = CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount());

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_SHAMAN_TELLURIC_CURRENTS, &basePoints0, NULL, NULL, true);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_telluric_currents_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_sha_telluric_currents_AuraScript();
        }
};

// 51490 - Thunderstorm
class spell_sha_thunderstorm : public SpellScriptLoader
{
    public:
        spell_sha_thunderstorm() : SpellScriptLoader("spell_sha_thunderstorm") { }

        enum
        {
            SPELL_THUNDERSTORM_SLOW = 100955
        };

        class spell_sha_thunderstorm_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_thunderstorm_SpellScript);

            void HandleKnockBack(SpellEffIndex effIndex)
            {
                // Glyph of Thunderstorm
                if (GetCaster()->HasAura(SPELL_SHAMAN_GLYPH_OF_THUNDERSTORM))
                    PreventHitDefaultEffect(effIndex);
                else
                    GetCaster()->CastSpell(GetHitUnit(), SPELL_THUNDERSTORM_SLOW, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_thunderstorm_SpellScript::HandleKnockBack, EFFECT_2, SPELL_EFFECT_KNOCK_BACK);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_thunderstorm_SpellScript();
        }
};

// Searing Flames
class spell_sha_searing_flames : public SpellScriptLoader
{
public:
    spell_sha_searing_flames() : SpellScriptLoader("spell_sha_searing_flames") { }

    class spell_sha_searing_flames_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_sha_searing_flames_SpellScript);

        void HandleOnHit()
        {
            Unit* caster = GetCaster();
            // Don't apply when initial spell didnt hit
            if (GetSpell()->GetProcEx() & PROC_EX_MISS)
                return;

            // Searing Flames
            if (Unit* owner = caster->GetOwner())
                if (AuraEffect* aur = owner->GetDummyAuraEffect(SPELLFAMILY_SHAMAN, 680, EFFECT_0))
                    if (roll_chance_i(aur->GetAmount()))
                    {
                        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(77661);
                        uint32 ticks = spellInfo->GetDuration() / spellInfo->Effects[EFFECT_0].Amplitude;
                        int32 basepoints0 = GetHitDamage() / ticks;
                        caster->CastCustomSpell(GetHitUnit(), 77661, &basepoints0, NULL, NULL, true, NULL, NULL, owner->GetGUID());
                    }
        }

        void Register()
        {
            AfterHit += SpellHitFn(spell_sha_searing_flames_SpellScript::HandleOnHit);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_sha_searing_flames_SpellScript();
    }
};

// 98020 - Spirit Link
class spell_sha_spirit_link : public SpellScriptLoader
{
    enum
    {
        SPELL_SPIRIT_LINK_DAMAGE            = 98021
    };

    class spell_sha_spirit_link_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_sha_spirit_link_SpellScript)

        void CalcTargetHealth(WorldObjectList& targets)
        {
            uint32 totalPct = 0;
            if (targets.empty())
                return;

            for (WorldObjectList::const_iterator itr = targets.begin(); itr != targets.end(); ++itr)
            {
                Unit* player = (*itr)->ToPlayer();

                if (player == NULL)
                    continue;

                totalPct += player->GetHealthPct();
            }

            targetPercentage = totalPct / targets.size();
        }

        bool Load()
        {
            targetPercentage = 0;
            return true;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            Unit* target = GetHitUnit();
            if (!caster || !target)
                return;

            int32 bp0 = 0; // damage
            int32 bp1 = 0; // heal
            uint32 healthPct = target->GetHealthPct();

            if (healthPct < targetPercentage)
                bp1 = int32(target->CountPctFromMaxHealth(targetPercentage - healthPct));
            else if (healthPct > targetPercentage)
                bp0 = int32(target->CountPctFromMaxHealth(healthPct - targetPercentage));
            else
                return;

            caster->CastCustomSpell(target, SPELL_SPIRIT_LINK_DAMAGE, &bp0, &bp1, NULL, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_sha_spirit_link_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_sha_spirit_link_SpellScript::CalcTargetHealth, EFFECT_0, TARGET_UNIT_CASTER_AREA_RAID);
        }

    private:
        uint32 targetPercentage;
    };

public:
    spell_sha_spirit_link() : SpellScriptLoader("spell_sha_spirit_link") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_sha_spirit_link_SpellScript();
    }
};

// 51562 - Tidal Waves
class spell_sha_tidal_waves : public SpellScriptLoader
{
    public:
        spell_sha_tidal_waves() : SpellScriptLoader("spell_sha_tidal_waves") { }

        class spell_sha_tidal_waves_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_tidal_waves_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_SHAMAN_TIDAL_WAVES))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                int32 basePoints0 = -aurEff->GetAmount();
                int32 basePoints1 = aurEff->GetAmount();

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_SHAMAN_TIDAL_WAVES, &basePoints0, &basePoints1, NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_sha_tidal_waves_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_tidal_waves_AuraScript();
        }
};

// 77747 - Totemic Wrath
class spell_sha_totemic_wrath : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum { TOTEMIC_WRATH_TALENT = 77746 };

        SpellCastResult CheckCast()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return SPELL_FAILED_DONT_REPORT;

            Unit const * const owner = caster->GetOwner();
            if (!owner || !owner->HasAura(TOTEMIC_WRATH_TALENT))
                return SPELL_FAILED_DONT_REPORT;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_sha_totemic_wrath()
        : SpellScriptLoader("spell_sha_totemic_wrath")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 73680 Unleash Elements
class spell_sha_unleash_elements : public SpellScriptLoader
{
public:
    spell_sha_unleash_elements() : SpellScriptLoader("spell_sha_unleash_elements") { }

    class spell_sha_unleash_elements_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_sha_unleash_elements_SpellScript)
        bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SHAMAN_SPELL_UNLEASH_ELEMENTS))
                return false;

            return true;
        }

        SpellCastResult CheckCast()
        {
            Player* caster = GetCaster()->ToPlayer();
            if (!caster)
                return SPELL_CAST_OK;

            if (Unit* target = GetExplTargetUnit())
            {
                bool isFriendly = caster->IsFriendlyTo(target);
                bool hasEarthliving = false;
                bool badTargets = false;
                bool anyEnchant = false;
                Item *weapons[2];
                weapons[0] = caster->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
                weapons[1] = caster->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
                for (uint8 i = 0; i < 2; i++)
                {
                    if (!weapons[i])
                        continue;

                    switch (weapons[i]->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT))
                    {
                        case 3345:
                            anyEnchant = true;
                            hasEarthliving = true;
                            break;
                        case 5: // Flametongue Weapon
                        case 2: // Frostbrand Weapon
                        case 3021: // Rockbiter Weapon
                        case 283: // Windfury Weapon
                            badTargets = isFriendly;
                            anyEnchant = true;
                            break;
                    }
                }
                if (!anyEnchant)
                {
                    SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_NO_ACTIVE_ENCHANTMENT);
                    return SPELL_FAILED_CUSTOM_ERROR;
                }

                if (badTargets && !hasEarthliving)
                    return SPELL_FAILED_BAD_TARGETS;
            }
            return SPELL_CAST_OK;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Player* player = GetCaster()->ToPlayer();
            if (!player)
                return;

            Unit* target = GetHitUnit();
            Item *weapons[2];
            weapons[0] = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
            weapons[1] = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);

            for (uint8 i = 0; i < 2; i++)
            {
                if (!weapons[i])
                    continue;

                switch (weapons[i]->GetEnchantmentId(TEMP_ENCHANTMENT_SLOT))
                {
                    case 3345: // Earthliving Weapon
                        // Unleash Life
                        if (!target->IsFriendlyTo(player))
                            target = player;
                        player->CastSpell(target, 73685, true);
                        break;
                    case 5: // Flametongue Weapon
                        // Unleash Flame
                        if (!target->IsFriendlyTo(player))
                            player->CastSpell(target, 73683, true);
                        break;
                    case 2: // Frostbrand Weapon
                        // Unleash Frost
                        if (!target->IsFriendlyTo(player))
                            player->CastSpell(target, 73682, true);
                        break;
                    case 3021: // Rockbiter Weapon
                        // Unleash Earth
                        if (!target->IsFriendlyTo(player))
                            player->CastSpell(target, 73684, true);
                        break;
                    case 283: // Windfury Weapon
                        // Unleash Wind
                        if (!target->IsFriendlyTo(player))
                            player->CastSpell(target, 73681, true);
                        break;
                }
            }
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_sha_unleash_elements_SpellScript::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_sha_unleash_elements_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_sha_unleash_elements_SpellScript();
    }
};

// 99202 - Shaman T12 Elemental 2P Bonus
class spell_sha_t12_elemental_2p_bonus : public SpellScriptLoader
{
    public:
        spell_sha_t12_elemental_2p_bonus() : SpellScriptLoader("spell_sha_t12_elemental_2p_bonus") { }

        class spell_sha_t12_elemental_2p_bonus_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_sha_t12_elemental_2p_bonus_SpellScript);

            void HandleEffect(SpellEffIndex /*effIndex*/)
            {
                if (GetCaster()->ToPlayer())
                    GetCaster()->ToPlayer()->ReduceSpellCooldown(SPELL_SHAMAN_FIRE_ELEMENTAL_TOTEM, 4*IN_MILLISECONDS);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_sha_t12_elemental_2p_bonus_SpellScript::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_sha_t12_elemental_2p_bonus_SpellScript();
        }
};

// 33757 Windfury Weapon (Passive)
class spell_sha_windfury_weapon : public SpellScriptLoader
{
    public:
        spell_sha_windfury_weapon() : SpellScriptLoader("spell_sha_windfury_weapon") { }

        class spell_sha_windfury_weapon_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_sha_windfury_weapon_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                Item* castItem = GetAura()->GetCastItemGUID() && GetUnitOwner()->GetTypeId() == TYPEID_PLAYER
                ? GetUnitOwner()->ToPlayer()->GetItemByGuid(GetAura()->GetCastItemGUID()) : NULL;

                return castItem && eventInfo.GetProcTarget() && eventInfo.GetProcTarget()->IsAlive() &&
                    !GetUnitOwner()->ToPlayer()->HasSpellCooldown(std::numeric_limits<uint32>::max() - GetId());
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                Item* castItem = GetUnitOwner()->ToPlayer()->GetItemByGuid(GetAura()->GetCastItemGUID());
                Player * player = GetUnitOwner()->ToPlayer();
                uint32 const procFlag = eventInfo.GetTypeMask();

                WeaponAttackType attType = player->GetAttackBySlot(castItem->GetSlot());
                if ((attType != BASE_ATTACK && attType != OFF_ATTACK)
                    || (attType == BASE_ATTACK && procFlag & PROC_FLAG_DONE_OFFHAND_ATTACK)
                    || (attType == OFF_ATTACK && procFlag & PROC_FLAG_DONE_MAINHAND_ATTACK))
                    return;

                // Unleash wind cannot proc windfury
                if (eventInfo.GetSpellInfo() && eventInfo.GetSpellInfo()->Id == 73681)
                    return;

                // Now compute real proc chance...
                uint32 chance = 20;
                player->ApplySpellMod(GetId(), SPELLMOD_CHANCE_OF_SUCCESS, chance);

                Item* addWeapon = player->GetWeaponForAttack(attType == BASE_ATTACK ? OFF_ATTACK : BASE_ATTACK, true);
                uint32 enchant_id_add = addWeapon ? addWeapon->GetEnchantmentId(EnchantmentSlot(TEMP_ENCHANTMENT_SLOT)) : 0;
                SpellItemEnchantmentEntry const* pEnchant = sSpellItemEnchantmentStore.LookupEntry(enchant_id_add);
                if (pEnchant && pEnchant->spellid[0] == GetId())
                    chance += 14;

                if (!roll_chance_i(chance))
                    return;

                // Now amount of extra power stored in 1 effect of Enchant spell
                uint32 spellId = 8232;
                SpellInfo const* windfurySpellInfo = sSpellMgr->GetSpellInfo(spellId);
                if (!windfurySpellInfo)
                {
                    TC_LOG_ERROR("entities.unit", "Unit::HandleDummyAuraProc: non-existing spell id: %u (Windfury)", spellId);
                    return;
                }

                int32 triggered_spell_id = 0;
                int32 extra_attack_power = GetUnitOwner()->CalculateSpellDamage(eventInfo.GetProcTarget(), windfurySpellInfo, EFFECT_1);

                // Value gained from additional AP
                int32 basepoints0 = int32(extra_attack_power / 14.0f * GetUnitOwner()->GetAttackTime(attType) / 1000);

                if (procFlag & PROC_FLAG_DONE_MAINHAND_ATTACK)
                    triggered_spell_id = 25504;

                if (procFlag & PROC_FLAG_DONE_OFFHAND_ATTACK)
                    triggered_spell_id = 33750;

                // apply cooldown before cast to prevent processing itself
                GetUnitOwner()->ToPlayer()->AddSpellCooldown(std::numeric_limits<uint32>::max() - GetId(), 0, 3 * IN_MILLISECONDS);

                // Attack Three times
                if(triggered_spell_id)
                    for (uint32 i = 0; i < 3; ++i)
                        GetUnitOwner()->CastCustomSpell(eventInfo.GetProcTarget(), triggered_spell_id, &basepoints0, NULL, NULL, true, castItem, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_sha_windfury_weapon_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_sha_windfury_weapon_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_sha_windfury_weapon_AuraScript();
        }
};

/*PET SCALING*/
class spell_sha_pet_scaling_04 : public SpellScriptLoader
{
public:
    spell_sha_pet_scaling_04() : SpellScriptLoader("spell_sha_pet_scaling_04") { }

    class spell_sha_pet_scaling_04_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_sha_pet_scaling_04_AuraScript);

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

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_sha_pet_scaling_04_AuraScript::CalculateAmountMeleeHit, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_sha_pet_scaling_04_AuraScript::CalculateAmountSpellHit, EFFECT_1, SPELL_AURA_MOD_SPELL_HIT_CHANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_sha_pet_scaling_04_AuraScript();
    }
};

void AddSC_shaman_spell_scripts()
{
    new spell_sha_ancestral_awakening();
    new spell_sha_ancestral_awakening_proc();
    new spell_sha_ancestral_resolve();
    new spell_sha_bloodlust();
    new spell_sha_chain_heal();
    new spell_sha_earth_shield();
    new spell_sha_earthbind_totem();
    new spell_sha_earthen_power();
    new spell_sha_earthquake();
    new spell_sha_earthquake_proc();
    new spell_sha_elemental_overload();
    new spell_sha_feedback();
    new spell_sha_fire_nova();
    new spell_sha_flame_shock();
    new spell_sha_fulmination();
    new spell_sha_focused_insight();
    new spell_sha_glyph_of_healing_wave();
    new spell_sha_healing_rain();
    new spell_sha_healing_stream_totem();
    new spell_sha_heroism();
    new spell_sha_lava_lash();
    new spell_sha_lava_surge();
    new spell_sha_lava_surge_proc();
    new spell_sha_mana_tide_totem();
    new spell_sha_nature_guardian();
    new spell_sha_resurgence();
    new spell_sha_rolling_thunder();
    new spell_sha_searing_flames();
    new spell_sha_spirit_link();
    new spell_sha_telluric_currents();
    new spell_sha_thunderstorm();
    new spell_sha_tidal_waves();
    new spell_sha_totemic_wrath();
    new spell_sha_unleash_elements();
    new spell_sha_t12_elemental_2p_bonus();
    new spell_sha_windfury_weapon();
    new spell_sha_pet_scaling_04();
}
