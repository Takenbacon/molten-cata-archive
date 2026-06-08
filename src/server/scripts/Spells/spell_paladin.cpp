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
 * Scripts for spells with SPELLFAMILY_PALADIN and SPELLFAMILY_GENERIC spells used by paladin players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_pal_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Group.h"

namespace {

int32 GetHolyPower(Unit const *unit)
{
    uint32 const divinePurposeProcId = 90174;
    return unit->HasAura(divinePurposeProcId)
            ? unit->GetMaxPower(POWER_HOLY_POWER)
            : unit->GetPower(POWER_HOLY_POWER);
}

} // namespace

enum PaladinSpells
{
    SPELL_PALADIN_DIVINE_PLEA                    = 54428,
    SPELL_PALADIN_BLESSING_OF_SANCTUARY_BUFF     = 67480,
    SPELL_PALADIN_BLESSING_OF_SANCTUARY_ENERGIZE = 57319,

    SPELL_PALADIN_AVENGERS_SHIELD                = 31935,
    SPELL_PALADIN_AURA_MASTERY_IMMUNE            = 64364,
    SPELL_PALADIN_BEACON_OF_LIGHT_MARKER         = 53563,
    SPELL_PALADIN_BEACON_OF_LIGHT_HEAL           = 53652,
    SPELL_PALADIN_BLESSING_OF_LOWER_CITY_DRUID   = 37878,
    SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PALADIN = 37879,
    SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PRIEST  = 37880,
    SPELL_PALADIN_BLESSING_OF_LOWER_CITY_SHAMAN  = 37881,

    SPELL_PALADIN_DIVINE_STORM                   = 53385,
    SPELL_PALADIN_DIVINE_STORM_DUMMY             = 54171,
    SPELL_PALADIN_DIVINE_STORM_HEAL              = 54172,

    SPELL_PALADIN_EYE_FOR_AN_EYE_RANK_1          = 9799,
    SPELL_PALADIN_EYE_FOR_AN_EYE_DAMAGE          = 25997,

    SPELL_PALADIN_HAND_OF_SACRIFICE              = 6940,
    SPELL_PALADIN_DIVINE_SACRIFICE               = 64205,

    SPELL_PALADIN_GLYPH_OF_SALVATION             = 63225,

    SPELL_PALADIN_LONG_ARM_OF_THE_LAW            = 87173,

    SPELL_PALADIN_RIGHTEOUS_DEFENSE_TAUNT        = 31790,

    SPELL_GENERIC_ARENA_DAMPENING                = 74410,
    SPELL_GENERIC_BATTLEGROUND_DAMPENING         = 74411
};

// 31850 - Ardent Defender
class spell_pal_ardent_defender : public SpellScriptLoader
{
    public:
        spell_pal_ardent_defender() : SpellScriptLoader("spell_pal_ardent_defender") { }

        class spell_pal_ardent_defender_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_ardent_defender_AuraScript);

            uint32 absorbPct, healPct;

            enum Spell
            {
                PAL_SPELL_ARDENT_DEFENDER_HEAL = 66235,
            };

            bool Load()
            {
                healPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue();
                absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue();
                return GetUnitOwner()->GetTypeId() == TYPEID_PLAYER;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                // Set absorbtion amount to unlimited
                amount = -1;
            }

            void Absorb(AuraEffect* aurEff, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                Unit* victim = GetTarget();
                int32 remainingHealth = victim->GetHealth() - dmgInfo.GetDamage();
                // If damage kills us
                if (remainingHealth <= 0)
                {
                    // Cast healing spell, completely avoid damage
                    absorbAmount = dmgInfo.GetDamage();

                    int32 healAmount = int32(victim->CountPctFromMaxHealth(healPct));
                    victim->CastCustomSpell(victim, PAL_SPELL_ARDENT_DEFENDER_HEAL, &healAmount, NULL, NULL, true, NULL, aurEff);
                }
                else
                {
                    // Reduce normal incoming damage
                    absorbAmount = CalculatePct(dmgInfo.GetDamage(), absorbPct);
                }
            }

            void Register()
            {
                 DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_pal_ardent_defender_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                 OnEffectAbsorb += AuraEffectAbsorbFn(spell_pal_ardent_defender_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pal_ardent_defender_AuraScript();
        }
};

// 31884 - Avenging Wrath
class spell_pal_avenging_wrath : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SANCTIFIED_WRATH_R1     = 53375,
            HAMMER_OF_WRATH_ENABLER = 57318
        };

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetAuraOfRankedSpell(SANCTIFIED_WRATH_R1);
        }

        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            if (Unit* const caster = GetCaster())
                caster->CastSpell(caster, HAMMER_OF_WRATH_ENABLER, true);
        }

        void HandleEffectRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            if (Unit* const caster = GetCaster())
                caster->RemoveAurasDueToSpell(HAMMER_OF_WRATH_ENABLER);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_pal_avenging_wrath()
        : SpellScriptLoader("spell_pal_avenging_wrath")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 37877 - Blessing of Faith
class spell_pal_blessing_of_faith : public SpellScriptLoader
{
    public:
        spell_pal_blessing_of_faith() : SpellScriptLoader("spell_pal_blessing_of_faith") { }

        class spell_pal_blessing_of_faith_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pal_blessing_of_faith_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_BLESSING_OF_LOWER_CITY_DRUID)
                        || !sSpellMgr->GetSpellInfo(SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PALADIN)
                        || !sSpellMgr->GetSpellInfo(SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PRIEST)
                        || !sSpellMgr->GetSpellInfo(SPELL_PALADIN_BLESSING_OF_LOWER_CITY_SHAMAN))
                {
                    return false;
                }

                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Unit* unitTarget = GetHitUnit())
                {
                    uint32 spell_id = 0;
                    switch (unitTarget->getClass())
                    {
                        case CLASS_DRUID:
                            spell_id = SPELL_PALADIN_BLESSING_OF_LOWER_CITY_DRUID;
                            break;
                        case CLASS_PALADIN:
                            spell_id = SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PALADIN;
                            break;
                        case CLASS_PRIEST:
                            spell_id = SPELL_PALADIN_BLESSING_OF_LOWER_CITY_PRIEST;
                            break;
                        case CLASS_SHAMAN:
                            spell_id = SPELL_PALADIN_BLESSING_OF_LOWER_CITY_SHAMAN;
                            break;
                        default:
                            return; // ignore for non-healing classes
                    }
                    Unit* caster = GetCaster();
                    caster->CastSpell(caster, spell_id, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_pal_blessing_of_faith_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pal_blessing_of_faith_SpellScript();
        }
};

// 4987 - Cleanse
class spell_pal_cleanse : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            CHECKED_MECHANIC_MASK = (1 << MECHANIC_SNARE) | (1 << MECHANIC_ROOT),

            ACTS_OF_SACRIFICE_R1 = 85446
        };

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetAuraOfRankedSpell(ACTS_OF_SACRIFICE_R1);
        }

        void HandleBeforeHit()
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            Unit const * const target = GetHitUnit();
            if (!target || target != caster)
                return;

            Unit::AuraApplicationMap &auras = caster->GetAppliedAuras();
            for (Unit::AuraApplicationMap::iterator i = auras.begin(); i != auras.end(); ++i)
            {
                Aura const * const aura = i->second->GetBase();
                if ((aura->GetSpellInfo()->GetAllEffectsMechanicMask() & CHECKED_MECHANIC_MASK) != 0)
                {
                    caster->RemoveAura(i, AURA_REMOVE_BY_ENEMY_SPELL);
                    break;
                }
            }
        }

        void Register()
        {
            BeforeHit += SpellHitFn(script_impl::HandleBeforeHit);
        }
    };

public:
    spell_pal_cleanse()
        : SpellScriptLoader("spell_pal_cleanse")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_pal_divine_purpose : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { DIVINE_PURPOSE_PROC = 90174 };

        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();
            if (Unit* const caster = eventInfo.GetActor())
                caster->CastSpell(caster, DIVINE_PURPOSE_PROC, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_divine_purpose()
        : SpellScriptLoader("spell_pal_divine_purpose")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 64205 - Divine Sacrifice
class spell_pal_divine_sacrifice : public SpellScriptLoader
{
    public:
        spell_pal_divine_sacrifice() : SpellScriptLoader("spell_pal_divine_sacrifice") { }

        class spell_pal_divine_sacrifice_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_divine_sacrifice_AuraScript);

            uint32 groupSize, minHpPct;
            int32 remainingAmount;

            bool Load()
            {

                if (Unit* caster = GetCaster())
                {
                    if (Player * const player = caster->ToPlayer())
                    {
                        if (player->GetGroup())
                            groupSize = player->GetGroup()->GetMembersCount();
                        else
                            groupSize = 1;
                    }
                    else
                        return false;

                    remainingAmount = (caster->CountPctFromMaxHealth(GetSpellInfo()->Effects[EFFECT_2].CalcValue(caster)) * groupSize);
                    minHpPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue(caster);
                    return true;
                }
                return false;
            }

            void Split(AuraEffect* /*aurEff*/, DamageInfo & /*dmgInfo*/, uint32& splitAmount)
            {
                remainingAmount -= splitAmount;
                // break when absorbed everything it could, or if the casters hp drops below 20%
                if (Unit* caster = GetCaster())
                    if (remainingAmount <= 0 || (caster->GetHealthPct() < minHpPct))
                        caster->RemoveAura(SPELL_PALADIN_DIVINE_SACRIFICE);
            }

            void Register()
            {
                OnEffectSplit += AuraEffectSplitFn(spell_pal_divine_sacrifice_AuraScript::Split, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pal_divine_sacrifice_AuraScript();
        }
};

// 53385 - Divine Storm
class spell_pal_divine_storm : public SpellScriptLoader
{
    public:
        spell_pal_divine_storm() : SpellScriptLoader("spell_pal_divine_storm") { }

        class spell_pal_divine_storm_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pal_divine_storm_SpellScript);

            uint32 healPct;
            uint32 _targetCount;

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_DIVINE_STORM_DUMMY))
                    return false;
                return true;
            }

            bool Load()
            {
                healPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue(GetCaster());
                return true;
            }

            void TriggerHeal()
            {
                Unit* caster = GetCaster();
                caster->CastCustomSpell(SPELL_PALADIN_DIVINE_STORM_DUMMY, SPELLVALUE_BASE_POINT0, (GetHitDamage() * healPct) / 100, caster, true);
            }

            void HandleEnergize(SpellEffIndex effIndex)
            {
                if (_targetCount < 4)
                    PreventHitDefaultEffect(effIndex);
            }

            void CountTargets(WorldObjectList& targetList)
            {
                _targetCount = targetList.size();
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_pal_divine_storm_SpellScript::TriggerHeal);
                OnEffectHitTarget += SpellEffectFn(spell_pal_divine_storm_SpellScript::HandleEnergize, EFFECT_0, SPELL_EFFECT_ENERGIZE);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pal_divine_storm_SpellScript::CountTargets, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pal_divine_storm_SpellScript();
        }
};

// 54171 - Divine Storm (Dummy)
class spell_pal_divine_storm_dummy : public SpellScriptLoader
{
    public:
        spell_pal_divine_storm_dummy() : SpellScriptLoader("spell_pal_divine_storm_dummy") { }

        class spell_pal_divine_storm_dummy_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pal_divine_storm_dummy_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_DIVINE_STORM_HEAL))
                    return false;
                return true;
            }

            void CountTargets(WorldObjectList& targetList)
            {
                _targetCount = targetList.size();
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (!_targetCount || ! GetHitUnit())
                    return;

                int32 heal = GetEffectValue() / _targetCount;
                GetCaster()->CastCustomSpell(GetHitUnit(), SPELL_PALADIN_DIVINE_STORM_HEAL, &heal, NULL, NULL, true);
            }
        private:
            uint32 _targetCount;

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_pal_divine_storm_dummy_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pal_divine_storm_dummy_SpellScript::CountTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_RAID);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pal_divine_storm_dummy_SpellScript();
        }
};

class spell_pal_eternal_glory : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ETERNAL_GLORY_PROC = 88676,
            DIVINE_PURPOSE_PROC = 90174
        };

        class DelayedProcEvent : public BasicEvent
        {
        public:
            DelayedProcEvent(Unit *caster, int32 basepoints)
                : caster_(caster)
            {
                values_.AddSpellMod(SPELLVALUE_BASE_POINT0, basepoints);
            }

            bool Execute(uint64, uint32)
            {
                caster_->CastCustomSpell(ETERNAL_GLORY_PROC, values_, caster_, TRIGGERED_FULL_MASK);
                // Add internal 15 sec cooldown
                if (caster_->ToPlayer())
                    caster_->ToPlayer()->AddSpellCooldown(ETERNAL_GLORY_PROC, 0, 15 * IN_MILLISECONDS);
                return true;
            }

        private:
            Unit *caster_;
            CustomSpellValues values_;
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            // As Divine Purpose prevents consuming Holy Power, proc is useless
            if (!caster)
                return false;

            if (caster->GetTypeId() == TYPEID_PLAYER && caster->ToPlayer()->HasSpellCooldown(ETERNAL_GLORY_PROC))
                return false;

            return !caster->HasAura(DIVINE_PURPOSE_PROC);
        }

        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            EventProcessor &events = caster->m_Events;

            DelayedProcEvent *procEvent = new DelayedProcEvent(caster, caster->GetPower(POWER_HOLY_POWER));
            events.AddEvent(procEvent, events.CalculateTime(1));
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_eternal_glory()
        : SpellScriptLoader("spell_pal_eternal_glory")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 879 - Exorcism
class spell_pal_exorcism : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleEffect(SpellEffIndex effIndex)
        {
            if(Unit* caster = GetCaster())
            {
                // Prevent periodic aura - Handled in Glyph script
                PreventHitAura();
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleEffect, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
        }
    };

public:
    spell_pal_exorcism()
        : SpellScriptLoader("spell_pal_exorcism")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 33695 - Exorcism and Holy Wrath Damage
class spell_pal_exorcism_and_holy_wrath_damage : public SpellScriptLoader
{
    public:
        spell_pal_exorcism_and_holy_wrath_damage() : SpellScriptLoader("spell_pal_exorcism_and_holy_wrath_damage") { }

        class spell_pal_exorcism_and_holy_wrath_damage_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_exorcism_and_holy_wrath_damage_AuraScript);

            void HandleEffectCalcSpellMod(AuraEffect const* aurEff, SpellModifier*& spellMod)
            {
                if (!spellMod)
                {
                    spellMod = new SpellModifier(aurEff->GetBase());
                    spellMod->op = SPELLMOD_DAMAGE;
                    spellMod->type = SPELLMOD_FLAT;
                    spellMod->spellId = GetId();
                    spellMod->mask[1] = 0x200002;
                }

                spellMod->value = aurEff->GetAmount();
            }

            void Register()
            {
                DoEffectCalcSpellMod += AuraEffectCalcSpellModFn(spell_pal_exorcism_and_holy_wrath_damage_AuraScript::HandleEffectCalcSpellMod, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pal_exorcism_and_holy_wrath_damage_AuraScript();
        }
};

// 54934 - Glyph of Exorcism
class spell_pal_glyph_of_exorcism : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            EXORCISM = 879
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
            if (Aura const * const aura = caster->AddAura(EXORCISM, target))
                if (AuraEffect * const eff = aura->GetEffect(EFFECT_1))
                    eff->SetAmount(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount())/eff->GetTotalTicks());
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_glyph_of_exorcism()
        : SpellScriptLoader("spell_pal_glyph_of_exorcism")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// -75806 - Grand Crusader
class spell_pal_grand_crusader : public SpellScriptLoader
{
    public:
        spell_pal_grand_crusader() : SpellScriptLoader("spell_pal_grand_crusader") { }

        class spell_pal_grand_crusader_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_grand_crusader_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_AVENGERS_SHIELD))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetTarget()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                GetTarget()->ToPlayer()->RemoveSpellCooldown(SPELL_PALADIN_AVENGERS_SHIELD, true);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_pal_grand_crusader_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_pal_grand_crusader_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pal_grand_crusader_AuraScript();
        }
};

// -9799 - Eye for an Eye
class spell_pal_eye_for_an_eye : public SpellScriptLoader
{
    public:
        spell_pal_eye_for_an_eye() : SpellScriptLoader("spell_pal_eye_for_an_eye") { }

        class spell_pal_eye_for_an_eye_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_eye_for_an_eye_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_EYE_FOR_AN_EYE_DAMAGE))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 damage = CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount());
                GetTarget()->CastCustomSpell(SPELL_PALADIN_EYE_FOR_AN_EYE_DAMAGE, SPELLVALUE_BASE_POINT0, damage, eventInfo.GetProcTarget(), true, NULL, aurEff);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_pal_eye_for_an_eye_AuraScript::HandleEffectProc, EFFECT_0, m_scriptSpellId == SPELL_PALADIN_EYE_FOR_AN_EYE_RANK_1 ? SPELL_AURA_DUMMY : SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pal_eye_for_an_eye_AuraScript();
        }
};

// 76672 - Mastery: Hand of Light
class spell_pal_hand_of_light : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            HAND_OF_LIGHT_PROC = 96172
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target && caster != target;
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            DamageInfo const * const info = eventInfo.GetDamageInfo();
            int32 bp0 = (info->GetAbsorb() + info->GetDamage()) * aurEff->GetAmount() / 100.0f;

            // Inquisition
            if (AuraEffect const * const eff = caster->GetAuraEffect(84963 , EFFECT_0))
                AddPct(bp0, eff->GetAmount());

            caster->CastCustomSpell(target, HAND_OF_LIGHT_PROC, &bp0, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_pal_hand_of_light()
        : SpellScriptLoader("spell_pal_hand_of_light")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 6940 - Hand of Sacrifice
class spell_pal_hand_of_sacrifice : public SpellScriptLoader
{
    public:
        spell_pal_hand_of_sacrifice() : SpellScriptLoader("spell_pal_hand_of_sacrifice") { }

        class spell_pal_hand_of_sacrifice_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_hand_of_sacrifice_AuraScript);

            int32 remainingAmount;

            bool Load()
            {
                if (Unit* caster = GetCaster())
                {
                    remainingAmount = caster->GetMaxHealth();
                    return true;
                }
                return false;
            }

            void Split(AuraEffect* /*aurEff*/, DamageInfo & /*dmgInfo*/, uint32& splitAmount)
            {
                remainingAmount -= splitAmount;

                if (remainingAmount <= 0)
                {
                    GetTarget()->RemoveAura(SPELL_PALADIN_HAND_OF_SACRIFICE);
                }
            }

            void Register()
            {
                OnEffectSplit += AuraEffectSplitFn(spell_pal_hand_of_sacrifice_AuraScript::Split, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pal_hand_of_sacrifice_AuraScript();
        }
};

class spell_pal_holy_radiance : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            HOLY_RADIANCE_PERIODIC_HEAL = 86452
        };

        void HandleEffectPeriodic(AuraEffect const *)
        {
            PreventDefaultAction();

            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();

            if (caster && target)
                caster->CastSpell(target, HOLY_RADIANCE_PERIODIC_HEAL, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_pal_holy_radiance()
        : SpellScriptLoader("spell_pal_holy_radiance")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_holy_shock : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            HOLY_SHOCK_DAMAGE  = 25912,
            HOLY_SHOCK_HEALING = 25914
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(HOLY_SHOCK_DAMAGE)
                    && sSpellMgr->GetSpellInfo(HOLY_SHOCK_HEALING);
        }

        SpellCastResult CheckCast()
        {
            Unit const * const target = GetExplTargetUnit();
            if (!target)
                return SPELL_FAILED_BAD_TARGETS;

            Unit const * const caster = GetCaster();
            if (!caster->IsFriendlyTo(target))
            {
                if (!caster->IsValidAttackTarget(target))
                    return SPELL_FAILED_BAD_TARGETS;
                if (!caster->isInFront(target))
                    return SPELL_FAILED_UNIT_NOT_INFRONT;
            }

            return SPELL_CAST_OK;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();

            uint32 const spellId = caster->IsFriendlyTo(target)
                    ? HOLY_SHOCK_HEALING
                    : HOLY_SHOCK_DAMAGE;

            caster->CastSpell(target, spellId, true);
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_pal_holy_shock()
        : SpellScriptLoader("spell_pal_holy_shock")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 2812 - Holy Wrath
class spell_pal_holy_wrath : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        bool Load()
        {
            targetCount = 0;
            return true;
        }

        void CountTargets(std::list<WorldObject*>& targets)
        {
            targetCount = targets.size();
        }

        void FilterTargets(std::list<WorldObject*>& targets)
        {
            uint32 mask = CREATURE_TYPEMASK_DEMON_OR_UNDEAD;

            // Glyph of Holy Wrath
            if (GetCaster()->HasAura(56420))
                mask = (1 << (CREATURE_TYPE_DRAGONKIN - 1)) | (1 << (CREATURE_TYPE_ELEMENTAL - 1)) | (1 << (CREATURE_TYPE_DEMON - 1)) | (1 << (CREATURE_TYPE_UNDEAD - 1));

            for (std::list<WorldObject*>::iterator itr = targets.begin(); itr != targets.end();)
                if (Unit* unit = (*itr)->ToUnit())
                {
                    if (!(unit->GetCreatureTypeMask() & mask))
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

        void HandleDamage(SpellEffIndex /*effIndex*/)
        {
            SetHitDamage(GetHitDamage() / float(targetCount));
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::CountTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }

        uint32 targetCount;
    };

public:
    spell_pal_holy_wrath()
        : SpellScriptLoader("spell_pal_holy_wrath")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 76669 - Mastery: Illuminated Healing
class spell_pal_illuminated_healing : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { ILLUMINATED_HEALING_PROC = 86273 };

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

            HealInfo const * const info = eventInfo.GetHealInfo();
            int32 bp0 = info->GetHeal() * aurEff->GetAmount() / 100.0f;

            if (Aura * const aur = target->GetAura(ILLUMINATED_HEALING_PROC, caster->GetGUID()))
            {
                int32 const cap = caster->GetMaxHealth() / 3;
                AuraEffect * const eff = aur->GetEffect(EFFECT_0);
                eff->ChangeAmount(std::min(bp0 + eff->GetAmount(), cap));
                aur->RefreshDuration();
            }
            else
            {
                caster->CastCustomSpell(target, ILLUMINATED_HEALING_PROC, &bp0, NULL, NULL, true);
            }
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_illuminated_healing()
        : SpellScriptLoader("spell_pal_illuminated_healing")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_inquisition : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            PALADIN_T11_RETRIBUTION_4P_BONUS = 90299
        };

        void CalcMaxDuration(int32 &maxDuration)
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            int32 const powerMod = GetHolyPower(caster)
                    + (caster->HasAura(PALADIN_T11_RETRIBUTION_4P_BONUS) ? 1 : 0);

            maxDuration *= powerMod;
        }

        void Register()
        {
            OnCalcMaxDuration += AuraCalcMaxDurationFn(script_impl::CalcMaxDuration);
        }
    };

public:
    spell_pal_inquisition()
        : SpellScriptLoader("spell_pal_inquisition")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_judgement : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            JUDGEMENT_DAMAGE = 54158
        };

        void HandleScript(SpellEffIndex)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (caster && target)
                caster->CastSpell(target, JUDGEMENT_DAMAGE);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_pal_judgement()
        : SpellScriptLoader("spell_pal_judgement")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_pal_judgement_energize : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            amount = GetUnitOwner()->GetCreatePowers(POWER_MANA) * amount / 1000;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_ENERGIZE);
        }
    };

public:
    spell_pal_judgement_energize()
        : SpellScriptLoader("spell_pal_judgement_energize")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_judgement_proc_self : public SpellScriptLoader
{
    uint32 m_procSpellId;

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        uint32 m_procSpellId;

    public:
        script_impl(uint32 procSpellId)
            : m_procSpellId(procSpellId)
        { }

    private:
        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();
            if (Unit* const caster = eventInfo.GetActor())
                caster->CastSpell(caster, m_procSpellId, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_judgement_proc_self(char const *name, uint32 procSpellId)
        : SpellScriptLoader(name)
        , m_procSpellId(procSpellId)
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl(m_procSpellId);
    }
};

class spell_pal_judgement_proc_target : public SpellScriptLoader
{
    uint32 m_procSpellId;
    SpellEffIndex m_effIndex;

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            JUDGEMENT_DAMAGE = 54158
        };

        uint32 m_procSpellId;
        SpellEffIndex m_effIndex;

    public:
        script_impl(uint32 procSpellId, SpellEffIndex effIndex)
            : m_procSpellId(procSpellId)
            , m_effIndex(effIndex)
        { }

    private:
        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (!spell || spell->Id != JUDGEMENT_DAMAGE)
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void OnProc(AuraEffect const *, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            caster->CastSpell(target, m_procSpellId, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, m_effIndex, SPELL_AURA_ADD_FLAT_MODIFIER);
        }
    };

public:
    spell_pal_judgement_proc_target(char const *name, uint32 procSpellId,
                                           SpellEffIndex effIndex)
        : SpellScriptLoader(name)
        , m_procSpellId(procSpellId)
        , m_effIndex(effIndex)
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl(m_procSpellId, m_effIndex);
    }
};

class spell_pal_light_of_dawn : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void FilterTargets(WorldObjectList& targets)
        {
            targets.remove(GetCaster());

            std::list<Unit*> unitList;
            for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end(); ++itr)
                if((*itr)->ToUnit())
                    unitList.push_back((*itr)->ToUnit());

            uint32 maxSize = 6;

            // Glyph of Light of Dawn
            if (GetCaster() && GetCaster()->HasAura(54940))
                maxSize = 4;

            if (unitList.size() > maxSize)
            {
                unitList.sort(Trinity::HealthPctOrderPred());
                unitList.resize(maxSize);
            }

            targets.clear();
            for (std::list<Unit*>::iterator itr = unitList.begin(); itr != unitList.end(); ++itr)
                targets.push_back(*itr);
        }

        void ChangeHeal(SpellEffIndex)
        {
            if (Unit const * const caster = GetCaster())
                SetHitHeal(GetHitHeal() * GetHolyPower(caster));
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_ALLY);
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeHeal, EFFECT_0, SPELL_EFFECT_HEAL);
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeHeal, EFFECT_1, SPELL_EFFECT_HEAL);
        }
    };

public:
    spell_pal_light_of_dawn()
        : SpellScriptLoader("spell_pal_light_of_dawn")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 82661 - Long Arm of the Law
class spell_pal_long_arm_of_the_law : public SpellScriptLoader
{
    public:
        spell_pal_long_arm_of_the_law() : SpellScriptLoader("spell_pal_long_arm_of_the_law") { }

        class spell_pal_long_arm_of_the_law_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pal_long_arm_of_the_law_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_LONG_ARM_OF_THE_LAW))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return !GetTarget()->IsWithinDistInMap(eventInfo.GetProcTarget(), 15.0f);
            }

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_PALADIN_LONG_ARM_OF_THE_LAW, true);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_pal_long_arm_of_the_law_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_pal_long_arm_of_the_law_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pal_long_arm_of_the_law_AuraScript();
        }
};

// 31789 - Righteous Defense
class spell_pal_righteous_defense : public SpellScriptLoader
{
    public:
        spell_pal_righteous_defense() : SpellScriptLoader("spell_pal_righteous_defense") { }

        class spell_pal_righteous_defense_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pal_righteous_defense_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PALADIN_RIGHTEOUS_DEFENSE_TAUNT))
                    return false;
                return true;
            }

            SpellCastResult CheckCast()
            {
                Unit* caster = GetCaster();
                if (caster->GetTypeId() != TYPEID_PLAYER)
                    return SPELL_FAILED_DONT_REPORT;

                if (Unit* target = GetExplTargetUnit())
                {
                    if (!target->IsFriendlyTo(caster) || target->getAttackers().empty())
                        return SPELL_FAILED_BAD_TARGETS;
                }
                else
                    return SPELL_FAILED_BAD_TARGETS;

                return SPELL_CAST_OK;
            }

            void HandleTriggerSpellLaunch(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
            }

            void HandleTriggerSpellHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                if (Unit* target = GetHitUnit())
                    GetCaster()->CastSpell(target, SPELL_PALADIN_RIGHTEOUS_DEFENSE_TAUNT, true);
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_pal_righteous_defense_SpellScript::CheckCast);
                //! WORKAROUND
                //! target select will be executed in hitphase of effect 0
                //! so we must handle trigger spell also in hit phase (default execution in launch phase)
                //! see issue #3718
                OnEffectLaunchTarget += SpellEffectFn(spell_pal_righteous_defense_SpellScript::HandleTriggerSpellLaunch, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
                OnEffectHitTarget += SpellEffectFn(spell_pal_righteous_defense_SpellScript::HandleTriggerSpellHit, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pal_righteous_defense_SpellScript();
        }
};

class spell_pal_safeless_healer : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();
            if (!caster || !target || caster == target)
                return;

            uint8 const effIndex = aurEff->GetEffIndex();
            SpellInfo const *info = aurEff->GetSpellInfo();
            uint32 const triggerSpellId = info->Effects[effIndex].TriggerSpell;

            int32 bp0 = aurEff->GetAmount() * GetHolyPower(caster);
            caster->CastCustomSpell(caster, triggerSpellId, &bp0, NULL, NULL, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_safeless_healer()
        : SpellScriptLoader("spell_pal_safeless_healer")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_seal_of_insight : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SEAL_OF_INSIGHT_PROC = 20167
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SEAL_OF_INSIGHT_PROC) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (spell && spell->IsAffectingArea())
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            SpellInfo const * const procSpell = sSpellMgr->GetSpellInfo(SEAL_OF_INSIGHT_PROC);

            int32 const bp1 = procSpell->Effects[EFFECT_1].CalcValue() * caster->GetCreateMana() / 100;
            caster->CastCustomSpell(caster, SEAL_OF_INSIGHT_PROC, NULL, &bp1, NULL, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_pal_seal_of_insight()
        : SpellScriptLoader("spell_pal_seal_of_insight")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_seal_of_justice : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SEAL_OF_JUSTICE_PROC = 20170
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SEAL_OF_JUSTICE_PROC) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (spell && spell->IsAffectingArea())
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            float const ap = caster->GetTotalAttackPowerValue(BASE_ATTACK);
            int32 const holy = caster->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_HOLY)
                    + target->SpellBaseDamageBonusTaken(SPELL_SCHOOL_MASK_HOLY);

            int32 const bp = int32((ap * 0.005f + holy * 0.01f) * caster->GetAttackTime(BASE_ATTACK) / 1000.0f + 0.5f);
            caster->CastCustomSpell(SEAL_OF_JUSTICE_PROC, SPELLVALUE_BASE_POINT1, bp, target, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_seal_of_justice()
        : SpellScriptLoader("spell_pal_seal_of_justice")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_seal_of_righteousness : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SEAL_OF_RIGHTEOUSNESS_PROC = 25742,
            SEAL_OF_RIGHTEOUSNESS_AOE_PROC = 101423
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SEAL_OF_RIGHTEOUSNESS_PROC) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            float const ap = caster->GetTotalAttackPowerValue(BASE_ATTACK);
            int32 const holy = caster->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_HOLY)
                    + target->SpellBaseDamageBonusTaken(SPELL_SCHOOL_MASK_HOLY);

            int32 const bp = int32((ap * 0.011f + holy * 0.022f) * caster->GetAttackTime(BASE_ATTACK) / 1000.0f + 0.5f);
            caster->CastCustomSpell(caster->HasAura(85126, ObjectGuid::Empty, ObjectGuid::Empty, EFFECT_0) ? SEAL_OF_RIGHTEOUSNESS_AOE_PROC : SEAL_OF_RIGHTEOUSNESS_PROC, SPELLVALUE_BASE_POINT0, bp, target, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_seal_of_righteousness()
        : SpellScriptLoader("spell_pal_seal_of_righteousness")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_seal_of_truth : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            CENSURE = 31803,
            SEAL_OF_TRUTH_PROC = 42463
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(CENSURE) != NULL
                    && sSpellMgr->GetSpellInfo(SEAL_OF_TRUTH_PROC) != NULL;
        }

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (spell && spell->IsAffectingArea())
                return false;

            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();
            return caster && target && caster != target;
        }

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            if (Aura const * const aur = target->GetAura(CENSURE, caster->GetGUID()))
            {
                SpellInfo const * const spEntry = sSpellMgr->GetSpellInfo(SEAL_OF_TRUTH_PROC);

                int32 const maxStackAmount = aur->GetSpellInfo()->StackAmount;
                int32 const effectAmount = spEntry->Effects[EFFECT_0].CalcValue();
                int32 const scaledAmount = int32(float(effectAmount * aur->GetStackAmount()) / maxStackAmount + 0.5f);

                caster->CastCustomSpell(target, SEAL_OF_TRUTH_PROC, &scaledAmount, NULL, NULL, true);
            }

            caster->CastSpell(target, CENSURE, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_seal_of_truth()
        : SpellScriptLoader("spell_pal_seal_of_truth")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_pal_shield_of_the_righteous : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void ChangeDamage(SpellEffIndex)
        {
            int32 damage = GetHitDamage();
            damage += (GetCaster()->GetTotalAttackPowerValue(BASE_ATTACK) * 0.10f);

            switch (GetHolyPower(GetCaster()))
            {
                case 2:
                    damage *= 3;
                    break;
                case 3:
                    damage *= 6;
                    break;
            }

            SetHitDamage(damage);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_pal_shield_of_the_righteous()
        : SpellScriptLoader("spell_pal_shield_of_the_righteous")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 85256 - Templar's Verdict
/// Updated 4.3.4
class spell_pal_templar_s_verdict : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster->GetTypeId() == TYPEID_PLAYER
                    && caster->getClass() == CLASS_PALADIN;
        }

        void ChangeDamage(SpellEffIndex /*effIndex*/)
        {
            int32 damage = GetHitDamage();

            switch (GetHolyPower(GetCaster()))
            {
                case 2: // 90%
                    damage *= 3;
                    break;
                case 3: // 235%
                    damage *= 7.83f;
                    break;
            }

            SetHitDamage(damage);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeDamage, EFFECT_0, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
        }
    };

public:
    spell_pal_templar_s_verdict()
        : SpellScriptLoader("spell_pal_templar_s_verdict")
    { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_pal_word_of_glory : public SpellScriptLoader
{
    enum
    {
        SELFLESS_HEALER = 85803,
        GUARDED_BY_THE_LIGHT = 85639,
        GLYPH_OF_LONG_WORD = 93466
    };

    static float CalcHealingBonus(Unit const *caster, Unit const *target)
    {
        uint32 const talentSpellId = (caster != target)
                ? SELFLESS_HEALER
                : GUARDED_BY_THE_LIGHT;

        float bonus = GetHolyPower(caster);
        if (AuraEffect const *eff = caster->GetAuraEffectOfRankedSpell(talentSpellId, EFFECT_0))
            bonus *= (eff->GetAmount() + 100.0f) / 100.0f;

        return bonus;
    }

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        void HandleInitEffects(uint8 &effectMask)
        {
            Unit const * const caster = GetCaster();
            if (!caster || !caster->HasAura(GLYPH_OF_LONG_WORD))
                effectMask &= ~(1 << EFFECT_1);
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetUnitOwner();
            if (caster && target)
                amount *= CalcHealingBonus(caster, target);
        }

        void Register()
        {
            OnInitEffects += AuraInitEffectsFn(aura_script_impl::HandleInitEffects);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_PERIODIC_HEAL);
        }
    };

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        void ChangeHeal(SpellEffIndex)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (caster && target)
                SetHitHeal(GetHitHeal() * CalcHealingBonus(caster, target));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::ChangeHeal, EFFECT_0, SPELL_EFFECT_HEAL);
        }
    };

public:
    spell_pal_word_of_glory()
        : SpellScriptLoader("spell_pal_word_of_glory")
    { }

    AuraScript * GetAuraScript() const
    {
        return new aura_script_impl;
    }

    SpellScript * GetSpellScript() const
    {
        return new spell_script_impl;
    }
};

class spell_pal_guardian_kings : public SpellScriptLoader
{
    enum
    {
        SPELL_HOLY_SPEC                     = 20473,
        SPELL_PROT_SPEC                     = 31935,
        SPELL_RET_SPEC                      = 85256,
        SPELL_GUARDIAN_HOLY                 = 86669,
        SPELL_GUARDIAN_PROT                 = 86659,
        SPELL_GUARDIAN_RET                  = 86698,
        SPELL_GUARDIAN_OF_ANCIENT_KINGS     = 86150
    };

    class spell_pal_guardian_kings_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_pal_guardian_kings_SpellScript)
            bool Validate(SpellInfo const* /*spellEntry*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_GUARDIAN_OF_ANCIENT_KINGS))
                return false;
            return true;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
            {
                if(caster->HasSpell(SPELL_HOLY_SPEC))
                    caster->CastSpell(caster, SPELL_GUARDIAN_HOLY, true);
                else if(caster->HasSpell(SPELL_PROT_SPEC))
                    caster->CastSpell(caster, SPELL_GUARDIAN_PROT, true);
                else if(caster->HasSpell(SPELL_RET_SPEC))
                    caster->CastSpell(caster, SPELL_GUARDIAN_RET, true);
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_pal_guardian_kings_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
public:
    spell_pal_guardian_kings() : SpellScriptLoader("spell_pal_guardian_kings") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_pal_guardian_kings_SpellScript();
    }
};

class spell_ancient_crusader : public SpellScriptLoader
{
    enum
    {
        SPELL_ANCIENT_POWER     = 86700
    };

    class spell_ancient_crusader_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_ancient_crusader_AuraScript);

        void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
        {
            if (Unit* caster = GetCaster())
            {
                if (caster->IsGuardian())
                    caster = caster->GetCharmerOrOwnerPlayerOrPlayerItself();

                caster->CastSpell(caster, SPELL_ANCIENT_POWER, true);
            }
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(spell_ancient_crusader_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_ancient_crusader() : SpellScriptLoader("spell_ancient_crusader") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_ancient_crusader_AuraScript();
    }
};

class spell_pal_ancient_power : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { ANCIENT_FURY = 86704 };

        void HandleEffectRemove(AuraEffect const * aurEff, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            if (!target)
                return;

            if (Unit* const caster = GetCaster())
            {
                //if(GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_STACK)
                {
                    const int32 bp0 = sSpellMgr->GetSpellInfo(86704)->Effects[EFFECT_0].CalcValue(target) * aurEff->GetBase()->GetStackAmount();
                    caster->CastCustomSpell(caster, ANCIENT_FURY, &bp0, NULL, NULL, true);
                }
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_pal_ancient_power()
        : SpellScriptLoader("spell_pal_ancient_power")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

typedef std::list<Creature*> CreatureList;

class spell_pal_ancient_healer : public SpellScriptLoader
{
    enum
    {
        SPELL_ANCIENT_HEALER_EFF    = 86674,
        NPC_GUARDIAN                = 46499
    };

    class spell_pal_ancient_healer_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_pal_ancient_healer_AuraScript);

        void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
        {
            if (Unit* caster = GetCaster())
            {
                CreatureList lGuardians;
                caster->GetCreatureListWithEntryInGrid(lGuardians, NPC_GUARDIAN, 20.0f);
                Guardian * myGuardian = NULL;
                for (CreatureList::const_iterator itr = lGuardians.begin(); itr != lGuardians.end(); ++itr)
                {
                    if ((*itr)->GetOwnerGUID() == caster->GetGUID())
                    {
                        myGuardian = (Guardian*)*itr;
                        break;
                    }
                }

                if (myGuardian == NULL)
                    return;

                int32 bp0 = eventInfo.GetDamageInfo()->GetDamage();
                int32 bp1 = bp0;

                if (bp0 == 0)
                    return;

                ApplyPct(bp1, 10);

                myGuardian->SetSheath(SHEATH_STATE_MELEE);
                myGuardian->CastCustomSpell(eventInfo.GetActionTarget(), 86678, &bp0, &bp1, NULL, true);
            }
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(spell_pal_ancient_healer_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pal_ancient_healer() : SpellScriptLoader("spell_pal_ancient_healer") { }

    AuraScript* GetAuraScript() const
    {
        return new spell_pal_ancient_healer_AuraScript();
    }
};

// Summon charger - 23214
// Summon Thalassian Charger - 34767
// Summon Great Exarch's Elekk - 73630
class spell_pal_summon_charger : public SpellScriptLoader
{
public:
    spell_pal_summon_charger() : SpellScriptLoader("spell_pal_summon_charger") { }

    class spell_pal_summon_charger_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_pal_summon_charger_SpellScript);

        void HandleAfterCast()
        {
            enum
            {
                PALADIN_SPELL_SUMMON_HOLY_MOUNT_VISUAL  = 31726,
            };

            GetCaster()->CastSpell(GetCaster(), PALADIN_SPELL_SUMMON_HOLY_MOUNT_VISUAL, true);
        }

        void Register()
        {
            AfterCast += SpellCastFn(spell_pal_summon_charger_SpellScript::HandleAfterCast);
        }

    };

    SpellScript* GetSpellScript() const
    {
        return new spell_pal_summon_charger_SpellScript();
    }
};

// 26573 - Consecration
class spell_pal_consecration : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            CONSECRATION_BUNNY_ENTRY = 43499,
            CONSECRATION_BUNNY_RANGE = 5,
            SPELL_CONSECRATION_DAMAGE = 81297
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
                std::list<Creature *> crList;
                caster->GetCreatureListWithEntryInGrid(crList, CONSECRATION_BUNNY_ENTRY, CONSECRATION_BUNNY_RANGE);
                for (std::list<Creature *>::const_iterator i = crList.begin(); i != crList.end(); ++i)
                    if ((*i)->GetOwnerGUID() == caster->GetGUID())
                    {
                        m_center.Relocate(*i);
                        break;
                    }
                m_searchDone = true;
            }

            static Position const zero = { 0.0f, 0.0f, 0.0f, 0.0f };

            if (m_center != zero)
                caster->CastSpell(m_center, SPELL_CONSECRATION_DAMAGE, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_pal_consecration()
        : SpellScriptLoader("spell_pal_consecration")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

void AddSC_paladin_spell_scripts()
{
    new spell_pal_ardent_defender();
    new spell_pal_avenging_wrath();
    new spell_pal_blessing_of_faith();
    new spell_pal_cleanse();
    new spell_pal_divine_purpose();
    new spell_pal_divine_sacrifice();
    new spell_pal_divine_storm();
    new spell_pal_divine_storm_dummy();
    new spell_pal_eternal_glory();
    new spell_pal_exorcism();
    new spell_pal_exorcism_and_holy_wrath_damage();
    new spell_pal_eye_for_an_eye();
    new spell_pal_hand_of_light();
    new spell_pal_glyph_of_exorcism();
    new spell_pal_grand_crusader();
    new spell_pal_hand_of_sacrifice();
    new spell_pal_holy_radiance();
    new spell_pal_holy_shock();
    new spell_pal_holy_wrath();
    new spell_pal_illuminated_healing();
    new spell_pal_inquisition();
    new spell_pal_judgement();
    new spell_pal_judgement_energize();
    new spell_pal_judgement_proc_self("spell_pal_judgements_of_the_bold", 89906);
    new spell_pal_judgement_proc_self("spell_pal_judgements_of_the_wise", 31930);
    new spell_pal_judgement_proc_target("spell_pal_communion", 57669, EFFECT_1);
    new spell_pal_judgement_proc_target("spell_pal_judgements_of_the_just", 68055, EFFECT_0);
    new spell_pal_light_of_dawn();
    new spell_pal_long_arm_of_the_law();
    new spell_pal_righteous_defense();
    new spell_pal_safeless_healer();
    new spell_pal_seal_of_insight();
    new spell_pal_seal_of_justice();
    new spell_pal_seal_of_righteousness();
    new spell_pal_seal_of_truth();
    new spell_pal_shield_of_the_righteous();
    new spell_pal_templar_s_verdict();
    new spell_pal_word_of_glory();
    new spell_pal_guardian_kings();
    new spell_ancient_crusader();
    new spell_pal_ancient_power();
    new spell_pal_ancient_healer();
    new spell_pal_summon_charger();
    new spell_pal_consecration();
}
