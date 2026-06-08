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
 * Scripts for spells with SPELLFAMILY_WARRIOR and SPELLFAMILY_GENERIC spells used by warrior players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_warr_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Group.h"

enum WarriorSpells
{
    SPELL_WARRIOR_BLOODTHIRST                       = 23885,
    SPELL_WARRIOR_BLOODTHIRST_DAMAGE                = 23881,
    SPELL_WARRIOR_CHARGE                            = 34846,
    SPELL_WARRIOR_DEEP_WOUNDS_RANK_1                = 12162,
    SPELL_WARRIOR_DEEP_WOUNDS_RANK_2                = 12850,
    SPELL_WARRIOR_DEEP_WOUNDS_RANK_3                = 12868,
    SPELL_WARRIOR_DEEP_WOUNDS_RANK_PERIODIC         = 12721,
    SPELL_WARRIOR_EXECUTE                           = 20647,
    SPELL_WARRIOR_GLYPH_OF_EXECUTION                = 58367,
    SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_BUFF        = 65156,
    SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_TALENT      = 64976,
    SPELL_WARRIOR_MORTAL_STRIKE                     = 12294,
    SPELL_WARRIOR_LAST_STAND_TRIGGERED              = 12976,
    SPELL_WARRIOR_RALLYING_CRY                      = 97463,
    SPELL_WARRIOR_REND                              = 94009,
    SPELL_WARRIOR_RETALIATION_DAMAGE                = 22858,
    SPELL_WARRIOR_SHIELD_SLAM                       = 23922,
    SPELL_WARRIOR_SLAM                              = 50782,
    SPELL_WARRIOR_SLAM_OFFHAND                      = 81101,
    SPELL_WARRIOR_SINGLE_MINDED_FURY                = 81099,
    SPELL_WARRIOR_SUNDER_ARMOR                      = 58567,
    SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK     = 26654,
    SPELL_WARRIOR_TAUNT                             = 355,
    SPELL_WARRIOR_VIGILANCE_PROC                    = 50725,
    SPELL_WARRIOR_VIGILANCE_REDIRECT_THREAT         = 59665,

    SPELL_PALADIN_BLESSING_OF_SANCTUARY             = 20911,
    SPELL_PALADIN_GREATER_BLESSING_OF_SANCTUARY     = 25899,
    SPELL_PRIEST_RENEWED_HOPE                       = 63944,
};

enum WarriorSpellIcons
{
    WARRIOR_ICON_ID_SUDDEN_DEATH                    = 1989,
};

class spell_warr_bladestorm : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void HandlePeriodic(AuraEffect const *)
        {
            Unit *unit = GetCaster();
            if (!unit || unit->GetTypeId() != TYPEID_PLAYER)
                return;

            Player * const player = unit->ToPlayer();
            if (!player->CanUseEquippedWeapon(true))
            {
                PreventDefaultAction();
                player->RemoveAurasDueToSpell(GetId());
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

public:
    spell_warr_bladestorm()
        : SpellScriptLoader("spell_warr_bladestorm")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

/// Updated 4.3.4
class spell_warr_bloodthirst : public SpellScriptLoader
{
    public:
        spell_warr_bloodthirst() : SpellScriptLoader("spell_warr_bloodthirst") { }

        class spell_warr_bloodthirst_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_bloodthirst_SpellScript);

            void HandleDamage(SpellEffIndex effIndex)
            {
                int32 damage = GetEffectValue();
                ApplyPct(damage, GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK));

                if (Unit* target = GetHitUnit())
                {
                    damage = GetCaster()->SpellDamageBonusDone(target, GetSpellInfo(), effIndex, uint32(damage), SPELL_DIRECT_DAMAGE);
                    damage = target->SpellDamageBonusTaken(GetCaster(), GetSpellInfo(), effIndex, uint32(damage), SPELL_DIRECT_DAMAGE);
                }

                SetHitDamage(damage);
            }

            void HandleAfterHit()
            {
                int32 damage = GetSpellInfo()->Effects[EFFECT_1].CalcValue(GetCaster());
                GetCaster()->CastCustomSpell(GetCaster(), SPELL_WARRIOR_BLOODTHIRST, &damage, NULL, NULL, true, NULL);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_bloodthirst_SpellScript::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                AfterHit += SpellHitFn(spell_warr_bloodthirst_SpellScript::HandleAfterHit);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_bloodthirst_SpellScript();
        }
};

/// Updated 4.3.4
class spell_warr_bloodthirst_heal : public SpellScriptLoader
{
    public:
        spell_warr_bloodthirst_heal() : SpellScriptLoader("spell_warr_bloodthirst_heal") { }

        class spell_warr_bloodthirst_heal_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_bloodthirst_heal_SpellScript);

            void HandleHeal(SpellEffIndex /*effIndex*/)
            {
                if (SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARRIOR_BLOODTHIRST_DAMAGE))
                {
                    int32 heal = GetCaster()->CountPctFromMaxHealth(spellInfo->Effects[EFFECT_1].CalcValue(GetCaster())) / 1000;

                    // Field Dressing
                    if (AuraEffect * const eff = GetCaster()->GetAuraEffectOfRankedSpell(84579, EFFECT_1))
                        AddPct(heal, eff->CalculateAmount(GetCaster()));

                    SetHitHeal(heal);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_bloodthirst_heal_SpellScript::HandleHeal, EFFECT_0, SPELL_EFFECT_HEAL);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_bloodthirst_heal_SpellScript();
        }
};

/// Updated 4.3.4
class spell_warr_charge : public SpellScriptLoader
{
    public:
        spell_warr_charge() : SpellScriptLoader("spell_warr_charge") { }

        class spell_warr_charge_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_charge_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_TALENT) || !sSpellMgr->GetSpellInfo(SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_BUFF) || !sSpellMgr->GetSpellInfo(SPELL_WARRIOR_CHARGE))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                int32 chargeBasePoints0 = GetEffectValue();
                Unit* caster = GetCaster();
                caster->CastCustomSpell(caster, SPELL_WARRIOR_CHARGE, &chargeBasePoints0, NULL, NULL, true);

                // Juggernaut crit bonus
                if (caster->HasAura(SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_TALENT))
                {
                    caster->CastSpell(caster, SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_BUFF, true);
                    // Intercept shared cooldown
                    caster->CastSpell(caster, 96216);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_charge_SpellScript::HandleDummy, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_charge_SpellScript();
        }
};

class spell_warr_intercept : public SpellScriptLoader
{
    public:
        spell_warr_intercept() : SpellScriptLoader("spell_warr_intercept") { }

        class spell_warr_intercept_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_intercept_SpellScript);
            
            void HandleChargeCooldown(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (caster->HasAura(SPELL_WARRIOR_JUGGERNAUT_CRIT_BONUS_TALENT))
                    caster->CastSpell(caster, 96215);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_intercept_SpellScript::HandleChargeCooldown, EFFECT_0, SPELL_EFFECT_CHARGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_intercept_SpellScript();
        }
};

class spell_warr_colossus_smash : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            Unit const * const target = GetUnitOwner();
            if (target && target->GetTypeId() == TYPEID_PLAYER)
                amount >>= 1;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_BYPASS_ARMOR_FOR_CASTER);
        }
    };

public:
    spell_warr_colossus_smash()
        : SpellScriptLoader("spell_warr_colossus_smash")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

/// Updated 4.3.4
class spell_warr_concussion_blow : public SpellScriptLoader
{
    public:
        spell_warr_concussion_blow() : SpellScriptLoader("spell_warr_concussion_blow") { }

        class spell_warr_concussion_blow_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_concussion_blow_SpellScript);

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                SetHitDamage(CalculatePct(GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK), GetEffectValue()));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_concussion_blow_SpellScript::HandleDummy, EFFECT_2, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_concussion_blow_SpellScript();
        }
};

/// Updated 4.3.4
class spell_warr_deep_wounds : public SpellScriptLoader
{
    public:
        spell_warr_deep_wounds() : SpellScriptLoader("spell_warr_deep_wounds") { }

        class spell_warr_deep_wounds_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_deep_wounds_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_DEEP_WOUNDS_RANK_1) || !sSpellMgr->GetSpellInfo(SPELL_WARRIOR_DEEP_WOUNDS_RANK_2) || !sSpellMgr->GetSpellInfo(SPELL_WARRIOR_DEEP_WOUNDS_RANK_3))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                int32 damage = GetEffectValue();
                Unit* caster = GetCaster();
                if (Unit* target = GetHitUnit())
                {
                    // apply percent damage mods
                    damage = caster->SpellDamageBonusDone(target, GetSpellInfo(), effIndex, damage, SPELL_DIRECT_DAMAGE);

                    ApplyPct(damage, 16 * sSpellMgr->GetSpellRank(GetSpellInfo()->Id));

                    damage = target->SpellDamageBonusTaken(caster, GetSpellInfo(), effIndex, damage, SPELL_DIRECT_DAMAGE);

                    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_WARRIOR_DEEP_WOUNDS_RANK_PERIODIC);
                    uint32 ticks = spellInfo->GetDuration() / spellInfo->Effects[EFFECT_0].Amplitude;

                    // Add remaining ticks to damage done
                    if (AuraEffect const* aurEff = target->GetAuraEffect(SPELL_WARRIOR_DEEP_WOUNDS_RANK_PERIODIC, EFFECT_0, caster->GetGUID()))
                        damage += aurEff->GetAmount() * (ticks - aurEff->GetTickNumber());

                    damage /= ticks;

                    caster->CastCustomSpell(target, SPELL_WARRIOR_DEEP_WOUNDS_RANK_PERIODIC, &damage, NULL, NULL, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_deep_wounds_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_deep_wounds_SpellScript();
        }
};

/// Updated 4.3.4
class spell_warr_execute : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleEffect(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            if (GetHitUnit())
            {
                SpellInfo const* spellInfo = GetSpellInfo();
                int32 rageUsed = std::min<int32>(200, caster->GetPower(POWER_RAGE));
                int32 newRage = std::max<int32>(0, caster->GetPower(POWER_RAGE) - rageUsed);

                // Sudden Death rage save
                if (AuraEffect* aurEff = caster->GetAuraEffect(SPELL_AURA_PROC_TRIGGER_SPELL, SPELLFAMILY_GENERIC, WARRIOR_ICON_ID_SUDDEN_DEATH, EFFECT_0))
                {
                    int32 ragesave = aurEff->GetSpellInfo()->Effects[EFFECT_0].CalcValue() * 10;
                    newRage = std::max(newRage, ragesave);
                }

                caster->SetPower(POWER_RAGE, uint32(newRage));
                /// Formula taken from the DBC: "${10+$AP*0.437*$m1/100}"
                int32 baseDamage = GetEffectValue() + int32(10 + caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.437f * GetEffectValue() / 100.0f);
                /// Formula taken from the DBC: "${$ap*0.874*$m1/100-1} = 20 rage"
                int32 moreDamage = int32(rageUsed * (caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.874f * GetEffectValue() / 100.0f - 1) / 200);
                SetEffectDamage(baseDamage + moreDamage);
            }
        }

        void Register()
        {
            OnEffectLaunchTarget += SpellEffectFn(script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_warr_execute()
        : SpellScriptLoader("spell_warr_execute")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};
// 58387 - Glyph of Sunder Armor
class spell_warr_glyph_of_sunder_armor : public SpellScriptLoader
{
    public:
        spell_warr_glyph_of_sunder_armor() : SpellScriptLoader("spell_warr_glyph_of_sunder_armor") { }

        class spell_warr_glyph_of_sunder_armor_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_glyph_of_sunder_armor_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_SUNDER_ARMOR))
                    return false;
                return true;
            }

            bool Load() override
            {
                _target = NULL;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                _target = GetTarget()->SelectNearbyTarget(eventInfo.GetProcTarget());
                return _target;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(_target, SPELL_WARRIOR_SUNDER_ARMOR, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_warr_glyph_of_sunder_armor_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warr_glyph_of_sunder_armor_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }

        private:
            Unit* _target;
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warr_glyph_of_sunder_armor_AuraScript();
        }
};

// 1715 - Hamstring
/// Updated 4.3.4
class spell_warr_hamstring : public SpellScriptLoader
{
    public:
        spell_warr_hamstring() : SpellScriptLoader("spell_warr_hamstring") { }

        class spell_warr_hamstring_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_hamstring_SpellScript);

            void HandleHamstring()
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                if (!caster && !target)
                    return;

                Player* player = caster->ToPlayer();
                if (!player)
                    return;

                // Look for Improved Hamstring
                if ((player->HasAura(12289) || player->HasAura(12668)) && !player->HasSpellCooldown(23694))
                {
                    // Trigger immobilize only if Hamstring is already applied.
                    if (target->HasAura(1715, player->GetGUID()))
                    {
                        player->CastSpell(target, 23694, true);
                        player->AddSpellCooldown(23694, 0, (player->HasAura(12289) ? 60000 : 30000));
                    }
                }
            }

            void Register()
            {
                BeforeHit += SpellHitFn(spell_warr_hamstring_SpellScript::HandleHamstring);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_hamstring_SpellScript();
        }
};

class spell_warr_heroic_leap : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        SpellCastResult CheckCast()
        {
            // Cannot cast while rooted
            if (GetCaster()->HasUnitState(UNIT_STATE_ROOT))
                return SPELL_FAILED_ROOTED;
            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_warr_heroic_leap()
        : SpellScriptLoader("spell_warr_heroic_leap")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 80128, 80129 - Impending Victory
class spell_warr_impending_victory : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();

            return caster && target && target->HasAuraState(AURA_STATE_HEALTHLESS_20_PERCENT);
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();

            uint32 const spellId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
            int32 const bp = aurEff->GetAmount();
            caster->CastCustomSpell(caster, spellId, &bp, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_warr_impending_victory()
        : SpellScriptLoader("spell_warr_impending_victory")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 59725 - Improved Spell Reflection
class spell_warr_improved_spell_reflection : public SpellScriptLoader
{
    public:
        spell_warr_improved_spell_reflection() : SpellScriptLoader("spell_warr_improved_spell_reflection") { }

        class spell_warr_improved_spell_reflection_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_improved_spell_reflection_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                if (GetCaster())
                    unitList.remove(GetCaster());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_improved_spell_reflection_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_PARTY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_improved_spell_reflection_SpellScript();
        }
};

// 5246 - Intimidating Shout
class spell_warr_intimidating_shout : public SpellScriptLoader
{
    enum
    {
        INTIMIDATING_SHOUT_TRIGGERED_SPELL  = 20511,
        GLYPH_OF_INTIMIDATING_SHOUT_AURA    = 63327
    };

    public:
        spell_warr_intimidating_shout() : SpellScriptLoader("spell_warr_intimidating_shout") { }

        class spell_warr_intimidating_shout_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_intimidating_shout_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                if (unitList.empty())
                    return;

                unitList.remove(GetExplTargetWorldObject());

                if (unitList.size() > 5)
                    unitList.resize(5);

                if (Unit* const caster = GetCaster())
                    if (caster->HasAura(GLYPH_OF_INTIMIDATING_SHOUT_AURA)) // Cast this spell on all targets
                    {
                        for (auto it : unitList)
                            GetCaster()->CastSpell(it->ToUnit(), INTIMIDATING_SHOUT_TRIGGERED_SPELL, true);

                        unitList.clear(); // To prevent default actions on these targets
                    }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_intimidating_shout_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_intimidating_shout_SpellScript::FilterTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_intimidating_shout_SpellScript();
        }
};

// -84583 Lambs to the Slaughter
class spell_warr_lambs_to_the_slaughter : public SpellScriptLoader
{
    public:
        spell_warr_lambs_to_the_slaughter() : SpellScriptLoader("spell_warr_lambs_to_the_slaughter") { }

        class spell_warr_lambs_to_the_slaughter_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_lambs_to_the_slaughter_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_MORTAL_STRIKE) ||
                    !sSpellMgr->GetSpellInfo(SPELL_WARRIOR_REND))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                if (Aura* aur = eventInfo.GetProcTarget()->GetAura(SPELL_WARRIOR_REND, GetTarget()->GetGUID()))
                {
                    aur->SetDuration(aur->GetSpellInfo()->GetMaxDuration(), true);
                    aur->RecalculateAmountOfEffects();
                }

            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warr_lambs_to_the_slaughter_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warr_lambs_to_the_slaughter_AuraScript();
        }
};

// 12975 - Last Stand
/// Updated 4.3.4
class spell_warr_last_stand : public SpellScriptLoader
{
    public:
        spell_warr_last_stand() : SpellScriptLoader("spell_warr_last_stand") { }

        class spell_warr_last_stand_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_last_stand_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_LAST_STAND_TRIGGERED))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    int32 healthModSpellBasePoints0 = int32(caster->CountPctFromMaxHealth(GetEffectValue()));
                    caster->CastCustomSpell(caster, SPELL_WARRIOR_LAST_STAND_TRIGGERED, &healthModSpellBasePoints0, NULL, NULL, true, NULL);
                }
            }

            void Register()
            {
                // add dummy effect spell handler to Last Stand
                OnEffectHit += SpellEffectFn(spell_warr_last_stand_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_last_stand_SpellScript();
        }
};

// 97462 - Rallying Cry
class spell_warr_rallying_cry : public SpellScriptLoader
{
    public:
        spell_warr_rallying_cry() : SpellScriptLoader("spell_warr_rallying_cry") { }

        class spell_warr_rallying_cry_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_rallying_cry_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_RALLYING_CRY))
                    return false;
                return true;
            }

            bool Load() override
            {
                return GetCaster()->GetTypeId() ==  TYPEID_PLAYER;
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                int32 basePoints0 = int32(GetHitUnit()->CountPctFromMaxHealth(GetEffectValue()));

                GetCaster()->CastCustomSpell(GetHitUnit(), SPELL_WARRIOR_RALLYING_CRY, &basePoints0, NULL, NULL, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_rallying_cry_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_warr_rallying_cry_SpellScript();
        }
};

// 94009 - Rend
class spell_warr_rend : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void CalculateAmount(AuraEffect const* aurEff, int32& amount, bool& canBeRecalculated)
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            // $0.25 * (($MWB + $mwb) / 2 + $AP / 14 * $MWS) bonus per tick
            float ap = caster->GetTotalAttackPowerValue(BASE_ATTACK);
            int32 mws = caster->GetAttackTime(BASE_ATTACK);
            float mwbMin = caster->GetWeaponDamageRange(BASE_ATTACK, MINDAMAGE);
            float mwbMax = caster->GetWeaponDamageRange(BASE_ATTACK, MAXDAMAGE);
            float mwb = ((mwbMin + mwbMax) / 2 + ap * mws / 14000) * 0.25f;

            amount += int32(caster->ApplyEffectModifiers(GetSpellInfo(), aurEff->GetEffIndex(), mwb));
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_warr_rend()
        : SpellScriptLoader("spell_warr_rend")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl();
    }
};

// 20230 - Retaliation
class spell_warr_retaliation : public SpellScriptLoader
{
    public:
        spell_warr_retaliation() : SpellScriptLoader("spell_warr_retaliation") { }

        class spell_warr_retaliation_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_retaliation_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_RETALIATION_DAMAGE))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                // caster is not stunned
                if (GetTarget()->HasUnitState(UNIT_STATE_STUNNED))
                    return false;
                // check attack comes not from behind
                return GetTarget()->isInFront(eventInfo.GetProcTarget(), M_PI);
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_WARRIOR_RETALIATION_DAMAGE, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_warr_retaliation_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warr_retaliation_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warr_retaliation_AuraScript();
        }
};

// 64382 - Shattering Throw
class spell_warr_shattering_throw : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl);

        bool _hasImmunity;

        bool Load()
        {
            _hasImmunity = false;
            return true;
        }

        void CheckAuras()
        {
            if (Unit* target = GetHitUnit())
                if (target->HasAuraWithMechanic(1 << MECHANIC_IMMUNE_SHIELD))
                    _hasImmunity = true;
        }

        void RemoveAura()
        {
            if (_hasImmunity && GetHitUnit())
                PreventHitAura();
        }

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (_hasImmunity)
            {
                SetHitDamage(0);
                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAurasWithMechanic(1 << MECHANIC_IMMUNE_SHIELD, AURA_REMOVE_BY_ENEMY_SPELL);
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            BeforeHit += SpellHitFn(spell_impl::CheckAuras);
            AfterHit += SpellHitFn(spell_impl::RemoveAura);
        }
    };

public:
    spell_warr_shattering_throw() : SpellScriptLoader("spell_warr_shattering_throw") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

// 1464 - Slam
/// Updated 4.3.4
class spell_warr_slam : public SpellScriptLoader
{
    public:
        spell_warr_slam() : SpellScriptLoader("spell_warr_slam") { }

        class spell_warr_slam_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_slam_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_SLAM))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                int32 bp0 = GetEffectValue();
                Player * caster = GetCaster()->ToPlayer();
                if (caster && GetHitUnit())
                {
                    caster->CastCustomSpell(GetHitUnit(), SPELL_WARRIOR_SLAM, &bp0, NULL, NULL, true, 0);
                    if (caster->HasAura(SPELL_WARRIOR_SINGLE_MINDED_FURY))
                    {
                        // Must dual-wield one-hand weapons
                        Item* mainHand = caster->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);
                        Item* offHand = caster->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);
                        if (!mainHand || !offHand)
                            return;
                        if ((mainHand->GetTemplate()->InventoryType == INVTYPE_WEAPON || mainHand->GetTemplate()->InventoryType == INVTYPE_WEAPONMAINHAND)
                            && (offHand->GetTemplate()->InventoryType == INVTYPE_WEAPON || offHand->GetTemplate()->InventoryType == INVTYPE_WEAPONOFFHAND))
                        {
                            caster->CastSpell(GetHitUnit(), SPELL_WARRIOR_SLAM_OFFHAND, true, offHand);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_slam_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_slam_SpellScript();
        }
};

// 76838 - Mastery: Strikes of Opportunity
class spell_warr_strikes_of_opportunity : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            OPPORTUNITY_STRIKE = 76858
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const procSpell = eventInfo.GetSpellInfo();
            return !procSpell || (procSpell->Id != OPPORTUNITY_STRIKE && procSpell->Id != SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK);
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            if (!roll_chance_i(aurEff->GetAmount()))
                return;

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            if (caster && target)
                caster->CastSpell(target, OPPORTUNITY_STRIKE, true);
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_warr_strikes_of_opportunity()
        : SpellScriptLoader("spell_warr_strikes_of_opportunity")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 12328, 18765, 35429 - Sweeping Strikes
class spell_warr_sweeping_strikes : public SpellScriptLoader
{
    public:
        spell_warr_sweeping_strikes() : SpellScriptLoader("spell_warr_sweeping_strikes") { }

        class spell_warr_sweeping_strikes_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_sweeping_strikes_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK))
                    return false;
                return true;
            }

            bool Load()
            {
                _procTarget = NULL;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                _procTarget = eventInfo.GetActor()->SelectNearbyTarget(eventInfo.GetProcTarget());
                return _procTarget;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(_procTarget, SPELL_WARRIOR_SWEEPING_STRIKES_EXTRA_ATTACK, true, NULL, aurEff);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_warr_sweeping_strikes_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warr_sweeping_strikes_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }

        private:
            Unit* _procTarget;
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warr_sweeping_strikes_AuraScript();
        }
};

// -46951 - Sword and Board
class spell_warr_sword_and_board : public SpellScriptLoader
{
    public:
        spell_warr_sword_and_board() : SpellScriptLoader("spell_warr_sword_and_board") { }

        class spell_warr_sword_and_board_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_sword_and_board_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_SHIELD_SLAM))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                // Remove cooldown on Shield Slam
                if (Player* player = GetTarget()->ToPlayer())
                    player->RemoveSpellCooldown(SPELL_WARRIOR_SHIELD_SLAM, true);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_warr_sword_and_board_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_warr_sword_and_board_AuraScript();
        }
};

// 6343 Thunder Clap
class spell_warr_thunder_clap : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            BLOOD_AND_THUNDER_R1 = 84614,
            REND_DOT             = 94009
        };

        bool m_castRend;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(84614, EFFECT_0);
            return eff && roll_chance_i(eff->GetAmount());
        }

        void CheckForRend(WorldObjectList &unitList)
        {
            Unit const * const caster = GetCaster();
            for (WorldObjectList::const_iterator i = unitList.begin(); i != unitList.end(); ++i)
            {
                Unit const * const target = (*i)->ToUnit();
                if (target && target->HasAura(REND_DOT, caster->GetGUID()))
                {
                    m_castRend = true;
                    return;
                }
            }
            m_castRend = false;
        }

        void HandleAfterHit()
        {
            if (!m_castRend)
                return;

            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (caster && target)
                caster->CastSpell(target, REND_DOT, true);
        }


        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::CheckForRend, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_warr_thunder_clap()
        : SpellScriptLoader("spell_warr_thunder_clap")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 34428 - Victory Rush
class spell_warr_victory_rush : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            VICTORIOUS = 82368
        };

        void ChangeDamage(SpellEffIndex)
        {
            SetHitDamage(GetHitDamage() * GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK) / 100.0f);
        }

        void ChangeHeal(SpellEffIndex)
        {
            if (AuraEffect const* const aurEff = GetCaster()->GetAuraEffect(VICTORIOUS, EFFECT_0))
                SetEffectValue(aurEff->GetAmount());
        }

        void HandleOnCast()
        {
            GetCaster()->RemoveAurasDueToSpell(32216);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeHeal, EFFECT_2, SPELL_EFFECT_HEAL_PCT);
            OnCast += SpellCastFn(script_impl::HandleOnCast);
        }
    };

public:
    spell_warr_victory_rush()
        : SpellScriptLoader("spell_warr_victory_rush")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 50720 - Vigilance
class spell_warr_vigilance : public SpellScriptLoader
{
    public:
        spell_warr_vigilance() : SpellScriptLoader("spell_warr_vigilance") { }

        class spell_warr_vigilance_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_vigilance_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_VIGILANCE_PROC))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_WARRIOR_VIGILANCE_REDIRECT_THREAT))
                    return false;
                return true;
            }

            bool Load()
            {
                _procTarget = NULL;
                return true;
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    GetTarget()->CastSpell(caster, SPELL_WARRIOR_VIGILANCE_REDIRECT_THREAT, true);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->ResetRedirectThreat();
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                _procTarget = GetCaster();
                return _procTarget;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                // Remove aura if caster doesn't have it anymore (talent-spec change)
                if (!_procTarget->HasSpell(50720))
                {
                    GetTarget()->RemoveAurasDueToSpell(50720, _procTarget->GetGUID());
                    return;
                }

                GetTarget()->CastSpell(_procTarget, SPELL_WARRIOR_VIGILANCE_PROC, true, NULL, aurEff);

                // Transfer Vengeance to warrior
                int32 bp = eventInfo.GetDamageInfo()->GetDamage() * 0.33f + 0.5f;
                bp = CalculatePct(bp, aurEff->GetSpellInfo()->Effects[EFFECT_1].BasePoints);
                if (eventInfo.GetActor() && eventInfo.GetActor()->ToCreature())
                {
                    _procTarget->AddNpcDamageTaken(bp, 0);
                    if (!_procTarget->HasAura(76691))
                        _procTarget->CastCustomSpell(_procTarget, 76691, &bp, &bp, &bp, true);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_warr_vigilance_AuraScript::HandleApply, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                OnEffectRemove += AuraEffectRemoveFn(spell_warr_vigilance_AuraScript::HandleRemove, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                DoCheckProc += AuraCheckProcFn(spell_warr_vigilance_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_warr_vigilance_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }

        private:
            Unit* _procTarget;
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warr_vigilance_AuraScript();
        }
};

// 50725 - Vigilance
class spell_warr_vigilance_trigger : public SpellScriptLoader
{
    public:
        spell_warr_vigilance_trigger() : SpellScriptLoader("spell_warr_vigilance_trigger") { }

        class spell_warr_vigilance_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_vigilance_trigger_SpellScript);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                // Remove Taunt cooldown
                if (Player* target = GetHitPlayer())
                    target->RemoveSpellCooldown(SPELL_WARRIOR_TAUNT, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warr_vigilance_trigger_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_vigilance_trigger_SpellScript();
        }
};

// 1680 - Whirlwind
class spell_warr_whirlwind : public SpellScriptLoader
{
    public:
        spell_warr_whirlwind() : SpellScriptLoader("spell_warr_whirlwind") { }

        class spell_warr_whirlwind_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warr_whirlwind_SpellScript);

            void CountTargets(WorldObjectList& targetList)
            {
                _targetCount = targetList.size();
            }

            void HandleReduce()
            {
                // Reduce whirlwind cooldown by 4 sec if it hits 4 or more targets
                if (_targetCount >= 4)
                    if (GetCaster() && GetCaster()->GetTypeId() == TYPEID_PLAYER)
                        GetCaster()->ToPlayer()->ReduceSpellCooldown(1680, 6000);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_warr_whirlwind_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                AfterCast += SpellCastFn(spell_warr_whirlwind_SpellScript::HandleReduce);
            }

        private:
            uint32 _targetCount;
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_warr_whirlwind_SpellScript();
        }
};

// 871 - Shield Wall
class spell_warr_shield_wall : public SpellScriptLoader
{
    public:
        spell_warr_shield_wall() : SpellScriptLoader("spell_warr_shield_wall") { }

        class spell_warr_shield_wall_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_warr_shield_wall_AuraScript);

            void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                Player * const target = GetTarget()->ToPlayer();
                if (!target || !target->GetGroup())
                    return;

                // Warrior T13 Protection 4P Bonus
                if (AuraEffect const * const eff = target->GetAuraEffect(105911, EFFECT_0))
                    for (GroupReference* itr = target->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
                        if (Player* player = itr->GetSource())
                        {
                            // Hacky, should check for range too. This is to prevent modifying group members across maps during map updates (which is where spells are handled).
                            if (!player->IsInMap(target))
                                continue;

                            // Do not re-cast on self
                            if (target == player || player->HasAura(GetId()))
                                continue;

                            player->CastCustomSpell(GetId(), SPELLVALUE_BASE_POINT0, CalculatePct(aurEff->GetAmount(), eff->GetAmount()), player, true/*, NULL, eff, target->GetGUID()*/);
                        }
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(spell_warr_shield_wall_AuraScript::AfterApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_warr_shield_wall_AuraScript();
        }
};

// 2565 - Shield Block
class spell_warr_shield_block : public SpellScriptLoader
{
public:
    spell_warr_shield_block() : SpellScriptLoader("spell_warr_shield_block") { }

    class spell_warr_shield_block_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_warr_shield_block_AuraScript);

        void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* caster = GetCaster())
                if (AuraEffect* effect = GetAura()->GetEffect(EFFECT_2))
                    effect->RecalculateAmount(caster);
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &/*canBeRecalculated*/)
        {
            if (Unit* const caster = GetCaster())
                if (Player* player = caster->ToPlayer())
                {
                    float avoidance = player->GetFloatValue(PLAYER_BLOCK_PERCENTAGE) + player->GetFloatValue(PLAYER_DODGE_PERCENTAGE) + player->GetFloatValue(PLAYER_PARRY_PERCENTAGE);
                    amount = avoidance > 100 ? avoidance - 100 : 0;
                }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_warr_shield_block_AuraScript::CalculateAmount, EFFECT_2, SPELL_AURA_MOD_BLOCK_CRIT_CHANCE);
            AfterEffectApply += AuraEffectApplyFn(spell_warr_shield_block_AuraScript::AfterApply, EFFECT_2, SPELL_AURA_MOD_BLOCK_CRIT_CHANCE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_warr_shield_block_AuraScript();
    }
};

// Intervene
class spell_warr_intervene : public SpellScriptLoader
{
public:
    spell_warr_intervene() : SpellScriptLoader("spell_warr_intervene") { }

    class spell_warr_intervene_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_warr_intervene_SpellScript);

        void HandleAfterHit()
        {
            GetHitUnit()->CastSpell(GetHitUnit(), 59667, true);
        }

        void Register() override
        {
            AfterHit += SpellHitFn(spell_warr_intervene_SpellScript::HandleAfterHit);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_warr_intervene_SpellScript();
    }
};

void AddSC_warrior_spell_scripts()
{
    new spell_warr_bladestorm();
    new spell_warr_bloodthirst();
    new spell_warr_bloodthirst_heal();
    new spell_warr_charge();
    new spell_warr_colossus_smash();
    new spell_warr_concussion_blow();
    new spell_warr_deep_wounds();
    new spell_warr_execute();
    new spell_warr_glyph_of_sunder_armor();
    new spell_warr_hamstring();
    new spell_warr_heroic_leap();
    new spell_warr_impending_victory();
    new spell_warr_improved_spell_reflection();
    new spell_warr_intimidating_shout();
    new spell_warr_lambs_to_the_slaughter();
    new spell_warr_last_stand();
    new spell_warr_rallying_cry();
    new spell_warr_rend();
    new spell_warr_retaliation();
    new spell_warr_shattering_throw();
    new spell_warr_slam();
    new spell_warr_strikes_of_opportunity();
    new spell_warr_sweeping_strikes();
    new spell_warr_sword_and_board();
    new spell_warr_thunder_clap();
    new spell_warr_victory_rush();
    new spell_warr_vigilance();
    new spell_warr_vigilance_trigger();
    new spell_warr_whirlwind();
    new spell_warr_shield_wall();
    new spell_warr_shield_block();
    new spell_warr_intercept();
    new spell_warr_intervene();
}
