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
 * Scripts for spells with SPELLFAMILY_MAGE and SPELLFAMILY_GENERIC spells used by mage players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_mage_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Pet.h"

enum MageSpells
{
    SPELL_ARCANCE_POTENCY_RANK_1                 = 31571,
    SPELL_ARCANCE_POTENCY_RANK_2                 = 31572,
    SPELL_ARCANCE_POTENCY_TRIGGER_RANK_1         = 57529,
    SPELL_ARCANCE_POTENCY_TRIGGER_RANK_2         = 57531,
    SPELL_MAGE_BLAZING_SPEED                     = 31643,
    SPELL_MAGE_COLD_SNAP                         = 11958,
    SPELL_MAGE_FOCUS_MAGIC_PROC                  = 54648,
    SPELL_MAGE_FROST_NOVA                        = 122,
    SPELL_MAGE_MASTER_OF_ELEMENTS_ENERGIZE       = 29077,
    SPELL_MAGE_PERMAFROST                        = 91394,
    SPELL_MAGE_SLOW                              = 31589,
    SPELL_MAGE_SQUIRREL_FORM                     = 32813,
    SPELL_MAGE_GIRAFFE_FORM                      = 32816,
    SPELL_MAGE_SERPENT_FORM                      = 32817,
    SPELL_MAGE_DRAGONHAWK_FORM                   = 32818,
    SPELL_MAGE_WORGEN_FORM                       = 32819,
    SPELL_MAGE_SHEEP_FORM                        = 32820,
    SPELL_MAGE_GLYPH_OF_BLAST_WAVE               = 62126,

    SPELL_MAGE_FLAMESTRIKE                       = 2120,

    SPELL_MAGE_CHILLED_R1                        = 12484,
    SPELL_MAGE_CHILLED_R2                        = 12485,

    SPELL_MAGE_CONE_OF_COLD_AURA_R1              = 11190,
    SPELL_MAGE_CONE_OF_COLD_AURA_R2              = 12489,
    SPELL_MAGE_CONE_OF_COLD_TRIGGER_R1           = 83301,
    SPELL_MAGE_CONE_OF_COLD_TRIGGER_R2           = 83302,

    SPELL_MAGE_SHATTERED_BARRIER_R1              = 44745,
    SPELL_MAGE_SHATTERED_BARRIER_R2              = 54787,
    SPELL_MAGE_SHATTERED_BARRIER_FREEZE_R1       = 55080,
    SPELL_MAGE_SHATTERED_BARRIER_FREEZE_R2       = 83073,

    SPELL_MAGE_FINGERS_OF_FROST                  = 44544
};

enum MageIcons
{
    ICON_MAGE_IMPROVED_FLAMESTRIKE               = 37,
    ICON_MAGE_IMPROVED_FREEZE                    = 94
};

enum MiscSpells
{
    SPELL_PRIEST_SHADOW_WORD_DEATH                  = 32409
};

namespace {

class spell_mage_incanters_absorbtion_base_AuraScript : public AuraScript
{
    enum
    {
        INCANTERS_ABSORBTION_R1 = 44394,
        INCANTERS_ABSORBTION_TRIGGERED = 44413
    };

public:
    void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
    {
        canBeRecalculated = false;

        Unit* caster = GetCaster();
        if (!caster)
            return;

        // +80.7% from sp bonus
        float bonus = 0.807f;

        bonus *= caster->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask());
        bonus *= caster->CalculateLevelPenalty(GetSpellInfo());

        amount += static_cast<int32>(bonus);
    }

    void HandleAbsorb(AuraEffect *, DamageInfo &, uint32& absorbAmount)
    {
        Unit* const target = GetTarget();

        AuraEffect const *talentEff = target->GetAuraEffectOfRankedSpell(INCANTERS_ABSORBTION_R1, EFFECT_0);
        if (!talentEff)
            return;

        int32 bp = CalculatePct(absorbAmount, talentEff->GetAmount());

        if (AuraEffect *procEff = target->GetAuraEffect(INCANTERS_ABSORBTION_TRIGGERED, EFFECT_0))
        {
            bp += procEff->GetAmount();
            bp = std::min<int32>(bp, target->CountPctFromMaxHealth(5));
            procEff->ChangeAmount(bp);
            procEff->GetBase()->RefreshDuration();
        }
        else
        {
            target->CastCustomSpell(target, INCANTERS_ABSORBTION_TRIGGERED, &bp, NULL, NULL, true);
        }
    }
};

class PyromaniacState
{
    enum
    {
        PYROMANIAC_R1         = 34293,
        PYROMANIAC_HASTE      = 83582,
        REQUIRED_TARGET_COUNT = 3,

        PYROBLAST      = 11366,
        IGNITE         = 12654,
        LIVING_BOMB    = 44457,
        FROSTFIRE_BOLT = 44614
    };


    typedef GuidSet UniqueTargetSet;

public:
    static void updateFor(Player *player)
    {
        static uint32 const checkedAuras[] = { PYROBLAST, IGNITE, LIVING_BOMB, FROSTFIRE_BOLT, 0 };

        UniqueTargetSet uniqueTargets;

        for (uint32 const *i = checkedAuras; *i != 0; ++i)
        {
            Player::AuraTargetList const *targets = player->listOfTargetsOfAura(*i);
            if (!targets || targets->empty())
                continue;

            for (Player::AuraTargetList::const_iterator j = targets->begin(); j != targets->end(); ++j)
                uniqueTargets.insert(*j);
        }

        if (uniqueTargets.size() < REQUIRED_TARGET_COUNT)
        {
            player->RemoveAurasDueToSpell(PYROMANIAC_HASTE);
        }
        else if (!player->HasAura(PYROMANIAC_HASTE))
        {
            if (AuraEffect const * const eff = player->GetAuraEffectOfRankedSpell(PYROMANIAC_R1, EFFECT_0))
            {
                int32 const bp = eff->GetAmount();
                player->CastCustomSpell(player, PYROMANIAC_HASTE, &bp, NULL, NULL, true);
            }
        }
    }
};

} // namespace

// 79684 - Arcane Missiles
class spell_mage_arcane_missiles : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ARCANE_MISSILES = 5143,
            ARCANE_MISSILES_DAMAGE = 7268,
            HOT_STREAK = 44445,
            BRAIN_FREEZE_R1 = 44546
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const procSpell = eventInfo.GetSpellInfo();
            if (!procSpell || procSpell->Id == ARCANE_MISSILES_DAMAGE)
                return false;

            Player const * const caster = eventInfo.GetActor()->ToPlayer();
            if (!caster || !caster->HasSpell(ARCANE_MISSILES))
                return false;

            if (caster->HasAura(HOT_STREAK) || caster->GetAuraOfRankedSpell(BRAIN_FREEZE_R1))
                return false;

            return true;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &)
        {
            if (!roll_chance_i(aurEff->GetAmount()))
                PreventDefaultAction();
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_mage_arcane_missiles()
        : SpellScriptLoader("spell_mage_arcane_missiles")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// -31571 - Arcane Potency
class spell_mage_arcane_potency : public SpellScriptLoader
{
    public:
        spell_mage_arcane_potency () : SpellScriptLoader("spell_mage_arcane_potency") { }

        class spell_mage_arcane_potency_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_arcane_potency_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ARCANCE_POTENCY_RANK_1) ||
                    !sSpellMgr->GetSpellInfo(SPELL_ARCANCE_POTENCY_RANK_2) ||
                    !sSpellMgr->GetSpellInfo(SPELL_ARCANCE_POTENCY_TRIGGER_RANK_1) ||
                    !sSpellMgr->GetSpellInfo(SPELL_ARCANCE_POTENCY_TRIGGER_RANK_2))
                    return false;
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                uint32 spellId = 0;

                if (GetSpellInfo()->Id == SPELL_ARCANCE_POTENCY_RANK_1)
                    spellId = SPELL_ARCANCE_POTENCY_TRIGGER_RANK_1;
                else if (GetSpellInfo()->Id == SPELL_ARCANCE_POTENCY_RANK_2)
                    spellId = SPELL_ARCANCE_POTENCY_TRIGGER_RANK_2;
                if (!spellId)
                    return;

                GetTarget()->CastSpell(GetTarget(), spellId, true, NULL, aurEff);

            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_mage_arcane_potency_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_arcane_potency_AuraScript();
        }
};

// 11113 - Blast Wave
class spell_mage_blast_wave : public SpellScriptLoader
{
    public:
        spell_mage_blast_wave() : SpellScriptLoader("spell_mage_blast_wave") { }

        class spell_mage_blast_wave_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_blast_wave_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_FLAMESTRIKE))
                    return false;
                return true;
            }

            void CountTargets(WorldObjectList& targetList)
            {
                _targetCount = targetList.size();
            }

            void HandleImprovedFlamestrike()
            {
                if (_targetCount >= 2)
                    if (AuraEffect* aurEff = GetCaster()->GetAuraEffect(SPELL_AURA_DUMMY, SPELLFAMILY_MAGE, ICON_MAGE_IMPROVED_FLAMESTRIKE, EFFECT_0))
                        if (roll_chance_i(aurEff->GetAmount()))
                        {
                            float x, y, z;
                            WorldLocation const* loc = GetExplTargetDest();
                            if (!loc)
                                return;

                            loc->GetPosition(x, y, z);
                            GetCaster()->CastSpell(x, y, z, SPELL_MAGE_FLAMESTRIKE, true);
                        }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_blast_wave_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                AfterCast += SpellCastFn(spell_mage_blast_wave_SpellScript::HandleImprovedFlamestrike);
            }

        private:
            uint32 _targetCount;
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_mage_blast_wave_SpellScript();
        }
};

// -31641 - Blazing Speed
class spell_mage_blazing_speed : public SpellScriptLoader
{
    public:
        spell_mage_blazing_speed() : SpellScriptLoader("spell_mage_blazing_speed") { }

        class spell_mage_blazing_speed_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_blazing_speed_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_BLAZING_SPEED))
                    return false;
                return true;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_BLAZING_SPEED, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_mage_blazing_speed_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_blazing_speed_AuraScript();
        }
};

// 42208 - Blizzard
/// Updated 4.3.4
class spell_mage_blizzard : public SpellScriptLoader
{
   public:
       spell_mage_blizzard() : SpellScriptLoader("spell_mage_blizzard") { }

       class spell_mage_blizzard_SpellScript : public SpellScript
       {
           PrepareSpellScript(spell_mage_blizzard_SpellScript);

           bool Validate(SpellInfo const* /*spellInfo*/)
           {
               if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_CHILLED_R1))
                   return false;
               if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_CHILLED_R2))
                   return false;
               return true;
           }

           void AddChillEffect(SpellEffIndex /*effIndex*/)
           {
               Unit* caster = GetCaster();
               if (Unit* unitTarget = GetHitUnit())
               {
                   if (caster->IsScriptOverriden(GetSpellInfo(), 836))
                       caster->CastSpell(unitTarget, SPELL_MAGE_CHILLED_R1, true);
                   else if (caster->IsScriptOverriden(GetSpellInfo(), 988))
                       caster->CastSpell(unitTarget, SPELL_MAGE_CHILLED_R2, true);
               }
           }

           void Register()
           {
               OnEffectHitTarget += SpellEffectFn(spell_mage_blizzard_SpellScript::AddChillEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
           }
       };

       SpellScript* GetSpellScript() const
       {
           return new spell_mage_blizzard_SpellScript();
       }
};

// 86948, 86949 - Cauterize
class spell_mage_cauterize : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_CAUTERIZE_PROC = 87023
        };

        int32 m_absorbChance;
        int32 m_healthPct;

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SPELL_CAUTERIZE_PROC) != NULL;
        }

        bool Load()
        {
            Unit const * const owner = GetUnitOwner();
            if (!owner || owner->GetTypeId() != TYPEID_PLAYER)
                return false;
            m_absorbChance = GetSpellInfo()->Effects[EFFECT_0].CalcValue();
            m_healthPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue();
            return true;
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;
            amount = -1;
        }

        void Absorb(AuraEffect *, DamageInfo &dmgInfo, uint32& absorbAmount)
        {
            Player * const target = GetTarget()->ToPlayer();

            if (dmgInfo.GetDamage() < target->GetHealth()
                    || target->HasSpellCooldown(SPELL_CAUTERIZE_PROC)
                    || !roll_chance_i(m_absorbChance))
            {
                return;
            }

            // Absorb all damage and cast proc spell with correct healing value
            absorbAmount = dmgInfo.GetDamage();

            int32 const bp1 = target->CountPctFromMaxHealth(m_healthPct);
            target->CastCustomSpell(target, SPELL_CAUTERIZE_PROC, NULL, &bp1, NULL, true);
            target->AddSpellCooldown(SPELL_CAUTERIZE_PROC, 0, 60 * IN_MILLISECONDS);
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            OnEffectAbsorb += AuraEffectAbsorbFn(script_impl::Absorb, EFFECT_0);
        }
    };

public:
    spell_mage_cauterize()
        : SpellScriptLoader("spell_mage_cauterize")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 11958 - Cold Snap
class spell_mage_cold_snap : public SpellScriptLoader
{
    public:
        spell_mage_cold_snap() : SpellScriptLoader("spell_mage_cold_snap") { }

        class spell_mage_cold_snap_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_cold_snap_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player* caster = GetCaster()->ToPlayer();
                // immediately finishes the cooldown on Frost spells
                const SpellCooldowns& cm = caster->GetSpellCooldownMap();
                for (SpellCooldowns::const_iterator itr = cm.begin(); itr != cm.end();)
                {
                    SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(itr->first);

                    if (spellInfo
                            && ((spellInfo->SpellFamilyName == SPELLFAMILY_MAGE
                            && (spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_FROST)
                            && spellInfo->Id != SPELL_MAGE_COLD_SNAP
                            && spellInfo->GetRecoveryTime() > 0) || spellInfo->Id == 92283))
                    {
                        caster->RemoveSpellCooldown((itr++)->first, true);
                    }
                    else
                        ++itr;
                }
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_mage_cold_snap_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_mage_cold_snap_SpellScript();
        }
};

// 11129 - Combustion
class spell_mage_combustion : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            COMBUSTION_PROC = 83853
        };

        void HandleEffect(SpellEffIndex /*effIndex*/)
        {
            int32 bp0 = 0;

            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();

            Unit::AuraEffectList const &dots = target->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE);
            for (Unit::AuraEffectList::const_iterator i = dots.begin(); i != dots.end(); ++i)
            {
                AuraEffect const * const eff = *i;

                if (eff->GetSpellInfo()->GetSchoolMask() == SPELL_SCHOOL_MASK_FIRE
                        && eff->GetCasterGUID() == caster->GetGUID()
                        && eff->GetBase()->GetCastItemGUID() == 0)
                {
                    // We have to do it this way to properly handle attack power bonuses for each DoT
                    // Hack can be removed as soon as DoT tick damage is precomputed at DoT apply
                    uint32 damage = eff->GetAmount();
                    damage = target->SpellDamageBonusTaken(caster, eff->GetSpellInfo(), eff->GetEffIndex(), damage, DOT);
                    int32 amplitude = eff->GetSpellInfo()->Effects[eff->GetEffIndex()].Amplitude ? eff->GetSpellInfo()->Effects[eff->GetEffIndex()].Amplitude : 1000;
                    bp0 += damage * 1000.0f / amplitude;
                }
            }

            if (bp0 != 0)
                caster->CastCustomSpell(target, COMBUSTION_PROC, &bp0, NULL, NULL, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_mage_combustion()
        : SpellScriptLoader("spell_mage_combustion")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 120 - Cone of Cold
/// Updated 4.3.4
class spell_mage_cone_of_cold : public SpellScriptLoader
{
    public:
        spell_mage_cone_of_cold() : SpellScriptLoader("spell_mage_cone_of_cold") { }

        class spell_mage_cone_of_cold_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_cone_of_cold_SpellScript);

            void HandleConeOfColdScript()
            {
                Unit* caster = GetCaster();
                if (Unit* unitTarget = GetHitUnit())
                {
                    if (caster->HasAura(SPELL_MAGE_CONE_OF_COLD_AURA_R1)) // Improved Cone of Cold Rank 1
                        unitTarget->CastSpell(unitTarget, SPELL_MAGE_CONE_OF_COLD_TRIGGER_R1, true);
                    else if (caster->HasAura(SPELL_MAGE_CONE_OF_COLD_AURA_R2)) // Improved Cone of Cold Rank 2
                        unitTarget->CastSpell(unitTarget, SPELL_MAGE_CONE_OF_COLD_TRIGGER_R2, true);
                }
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_mage_cone_of_cold_SpellScript::HandleConeOfColdScript);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_mage_cone_of_cold_SpellScript();
        }
};

// 42955 Conjure Refreshment
/// Updated 4.3.4
struct ConjureRefreshmentData
{
    uint32 minLevel;
    uint32 maxLevel;
    uint32 spellId;
};

uint8 const MAX_CONJURE_REFRESHMENT_SPELLS = 7;
ConjureRefreshmentData const _conjureData[MAX_CONJURE_REFRESHMENT_SPELLS] =
{
    { 33, 43, 92739 },
    { 44, 53, 92799 },
    { 54, 63, 92802 },
    { 64, 73, 92805 },
    { 74, 79, 74625 },
    { 80, 84, 92822 },
    { 85, 85, 92727 }
};

// 42955 - Conjure Refreshment
class spell_mage_conjure_refreshment : public SpellScriptLoader
{
    public:
        spell_mage_conjure_refreshment() : SpellScriptLoader("spell_mage_conjure_refreshment") { }

        class spell_mage_conjure_refreshment_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_conjure_refreshment_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                for (uint8 i = 0; i < MAX_CONJURE_REFRESHMENT_SPELLS; ++i)
                    if (!sSpellMgr->GetSpellInfo(_conjureData[i].spellId))
                        return false;
                return true;
            }

            bool Load() override
            {
                if (GetCaster()->GetTypeId() != TYPEID_PLAYER)
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                uint8 level = GetHitUnit()->getLevel();
                for (uint8 i = 0; i < MAX_CONJURE_REFRESHMENT_SPELLS; ++i)
                {
                    ConjureRefreshmentData const& spellData = _conjureData[i];
                    if (level < spellData.minLevel || level > spellData.maxLevel)
                        continue;
                    GetHitUnit()->CastSpell(GetHitUnit(), spellData.spellId, true);
                    break;
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_mage_conjure_refreshment_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_mage_conjure_refreshment_SpellScript();
        }
};

// 44572 - Deep Freeze
class spell_mage_deep_freeze : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            FINGERS_OF_FROST = 44544
        };

        void HandleApplyEffect(AuraEffect const *, AuraEffectHandleModes)
        {
            if (Unit* const caster = GetCaster())
                caster->RemoveAuraFromStack(FINGERS_OF_FROST);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleApplyEffect, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

public:
    spell_mage_deep_freeze()
        : SpellScriptLoader("spell_mage_deep_freeze")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_mage_fire_dot : public SpellScriptLoader
{
    SpellEffIndex effectIndex_;

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        SpellEffIndex effectIndex_;

    public:
        script_impl(SpellEffIndex effectIndex)
            : effectIndex_(effectIndex)
        { }

    private:
        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        void OnApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (caster && caster->GetTypeId() == TYPEID_PLAYER)
            {
                Player * const player = GetCaster()->ToPlayer();
                player->auraAppliedOnTarget(GetId(), GetTarget()->GetGUID());
                PyromaniacState::updateFor(player);
            }
        }

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (caster && caster->GetTypeId() == TYPEID_PLAYER)
            {
                Player * const player = GetCaster()->ToPlayer();
                player->auraRemovedFromTarget(GetId(), GetTarget()->GetGUID());
                PyromaniacState::updateFor(player);
            }
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(script_impl::OnApply, effectIndex_, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, effectIndex_, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_mage_fire_dot(char const *name, SpellEffIndex effectIndex)
        : SpellScriptLoader(name)
        , effectIndex_(effectIndex)
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl(effectIndex_);
    }
};

// 54646 - Focus Magic
class spell_mage_focus_magic : public SpellScriptLoader
{
    public:
        spell_mage_focus_magic() : SpellScriptLoader("spell_mage_focus_magic") { }

        class spell_mage_focus_magic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_focus_magic_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_FOCUS_MAGIC_PROC))
                    return false;
                return true;
            }

            bool Load()
            {
                _procTarget = NULL;
                return true;
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                _procTarget = GetCaster();
                if (!_procTarget || !_procTarget->IsInWorld() || !_procTarget->IsAlive())
                    return false;
                // Check if caster has talent active
                if (!_procTarget->HasSpell(GetId()))
                {
                    //GetTarget()->RemoveAurasDueToSpell(GetId(), _procTarget->GetGUID());
                    return false;
                }
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                _procTarget->CastSpell(_procTarget, SPELL_MAGE_FOCUS_MAGIC_PROC, true, NULL, aurEff);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_mage_focus_magic_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_mage_focus_magic_AuraScript::HandleProc, EFFECT_1, SPELL_AURA_PROC_TRIGGER_SPELL);
            }

        private:
            Unit* _procTarget;
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_mage_focus_magic_AuraScript();
        }
};

// 116 - Frostbolt
/// Updated 4.3.4
class spell_mage_frostbolt : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SHATTER_R1 = 11170,
            EARLY_FROST_RANK_1 = 83049,
            EARLY_FROST_COOLDOWN_RANK_1 = 83162,
            EARLY_FROST_COOLDOWN_RANK_2 = 83239
        };

        void RecalculateDamage(SpellEffIndex)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (!caster || !target || !target->HasAuraState(AURA_STATE_FROZEN, GetSpellInfo(), caster))
                return;

            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(SHATTER_R1, EFFECT_1))
            {
                int32 damage = GetHitDamage();
                SetHitDamage(AddPct(damage, eff->GetAmount()));
            }
        }

        void RemoveEarlyFrost()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            Aura const * const earlyFrost = caster->GetAuraOfRankedSpell(EARLY_FROST_RANK_1);
            if (!earlyFrost)
                return;

            uint32 const spellId = (earlyFrost->GetId() == EARLY_FROST_RANK_1)
                    ? EARLY_FROST_COOLDOWN_RANK_1
                    : EARLY_FROST_COOLDOWN_RANK_2;

            if (!caster->HasAura(spellId))
                caster->CastSpell(caster, spellId, true);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::RecalculateDamage, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            AfterCast += SpellCastFn(script_impl::RemoveEarlyFrost);
        }
    };

public:
    spell_mage_frostbolt()
        : SpellScriptLoader("spell_mage_frostbolt")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 56372 - Glyph of Ice Block
class spell_mage_glyph_of_ice_block : public SpellScriptLoader
{
    public:
        spell_mage_glyph_of_ice_block() : SpellScriptLoader("spell_mage_glyph_of_ice_block") { }

        class spell_mage_glyph_of_ice_block_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_glyph_of_ice_block_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_FROST_NOVA))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetTarget()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                // Remove Frost Nova cooldown
                GetTarget()->ToPlayer()->RemoveSpellCooldown(SPELL_MAGE_FROST_NOVA, true);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_mage_glyph_of_ice_block_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_mage_glyph_of_ice_block_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_glyph_of_ice_block_AuraScript();
        }
};

// 56374 - Glyph of Icy Veins
class spell_mage_glyph_of_icy_veins : public SpellScriptLoader
{
    public:
        spell_mage_glyph_of_icy_veins() : SpellScriptLoader("spell_mage_glyph_of_icy_veins") { }

        class spell_mage_glyph_of_icy_veins_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_glyph_of_icy_veins_AuraScript);

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                GetTarget()->RemoveAurasByType(SPELL_AURA_HASTE_SPELLS, ObjectGuid::Empty, 0, true, false);
                GetTarget()->RemoveAurasByType(SPELL_AURA_MOD_DECREASE_SPEED);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_mage_glyph_of_icy_veins_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_glyph_of_icy_veins_AuraScript();
        }
};

// 56375 - Glyph of Polymorph
class spell_mage_glyph_of_polymorph : public SpellScriptLoader
{
    public:
        spell_mage_glyph_of_polymorph() : SpellScriptLoader("spell_mage_glyph_of_polymorph") { }

        class spell_mage_glyph_of_polymorph_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_glyph_of_polymorph_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_SHADOW_WORD_DEATH))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* target = eventInfo.GetProcTarget();

                target->RemoveAurasByType(SPELL_AURA_PERIODIC_DAMAGE, ObjectGuid::Empty, SPELL_PRIEST_SHADOW_WORD_DEATH); // SW:D shall not be removed.
                target->RemoveAurasByType(SPELL_AURA_PERIODIC_DAMAGE_PERCENT, ObjectGuid::Empty, 49016); // Unholy Frenzy Should not be removed
                target->RemoveAurasByType(SPELL_AURA_PERIODIC_LEECH);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_mage_glyph_of_polymorph_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_glyph_of_polymorph_AuraScript();
        }
};

// 11426 - Ice Barrier
/// Updated 4.3.4
class spell_mage_ice_barrier : public SpellScriptLoader
{
   public:
       spell_mage_ice_barrier() : SpellScriptLoader("spell_mage_ice_barrier") { }

       class spell_mage_ice_barrier_AuraScript : public AuraScript
       {
           PrepareAuraScript(spell_mage_ice_barrier_AuraScript);

           void AfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
           {
               if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || aurEff->GetAmount() > 0)
                   return;

               if (GetTarget()->HasAura(SPELL_MAGE_SHATTERED_BARRIER_R1))
                   GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_SHATTERED_BARRIER_FREEZE_R1, true);
               else if (GetTarget()->HasAura(SPELL_MAGE_SHATTERED_BARRIER_R2))
                   GetTarget()->CastSpell(GetTarget(), SPELL_MAGE_SHATTERED_BARRIER_FREEZE_R2, true);
           }

           void CalculateAmount(AuraEffect const *, int32 &amount, bool & /*canBeRecalculated*/)
            {
                if (Unit* caster = GetCaster())
                {
                    amount += caster->SpellBaseDamageBonusDone(GetSpellInfo()->GetSchoolMask()) * 0.87f;
                    // Glyph of Ice Barrier
                    if (AuraEffect const* const glyph = caster->GetAuraEffect(63095, EFFECT_0))
                        AddPct(amount, glyph->GetAmount());
                }
            }

           void Register()
           {
                AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ice_barrier_AuraScript::AfterRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_ice_barrier_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
           }
       };

       AuraScript* GetAuraScript() const override
       {
           return new spell_mage_ice_barrier_AuraScript();
       }
};

// 30455 - Ice Lance
class spell_mage_ice_lance : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            FINGERS_OF_FROST = 44544
        };

        void EffectHitTarget(SpellEffIndex)
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            if (caster->HasAura(FINGERS_OF_FROST))
                caster->RemoveAuraFromStack(FINGERS_OF_FROST);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::EffectHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_mage_ice_lance()
        : SpellScriptLoader("spell_mage_ice_lance")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// -11119 - Ignite
class spell_mage_ignite : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_MAGE_IGNITE = 12654
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SPELL_MAGE_IGNITE) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            // Do not proc ignite from Molten Armor
            if (SpellInfo const* spellInfo = eventInfo.GetSpellInfo())
                if (spellInfo->Id == 34913 || spellInfo->Id == 44461)
                    return false;

            if (!(eventInfo.GetHitMask() & PROC_EX_CRITICAL_HIT))
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            SpellInfo const * const igniteDot = sSpellMgr->GetSpellInfo(SPELL_MAGE_IGNITE);
            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            // Here we have 40% from our crit damage
            int32 totalAmount = CalculatePct(eventInfo.GetDamageInfo()->GetDamage() + eventInfo.GetDamageInfo()->GetAbsorb(), aurEff->GetAmount());
            uint32 totalTicks = igniteDot->GetMaxTicks();

            // If target already have ignite from caster old timer would be refreshed.
            // Due to Aura::RefreshTimers() mechanics to new max timer would be added additional tick.
            // As a result total ticks would be totalTicks + 1
            if (AuraEffect* auraEff = target->GetAuraEffect(SPELL_MAGE_IGNITE, EFFECT_0, caster->GetGUID()))
            {
                // Increasing total ticks of next ignite debuff
                totalTicks += 1;

                // Now we should calculate remaining total damage from old ignite debuff
                int32 remainingTicks = (auraEff->GetBase()->GetDuration() + 2000) / 2000;
                totalAmount += auraEff->GetBaseAmount() * remainingTicks;
            }

            // Calculate amount per tick
            int32 amount = totalAmount / totalTicks;
            caster->CastCustomSpell(SPELL_MAGE_IGNITE, SPELLVALUE_BASE_POINT0, amount, target, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_mage_ignite()
        : SpellScriptLoader("spell_mage_ignite")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_mage_ignite_periodic : public SpellScriptLoader
{
    public:
        spell_mage_ignite_periodic() : SpellScriptLoader("spell_mage_ignite_periodic") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : currAmount(0)
                , nextAmount(0)
                , refreshed(false)
                , needRecalculate(false)
            { }

            int32 currAmount;
            int32 nextAmount;
            bool refreshed;
            bool needRecalculate;

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes mode)
            {
                if (mode & AURA_EFFECT_HANDLE_REAPPLY)
                {
                    // Auara reapplied, we need to add base amount to next base amount
                    nextAmount += aurEff->GetAmount();
                }
                else if (mode & AURA_EFFECT_HANDLE_REAL)
                {
                    // Aura just applied, save current base amount in case of reapply
                    currAmount = aurEff->GetAmount();
                }
            }

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes mode)
            {
                if (mode & AURA_EFFECT_HANDLE_REAPPLY)
                {
                    // This is first time when aura reapplied in a row. If aura have more than 1 tick, add it's damage to next base amount
                    if (!refreshed)
                    {
                        refreshed = true;
                        int32 const remainingTicks = aurEff->GetTotalTicks() - static_cast<int32>(aurEff->GetTickNumber());

                        if (!needRecalculate)
                        {
                            int32 totalTicks = remainingTicks > 0 ? remainingTicks - 1 : 0;
                            nextAmount += aurEff->GetAmount() * totalTicks / GetSpellInfo()->GetMaxTicks();
                        }
                        else
                        {
                            // Could happen if we have 3 crits in a row and first ongoing tick is applied but currBaseAmount still not recalculated
                            // In that case nextAmount become ongoing tick and should be saved for refresh
                            currAmount = nextAmount;
                            // First part of nextAmount is going to next tick, other become part of new dot and should be spread amoung next ticks
                            nextAmount = nextAmount * (GetSpellInfo()->GetMaxTicks() - 1) / GetSpellInfo()->GetMaxTicks();
                        }
                    }
                }
            }

            void HandleEffectPeriodicUpdate(AuraEffect* aurEff)
            {
                if (refreshed)
                {
                    // First ongoing tick after refreshing just triggered, need recalculate amount on next periodic update
                    refreshed = false;
                    needRecalculate = true;
                    aurEff->SetAmount(currAmount);
                }
                else if (needRecalculate)
                {
                    // Second tick after refreshing, update curr base amount to new one
                    needRecalculate = false;
                    currAmount = nextAmount;
                    nextAmount = 0;
                    aurEff->SetAmount(currAmount);
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::HandleEffectPeriodicUpdate, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

// 12355 - Impact
class spell_mage_impact_spread : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl);

        uint8 livingBombCount;

        bool Load()
        {
            livingBombCount = 0;
            return true;
        }

        void FilterTargets(std::list<WorldObject*>& targets)
        {
            if (GetExplTargetUnit())
                targets.remove(GetExplTargetUnit());

            for (std::list<WorldObject*>::iterator itr = targets.begin(); itr != targets.end();)
                if (Unit* unit = (*itr)->ToUnit())
                {
                    if ((!unit->IsInCombat() || unit->HasBreakableByDamageCrowdControlAura(NULL)) && !unit->IsTargetDummy())
                    {
                        WorldObject* temp = (*itr);
                        itr++;
                        targets.remove(temp);
                    }
                    else
                        itr++;
                }
                else
                    itr++;
        }

        void HandleScriptEffect(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            if (Unit* unitTarget = GetExplTargetUnit())
            {
                std::vector<Aura*> aurasToAdd;
                Unit::AuraEffectList const & aurasA = unitTarget->GetAuraEffectsByType(SPELL_AURA_PERIODIC_DAMAGE);
                for (Unit::AuraEffectList::const_iterator itr = aurasA.begin(); itr != aurasA.end(); ++itr)
                {
                    if (((*itr)->GetCasterGUID() != caster->GetGUID())
                        || (*itr)->GetSpellInfo()->SpellFamilyName != SPELLFAMILY_MAGE)
                        continue;

                    // Living bomb spread via Impact is limited to two targets
                    if ((*itr)->GetSpellInfo()->Id == 44457)
                    {
                        if (livingBombCount >= 2)
                            continue;

                        ++livingBombCount;
                    }

                    aurasToAdd.push_back((*itr)->GetBase());
                }

                for (std::vector<Aura*>::iterator itr = aurasToAdd.begin(); itr != aurasToAdd.end(); ++itr)
                    caster->AddAuraForTarget((*itr), GetHitUnit());
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_mage_impact_spread()
        : SpellScriptLoader("spell_mage_impact_spread")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// -44457 - Living Bomb
class spell_mage_living_bomb : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            LIVING_BOMB_TARGET_LIMIT = 3
        };

        bool Validate(SpellInfo const* spellInfo)
        {
            if (!sSpellMgr->GetSpellInfo(uint32(spellInfo->Effects[EFFECT_1].CalcValue())))
                return false;
            return true;
        }

        void AfterApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            Player * const player = caster->ToPlayer();
            if (!player)
                return;

            Player::AuraTargetList const *auraTargets = player->listOfTargetsOfAura(GetId());
            if (auraTargets && auraTargets->size() == LIVING_BOMB_TARGET_LIMIT)
            {
                // If Living Bomb is already active on 3 targets and another
                // Living Bomb is applied, the earliest aura should be removed
                ObjectGuid firstTargetGuid = auraTargets->front();
                if (Unit * const target = ObjectAccessor::GetUnit(*player, firstTargetGuid))
                    target->RemoveAurasDueToSpell(GetId(), player->GetGUID());
                else
                    player->auraRemovedFromTarget(GetId(), firstTargetGuid);
            }

            player->auraAppliedOnTarget(GetId(), GetTarget()->GetGUID());
            PyromaniacState::updateFor(player);
        }

        void AfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            if (Player * const player = caster->ToPlayer())
            {
                player->auraRemovedFromTarget(GetId(), GetTarget()->GetGUID());
                PyromaniacState::updateFor(player);
            }

            AuraRemoveMode removeMode = GetTargetApplication()->GetRemoveMode();
            if (removeMode != AURA_REMOVE_BY_EXPIRE)
                return;

            Unit *target = GetTarget();
            if (!target || target->HasUnitState(UNIT_STATE_ISOLATED))
                return;

            caster->CastSpell(target, uint32(aurEff->GetAmount()), true, NULL, aurEff);
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(script_impl::AfterApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            AfterEffectRemove += AuraEffectRemoveFn(script_impl::AfterRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_mage_living_bomb()
        : SpellScriptLoader("spell_mage_living_bomb")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 44614 - Frostfire Bolt
class spell_mage_frostfire_bolt : public SpellScriptLoader
{
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        enum
        {
            FINGERS_OF_FROST = 44544,
            BRAIN_FREEZE = 57761,
            FROSTFIRE_BOLT = 44614,
            GLYPH_OF_FROSTFIRE_BOLT = 61205
        };

        bool Load() { return GetCaster(); }

        void EffectHit(SpellEffIndex)
        {
            Unit* const caster = GetCaster();

            if (caster->HasAura(FINGERS_OF_FROST))
                caster->RemoveAuraFromStack(FINGERS_OF_FROST);

            caster->RemoveAuraFromStack(BRAIN_FREEZE);
        }

        void OnHitHandler()
        {
            if (!GetHitUnit())
                return;

            AuraEffect* glyph = GetCaster()->GetAuraEffect(GLYPH_OF_FROSTFIRE_BOLT, EFFECT_0);
            if (Aura* debuff = GetHitAura())
            {
                if (debuff->GetApplicationOfTarget(GetHitUnit()->GetGUID()))
                {
                    // Modify slow based on glyph
                    if (AuraEffect* slow = debuff->GetEffect(EFFECT_0))
                    {
                        if (glyph)
                        {
                            slow->SetAmount(0);
                            slow->HandleEffect(GetHitUnit(), AURA_REMOVE_BY_DEFAULT, false);
                        }
                    }

                    // Modify dot based on glyph
                    if (AuraEffect* dot = debuff->GetEffect(EFFECT_2))
                    {
                        if (!glyph)
                        {
                            dot->SetAmount(0);
                            dot->HandleEffect(GetHitUnit(), AURA_REMOVE_BY_DEFAULT, false);
                            dot->SetPeriodic(false);
                        }
                    }
                }
            }

            // 3% additional DoT (4 times)
            if (GetCaster()->HasAura(GLYPH_OF_FROSTFIRE_BOLT))
                if (AuraEffect* frostFireGlyph = GetHitUnit()->GetAuraEffect(FROSTFIRE_BOLT, EFFECT_2))
                    frostFireGlyph->SetAmount(round(GetHitDamage() * frostFireGlyph->GetBase()->GetStackAmount() * 0.03 / 4));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::EffectHit, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            OnHit += SpellHitFn(spell_script_impl::OnHitHandler);
        }
    };

public:
    spell_mage_frostfire_bolt()
        : SpellScriptLoader("spell_mage_frostfire_bolt")
    { }

    SpellScript * GetSpellScript() const
    {
        return new spell_script_impl;
    }
};

// 543 - Mage Ward
/// Updated 4.3.4
class spell_mage_mage_ward : public SpellScriptLoader
{
    class script_impl : public spell_mage_incanters_absorbtion_base_AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            MOLTEN_SHIELDS = 11094,
            BLAZING_SPEED = 31643
        };

        void HandleEffectRemove(AuraEffect const *aurEff, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL
                    && aurEff->GetAmount() == 0)
            {
                Unit* const target = GetTarget();
                if (target && target->HasAura(MOLTEN_SHIELDS))
                    target->CastSpell(target, BLAZING_SPEED, true);
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            AfterEffectAbsorb += AuraEffectAbsorbFn(script_impl::HandleAbsorb, EFFECT_0);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_mage_mage_ward()
        : SpellScriptLoader("spell_mage_mage_ward")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 1463 - Mana Shield
/// Updated 4.3.4
class spell_mage_mana_shield : public SpellScriptLoader
{
    class script_impl : public spell_mage_incanters_absorbtion_base_AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            INCANTERS_ABSORBTION_R1 = 44394,
            INCANTERS_ABSORBTION_KNOCKBACK = 86261
        };

        void AfterRemove(AuraEffect const *aurEff, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL
                    && aurEff->GetAmount() == 0)
            {
                Unit* const target = GetTarget();
                if (target && target->GetAuraOfRankedSpell(INCANTERS_ABSORBTION_R1))
                    target->CastSpell(target, INCANTERS_ABSORBTION_KNOCKBACK, true);
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_MANA_SHIELD);
            AfterEffectManaShield += AuraEffectManaShieldFn(script_impl::HandleAbsorb, EFFECT_0);
            AfterEffectRemove += AuraEffectRemoveFn(script_impl::AfterRemove, EFFECT_0, SPELL_AURA_MANA_SHIELD, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_mage_mana_shield()
        : SpellScriptLoader("spell_mage_mana_shield")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

// -29074 - Master of Elements
class spell_mage_master_of_elements : public SpellScriptLoader
{
    public:
        spell_mage_master_of_elements() : SpellScriptLoader("spell_mage_master_of_elements") { }

        class spell_mage_master_of_elements_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_master_of_elements_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_MASTER_OF_ELEMENTS_ENERGIZE))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetSpellInfo();
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                SpellInfo const * procInfo = eventInfo.GetDamageInfo()->GetSpellInfo();
                SpellInfo const* triggeredInfo = eventInfo.GetProcAura();

                int32 mana = int32(eventInfo.GetSpellInfo()->CalcPowerCost(GetTarget(), eventInfo.GetSchoolMask()));
                mana = CalculatePct(mana, aurEff->GetAmount());

                // Blizzard
                if (!mana && triggeredInfo && triggeredInfo->IsChanneled())
                {
                    mana = int32(triggeredInfo->CalcPowerCost(GetTarget(), eventInfo.GetDamageInfo()->GetSchoolMask()));
                    mana = CalculatePct(mana, aurEff->GetAmount());
                    if (uint8 ticks = triggeredInfo->GetMaxTicks())
                        mana /= ticks;
                }

                if (mana > 0)
                    GetTarget()->CastCustomSpell(SPELL_MAGE_MASTER_OF_ELEMENTS_ENERGIZE, SPELLVALUE_BASE_POINT0, mana, GetTarget(), true, NULL, aurEff);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_mage_master_of_elements_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_mage_master_of_elements_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_mage_master_of_elements_AuraScript();
        }
};

// -11175 - Permafrost
class spell_mage_permafrost : public SpellScriptLoader
{
    public:
        spell_mage_permafrost() : SpellScriptLoader("spell_mage_permafrost") { }

        class spell_mage_permafrost_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_mage_permafrost_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_PERMAFROST))
                    return false;
               return true;
            }

            bool DoCheck(ProcEventInfo& eventInfo)
            {
                return GetTarget()->GetGuardianPet() && eventInfo.GetDamageInfo()->GetDamage();
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                int32 heal = int32(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount()));
                GetTarget()->CastCustomSpell(SPELL_MAGE_PERMAFROST, SPELLVALUE_BASE_POINT0, heal, (Unit*)NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_mage_permafrost_AuraScript::DoCheck);
                OnEffectProc += AuraEffectProcFn(spell_mage_permafrost_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_mage_permafrost_AuraScript();
        }
};

// 83156, 83157 - Piercing Chill
class spell_mage_piercing_chill : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            FROSTBOLT = 116,
            PIERCING_CHILL_PROC = 83154
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (!spell || spell->Id != FROSTBOLT)
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            // bp1 is unused by default, we will use it for custom target selection
            caster->CastCustomSpell(PIERCING_CHILL_PROC, SPELLVALUE_BASE_POINT1, aurEff->GetAmount(), target, TRIGGERED_FULL_MASK);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_mage_piercing_chill()
        : SpellScriptLoader("spell_mage_piercing_chill")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 83154 - Piercing Chill (procced)
class spell_mage_piercing_chill_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterSingleTarget(WorldObject *&target)
        {
            if (target == GetExplTargetWorldObject())
                target = NULL;
        }

        void FilterAreaTargets(WorldObjectList &targets)
        {
            WorldObject * const originalTarget = GetExplTargetWorldObject();

            targets.remove(originalTarget);
            if (targets.empty())
                return;

            targets.sort(Trinity::ObjectDistanceOrderPred(originalTarget));
            size_t const maxSize = std::max(GetSpellValue()->EffectBasePoints[1], 0);
            if (targets.size() > maxSize)
                targets.resize(maxSize);
        }

        void Register()
        {
            OnObjectTargetSelect += SpellObjectTargetSelectFn(script_impl::FilterSingleTarget, EFFECT_2, TARGET_UNIT_TARGET_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterAreaTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterAreaTargets, EFFECT_2, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };

public:
    spell_mage_piercing_chill_proc()
        : SpellScriptLoader("spell_mage_piercing_chill_proc")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

enum SilvermoonPolymorph
{
    NPC_AUROSALIA       = 18744
};

/// @todo move out of here and rename - not a mage spell
// 32826 - Polymorph (Visual)
class spell_mage_polymorph_cast_visual : public SpellScriptLoader
{
    public:
        spell_mage_polymorph_cast_visual() : SpellScriptLoader("spell_mage_polymorph_visual") { }

        class spell_mage_polymorph_cast_visual_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_polymorph_cast_visual_SpellScript);

            static const uint32 PolymorhForms[6];

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                // check if spell ids exist in dbc
                for (uint32 i = 0; i < 6; i++)
                    if (!sSpellMgr->GetSpellInfo(PolymorhForms[i]))
                        return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetCaster()->FindNearestCreature(NPC_AUROSALIA, 30.0f))
                    if (target->GetTypeId() == TYPEID_UNIT)
                        target->CastSpell(target, PolymorhForms[urand(0, 5)], true);
            }

            void Register()
            {
                // add dummy effect spell handler to Polymorph visual
                OnEffectHitTarget += SpellEffectFn(spell_mage_polymorph_cast_visual_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_mage_polymorph_cast_visual_SpellScript();
        }
};

uint32 const spell_mage_polymorph_cast_visual::spell_mage_polymorph_cast_visual_SpellScript::PolymorhForms[6] =
{
    SPELL_MAGE_SQUIRREL_FORM,
    SPELL_MAGE_GIRAFFE_FORM,
    SPELL_MAGE_SERPENT_FORM,
    SPELL_MAGE_DRAGONHAWK_FORM,
    SPELL_MAGE_WORGEN_FORM,
    SPELL_MAGE_SHEEP_FORM
};

class spell_mage_polymorph : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            IMPROVED_POLYMORPH_R1 = 11210,
            IMPROVED_POLYMORPH_STUN_R1 = 83046,
            IMPROVED_POLYMORPH_STUN_R2 = 83047,
            IMPROVED_POLYMORPH_MARKER = 87515
        };

        uint32 stunSpellId;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return false;

            AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(IMPROVED_POLYMORPH_R1, EFFECT_0);
            if (!eff)
                return false;

            stunSpellId = (eff->GetId() == IMPROVED_POLYMORPH_R1)
                    ? IMPROVED_POLYMORPH_STUN_R1
                    : IMPROVED_POLYMORPH_STUN_R2;

            return true;
        }

        void HandleEffectRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT)
                return;

            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();

            if (caster->HasAura(IMPROVED_POLYMORPH_MARKER))
                return;

            caster->CastSpell(caster, IMPROVED_POLYMORPH_MARKER, true);
            target->CastSpell(target, stunSpellId, true, NULL, NULL, GetCasterGUID());
        }

        void Register()
        {
             OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_CONFUSE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_mage_polymorph()
        : SpellScriptLoader("spell_mage_polymorph")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 86303, 86304 - Reactive Barrier
class spell_mage_reactive_barrier : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ICE_BARRIER = 11426
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(ICE_BARRIER) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const target = eventInfo.GetActionTarget();
            if (!target || target->HealthAbovePct(50))
                return false;
            if (target->GetTypeId() != TYPEID_PLAYER || target->ToPlayer()->HasSpellCooldown(ICE_BARRIER))
                return false;
            return true;
        }

        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const target = eventInfo.GetActionTarget();
            TriggerCastFlags flags = TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD);
            target->CastSpell(target, ICE_BARRIER, flags);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_mage_reactive_barrier()
        : SpellScriptLoader("spell_mage_reactive_barrier")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 43987 - Ritual of Refreshment
class spell_mage_ritual_of_refreshment : public SpellScriptLoader
{
    public:
        spell_mage_ritual_of_refreshment() : SpellScriptLoader("spell_mage_ritual_of_refreshment") { }

        class spell_mage_ritual_of_refreshment_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_mage_ritual_of_refreshment_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player* caster = GetCaster()->ToPlayer();
                caster->RemoveSpellCooldown(74650, true); // Rank 1
                caster->RemoveSpellCooldown(92824, true); // Rank 2
                caster->RemoveSpellCooldown(92827, true); // Rank 3
                if (caster->getLevel() > 75 && caster->getLevel() < 80)
                    caster->CastSpell(caster, 74650, true);
                if (caster->getLevel() > 80 && caster->getLevel() < 85)
                    caster->CastSpell(caster, 92824, true);
                if (caster->getLevel() == 85)
                    caster->CastSpell(caster, 92827, true);
            }

            void Register()
            {
                OnEffectHit += SpellEffectFn(spell_mage_ritual_of_refreshment_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_mage_ritual_of_refreshment_SpellScript();
        }
};

// 5405  - Replenish Mana (Mana Gem)
/// Updated 4.3.4
class spell_mage_replenish_mana : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            ITEM_MANA_GEM = 36799,

            SPELL_IMPROVED_MANA_GEM_R1 = 31584,
            SPELL_IMPROVED_MANA_GEM_PROC = 83098
        };

        int32 m_powerIncreasePct;

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SPELL_IMPROVED_MANA_GEM_PROC) != NULL;
        }

        bool Load()
        {
            Item const * const item = GetCastItem();
            if (!item || item->GetEntry() != ITEM_MANA_GEM)
                return false;

            AuraEffect const * const eff = GetCaster()->GetAuraEffectOfRankedSpell(SPELL_IMPROVED_MANA_GEM_R1, EFFECT_0);
            if (!eff)
                return false;

            m_powerIncreasePct = eff->GetAmount();
            return true;
        }

        void HandleImprovedManaGem()
        {
            Unit* const caster = GetCaster();
            int32 bp = CalculatePct(caster->GetMaxPower(POWER_MANA), m_powerIncreasePct);
            caster->CastCustomSpell(caster, SPELL_IMPROVED_MANA_GEM_PROC, &bp, &bp, NULL, true);
        }

        void Register()
        {
            AfterCast += SpellCastFn(script_impl::HandleImprovedManaGem);
        }
    };

public:
    spell_mage_replenish_mana()
        : SpellScriptLoader("spell_mage_replenish_mana")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 33395 Water Elemental's Freeze
/// Updated 4.3.4
class spell_mage_water_elemental_freeze : public SpellScriptLoader
{
   public:
       spell_mage_water_elemental_freeze() : SpellScriptLoader("spell_mage_freeze") { }

       class spell_mage_water_elemental_freeze_SpellScript : public SpellScript
       {
           PrepareSpellScript(spell_mage_water_elemental_freeze_SpellScript);

           bool Validate(SpellInfo const* /*spellInfo*/)
           {
               if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_FINGERS_OF_FROST))
                   return false;
               return true;
           }

           void CountTargets(WorldObjectList& targetList)
           {
               _didHit = !targetList.empty();
           }

           void HandleImprovedFreeze()
           {
               if (!_didHit)
                   return;

               Unit* owner = GetCaster()->GetOwner();
               if (!owner)
                   return;

               if (AuraEffect* aurEff = owner->GetAuraEffect(SPELL_AURA_DUMMY, SPELLFAMILY_MAGE, ICON_MAGE_IMPROVED_FREEZE, EFFECT_0))
               {
                   if (roll_chance_i(aurEff->GetAmount()))
                       owner->CastCustomSpell(SPELL_MAGE_FINGERS_OF_FROST, SPELLVALUE_AURA_STACK, 2, owner, true);
               }
           }

           void Register()
           {
               OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_water_elemental_freeze_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
               AfterCast += SpellCastFn(spell_mage_water_elemental_freeze_SpellScript::HandleImprovedFreeze);
           }

       private:
           bool _didHit;
       };

       SpellScript* GetSpellScript() const
       {
           return new spell_mage_water_elemental_freeze_SpellScript();
       }
};

// Flame orb target filter
class spell_mage_orb_filter : public SpellScriptLoader
{
public:
    spell_mage_orb_filter() : SpellScriptLoader("spell_mage_orb_filter") { }

    class spell_mage_orb_filter_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_mage_orb_filter_SpellScript);

        void FilterTargets(std::list<WorldObject*>& targets)
        {
            Position casterPos;
            GetCaster()->GetPosition(&casterPos);
            WorldObject* closestTarget = NULL;
            float closestDistance = 100.0f;
            for (std::list<WorldObject*>::const_iterator itr = targets.begin(); itr != targets.end(); itr++)
            {
                Position comparePos;
                (*itr)->GetPosition(&comparePos);
                float exactDist = casterPos.GetExactDist(&comparePos);
                if (exactDist < closestDistance && GetCaster()->CanSeeOrDetect((*itr))
                    && !((*itr)->ToUnit() && (*itr)->ToUnit()->HasBreakableByDamageCrowdControlAura()))
                {
                    closestDistance = exactDist;
                    closestTarget = (*itr);
                }
            }
            targets.clear();
            if (closestTarget)
                targets.push_back(closestTarget);
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Unit* caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_UNIT)
                return;

            if (caster->ToCreature()->HasSpellCooldown(GetSpellInfo()->Id))
                return;

            if (Unit* target = GetHitUnit())
            {
                // Flame Orb
                if (caster->GetEntry() == 44214)
                    caster->CastSpell(target, 82739, true, NULL, NULL, caster->GetOwnerGUID());
                else
                {
                    // Cast 40% slow if second rank of talent is learned
                    if (caster->GetOwner()->HasAura(84727))
                        caster->CastSpell(target, 84721, true, NULL, NULL, caster->GetOwnerGUID());
                    else
                        caster->CastSpell(target, 95969, true, NULL, NULL, caster->GetOwnerGUID());
                }
                caster->ToCreature()->_AddCreatureSpellCooldown(GetSpellInfo()->Id, time(NULL) + GetSpellInfo()->Effects[EFFECT_0].BasePoints / 1000);
                caster->CastSpell(target, 86719, true);
                if (!caster->HasAura(82736))
                    caster->CastSpell(caster, 82736);
            }
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_orb_filter_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(spell_mage_orb_filter_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_mage_orb_filter_SpellScript();
    }
};

// 82676 - Ring of Frost
class spell_mage_ring_of_frost : public SpellScriptLoader
{
public:
    spell_mage_ring_of_frost() : SpellScriptLoader("spell_mage_ring_of_frost") { }

    class spell_mage_ring_of_frost_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_mage_ring_of_frost_AuraScript);

        enum
        {
            SPELL_MAGE_RING_OF_FROST_SUMMON = 82676,
            SPELL_MAGE_RING_OF_FROST_FREEZE = 82691,
            SPELL_MAGE_RING_OF_FROST_DUMMY = 91264
        };

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_SUMMON))
                return false;
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_FREEZE))
                return false;
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_DUMMY))
                return false;
            return true;
        }

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            if (GetCaster() && GetCaster()->HasAuraType(SPELL_AURA_MOD_SILENCE))
                return;

            std::list<Creature*> MinionList;
            GetTarget()->GetAllMinionsByEntry(MinionList, GetSpellInfo()->Effects[EFFECT_0].MiscValue);
            for (std::list<Creature*>::iterator itr = MinionList.begin(); itr != MinionList.end(); itr++)
            {
                TempSummon* ringOfFrost = (*itr)->ToTempSummon();
                if (GetMaxDuration() - (int32)ringOfFrost->GetTimer() >= sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_DUMMY)->GetDuration())
                    GetTarget()->CastSpell(ringOfFrost->GetPositionX(), ringOfFrost->GetPositionY(), ringOfFrost->GetPositionZ(), SPELL_MAGE_RING_OF_FROST_FREEZE, true);
            }
        }

        void Apply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            std::list<Creature*> MinionList;
            GetTarget()->GetAllMinionsByEntry(MinionList, GetSpellInfo()->Effects[EFFECT_0].MiscValue);
            TempSummon* ringOfFrost = NULL;

            // Get the last summoned RoF, save it and despawn older ones
            for (std::list<Creature*>::iterator itr = MinionList.begin(); itr != MinionList.end(); itr++)
            {
                TempSummon* summon = (*itr)->ToTempSummon();

                if (ringOfFrost && summon)
                {
                    if (summon->GetTimer() > ringOfFrost->GetTimer())
                    {
                        ringOfFrost->DespawnOrUnsummon();
                        ringOfFrost = summon;
                    }
                    else
                        summon->DespawnOrUnsummon();
                }
                else if (summon)
                    ringOfFrost = summon;
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(spell_mage_ring_of_frost_AuraScript::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            OnEffectApply += AuraEffectApplyFn(spell_mage_ring_of_frost_AuraScript::Apply, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_mage_ring_of_frost_AuraScript();
    }
};

// 82691 - Ring of Frost (freeze effect)
class spell_mage_ring_of_frost_freeze : public SpellScriptLoader
{
public:
    spell_mage_ring_of_frost_freeze() : SpellScriptLoader("spell_mage_ring_of_frost_freeze") { }

    class spell_mage_ring_of_frost_freeze_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_mage_ring_of_frost_freeze_SpellScript);

        enum
        {
            SPELL_MAGE_RING_OF_FROST_SUMMON = 82676,
            SPELL_MAGE_RING_OF_FROST_FREEZE = 82691,
            SPELL_MAGE_RING_OF_FROST_DUMMY = 91264
        };

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_SUMMON))
                return false;
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_FREEZE))
                return false;
            return true;
        }

        void FilterTargets(std::list<WorldObject*>& targets)
        {
            float outRadius = sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_SUMMON)->Effects[EFFECT_0].CalcRadius();
            float inRadius = 4.7f;

            for (std::list<WorldObject*>::iterator itr = targets.begin(); itr != targets.end();)
                if (Unit* unit = (*itr)->ToUnit())
                {
                    if (unit->HasAura(SPELL_MAGE_RING_OF_FROST_DUMMY) || unit->HasAura(SPELL_MAGE_RING_OF_FROST_FREEZE) || unit->GetExactDist(GetExplTargetDest()) > outRadius || unit->GetExactDist(GetExplTargetDest()) < inRadius)
                    {
                        WorldObject* temp = (*itr);
                        itr++;
                        targets.remove(temp);
                    }
                    else
                        itr++;
                }
                else
                    itr++;
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_mage_ring_of_frost_freeze_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_mage_ring_of_frost_freeze_SpellScript();
    }

    class spell_mage_ring_of_frost_freeze_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_mage_ring_of_frost_freeze_AuraScript);

        enum
        {
            SPELL_MAGE_RING_OF_FROST_SUMMON = 82676,
            SPELL_MAGE_RING_OF_FROST_FREEZE = 82691,
            SPELL_MAGE_RING_OF_FROST_DUMMY = 91264
        };

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_MAGE_RING_OF_FROST_DUMMY))
                return false;
            return true;
        }

        void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
        {
            if (GetCaster())
                GetCaster()->CastSpell(GetTarget(), SPELL_MAGE_RING_OF_FROST_DUMMY, true);
        }

        void Register()
        {
            AfterEffectRemove += AuraEffectRemoveFn(spell_mage_ring_of_frost_freeze_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_mage_ring_of_frost_freeze_AuraScript();
    }
};

class spell_mage_pet_scaling_05 : public SpellScriptLoader
{
public:
    spell_mage_pet_scaling_05() : SpellScriptLoader("spell_mage_pet_scaling_05") { }

    class spell_mage_pet_scaling_05_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_mage_pet_scaling_05_AuraScript);

        bool Load()
        {
            if (!GetCaster() || !GetCaster()->ToTempSummon() || !GetCaster()->ToTempSummon()->GetSummoner() || GetCaster()->ToTempSummon()->GetSummoner()->GetTypeId() != TYPEID_PLAYER)
                return false;
            return true;
        }

        void CalculateAmountCritPct(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (Player* owner = GetCaster()->ToTempSummon()->GetSummoner()->ToPlayer())
            {
                float CritSpell = owner->GetSpellCritFromIntellect();
                CritSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_SPELL_CRIT_CHANCE);
                CritSpell += owner->GetTotalAuraModifier(SPELL_AURA_MOD_CRIT_PCT);
                CritSpell += owner->GetRatingBonusValue(CR_CRIT_SPELL);
                amount += int32(CritSpell);
            }
        }

        void CalculateAmountHaste(AuraEffect const* /* aurEff */, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster() || !GetCaster()->GetOwner())
                return;
            if (Player* owner = GetCaster()->ToTempSummon()->GetSummoner()->ToPlayer())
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
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_pet_scaling_05_AuraScript::CalculateAmountCritPct, EFFECT_0, SPELL_AURA_MOD_CRIT_PCT);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_pet_scaling_05_AuraScript::CalculateAmountHaste, EFFECT_1, SPELL_AURA_MELEE_SLOW);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_mage_pet_scaling_05_AuraScript::CalculateAmountResistance, EFFECT_2, SPELL_AURA_MOD_TARGET_RESISTANCE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_mage_pet_scaling_05_AuraScript();
    }
};

// Flame Strike
class spell_mage_flame_strike : public SpellScriptLoader
{
public:
    spell_mage_flame_strike() : SpellScriptLoader("spell_mage_flame_strike") { }

    class spell_mage_flame_strike_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_mage_flame_strike_SpellScript);

    public:
        spell_mage_flame_strike_SpellScript()
        {
        }

    private:

        void RemovePrevious()
        {
            if (DynamicObject* dyn = GetCaster()->GetDynObject(GetSpellInfo()->Id))
                dyn->Remove();
        }

        void Register() override
        {
            OnCast += SpellCastFn(spell_mage_flame_strike_SpellScript::RemovePrevious);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_mage_flame_strike_SpellScript();
    }
};

void AddSC_mage_spell_scripts()
{
    new spell_mage_arcane_missiles();
    new spell_mage_arcane_potency();
    new spell_mage_blast_wave();
    new spell_mage_blazing_speed();
    new spell_mage_blizzard();
    new spell_mage_cauterize();
    new spell_mage_cold_snap();
    new spell_mage_combustion();
    new spell_mage_cone_of_cold();
    new spell_mage_conjure_refreshment();
    new spell_mage_deep_freeze();
    new spell_mage_fire_dot("spell_mage_pyromaniac_frostfire_bolt", EFFECT_2);
    new spell_mage_fire_dot("spell_mage_pyromaniac_pyroblast", EFFECT_1);
    new spell_mage_fire_dot("spell_mage_pyromaniac_ignite", EFFECT_0);
    new spell_mage_focus_magic();
    new spell_mage_frostbolt();
    new spell_mage_frostfire_bolt();
    new spell_mage_glyph_of_ice_block();
    new spell_mage_glyph_of_icy_veins();
    new spell_mage_glyph_of_polymorph();
    new spell_mage_ice_barrier();
    new spell_mage_ice_lance();
    new spell_mage_ignite();
    //new spell_mage_ignite_periodic();
    new spell_mage_impact_spread();
    new spell_mage_living_bomb();
    new spell_mage_mage_ward();
    new spell_mage_mana_shield();
    new spell_mage_master_of_elements();
    new spell_mage_permafrost();
    new spell_mage_piercing_chill();
    new spell_mage_piercing_chill_proc();
    new spell_mage_polymorph_cast_visual();
    new spell_mage_polymorph();
    new spell_mage_reactive_barrier();
    new spell_mage_ritual_of_refreshment();
    new spell_mage_replenish_mana();
    new spell_mage_water_elemental_freeze();
    new spell_mage_orb_filter();
    new spell_mage_ring_of_frost();
    new spell_mage_ring_of_frost_freeze();
    new spell_mage_pet_scaling_05();
    new spell_mage_flame_strike();
}
