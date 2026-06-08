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
 * Scripts for spells with SPELLFAMILY_DEATHKNIGHT and SPELLFAMILY_GENERIC spells used by deathknight players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_dk_".
 */

#include "Battleground.h"
#include "Player.h"
#include "Pet.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "Group.h"

enum DeathKnightSpells
{
    SPELL_DK_ANTI_MAGIC_SHELL_TALENT            = 51052,
    SPELL_DK_BLOOD_BOIL_TRIGGERED               = 65658,
    SPELL_DK_CORPSE_EXPLOSION_TRIGGERED         = 43999,
    SPELL_DK_CORPSE_EXPLOSION_VISUAL            = 51270,
    SPELL_DK_GHOUL_EXPLODE                      = 47496,
    SPELL_DK_RUNE_TAP                           = 48982,
    SPELL_DK_RUNIC_POWER_ENERGIZE               = 49088,
    SPELL_DK_BLOOD_PRESENCE                     = 48266,
    SPELL_DK_IMPROVED_BLOOD_PRESENCE_TRIGGERED  = 63611,
    SPELL_DK_UNHOLY_PRESENCE                    = 48265,
    SPELL_DK_IMPROVED_UNHOLY_PRESENCE_TRIGGERED = 63622,
    SPELL_DK_WILL_OF_THE_NECROPOLIS             = 96171,
    SPELL_DK_SCENT_OF_BLOOD                     = 50422,
};

enum DeathKnightSpellIcons
{
    DK_ICON_ID_IMPROVED_DEATH_STRIKE            = 2751
};

enum DKPetCalculate
{
    SPELL_DEATH_KNIGHT_RUNE_WEAPON_02   = 51906,
    SPELL_DEATH_KNIGHT_PET_SCALING_01   = 54566,
    SPELL_DEATH_KNIGHT_PET_SCALING_02   = 51996,
    SPELL_DEATH_KNIGHT_PET_SCALING_03   = 61697,
    SPELL_NIGHT_OF_THE_DEAD             = 55620,
    ENTRY_ARMY_OF_THE_DEAD_GHOUL        = 24207,
    SPELL_DEATH_KNIGHT_GLYPH_OF_GHOUL   = 58686,
};

// 50462 - Anti-Magic Shell (on raid member)
class spell_dk_anti_magic_shell_raid : public SpellScriptLoader
{
    public:
        spell_dk_anti_magic_shell_raid() : SpellScriptLoader("spell_dk_anti_magic_shell_raid") { }

        class spell_dk_anti_magic_shell_raid_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_anti_magic_shell_raid_AuraScript);

            uint32 absorbPct;

            bool Load()
            {
                absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue(GetCaster());
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                /// @todo this should absorb limited amount of damage, but no info on calculation formula
                amount = -1;
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                absorbAmount = CalculatePct(dmgInfo.GetDamage(), absorbPct);
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_anti_magic_shell_raid_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                OnEffectAbsorb += AuraEffectAbsorbFn(spell_dk_anti_magic_shell_raid_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dk_anti_magic_shell_raid_AuraScript();
        }
};

// 48707 - Anti-Magic Shell (on self)
class spell_dk_anti_magic_shell_self : public SpellScriptLoader
{
    public:
        spell_dk_anti_magic_shell_self() : SpellScriptLoader("spell_dk_anti_magic_shell_self") { }

        class spell_dk_anti_magic_shell_self_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_anti_magic_shell_self_AuraScript);

            uint32 absorbPct, hpPct;
            bool Load()
            {
                absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue(GetCaster());
                hpPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue(GetCaster());
                return true;
            }

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_RUNIC_POWER_ENERGIZE))
                    return false;
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                amount = GetCaster()->CountPctFromMaxHealth(hpPct);
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                absorbAmount = std::min(CalculatePct(dmgInfo.GetDamage(), absorbPct), GetTarget()->CountPctFromMaxHealth(hpPct));
            }

            void Trigger(AuraEffect* aurEff, DamageInfo & /*dmgInfo*/, uint32& absorbAmount)
            {
                Unit* target = GetTarget();

                // Magic Suppression
                if (AuraEffect* aurEff = target->GetAuraEffectOfRankedSpell(49224, EFFECT_0))
                {
                    float damagePerRp = 540.0f;
                    switch (aurEff->GetId())
                    {
                    case 49610:
                        damagePerRp *= 0.66f;
                        break;
                    case 49611:
                        damagePerRp *= 0.33f;
                        break;
                    }

                    // Guessed
                    int32 energizeAmount = (absorbAmount / damagePerRp) * 10.0f;
                    target->CastCustomSpell(target, SPELL_DK_RUNIC_POWER_ENERGIZE, &energizeAmount, NULL, NULL, true, NULL, aurEff);
                }
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_anti_magic_shell_self_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                OnEffectAbsorb += AuraEffectAbsorbFn(spell_dk_anti_magic_shell_self_AuraScript::Absorb, EFFECT_0);
                AfterEffectAbsorb += AuraEffectAbsorbFn(spell_dk_anti_magic_shell_self_AuraScript::Trigger, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dk_anti_magic_shell_self_AuraScript();
        }
};

// 50461 - Anti-Magic Zone
class spell_dk_anti_magic_zone : public SpellScriptLoader
{
    public:
        spell_dk_anti_magic_zone() : SpellScriptLoader("spell_dk_anti_magic_zone") { }

        class spell_dk_anti_magic_zone_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_anti_magic_zone_AuraScript);

            uint32 absorbPct;

            bool Load()
            {
                absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue(GetCaster());
                return true;
            }

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_ANTI_MAGIC_SHELL_TALENT))
                    return false;
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                SpellInfo const* talentSpell = sSpellMgr->GetSpellInfo(SPELL_DK_ANTI_MAGIC_SHELL_TALENT);
                amount = talentSpell->Effects[EFFECT_0].CalcValue(GetCaster());
                if (Player* player = GetCaster()->ToPlayer())
                     amount += int32(2 * player->GetTotalAttackPowerValue(BASE_ATTACK));
            }

            void Absorb(AuraEffect* aurEff, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                absorbAmount = std::min(aurEff->GetAmount(), int32(CalculatePct(dmgInfo.GetDamage(), absorbPct)));
            }

            void Register()
            {
                 DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_anti_magic_zone_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                 OnEffectAbsorb += AuraEffectAbsorbFn(spell_dk_anti_magic_zone_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dk_anti_magic_zone_AuraScript();
        }
};

// 48721 - Blood Boil
class spell_dk_blood_boil : public SpellScriptLoader
{
    public:
        spell_dk_blood_boil() : SpellScriptLoader("spell_dk_blood_boil") { }

        class spell_dk_blood_boil_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dk_blood_boil_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_BLOOD_BOIL_TRIGGERED))
                    return false;
                return true;
            }

            bool Load()
            {
                _executed = false;
                return GetCaster()->GetTypeId() == TYPEID_PLAYER && GetCaster()->getClass() == CLASS_DEATH_KNIGHT;
            }

            void HandleAfterHit()
            {
                if (_executed || !GetHitUnit())
                    return;

                _executed = true;
                GetCaster()->CastSpell(GetCaster(), SPELL_DK_BLOOD_BOIL_TRIGGERED, true);
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_dk_blood_boil_SpellScript::HandleAfterHit);
            }

            bool _executed;
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dk_blood_boil_SpellScript();
        }
};

// 49222 - Bone Shild
class spell_dk_bone_shield : public SpellScriptLoader
{
    public:
        spell_dk_bone_shield() : SpellScriptLoader("spell_dk_bone_shield") { }

        class spell_dk_bone_shield_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_bone_shield_AuraScript);

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                if (Player * player = GetTarget()->ToPlayer())
                    if (player->HasSpellCooldown(std::numeric_limits<uint32>::max() - GetId()))
                        return false;
                return true;
            }

            void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                if (Player* player = GetTarget()->ToPlayer())
                    player->AddSpellCooldown(std::numeric_limits<uint32>::max() - GetId(), 0, 2 * IN_MILLISECONDS);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_dk_bone_shield_AuraScript::CheckProc);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dk_bone_shield_AuraScript();
        }
};

// 45524 - Chains of Ice
class spell_dk_chains_of_ice : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            CHILBLAINS_R1         = 50040,
            CHAINS_OF_ICE_ROOT_R1 = 96293,
            CHAINS_OF_ICE_ROOT_R2 = 96294
        };

        uint32 m_rootSpellId;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(CHILBLAINS_R1, EFFECT_0);
            if (!eff)
                return false;

            m_rootSpellId = (eff->GetId() == CHILBLAINS_R1)
                    ? CHAINS_OF_ICE_ROOT_R1 : CHAINS_OF_ICE_ROOT_R2;
            return true;
        }

        void HandleDummy(SpellEffIndex)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (caster && target)
                caster->CastSpell(target, m_rootSpellId, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
        }
    };

public:
    spell_dk_chains_of_ice()
        : SpellScriptLoader("spell_dk_chains_of_ice")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 77606 - Dark Simulacrum
class spell_dk_dark_simulacrum : public SpellScriptLoader
{
    enum
    {
        SPELL_DARK_SIMULACRUM_OVERRIDE      = 77616,
        SPELL_DARK_SIMULACRUM_DMG_BONUS     = 94984
    };

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* caster = aurEff->GetCaster();
            Unit* target = eventInfo.GetActor();
            const SpellInfo * spell = eventInfo.GetSpellInfo();

            if (!caster || !target || caster->GetTypeId() != TYPEID_PLAYER || !spell)
                return;

            // Used to bypass the checks below
            bool hardSkip = false;
            switch (spell->Id)
            {
                case 1122:  // Summon Infernal
                case 82676: // Summon Ring of Frost
                    hardSkip = true;
                    break;
            }

            if (!hardSkip)
            {
                bool hasManaCost = spell->PowerType == POWER_MANA && (spell->ManaCost || spell->ManaCostPercentage);
                if (!hasManaCost
                    || spell->DmgClass != SPELL_DAMAGE_CLASS_MAGIC
                    || spell->HasEffect(SPELL_EFFECT_SUMMON)
                    || spell->HasEffect(SPELL_EFFECT_SUMMON_PET)
                    || (spell->Stances && !(spell->AttributesEx2 & SPELL_ATTR2_NOT_NEED_SHAPESHIFT))
                    || spell->HasAura(SPELL_AURA_MOD_SHAPESHIFT))
                    return;
            }

            int32 spellId = spell->Id;
            int32 dmgBonus = target->SpellBaseDamageBonusDone(spell->GetSchoolMask());
            int32 healBonus = target->SpellBaseHealingBonusDone(spell->GetSchoolMask());

            caster->CastCustomSpell(caster, SPELL_DARK_SIMULACRUM_OVERRIDE, &spellId, NULL, NULL, true);
            caster->CastCustomSpell(caster, SPELL_DARK_SIMULACRUM_DMG_BONUS, &dmgBonus, &healBonus, NULL, true);

            caster->ToPlayer()->SetStolenSpell(spellId);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_dk_dark_simulacrum() : SpellScriptLoader("spell_dk_dark_simulacrum") { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 63560 - Dark Transformation
class spell_dk_dark_transformation : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SHADOW_INFUSION             = 91342,
            DARK_TRANSFORMATION_ENABLER = 93426
        };

        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();
            if (caster && target)
            {
                target->RemoveAurasDueToSpell(SHADOW_INFUSION);
                caster->RemoveAurasDueToSpell(DARK_TRANSFORMATION_ENABLER);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_dk_dark_transformation()
        : SpellScriptLoader("spell_dk_dark_transformation")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 96268 - Death's Advance
class spell_dk_deaths_advance : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        void HandlePeriodic(AuraEffect const *)
        {
            Player * const player = GetCaster()->ToPlayer();

            // While both unholy runes are on cooldown, duration is refreshed
            for (uint8 i = 0; i < 2; ++i)
                if (player->runeCanBeUsed(2 * RUNE_UNHOLY + i))
                    return;

            GetAura()->RefreshDuration();
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_dk_deaths_advance()
        : SpellScriptLoader("spell_dk_deaths_advance")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 47541, 52375, 59134 - Death Coil
class spell_dk_death_coil : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            DEATH_COIL_DAMAGE = 47632,
            DEATH_COIL_HEAL = 47633,
            SPELL_DK_ITEM_SIGIL_VENGEFUL_HEART = 64962,
        };

        bool Validate(SpellInfo const* /*spell*/)
        {
            return sSpellMgr->GetSpellInfo(DEATH_COIL_DAMAGE)
                    && sSpellMgr->GetSpellInfo(DEATH_COIL_HEAL);
        }

        SpellCastResult CheckCast()
        {
            Unit const * const target = GetExplTargetUnit();
            if (!target)
                return SPELL_FAILED_BAD_TARGETS;

            Unit const * const caster = GetCaster();

            if (!caster->IsFriendlyTo(target) && !caster->isInFront(target))
                return SPELL_FAILED_UNIT_NOT_INFRONT;
            if (target->IsFriendlyTo(caster) && target->GetCreatureType() != CREATURE_TYPE_UNDEAD)
                return SPELL_FAILED_BAD_TARGETS;

            return SPELL_CAST_OK;
        }

        void HandleDummy(SpellEffIndex)
        {
            int32 damage = GetEffectValue();
            Unit* caster = GetCaster();
            if (Unit* target = GetHitUnit())
            {
                if (caster->IsFriendlyTo(target))
                {
                    int32 bp = int32(damage * 3.5f);
                    caster->CastCustomSpell(target, DEATH_COIL_HEAL, &bp, NULL, NULL, true);
                }
                else
                {
                    if (AuraEffect const* auraEffect = caster->GetAuraEffect(SPELL_DK_ITEM_SIGIL_VENGEFUL_HEART, EFFECT_1))
                        damage += auraEffect->GetBaseAmount();
                    caster->CastCustomSpell(target, DEATH_COIL_DAMAGE, &damage, NULL, NULL, true);
                }
            }
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_dk_death_coil()
        : SpellScriptLoader("spell_dk_death_coil")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

// 52751 - Death Gate
class spell_dk_death_gate : public SpellScriptLoader
{
    public:
        spell_dk_death_gate() : SpellScriptLoader("spell_dk_death_gate") { }

        class spell_dk_death_gate_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dk_death_gate_SpellScript);

            SpellCastResult CheckClass()
            {
                if (GetCaster()->getClass() != CLASS_DEATH_KNIGHT)
                {
                    SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_MUST_BE_DEATH_KNIGHT);
                    return SPELL_FAILED_CUSTOM_ERROR;
                }

                return SPELL_CAST_OK;
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, GetEffectValue(), false);
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_dk_death_gate_SpellScript::CheckClass);
                OnEffectHitTarget += SpellEffectFn(spell_dk_death_gate_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dk_death_gate_SpellScript();
        }
};

// 49576 - Death Grip
class spell_dk_death_grip : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            DEATH_GRIP_PROC = 49560
        };

        void HandleDummy(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            Unit *caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (!caster || !target)
                return;

            // When this spell is reflected, DK is pulled to its target
            if (caster == target)
                caster = GetExplTargetUnit();

            caster->CastSpell(target, DEATH_GRIP_PROC, true);
        }

        void HandleOnHit()
        {
            Unit* target = GetHitUnit();
            if (target->ToCreature() && target->ToCreature()->IsDungeonBoss())
                return;

            SpellInfo const* triggered = sSpellMgr->GetSpellInfo(49560);
            Unit* caster = GetCaster();
            // Glyph of resilient grip
            if (AuraEffect* glyph = caster->GetAuraEffect(59309, EFFECT_0, caster->GetGUID()))
                if (target->IsImmunedToSpell(triggered))
                    caster->CastSpell(caster, 90289, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnHit += SpellHitFn(script_impl::HandleOnHit);
        }
    };

public:
    spell_dk_death_grip()
        : SpellScriptLoader("spell_dk_death_grip")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 49560 - Death Grip (procced)
class spell_dk_death_grip_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleDummy(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            Unit* const target = GetHitUnit();
            if (!target || target->HasAuraType(SPELL_AURA_DEFLECT_SPELLS))
                return;

            int32 const damage = GetEffectValue();
            Position const * const pos = GetExplTargetDest();

            target->CastSpell(*pos, damage, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }

    };

public:
    spell_dk_death_grip_proc()
        : SpellScriptLoader("spell_dk_death_grip_proc")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 48743 - Death Pact
class spell_dk_death_pact : public SpellScriptLoader
{
    public:
        spell_dk_death_pact() : SpellScriptLoader("spell_dk_death_pact") { }

        class spell_dk_death_pact_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dk_death_pact_SpellScript);

            SpellCastResult CheckCast()
            {
                // Check if we have valid targets, otherwise skip spell casting here
                if (Player* player = GetCaster()->ToPlayer())
                {
                    for (Unit::ControlList::const_iterator itr = player->m_Controlled.begin(); itr != player->m_Controlled.end(); ++itr)
                    {
                        Creature* undeadPet = (*itr)->ToCreature();
                        if (undeadPet
                                && undeadPet->IsAlive()
                                && undeadPet->GetOwnerGUID() == player->GetGUID()
                                && undeadPet->GetCreatureType() == CREATURE_TYPE_UNDEAD
                                && undeadPet->IsWithinDist(player, 100.0f, false))
                        {
                            return SPELL_CAST_OK;
                        }
                    }
                }

                return SPELL_FAILED_NO_PET;
            }

            void FilterTargets(WorldObjectList& targetList)
            {
                Unit* target = NULL;

                // First iterate for Ebon Gargoyle - it should have priority to be target
                for (WorldObjectList::iterator itr = targetList.begin(); itr != targetList.end(); ++itr)
                {
                    if (Unit* unit = (*itr)->ToUnit())
                        if (unit->GetOwnerGUID() == GetCaster()->GetGUID() && unit->GetEntry() == 27829)
                        {
                            target = unit;
                            break;
                        }
                }

                if (!target)
                {
                    for (WorldObjectList::iterator itr = targetList.begin(); itr != targetList.end(); ++itr)
                    {
                        if (Unit* unit = (*itr)->ToUnit())
                            if (unit->GetOwnerGUID() == GetCaster()->GetGUID() && unit->GetCreatureType() == CREATURE_TYPE_UNDEAD)
                            {
                                target = unit;
                                break;
                            }
                    }
                }

                targetList.clear();
                if (target)
                    targetList.push_back(target);
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_dk_death_pact_SpellScript::CheckCast);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dk_death_pact_SpellScript::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ALLY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dk_death_pact_SpellScript();
        }
};

// 50034, 54637, 56835 - Death Rune (checker)
class spell_dk_death_rune_checker : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER && caster->getClass() == CLASS_DEATH_KNIGHT;
        }

        void HandleEffectRemove(AuraEffect const *eff, AuraEffectHandleModes)
        {
            GetCaster()->ToPlayer()->RemoveRunesByAuraEffect(eff);
        }

        void HandlePeriodic(AuraEffect const *eff)
        {
            GetCaster()->ToPlayer()->RemoveRunesByAuraEffect(eff);
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_dk_death_rune_checker()
        : SpellScriptLoader("spell_dk_death_rune_checker")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 49998 - Death Strike
class spell_dk_death_strike : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_IMPROVED_DEATH_STRIKE_R1 = 62905,
            SPELL_DEATH_STRIKE_HEAL        = 45470,
            SPELL_BLOOD_SHIELD             = 77513,
            SPELL_BLOOD_SHIELD_ABSORB      = 77535,
            SPELL_DARK_SUCCOR              = 101568,
            SPELL_FROST_PRESENCE           = 48266,
            SPELL_UNHOLY_PRESENCE          = 48265,
            SPELL_BLOOD_PRESENCE           = 48263
        };

        void HandleDummy(SpellEffIndex /* effIndex */)
        {
            Unit* const caster = GetCaster();

            int32 minValue = GetEffectValue();

            if (Aura* const glyph = caster->GetAura(SPELL_DARK_SUCCOR))
            {
                if (caster->HasAura(SPELL_FROST_PRESENCE) || caster->HasAura(SPELL_UNHOLY_PRESENCE))
                    minValue = glyph->GetEffect(EFFECT_0)->GetAmount();
                caster->RemoveAura(glyph);
            }

            float pct = GetSpellInfo()->Effects[EFFECT_0].DamageMultiplier / 100.0f;
            int32 damageHeal = caster->GetDamageTakenInPastSecs(5);
            int32 healthHeal = caster->CountPctFromMaxHealth(minValue);
            // Improved Death Strike
            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(SPELL_IMPROVED_DEATH_STRIKE_R1, EFFECT_2))
                pct *= (eff->GetAmount() + 100.0f) / 100.0f;

            int32 bp = std::max<int32>(healthHeal, damageHeal * pct);
            caster->CastCustomSpell(caster, SPELL_DEATH_STRIKE_HEAL, &bp, NULL, NULL, true);

            if (!caster->HasAura(SPELL_BLOOD_PRESENCE))
                return;

            if (AuraEffect const* const aurEff = caster->GetAuraEffect(SPELL_BLOOD_SHIELD, EFFECT_0))
            {
                bp *= aurEff->GetAmount() / 100.0f;
                if (AuraEffect const* const rem = caster->GetAuraEffect(SPELL_BLOOD_SHIELD_ABSORB, EFFECT_0))
                    bp += rem->GetAmount();
                // Max cap is DK's max HP
                bp = std::min<int32>(bp, caster->GetMaxHealth());
                caster->CastCustomSpell(caster, SPELL_BLOOD_SHIELD_ABSORB, &bp, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_2, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_dk_death_strike()
        : SpellScriptLoader("spell_dk_death_strike")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 55078, 55095 - Diseases
class spell_dk_disease : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            BLOOD_PLAGUE           = 55078,
            FROST_FEVER            = 55095,
            RESILIENT_INFECTION_R1 = 81338,
            ACTIVATE_RUNE          = 90721
        };

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
                return;

            Unit* const caster = GetCaster();
            if (!caster)
                return;

            {
                AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(RESILIENT_INFECTION_R1, EFFECT_0);
                if (!eff || !roll_chance_i(eff->GetAmount()))
                    return;
            }

            caster->CastCustomSpell(ACTIVATE_RUNE, GetId() == FROST_FEVER ? SPELLVALUE_BASE_POINT0 : SPELLVALUE_BASE_POINT1, 1, caster);
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_dk_disease()
        : SpellScriptLoader("spell_dk_disease")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 51099, 51160 - Ebon Plaguebringer
class spell_dk_ebon_plaguebringer : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            EBON_PLAGUE = 65142
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            int32 const bp = aurEff->GetAmount();
            caster->CastCustomSpell(target, EBON_PLAGUE, &bp, NULL, NULL, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_dk_ebon_plaguebringer()
        : SpellScriptLoader("spell_dk_ebon_plaguebringer")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 85948 - Festering Strike
class spell_dk_festering_strike : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_CHAINS_OF_ICE = 45524,
            SPELL_BLOOD_PLAGUE  = 55078,
            SPELL_FROST_FEVER   = 55095,
            SPELL_EBON_PLAGUE   = 65142
        };

        void HandleScript(SpellEffIndex)
        {
            static uint32 const toBeRefreshed[] = { SPELL_CHAINS_OF_ICE, SPELL_BLOOD_PLAGUE, SPELL_FROST_FEVER, SPELL_EBON_PLAGUE, 0 };

            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (!caster || !target)
                return;

            int32 const durationBoost = GetEffectValue() * IN_MILLISECONDS;

            for (uint32 const *spellIdPtr = toBeRefreshed; *spellIdPtr; ++spellIdPtr)
            {
                if (Aura * const aur = target->GetAura(*spellIdPtr, caster->GetGUID()))
                {
                    int32 duration = aur->GetDuration() + durationBoost;
                    if(duration > aur->GetMaxDuration())
                        aur->SetMaxDuration(duration);

                    aur->SetDuration(duration);
                    if (aur->GetSpellInfo()->HasAura(SPELL_AURA_PERIODIC_DAMAGE))
                        aur->RecalculateAmountOfEffects();
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_dk_festering_strike()
        : SpellScriptLoader("spell_dk_festering_strike")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 47496 - Explode, Ghoul spell for Corpse Explosion
class spell_dk_ghoul_explode : public SpellScriptLoader
{
    public:
        spell_dk_ghoul_explode() : SpellScriptLoader("spell_dk_ghoul_explode") { }

        class spell_dk_ghoul_explode_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dk_ghoul_explode_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_CORPSE_EXPLOSION_TRIGGERED))
                    return false;
                return true;
            }

            void Suicide(SpellEffIndex /*effIndex*/)
            {
                if (Unit* unitTarget = GetHitUnit())
                {
                    // Corpse Explosion (Suicide)
                    unitTarget->CastSpell(unitTarget, SPELL_DK_CORPSE_EXPLOSION_TRIGGERED, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_dk_ghoul_explode_SpellScript::Suicide, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dk_ghoul_explode_SpellScript();
        }
};

class spell_dk_merciless_combat : public SpellScriptLoader
{
    SpellEffIndex m_effIndex;
    SpellEffects m_spellEffect;

    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            MERCILESS_COMBAT_R1 = 49024
        };

        SpellEffIndex m_effIndex;
        SpellEffects m_spellEffect;

    public:
        script_impl(SpellEffIndex effIndex, SpellEffects spellEffect)
            : m_effIndex(effIndex)
            , m_spellEffect(spellEffect)
        { }

    private:
        void ChangeDamage(SpellEffIndex)
        {
            Unit const * const target = GetHitUnit();
            if (!target || !target->HasAuraState(AURA_STATE_HEALTHLESS_35_PERCENT))
                return;

            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(MERCILESS_COMBAT_R1, EFFECT_0);
            if (!eff)
                return;

            int32 damage = GetHitDamage();
            SetHitDamage(AddPct(damage, eff->GetAmount()));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeDamage, m_effIndex, m_spellEffect);
        }
    };

public:
    spell_dk_merciless_combat(char const *name, SpellEffIndex effIndex, SpellEffects spellEffect)
        : SpellScriptLoader(name)
        , m_effIndex(effIndex)
        , m_spellEffect(spellEffect)
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl(m_effIndex, m_spellEffect);
    }
};

// 73975 - Necrotic Strike
class spell_dk_necrotic_strike : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void CalculateAmount(AuraEffect const * /*aurEff*/, int32 &amount, bool & /*canBeRecalculated*/)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetUnitOwner();
            if (!caster || !target)
                return;

            amount = (int32)(caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.70f);
            caster->ApplyResilience(target, &amount);

            if (AuraEffect const * const eff = target->GetAuraEffect(GetId(), EFFECT_0, caster->GetGUID()))
                amount += eff->GetAmount();
        }

        void Register()
        {
             DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_HEAL_ABSORB);
        }
    };

public:
    spell_dk_necrotic_strike()
        : SpellScriptLoader("spell_dk_necrotic_strike")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 46584 - Raise Dead
class spell_dk_raise_dead : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            MASTER_OF_GHOULS = 52143
        };

        bool Load()
        {
            Unit* const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        SpellCastResult CheckCast()
        {
            if (GetCaster()->GetPetGUID())
                return SPELL_FAILED_ALREADY_HAVE_PET;

            return SPELL_CAST_OK;
        }

        void HandleScript(SpellEffIndex effIndex)
        {
            PreventHitEffect(effIndex);

            Unit* const caster = GetCaster();

            effIndex = caster->HasAura(MASTER_OF_GHOULS) ? EFFECT_1 : EFFECT_0;
            uint32 const spellId = GetSpellInfo()->Effects[effIndex].BasePoints;

            caster->ToPlayer()->RemoveSpellCooldown(spellId);
            caster->CastSpell(caster, spellId, true);
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_dk_raise_dead()
        : SpellScriptLoader("spell_dk_raise_dead")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 56817 - Rune Strike
class spell_dk_rune_strike_trigger : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_BLOOD_PRESENCE = 48263
        };

        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            if (target && !target->HasAura(SPELL_BLOOD_PRESENCE))
                target->ModifyAuraState(AURA_STATE_DEFENSE, true);
        }

        void HandleEffectRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            if (target && !target->HasAura(SPELL_BLOOD_PRESENCE))
                target->ModifyAuraState(AURA_STATE_DEFENSE, false);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_dk_rune_strike_trigger()
        : SpellScriptLoader("spell_dk_rune_strike_trigger")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 50421 - Scent of Blood
class spell_dk_scent_of_blood : public SpellScriptLoader
{
    public:
        spell_dk_scent_of_blood() : SpellScriptLoader("spell_dk_scent_of_blood") { }

        class spell_dk_scent_of_blood_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_scent_of_blood_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_SCENT_OF_BLOOD))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_DK_SCENT_OF_BLOOD, true, NULL, aurEff);
                GetTarget()->RemoveAuraFromStack(GetId());
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_dk_scent_of_blood_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dk_scent_of_blood_AuraScript();
        }
};

// -48965 - Shadow Infusion
class spell_dk_shadow_infusion : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { DARK_TRANSFORMATION = 63560 };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            if (!caster
                    || caster->GetTypeId() != TYPEID_PLAYER
                    || caster->HasAuraType(SPELL_AURA_ARENA_PREPARATION)
                    || caster->HasAura(SPELL_PREPARATION))
            {
                return false;
            }

            Pet const * const pet = caster->ToPlayer()->GetPet();
            if (!pet || pet->HasAura(DARK_TRANSFORMATION))
                return false;

            return true;
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
        }
    };

public:
    spell_dk_shadow_infusion()
        : SpellScriptLoader("spell_dk_shadow_infusion")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 91342 - Shadow Infusion (procced)
class spell_dk_shadow_infusion_proc : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { DARK_TRANSFORMATION_ENABLER = 93426 };

        void HandleEffectApply(AuraEffect const *aurEff, AuraEffectHandleModes)
        {
            if (aurEff->GetBase()->GetStackAmount() == aurEff->GetSpellInfo()->StackAmount)
            {
                Unit* const owner = GetTarget()->GetOwner();
                if (Aura * const aur = owner->GetAura(DARK_TRANSFORMATION_ENABLER))
                    aur->RefreshDuration();
                else
                    owner->CastSpell(owner, DARK_TRANSFORMATION_ENABLER, true);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_dk_shadow_infusion_proc()
        : SpellScriptLoader("spell_dk_shadow_infusion_proc")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 55090 - Scourge Strike (55265, 55270, 55271)
class spell_dk_scourge_strike : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            ITEM_T8_MELEE_4P_BONUS = 64736,
            SCOURGE_STRIKE_TRIGGERED = 70890
        };

        float multiplier;

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            return sSpellMgr->GetSpellInfo(SCOURGE_STRIKE_TRIGGERED) != NULL;
        }

        bool Load()
        {
            multiplier = 1.0f;
            return true;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Unit const * const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (!caster || !target)
                return;

            multiplier = GetEffectValue() * target->GetDiseasesByCaster(caster->GetGUID()) / 100.f;
            if (AuraEffect const* aurEff = caster->GetAuraEffect(ITEM_T8_MELEE_4P_BONUS, EFFECT_0))
                AddPct(multiplier, aurEff->GetAmount());
        }

        void HandleAfterHit()
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (caster && target)
            {
                int32 value = GetTrueDamage() * multiplier;
                // Dreadblade Mastery
                if (AuraEffect const * const mastery = caster->GetAuraEffect(77515, EFFECT_0))
                    AddPct(value, mastery->GetAmount());

                caster->CastCustomSpell(target, SCOURGE_STRIKE_TRIGGERED, &value, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_2, SPELL_EFFECT_DUMMY);
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_dk_scourge_strike()
        : SpellScriptLoader("spell_dk_scourge_strike")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl();
    }
};

// -65661 Threat of Thassarian
class spell_dk_threat_of_thassarian : public SpellScriptLoader
{
    public:
        spell_dk_threat_of_thassarian() : SpellScriptLoader("spell_dk_threat_of_thassarian") { }

        class spell_dk_threat_of_thassarian_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_threat_of_thassarian_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetSpellInfo() && GetUnitOwner()->haveOffhandWeapon();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                // Chance as basepoints for dummy aura
                if (!roll_chance_i(aurEff->GetAmount()))
                    return;

                uint32 triggered_spell_id = 0;
                switch (eventInfo.GetSpellInfo()->Id)
                {
                    case 49020: triggered_spell_id = 66198; break; // Obliterate
                    case 49143: triggered_spell_id = 66196; break; // Frost Strike
                    case 45462: triggered_spell_id = 66216; break; // Plague Strike
                    case 49998: triggered_spell_id = 66188; break; // Death Strike
                    case 56815: triggered_spell_id = 66217; break; // Rune Strike
                    case 45902: triggered_spell_id = 66215; break; // Blood Strike
                    default:
                        return;
                }
                GetUnitOwner()->CastSpell(eventInfo.GetProcTarget(), triggered_spell_id, true);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dk_threat_of_thassarian_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dk_threat_of_thassarian_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dk_threat_of_thassarian_AuraScript();
        }
};

// 49194 - Unholy Blight
class spell_dk_unholy_blight : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            UNHOLY_BLIGHT_PROC = 50536
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            SpellInfo const* unholyBlight = sSpellMgr->GetSpellInfo(UNHOLY_BLIGHT_PROC);
            if (!unholyBlight)
                return;

            int32 remaining = target->GetRemainingPeriodicAmount(caster->GetGUID(), UNHOLY_BLIGHT_PROC, SPELL_AURA_PERIODIC_DAMAGE);
            int32 bp0 = eventInfo.GetDamageInfo()->GetDamage() * aurEff->GetAmount() / 100;
            bp0 = remaining + bp0 / (unholyBlight->GetMaxDuration() / unholyBlight->Effects[0].Amplitude);

            caster->CastCustomSpell(target, UNHOLY_BLIGHT_PROC, &bp0, NULL, NULL, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_dk_unholy_blight()
        : SpellScriptLoader("spell_dk_unholy_blight")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// -52284 - Will of the Necropolis
class spell_dk_will_of_the_necropolis : public SpellScriptLoader
{
    public:
        spell_dk_will_of_the_necropolis() : SpellScriptLoader("spell_dk_will_of_the_necropolis") { }

        class spell_dk_will_of_the_necropolis_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dk_will_of_the_necropolis_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DK_WILL_OF_THE_NECROPOLIS))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                //! HACK due to currenct proc system implementation
                if (Player* player = GetTarget()->ToPlayer())
                    if (player->HasSpellCooldown(GetId()))
                        return false;

               return GetTarget()->HealthBelowPctDamaged(30, eventInfo.GetDamageInfo()->GetDamage());
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                GetTarget()->CastSpell(GetTarget(), SPELL_DK_WILL_OF_THE_NECROPOLIS, true, NULL, aurEff);

                if (Player* player = GetTarget()->ToPlayer())
                {
                    player->RemoveSpellCooldown(SPELL_DK_RUNE_TAP, true);
                    player->AddSpellCooldown(GetId(), 0, 45 * IN_MILLISECONDS);
                }
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dk_will_of_the_necropolis_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dk_will_of_the_necropolis_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL_WITH_VALUE);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dk_will_of_the_necropolis_AuraScript();
        }
};

// 50842 - Pestilence
class spell_dk_pestilence : public SpellScriptLoader
{
    public:
        spell_dk_pestilence() : SpellScriptLoader("spell_dk_pestilence") { }

        class spell_dk_pestilence_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dk_pestilence_SpellScript);

            enum
            {
                SPELL_PESTILENCE_PENALTY    = 76243,
                SPELL_PESTILENCE_ANIMATION  = 91939,
                SPELL_BLOOD_PLAGUE          = 55078,
                SPELL_FROST_FEVER           = 55095,
                SPELL_EBON_PLAGUE           = 65142,
                SPELL_EBON_PLAGUEBRINGER    = 51099,
                SPELL_EBON_PLAGUEBRINGER_R2 = 51160,
            };

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PESTILENCE_PENALTY))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_PESTILENCE_ANIMATION))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_BLOOD_PLAGUE))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_FROST_FEVER))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_EBON_PLAGUE))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_EBON_PLAGUEBRINGER))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_EBON_PLAGUEBRINGER_R2))
                    return false;
                return true;
            }

            void OnHitTarget(SpellEffIndex /*effIndex*/)
            {
                Unit const * const mainTarget = GetSpell()->m_targets.GetUnitTarget();
                Unit* m_caster = GetCaster();
                if (m_caster && mainTarget && mainTarget != GetHitUnit())
                {
                    // Damage Penalty
                    m_caster->AddAura(SPELL_PESTILENCE_PENALTY, m_caster);
                    // Blood Plague
                    if (mainTarget->HasAura(SPELL_BLOOD_PLAGUE))
                        m_caster->CastSpell(GetHitUnit(), SPELL_BLOOD_PLAGUE, true);
                    // Frost Fever
                    if (mainTarget->HasAura(SPELL_FROST_FEVER))
                        m_caster->CastSpell(GetHitUnit(), SPELL_FROST_FEVER, true);
                    // Ebon Plague
                    if (m_caster->HasAura(SPELL_EBON_PLAGUEBRINGER))
                    {
                        int32 bp = 15;
                        m_caster->CastCustomSpell(GetHitUnit(), SPELL_EBON_PLAGUE, &bp, NULL, NULL, true);
                    }
                    else if (m_caster->HasAura(SPELL_EBON_PLAGUEBRINGER_R2))
                        m_caster->CastSpell(GetHitUnit(), SPELL_EBON_PLAGUE, true);
                    // animation
                    m_caster->CastSpell(GetHitUnit(), SPELL_PESTILENCE_ANIMATION, true);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_dk_pestilence_SpellScript::OnHitTarget, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_dk_pestilence_SpellScript;
        }
};

// 55233 - Vampiric Blood
class spell_dk_vampiric_blood : public SpellScriptLoader
{
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        enum
        {
            T13_BLOOD_4P_BONUS = 105587,
            VAMPIRIC_BROOD     = 105588
        };

        void HandleBeforeHit()
        {
            Player * const caster = GetCaster()->ToPlayer();
            if (caster && caster->GetGroup() && caster->HasAura(T13_BLOOD_4P_BONUS))
                caster->CastSpell(caster, VAMPIRIC_BROOD, true);
        }

        void Register() override
        {
            BeforeHit += SpellHitFn(spell_script_impl::HandleBeforeHit);
        }
    };

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;
            amount = GetCaster()->CountPctFromMaxHealth(amount);
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_INCREASE_HEALTH);
        }
    };

public:
    spell_dk_vampiric_blood()
        : SpellScriptLoader("spell_dk_vampiric_blood")
    { }

    SpellScript * GetSpellScript() const override
    {
        return new spell_script_impl;
    }

    AuraScript * GetAuraScript() const override
    {
        return new aura_script_impl;
    }
};

class spell_dk_vampiric_brood : public SpellScriptLoader
{
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        void RemoveCaster(WorldObjectList &targets)
        {
            targets.remove(GetCaster());
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::RemoveCaster, EFFECT_0, TARGET_UNIT_CASTER_AREA_RAID);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::RemoveCaster, EFFECT_1, TARGET_UNIT_CASTER_AREA_RAID);
        }
    };

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        enum
        {
            VAMPIRIC_BLOOD          = 55233,
            GLYPH_OF_VAMPIRIC_BLOOD = 58676
        };

        bool hasGlyph_;

        bool Load() override
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            hasGlyph_ = caster->HasAura(GLYPH_OF_VAMPIRIC_BLOOD);
            return true;
        }

        void CalculateHealBonus(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;

            if (!hasGlyph_)
                return;

            SpellInfo const * const spell = sSpellMgr->GetSpellInfo(VAMPIRIC_BLOOD);
            amount = spell->Effects[EFFECT_0].CalcValue(GetCaster()) / 2;
        }

        void CalculateHealth(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;
            amount = hasGlyph_ ? 0 : GetCaster()->CountPctFromMaxHealth(amount);
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateHealBonus, EFFECT_0, SPELL_AURA_MOD_HEALING_PCT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateHealth, EFFECT_1, SPELL_AURA_MOD_INCREASE_HEALTH);
        }
    };

public:
    spell_dk_vampiric_brood()
        : SpellScriptLoader("spell_dk_vampiric_brood")
    { }

    SpellScript * GetSpellScript() const override
    {
        return new spell_script_impl;
    }

    AuraScript * GetAuraScript() const override
    {
        return new aura_script_impl;
    }
};

// Acherus Deathcharger - 48778
class spell_dk_summon_acherus_deathcharger : public SpellScriptLoader
{
public:
    spell_dk_summon_acherus_deathcharger() : SpellScriptLoader("spell_dk_summon_acherus_deathcharger") { }

    class spell_dk_summon_acherus_deathcharger_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_dk_summon_acherus_deathcharger_SpellScript);

        void HandleAfterCast()
        {
            enum
            {
                DK_SPELL_SUMMON_UNHOLY_MOUNT_VISUAL = 50772,
            };

            GetCaster()->CastSpell(GetCaster(), DK_SPELL_SUMMON_UNHOLY_MOUNT_VISUAL, true);
        }

        void Register()
        {
            AfterCast += SpellCastFn(spell_dk_summon_acherus_deathcharger_SpellScript::HandleAfterCast);
        }

    };

    SpellScript* GetSpellScript() const
    {
        return new spell_dk_summon_acherus_deathcharger_SpellScript();
    }
};

class spell_dk_avoidance_passive : public SpellScriptLoader
{
public:
    spell_dk_avoidance_passive() : SpellScriptLoader("spell_dk_avoidance_passive") { }

    class spell_dk_avoidance_passive_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_avoidance_passive_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAvoidanceAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (Unit* owner = pet->GetOwner())
                {
                    // Army of the dead ghoul
                    if (pet->GetEntry() == ENTRY_ARMY_OF_THE_DEAD_GHOUL)
                        amount = -90;
                    // Night of the dead
                    else if (Aura* aur = owner->GetAuraOfRankedSpell(SPELL_NIGHT_OF_THE_DEAD))
                        amount = aur->GetSpellInfo()->Effects[EFFECT_2].CalcValue();
                }
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_avoidance_passive_AuraScript::CalculateAvoidanceAmount, EFFECT_0, SPELL_AURA_MOD_CREATURE_AOE_DAMAGE_AVOIDANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_avoidance_passive_AuraScript();
    }
};

class spell_dk_pet_scaling_01 : public SpellScriptLoader
{
public:
    spell_dk_pet_scaling_01() : SpellScriptLoader("spell_dk_pet_scaling_01") { }

    class spell_dk_pet_scaling_01_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_pet_scaling_01_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            _tempHealth = 0;
            return true;
        }

        void CalculateStaminaAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (pet->IsGuardian())
                {
                    if (Unit* owner = pet->GetOwner())
                    {
                        float mod = 1.0f;
                        // Glyph of Raise dead
                        if (AuraEffect const* aurEff = owner->GetAuraEffect(58686, 0))
                            AddPct(mod, aurEff->GetAmount());

                        float ownerBonus = float(owner->GetStat(STAT_STAMINA)) * mod;
                        amount += ownerBonus;
                    }
                }
            }
        }

        void ApplyEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                if (_tempHealth)
                    pet->SetHealth(_tempHealth);
        }

        void RemoveEffect(AuraEffect const* /* aurEff */, AuraEffectHandleModes /*mode*/)
        {
            if (Unit* pet = GetUnitOwner())
                _tempHealth = pet->GetHealth();
        }

        void CalculateStrengthAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                if (!pet->IsGuardian())
                    return;

                Unit* owner = pet->GetOwner();
                if (!owner)
                    return;

                float mod = 1.0f;
                // Glyph of raise dead
                if (AuraEffect const* aurEff = owner->GetAuraEffect(58686, 0))
                    AddPct(mod, aurEff->GetAmount());

                float ownerBonus = float(owner->GetStat(STAT_STRENGTH)) * mod;
                amount += ownerBonus;
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(spell_dk_pet_scaling_01_AuraScript::RemoveEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            AfterEffectApply += AuraEffectApplyFn(spell_dk_pet_scaling_01_AuraScript::ApplyEffect, EFFECT_0, SPELL_AURA_MOD_STAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_01_AuraScript::CalculateStaminaAmount, EFFECT_0, SPELL_AURA_MOD_STAT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_01_AuraScript::CalculateStrengthAmount, EFFECT_1, SPELL_AURA_MOD_STAT);
        }

    private:
        uint32 _tempHealth;
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_pet_scaling_01_AuraScript();
    }
};

class spell_dk_pet_scaling_02 : public SpellScriptLoader
{
public:
    spell_dk_pet_scaling_02() : SpellScriptLoader("spell_dk_pet_scaling_02") { }

    class spell_dk_pet_scaling_02_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_pet_scaling_02_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountMeleeHaste(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                // For others recalculate it from:
                float haste = (1.0f / owner->GetFloatValue(PLAYER_FIELD_MOD_HASTE) * 100.0f) - 100.0f;
                amount = int32(haste);
            }
        }

        void CalculateBonusDamagePct(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;

            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                Unit::AuraEffectList const& auraDamagePctList = owner->GetAuraEffectsByType(SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
                for (Unit::AuraEffectList::const_iterator itr = auraDamagePctList.begin(); itr != auraDamagePctList.end(); ++itr)
                    if ((*itr)->GetMiscValue() & SPELL_SCHOOL_MASK_NORMAL)
                        amount += (*itr)->GetAmount();
            }
        }


        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_02_AuraScript::CalculateBonusDamagePct, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_02_AuraScript::CalculateAmountMeleeHaste, EFFECT_1, SPELL_AURA_MELEE_SLOW);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_pet_scaling_02_AuraScript();
    }
};

class spell_dk_pet_scaling_03 : public SpellScriptLoader
{
public:
    spell_dk_pet_scaling_03() : SpellScriptLoader("spell_dk_pet_scaling_03") { }

    class spell_dk_pet_scaling_03_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_pet_scaling_03_AuraScript);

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

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_03_AuraScript::CalculateAmountMeleeHit, EFFECT_0, SPELL_AURA_MOD_HIT_CHANCE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_03_AuraScript::CalculateAmountSpellHit, EFFECT_1, SPELL_AURA_MOD_SPELL_HIT_CHANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_pet_scaling_03_AuraScript();
    }
};

class spell_dk_pet_scaling_05 : public SpellScriptLoader
{
public:
    spell_dk_pet_scaling_05() : SpellScriptLoader("spell_dk_pet_scaling_05") { }

    class spell_dk_pet_scaling_05_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_pet_scaling_05_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountMeleeCrit(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;

            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
                amount = int32(owner->GetFloatValue(PLAYER_CRIT_PERCENTAGE));
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_pet_scaling_05_AuraScript::CalculateAmountMeleeCrit, EFFECT_0, SPELL_AURA_MOD_CRIT_PCT);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_pet_scaling_05_AuraScript();
    }
};

class spell_dk_rune_weapon_scaling_02 : public SpellScriptLoader
{
public:
    spell_dk_rune_weapon_scaling_02() : SpellScriptLoader("spell_dk_rune_weapon_scaling_02") { }

    class spell_dk_rune_weapon_scaling_02_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_rune_weapon_scaling_02_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->GetOwner() || GetCaster()->GetOwner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateDamageDoneAmount(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* pet = GetUnitOwner())
            {
                Unit* owner = pet->GetOwner();
                if (!owner)
                    return;

                if (pet->IsGuardian())
                    ((Guardian*)pet)->SetBonusDamage(owner->GetTotalAttackPowerValue(BASE_ATTACK));

                amount += owner->CalculateDamage(BASE_ATTACK, true, true);
            }
        }

        void CalculateAmountMeleeHaste(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->GetOwner()->ToPlayer())
            {
                // For others recalculate it from:
                float HasteMelee = 0.0f;
                // Increase hit from SPELL_AURA_MOD_HIT_CHANCE
                HasteMelee += (1 - owner->m_modAttackSpeedPct[BASE_ATTACK]) * 100;

                amount += int32(HasteMelee);
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_rune_weapon_scaling_02_AuraScript::CalculateDamageDoneAmount, EFFECT_0, SPELL_AURA_MOD_DAMAGE_DONE);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_rune_weapon_scaling_02_AuraScript::CalculateAmountMeleeHaste, EFFECT_1, SPELL_AURA_MELEE_SLOW);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dk_rune_weapon_scaling_02_AuraScript();
    }
};

// Blood tap
class spell_dk_blood_tap : public SpellScriptLoader
{
    class script_impl_aura : public AuraScript
    {
        PrepareAuraScript(script_impl_aura)

        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            PreventDefaultAction();
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl_aura::HandleEffectApply, EFFECT_1, SPELL_AURA_CONVERT_RUNE, AURA_EFFECT_HANDLE_REAL);
        }
    };

    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl);

        int32 runeToTransform;
        int32 alternativeRune;

        bool Load()
        {
            runeToTransform = 0;
            alternativeRune = 0;
            return true;
        }

        void BeforeActivateRune(SpellEffIndex)
        {
            Player* caster = GetCaster()->ToPlayer();
            if (!caster)
                return;

            for (uint8 i = 0; i < MAX_RUNES; ++i)
            {
                RuneType current = caster->GetCurrentRune(i);
                if (current == RUNE_BLOOD)
                {
                    if (!caster->runeCanBeUsed(i))
                    {
                        runeToTransform = i + 1;
                        break;
                    }
                    else if (!alternativeRune)
                        alternativeRune = i + 1;
                }
            }
        }
        
        void Transform()
        {
            Player* caster = GetCaster()->ToPlayer();
            if (!caster || (!runeToTransform && !alternativeRune))
                return;

            if (AuraEffect* aurEff = caster->GetAuraEffect(GetSpellInfo()->Id, EFFECT_1))
                caster->AddRuneByAuraEffect(runeToTransform ? runeToTransform - 1 : alternativeRune - 1, RUNE_DEATH, aurEff, aurEff->GetAuraType(), aurEff->GetSpellInfo());
        }

        void Register()
        {
            OnEffectLaunch += SpellEffectFn(script_impl::BeforeActivateRune, EFFECT_0, SPELL_EFFECT_ACTIVATE_RUNE);
            OnHit += SpellHitFn(script_impl::Transform);
        }
    };

public:
    spell_dk_blood_tap()
        : SpellScriptLoader("spell_dk_blood_tap")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl_aura;
    }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 47476 Strangulate
class spell_dk_strangulate : public SpellScriptLoader
{
public:
    spell_dk_strangulate() : SpellScriptLoader("spell_dk_strangulate") { }

    class spell_dk_strangulate_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_dk_strangulate_SpellScript);

    public:
        spell_dk_strangulate_SpellScript(){}

        void HandleBeforeHit()
        {
            if (Unit* target = GetHitUnit())
                if (target->GetTypeId() != TYPEID_PLAYER)
                    GetCaster()->CastSpell(target, 32747, true);
        }

        void Register() override
        {
            BeforeHit += SpellHitFn(spell_dk_strangulate_SpellScript::HandleBeforeHit);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_dk_strangulate_SpellScript();
    }
};

// Frost Fever & Blood plague
class spell_dk_diseases : public SpellScriptLoader
{
public:
    spell_dk_diseases() : SpellScriptLoader("spell_dk_diseases") { }

    class spell_dk_diseases_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dk_diseases_AuraScript);

        void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Unit* caster = GetCaster())
            {
                // Hardcoded base damage multiplier
                float levelCoeff = GetSpellInfo()->Id == 55078 ? 0.39f : 0.32f;
                amount = ceil(caster->getLevel() * levelCoeff * 1.15f);
            }
        }

        void Register() override
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dk_diseases_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new spell_dk_diseases_AuraScript();
    }
};

void AddSC_deathknight_spell_scripts()
{
    new spell_dk_anti_magic_shell_raid();
    new spell_dk_anti_magic_shell_self();
    new spell_dk_anti_magic_zone();
    new spell_dk_blood_boil();
    new spell_dk_bone_shield();
    new spell_dk_chains_of_ice();
    new spell_dk_dark_simulacrum();
    new spell_dk_dark_transformation();
    new spell_dk_deaths_advance();
    new spell_dk_death_coil();
    new spell_dk_death_gate();
    new spell_dk_death_grip();
    new spell_dk_death_grip_proc();
    new spell_dk_death_pact();
    new spell_dk_death_rune_checker();
    new spell_dk_death_strike();
    new spell_dk_disease();
    new spell_dk_ebon_plaguebringer();
    new spell_dk_festering_strike();
    new spell_dk_ghoul_explode();
    new spell_dk_merciless_combat("spell_dk_icy_touch", EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    new spell_dk_merciless_combat("spell_dk_obliterate", EFFECT_1, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
    new spell_dk_merciless_combat("spell_dk_frost_strike", EFFECT_1, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
    new spell_dk_merciless_combat("spell_dk_howling_blast", EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
    new spell_dk_necrotic_strike();
    new spell_dk_pestilence();
    new spell_dk_raise_dead();
    new spell_dk_rune_strike_trigger();
    new spell_dk_scent_of_blood();
    new spell_dk_shadow_infusion();
    new spell_dk_shadow_infusion_proc();
    new spell_dk_scourge_strike();
    new spell_dk_threat_of_thassarian();
    new spell_dk_unholy_blight();
    new spell_dk_will_of_the_necropolis();
    new spell_dk_vampiric_blood();
    new spell_dk_vampiric_brood();
    new spell_dk_summon_acherus_deathcharger();
    new spell_dk_avoidance_passive();
    new spell_dk_pet_scaling_01();
    new spell_dk_pet_scaling_02();
    new spell_dk_pet_scaling_03();
    new spell_dk_pet_scaling_05();
    new spell_dk_rune_weapon_scaling_02();
    new spell_dk_blood_tap();
    new spell_dk_strangulate();
    new spell_dk_diseases();
}
