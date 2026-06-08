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
 * Scripts for spells with SPELLFAMILY_DRUID and SPELLFAMILY_GENERIC spells used by druid players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_dru_".
 */

#include "Player.h"
#include "PetAI.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "Containers.h"
#include "ScriptedCreature.h"
#include "Group.h"

enum DruidSpells
{
    SPELL_DRUID_BLOOD_IN_THE_WATER_PROC     = 80863,
    SPELL_DRUID_BRUTAL_IMPACT               = 16940,
    SPELL_DRUID_WRATH                       = 5176,
    SPELL_DRUID_STARFIRE                    = 2912,
    SPELL_DRUID_STARSURGE                   = 78674,
    SPELL_DRUID_ECLIPSE_GENERAL_ENERGIZE    = 89265,
    SPELL_DRUID_STARSURGE_ENERGIZE          = 86605,
    SPELL_DRUID_LUNAR_ECLIPSE_MARKER        = 67484, // Will make the yellow arrow on eclipse bar point to the blue side (lunar)
    SPELL_DRUID_SOLAR_ECLIPSE_MARKER        = 67483, // Will make the yellow arrow on eclipse bar point to the yellow side (solar)
    SPELL_DRUID_SOLAR_ECLIPSE               = 48517,
    SPELL_DRUID_LUNAR_ECLIPSE               = 48518,
    SPELL_DRUID_ENRAGE_MOD_DAMAGE           = 51185,
    SPELL_DRUID_GLYPH_OF_INNERVATE          = 54833,
    SPELL_DRUID_GLYPH_OF_STARFIRE           = 54846,
    SPELL_DRUID_GLYPH_OF_TYPHOON            = 62135,
    SPELL_DRUID_INCREASED_MOONFIRE_DURATION = 38414,
    SPELL_DRUID_KING_OF_THE_JUNGLE          = 48492,
    SPELL_DRUID_LIFEBLOOM                   = 33763,
    SPELL_DRUID_LIFEBLOOM_ENERGIZE          = 64372,
    SPELL_DRUID_LIFEBLOOM_FINAL_HEAL        = 33778,
    SPELL_DRUID_LIVING_SEED_HEAL            = 48503,
    SPELL_DRUID_LIVING_SEED_PROC            = 48504,
    SPELL_DRUID_REJUVENTAION_INSTANT_HEAL   = 64801,
    SPELL_DRUID_REVITALIZE                  = 48539,
    SPELL_DRUID_RIP                         = 1079,
    SPELL_DRUID_SAVAGE_ROAR                 = 62071,
    SPELL_DRUID_SKULL_BASH                  = 82364,
    SPELL_DRUID_TIGER_S_FURY_ENERGIZE       = 51178,
    SPELL_DRUID_ITEM_T8_BALANCE_RELIC       = 64950,
    SPELL_DRUID_GIFT_OF_EARTHMOTHER         = 51179,
    SPELL_REPLENISHMENT                     = 57669,
};

// -80318 - Blood in the Water
class spell_dru_blood_in_the_water : public SpellScriptLoader
{
    public:
        spell_dru_blood_in_the_water() : SpellScriptLoader("spell_dru_blood_in_the_water") { }

        class spell_dru_blood_in_the_water_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_blood_in_the_water_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                int32 amount = GetEffect(EFFECT_0)->GetAmount();
                // Druid T13 Feral 2P Bonus
                if (AuraEffect const * const eff = GetUnitOwner()->GetAuraEffect(105725, EFFECT_0))
                    amount = eff->GetSpellInfo()->Effects[EFFECT_1].BasePoints;

                return eventInfo.GetProcTarget()->GetHealthPct() <= amount;
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_DRUID_BLOOD_IN_THE_WATER_PROC, true);
                if (Aura* const aura = eventInfo.GetProcTarget()->GetAura(SPELL_DRUID_RIP, GetTarget()->GetGUID()))
                {
                    aura->RefreshDuration();
                    aura->RecalculateAmountOfEffects();
                }
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_dru_blood_in_the_water_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dru_blood_in_the_water_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_blood_in_the_water_AuraScript();
        }
};

// 1850 - Dash
class spell_dru_dash : public SpellScriptLoader
{
    public:
        spell_dru_dash() : SpellScriptLoader("spell_dru_dash") { }

        class spell_dru_dash_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_dash_AuraScript);

            enum
            {
                TALENT_FERAL_SWIFTNESS = 17002
            };

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes mode)
            {
                // Feral Swiftness - Remove movement impairing effects.
                if (Aura const* const aurEff = GetUnitOwner()->GetAuraOfRankedSpell(TALENT_FERAL_SWIFTNESS))
                    if (roll_chance_i(aurEff->GetSpellInfo()->Effects[EFFECT_1].BasePoints))
                        GetUnitOwner()->RemoveMovementImpairingAuras();
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
            {
                // do not set speed if not in cat form
                if (GetUnitOwner()->GetShapeshiftForm() != FORM_CAT)
                    amount = 0;
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_dru_dash_AuraScript::OnApply, EFFECT_0, SPELL_AURA_MOD_INCREASE_SPEED, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_dash_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_INCREASE_SPEED);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_dash_AuraScript();
        }
};

// Wrath, Starfire, and Starsurge
class spell_dru_eclipse_energize : public SpellScriptLoader
{
public:
    spell_dru_eclipse_energize(const char* scriptName, SpellEffects effect, SpellEffIndex effectIndex)
        : SpellScriptLoader(scriptName)
        , m_effect(effect)
        , m_effectIndex(effectIndex)
    { }

    SpellEffects m_effect;
    SpellEffIndex m_effectIndex;

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

    public:
        spell_script_impl(SpellEffects effect, SpellEffIndex effectIndex)
            : m_effect(effect)
            , m_effectIndex(effectIndex)
        { }

        SpellEffects m_effect;
        SpellEffIndex m_effectIndex;

        enum
        {
            
            SPELL_DRUID_SUNFIRE                  = 93402,
            SPELL_DRUID_WRATH                    = 5176,

            SPELL_DRUID_STARFIRE                 = 2912,

            SPELL_DRUID_MOONFIRE                 = 8921,
            SPELL_DRUID_STARSURGE                = 78674,
            SPELL_DRUID_SUDDEN_ECLIPSE           = 95746,

            SPELL_DRUID_ECLIPSE_GENERAL_ENERGIZE = 89265,
            SPELL_DRUID_STARSURGE_ENERGIZE       = 86605,
            SPELL_DRUID_LUNAR_ECLIPSE_MARKER     = 67484, // Will make the white arrow on eclipse bar point to the blue side (lunar)
            SPELL_DRUID_SOLAR_ECLIPSE_MARKER     = 67483, // Will make the white arrow on eclipse bar point to the yellow side (solar)
            SPELL_DRUID_SOLAR_ECLIPSE            = 48517,
            SPELL_DRUID_LUNAR_ECLIPSE            = 48518
        };

        bool Load()
        {
            Unit const* caster = GetCaster();

            if (caster->GetTypeId() != TYPEID_PLAYER)
                return false;

            if (caster->ToPlayer()->GetActiveTalentTree() != TALENT_TREE_DRUID_BALANCE)
                return false;

            return true;
        }

        void HandleEnergize(SpellEffIndex /*effIndex*/)
        {
            Player* caster = GetCaster()->ToPlayer();
            int32 energizeAmount = 0;

            switch (GetSpellInfo()->Id)
            {
                case SPELL_DRUID_SUNFIRE:
                case SPELL_DRUID_WRATH:
                {
                    energizeAmount = -GetSpellInfo()->Effects[EFFECT_1].BasePoints; // -13

                    bool const hasEclipse = (caster->HasAura(48517) || caster->HasAura(48518));

                    if (!hasEclipse)
                    {
                        // Euphoria - this implementation is a small hack as there should be spell casted (Euphoria 81069)
                        if (AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(81061, EFFECT_0))
                            if (roll_chance_i(aurEff->GetAmount()))
                                energizeAmount *= 2;

                        // Item - Druid T12 Balance 4P Bonus
                        if (caster->HasAura(99049) && GetSpellInfo()->Id == SPELL_DRUID_WRATH)
                            energizeAmount -= 3;
                    }

                    // If we are set to fill the lunar side or we've just logged in with 0 power..
                    if ((!caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER) && caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER))
                        || (caster->GetPower(POWER_ECLIPSE) == 0 && !caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER)))
                    {
                        if (GetSpellInfo()->Id == SPELL_DRUID_SUNFIRE)
                        {
                            // Lunar Shower
                            if(AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(81006, EFFECT_0))
                                energizeAmount = -8;
                            else
                                return;
                        }

                        caster->CastCustomSpell(caster, SPELL_DRUID_ECLIPSE_GENERAL_ENERGIZE, &energizeAmount, 0, 0, true);
                        // If the energize was due to 0 power, cast the eclipse marker aura
                        if (!caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER))
                            caster->CastSpell(caster, SPELL_DRUID_LUNAR_ECLIPSE_MARKER, true);
                    }
                    // The energizing effect brought us out of the solar eclipse, remove the aura
                    if (caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE) && caster->GetPower(POWER_ECLIPSE) <= 0)
                        caster->RemoveAurasDueToSpell(SPELL_DRUID_SOLAR_ECLIPSE);
                    break;
                }
                case SPELL_DRUID_STARFIRE:
                {
                    energizeAmount = GetSpellInfo()->Effects[EFFECT_1].BasePoints; // 20

                    bool const hasEclipse = (caster->HasAura(48517) || caster->HasAura(48518));

                    if (!hasEclipse)
                    {
                        // Euphoria - this implementation is a small hack as there should be spell casted (Euphoria 81069)
                        if (AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(81061, EFFECT_0))
                            if (roll_chance_i(aurEff->GetAmount()))
                                energizeAmount *= 2;

                        // Item - Druid T12 Balance 4P Bonus
                        if (caster->HasAura(99049) && GetSpellInfo()->Id == SPELL_DRUID_STARFIRE)
                            energizeAmount += 5;

                    }

                    // If we are set to fill the solar side or we've just logged in with 0 power..
                    if ((!caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER) && caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER))
                        || (caster->GetPower(POWER_ECLIPSE) == 0 && !caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER)))
                    {
                        caster->CastCustomSpell(caster, SPELL_DRUID_ECLIPSE_GENERAL_ENERGIZE, &energizeAmount, 0, 0, true);
                        // If the energize was due to 0 power, cast the eclipse marker aura
                        if (!caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER))
                            caster->CastSpell(caster, SPELL_DRUID_SOLAR_ECLIPSE_MARKER, true);
                    }
                    // The energizing effect brought us out of the lunar eclipse, remove the aura
                    if (caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE) && caster->GetPower(POWER_ECLIPSE) >= 0)
                        caster->RemoveAura(SPELL_DRUID_LUNAR_ECLIPSE);
                    break;
                }
                case SPELL_DRUID_MOONFIRE:
                case SPELL_DRUID_STARSURGE:
                case SPELL_DRUID_SUDDEN_ECLIPSE:
                {
                    // If we are set to fill the solar side or we've just logged in with 0 power (additional check must be done cause you can get to 0 from Solar Eclipse in rare cases)
                    if ((!caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER) && caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER))
                        || (caster->GetPower(POWER_ECLIPSE) == 0 && !caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER)))
                    {
                        bool noDirection = !caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER) && !caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER);
                        // Starsurge
                        energizeAmount = GetSpellInfo()->Effects[EFFECT_1].BasePoints; // 15
                        // Sudden Eclipse: Solar
                        if (GetSpellInfo()->Id == SPELL_DRUID_SUDDEN_ECLIPSE)
                            energizeAmount = sSpellMgr->GetSpellInfo(46832)->Effects[EFFECT_0].BasePoints; // 20

                        if (GetSpellInfo()->Id == SPELL_DRUID_MOONFIRE)
                        {
                            // Lunar Shower
                            if(AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(81006, EFFECT_0))
                                energizeAmount = 8;
                            else
                                return;
                        }

                        // Go towards lunar eclipse first
                        if (noDirection)
                            energizeAmount = GetSpellInfo()->Id == SPELL_DRUID_STARSURGE  ? energizeAmount :-energizeAmount;

                        caster->CastCustomSpell(caster, SPELL_DRUID_STARSURGE_ENERGIZE, &energizeAmount, 0, 0, true);

                        // If the energize was due to 0 power, cast the eclipse marker aura
                        if (noDirection)
                            caster->CastSpell(caster, GetSpellInfo()->Id == SPELL_DRUID_STARSURGE ? SPELL_DRUID_SOLAR_ECLIPSE_MARKER : SPELL_DRUID_LUNAR_ECLIPSE_MARKER, true);
                        else
                            caster->CastSpell(caster, SPELL_DRUID_SOLAR_ECLIPSE_MARKER, true);
                    }
                    else if (!caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE_MARKER) && caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE_MARKER))
                    {
                        // Starsurge
                        energizeAmount = -GetSpellInfo()->Effects[EFFECT_1].BasePoints; // 15
                        // Sudden Eclipse: Lunar
                        if (GetSpellInfo()->Id == SPELL_DRUID_SUDDEN_ECLIPSE)
                            energizeAmount = -sSpellMgr->GetSpellInfo(46832)->Effects[EFFECT_0].BasePoints; // 6

                        if (GetSpellInfo()->Id == SPELL_DRUID_MOONFIRE)
                        {
                            // Lunar Shower
                            if(AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(81006, EFFECT_0))
                                energizeAmount = -8;
                            else
                                return;
                        }

                        caster->CastCustomSpell(caster, SPELL_DRUID_STARSURGE_ENERGIZE, &energizeAmount, 0, 0, true);
                    }

                    // The energizing effect brought us out of the lunar eclipse, remove the aura
                    if (caster->HasAura(SPELL_DRUID_LUNAR_ECLIPSE) && caster->GetPower(POWER_ECLIPSE) >= 0)
                        caster->RemoveAura(SPELL_DRUID_LUNAR_ECLIPSE);
                    // The energizing effect brought us out of the solar eclipse, remove the aura
                    else if (caster->HasAura(SPELL_DRUID_SOLAR_ECLIPSE) && caster->GetPower(POWER_ECLIPSE) <= 0)
                        caster->RemoveAura(SPELL_DRUID_SOLAR_ECLIPSE);

                    // Trigger proc handler for Sudden Eclipse
                    if (GetSpellInfo()->Id == SPELL_DRUID_SUDDEN_ECLIPSE)
                    {
                        if (AuraEffect * eclipseDriver = caster->GetAuraEffect(79577, EFFECT_0))
                            caster->HandleAuraProcOnPowerAmount(caster, energizeAmount, eclipseDriver, GetSpellInfo(), 0, 0, 0);
                        if (AuraEffect * eclipseDriver = caster->GetAuraEffect(79577, EFFECT_1))
                            caster->HandleAuraProcOnPowerAmount(caster, energizeAmount, eclipseDriver, GetSpellInfo(), 0, 0, 0);
                    }

                    break;
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEnergize, m_effectIndex, m_effect);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl(m_effect, m_effectIndex);
    }
};

// 88433 - Empowered Touch (procced)
class spell_dru_empowered_touch_proc : public SpellScriptLoader
{
    public:
        spell_dru_empowered_touch_proc() : SpellScriptLoader("spell_dru_empowered_touch_proc") { }

        class spell_dru_empowered_touch_proc_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_empowered_touch_proc_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_REPLENISHMENT))
                    return false;
                return true;
            }

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                // Lifebloom
                if (Aura* const aura = GetHitUnit()->GetAura(SPELL_DRUID_LIFEBLOOM, GetCaster()->GetGUID()))
                {
                    aura->RefreshDuration();
                    // Cast Replenishment from Revitalize talent
                    if (GetCaster()->GetAuraEffectOfRankedSpell(SPELL_DRUID_REVITALIZE, EFFECT_0))
                        GetCaster()->CastSpell(GetCaster(), SPELL_REPLENISHMENT, true);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_dru_empowered_touch_proc_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_dru_empowered_touch_proc_SpellScript();
        }
};

// 16857 - Faerie Fire (Feral)
class spell_dru_faerie_fire_feral : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            FAERIE_FIRE_FERAL_DAMAGE = 60089
        };

        void HandleHit()
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (caster && target && caster->GetShapeshiftForm() == FORM_BEAR)
                caster->CastSpell(target, FAERIE_FIRE_FERAL_DAMAGE, true);
        }

        void Register()
        {
            AfterHit += SpellHitFn(script_impl::HandleHit);
        }
    };

public:
    spell_dru_faerie_fire_feral()
        : SpellScriptLoader("spell_dru_faerie_fire_feral")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_dru_feral_aggression : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl);

        void OnHitTarget(SpellEffIndex effIndex)
        {
            if (Unit* caster = GetCaster())
                if (AuraEffect const* feralSwiftness = caster->GetDummyAuraEffect(SPELLFAMILY_DRUID, 960, EFFECT_0))
                {
                    PreventHitDefaultEffect(effIndex);
                    caster->CastCustomSpell(91565, SPELLVALUE_AURA_STACK, feralSwiftness->GetAmount(), GetHitUnit(), true);
                }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::OnHitTarget, EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL);
        }
    };

public:
    spell_dru_feral_aggression()
        : SpellScriptLoader("spell_dru_feral_aggression")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

class spell_dru_frenzied_regeneration : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            FRENZIED_REGENERATION_PROC = 22845,
            GLYPH_OF_FRENZIED_REGENERATION = 54810,

            MAX_RAGE_PER_TICK = 100
        };

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;
            if (Unit* const caster = GetCaster())
                amount = caster->CountPctFromMaxHealth(amount);
        }

        void HandlePeriodic(AuraEffect const *aurEff)
        {
            PreventDefaultAction();

            Unit* const target = GetTarget();

            // Druid T13 Feral 4P Bonus - Do not handle periodic for raid members
            if (GetCaster() != target)
                return;

            if (!target || target->getPowerType() != POWER_RAGE)
                return;

            int32 rage = target->GetPower(POWER_RAGE);
            if (rage == 0)
                return;

            if (target->HasAura(GLYPH_OF_FRENZIED_REGENERATION))
                return;

            int32 mod = std::min<int32>(rage, MAX_RAGE_PER_TICK);
            int32 points = target->CalculateSpellDamage(target, GetSpellInfo(), EFFECT_1);
            int32 bp = target->GetMaxHealth() * (mod * points / 1000.0f) / 100.0f;

            target->CastCustomSpell(target, FRENZIED_REGENERATION_PROC, &bp,
                                    NULL, NULL, true, NULL, aurEff);


            // Druid T13 Feral 4P Bonus - Apply 25% of effect to raid
            if (AuraEffect const * const eff = target->GetAuraEffect(105735, EFFECT_0))
            {
                // Do not apply effect if caster has recently shapeshifted
                if (target->HasAura(108095) || target->GetTypeId() != TYPEID_PLAYER || !target->ToPlayer()->GetGroup())
                    return;

                for (GroupReference* itr = target->ToPlayer()->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
                    if (Player* player = itr->GetSource())
                    {
                        // Do not re-cast on self
                        if (target == player || !target->IsWithinDistInMap(player, 100.f) || player->HasAura(GetId()))
                            continue;
                        player->CastCustomSpell(FRENZIED_REGENERATION_PROC, SPELLVALUE_BASE_POINT0, CalculatePct(bp, 25), player, true, NULL, eff, target->GetGUID());
                    }
            }

            target->SetPower(POWER_RAGE, rage - mod);
        }

        void AfterApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            if (!target || target->HasAura(108095) || !target->ToPlayer() || !target->ToPlayer()->GetGroup())
                return;
            // Druid T13 Feral 4P Bonus
            if (AuraEffect const * const eff = target->GetAuraEffect(105735, EFFECT_0))
            {
                for (GroupReference* itr = target->ToPlayer()->GetGroup()->GetFirstMember(); itr != NULL; itr = itr->next())
                {
                    if (Player* player = itr->GetSource())
                    {
                        // Do not re-cast on self, check range, dont stack
                        if (target == player || !target->IsWithinDistInMap(player, 100.f) || player->HasAura(GetId()))
                            continue;
                        target->AddAura(GetId(), player);
                    }
                }
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_INCREASE_HEALTH_2);
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            AfterEffectApply += AuraEffectApplyFn(script_impl::AfterApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_dru_frenzied_regeneration()
        : SpellScriptLoader("spell_dru_frenzied_regeneration")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_dru_fury_swipes : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool checkProc(ProcEventInfo &eventInfo)
        {
            switch (eventInfo.GetActor()->GetShapeshiftForm())
            {
                case FORM_CAT:
                case FORM_BEAR:
                    return true;
                default:
                    return false;
            }
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::checkProc);
        }
    };

public:
    spell_dru_fury_swipes()
        : SpellScriptLoader("spell_dru_fury_swipes")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 54815 Glyph of Bloodletting
class spell_dru_glyph_of_blodletting : public SpellScriptLoader
{
    public:
        spell_dru_glyph_of_blodletting() : SpellScriptLoader("spell_dru_glyph_of_blodletting") { }

        class spell_dru_glyph_of_blodletting_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_glyph_of_blodletting_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetProcTarget();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                Unit* const target = eventInfo.GetProcTarget();
                // try to find spell Rip on the target
                if (AuraEffect const* ripEff = target->GetAuraEffect(SPELL_DRUID_RIP, EFFECT_0, GetUnitOwner()->GetGUID()))
                {
                    Aura * const aur = ripEff->GetBase();

                    // Rip's max duration, note: spells which modifies Rip's duration also counted
                    uint32 CountMin = aur->GetMaxDuration();

                    // just Rip's max duration without other spells
                    uint32 CountMax = ripEff->GetSpellInfo()->GetMaxDuration();

                    // add possible auras' and Glyph of Shred's max duration
                    CountMax += 3 * aurEff->GetAmount() * IN_MILLISECONDS;      // Glyph of Bloodletting        -> +6 seconds
                    CountMax += GetUnitOwner()->HasAura(60141) ? 4 * IN_MILLISECONDS : 0; // Rip Duration/Lacerate Damage -> +4 seconds

                    // if min < max -> that means caster didn't cast 3 shred yet
                    // so set Rip's duration and max duration
                    if (CountMin < CountMax)
                    {
                        aur->SetDuration(aur->GetDuration() + aurEff->GetAmount() * IN_MILLISECONDS);
                        aur->SetMaxDuration(CountMin + aurEff->GetAmount() * IN_MILLISECONDS);
                    }
                }
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dru_glyph_of_blodletting_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dru_glyph_of_blodletting_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dru_glyph_of_blodletting_AuraScript();
        }
};

// 54832 - Glyph of Innervate
class spell_dru_glyph_of_innervate : public SpellScriptLoader
{
    public:
        spell_dru_glyph_of_innervate() : SpellScriptLoader("spell_dru_glyph_of_innervate") { }

        class spell_dru_glyph_of_innervate_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_glyph_of_innervate_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_GLYPH_OF_INNERVATE))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                // Not proc from self Innervate
                return GetTarget() != eventInfo.GetProcTarget();
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(GetTarget(), SPELL_DRUID_GLYPH_OF_INNERVATE, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dru_glyph_of_innervate_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dru_glyph_of_innervate_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dru_glyph_of_innervate_AuraScript();
        }
};

// 54846 - Glyph of Starfire
class spell_dru_glyph_of_starfire : public SpellScriptLoader
{
    public:
        spell_dru_glyph_of_starfire() : SpellScriptLoader("spell_dru_glyph_of_starfire") { }

        class spell_dru_glyph_of_starfire_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_glyph_of_starfire_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_INCREASED_MOONFIRE_DURATION))
                    return false;
                return true;
            }

            void HandleScriptEffect(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (!caster->ToPlayer())
                    return;

                if (Unit* unitTarget = GetHitUnit())
                    if (AuraEffect const* aurEff = unitTarget->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_DRUID, 0x2, 0, 0, caster->GetGUID()))
                    {
                        Player::AuraTargetList const *targets = caster->ToPlayer()->listOfTargetsOfAura(aurEff->GetId());
                        Unit const * const lastTarget = Unit::GetUnit(*caster, targets->back());
                        if (unitTarget != lastTarget)
                            return;

                        Aura* aura = aurEff->GetBase();

                        uint32 countMin = aura->GetMaxDuration();
                        uint32 countMax = aura->GetSpellInfo()->GetMaxDuration() + 9000;
                        if (caster->HasAura(SPELL_DRUID_INCREASED_MOONFIRE_DURATION))
                            countMax += 3000;

                        if (countMin < countMax)
                        {
                            aura->SetDuration(uint32(aura->GetDuration() + 3000));
                            aura->SetMaxDuration(countMin + 3000);
                        }
                    }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_dru_glyph_of_starfire_SpellScript::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_dru_glyph_of_starfire_SpellScript();
        }
};

// 54845 - Glyph of Starfire
class spell_dru_glyph_of_starfire_proc : public SpellScriptLoader
{
    public:
        spell_dru_glyph_of_starfire_proc() : SpellScriptLoader("spell_dru_glyph_of_starfire_proc") { }

        class spell_dru_glyph_of_starfire_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_glyph_of_starfire_proc_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_GLYPH_OF_STARFIRE))
                    return false;
                return true;
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_DRUID_GLYPH_OF_STARFIRE, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_dru_glyph_of_starfire_proc_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dru_glyph_of_starfire_proc_AuraScript();
        }
};

// 29166 - Innervate
class spell_dru_innervate : public SpellScriptLoader
{
    public:
        spell_dru_innervate() : SpellScriptLoader("spell_dru_innervate") { }

        class spell_dru_innervate_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_innervate_AuraScript);

            void CalculateAmount(AuraEffect const* aurEff, int32& amount, bool& /*canBeRecalculated*/)
            {
                Unit* caster = GetCaster();
                if (!caster)
                    return;

                // If not casted self, it gives 5% only
                if (caster != GetUnitOwner())
                    amount = 5;

                if (!aurEff->GetTotalTicks())
                    return;

                amount = CalculatePct(int32(GetUnitOwner()->GetMaxPower(POWER_MANA) / aurEff->GetTotalTicks()), amount);

                // Dreamstate talent
                if (caster->GetGUID() == GetUnitOwner()->GetGUID())
                    if (AuraEffect * dreamstate = caster->GetDummyAuraEffect(SPELLFAMILY_DRUID, 2255, 0))
                        amount += int32(caster->GetMaxPower(POWER_MANA) * dreamstate->GetAmount() / (aurEff->GetTotalTicks() * 100.0f));
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_innervate_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_ENERGIZE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_innervate_AuraScript();
        }
};

// -5570 - Insect Swarm
class spell_dru_insect_swarm : public SpellScriptLoader
{
    public:
        spell_dru_insect_swarm() : SpellScriptLoader("spell_dru_insect_swarm") { }

        class spell_dru_insect_swarm_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_insect_swarm_AuraScript);

            void CalculateAmount(AuraEffect const* aurEff, int32 & amount, bool & /*canBeRecalculated*/)
            {
                if (Unit* caster = GetCaster())
                    if (AuraEffect const* relicAurEff = caster->GetAuraEffect(SPELL_DRUID_ITEM_T8_BALANCE_RELIC, EFFECT_0))
                        amount += relicAurEff->GetAmount() / aurEff->GetTotalTicks();
            }

            void Register()
            {
                 DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_insect_swarm_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_insect_swarm_AuraScript();
        }
};

// -33763 - Lifebloom
class spell_dru_lifebloom : public SpellScriptLoader
{
    public:
        spell_dru_lifebloom() : SpellScriptLoader("spell_dru_lifebloom") { }

        class spell_dru_lifebloom_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_lifebloom_AuraScript);

            bool Validate(SpellInfo const* /*spell*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_LIFEBLOOM_FINAL_HEAL))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_LIFEBLOOM_ENERGIZE))
                    return false;
                return true;
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetCaster() && GetCaster()->GetAuraEffectOfRankedSpell(SPELL_DRUID_REVITALIZE, EFFECT_0))
                    GetCaster()->CastSpell(GetCaster(), SPELL_REPLENISHMENT, true);
            }

            void AfterRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                // Final heal only on duration end
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                    return;

                // final heal
                int32 stack = GetStackAmount();
                int32 healAmount = aurEff->GetAmount();
                if (Unit* caster = GetCaster())
                {
                    healAmount = caster->SpellHealingBonusDone(GetTarget(), GetSpellInfo(), aurEff->GetEffIndex(), healAmount, DOT, 0);
                    healAmount = caster->SpellHealingBonusDone(GetTarget(), GetSpellInfo(), aurEff->GetEffIndex(), healAmount, HEAL, stack);
                    // Gift of Nature
                    if (AuraEffect const* const aurEff = caster->GetAuraEffect(87305, EFFECT_0))
                        AddPct(healAmount, aurEff->GetAmount());
                    // Gift of Earthmother
                    if (AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(SPELL_DRUID_GIFT_OF_EARTHMOTHER, EFFECT_0))
                        healAmount = int32(healAmount * (aurEff->GetAmount() + 100.0f) / 100.0f);
                    // Mastery: Harmony
                    if (AuraEffect const* const mastery = caster->GetAuraEffect(77495, EFFECT_0))
                    {
                        int32 bp0 = mastery->GetAmount();
                        AddPct(healAmount, bp0);
                        caster->CastCustomSpell(caster, 100977, &bp0, &bp0, NULL, true);
                    }

                    GetTarget()->CastCustomSpell(GetTarget(), SPELL_DRUID_LIFEBLOOM_FINAL_HEAL, &healAmount, NULL, NULL, true, NULL, aurEff, GetCasterGUID());
                    return;
                }

                GetTarget()->CastCustomSpell(GetTarget(), SPELL_DRUID_LIFEBLOOM_FINAL_HEAL, &healAmount, NULL, NULL, true, NULL, aurEff, GetCasterGUID());
            }

            void HandleDispel(DispelInfo* dispelInfo)
            {
                if (Unit* target = GetUnitOwner())
                {
                    if (AuraEffect const* aurEff = GetEffect(EFFECT_1))
                    {
                        // final heal
                        int32 healAmount = aurEff->GetAmount();
                        if (Unit* caster = GetCaster())
                        {
                            healAmount = caster->SpellHealingBonusDone(target, GetSpellInfo(), aurEff->GetEffIndex(), healAmount, DOT, 0);
                            healAmount = target->SpellHealingBonusDone(caster, GetSpellInfo(), aurEff->GetEffIndex(), healAmount, HEAL, dispelInfo->GetRemovedCharges());
                            // Gift of Nature
                            if (AuraEffect const* const aurEff = caster->GetAuraEffect(87305, EFFECT_0))
                                AddPct(healAmount, aurEff->GetAmount());
                            // Gift of Earthmother
                            if (AuraEffect const* const aurEff = caster->GetAuraEffectOfRankedSpell(SPELL_DRUID_GIFT_OF_EARTHMOTHER, EFFECT_0))
                                healAmount = int32(healAmount * (aurEff->GetAmount() + 100.0f) / 100.0f);
                            // Mastery: Harmony
                            if (AuraEffect const* const mastery = caster->GetAuraEffect(77495, EFFECT_0))
                            {
                                int32 bp0 = mastery->GetAmount();
                                AddPct(healAmount, bp0);
                                caster->CastCustomSpell(caster, 100977, &bp0, &bp0, NULL, true);
                            }
                            target->CastCustomSpell(target, SPELL_DRUID_LIFEBLOOM_FINAL_HEAL, &healAmount, NULL, NULL, true, NULL, NULL, GetCasterGUID());
                            return;
                        }

                        target->CastCustomSpell(target, SPELL_DRUID_LIFEBLOOM_FINAL_HEAL, &healAmount, NULL, NULL, true, NULL, NULL, GetCasterGUID());
                    }
                }
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(spell_dru_lifebloom_AuraScript::HandleApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                AfterEffectRemove += AuraEffectRemoveFn(spell_dru_lifebloom_AuraScript::AfterRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterDispel += AuraDispelFn(spell_dru_lifebloom_AuraScript::HandleDispel);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_lifebloom_AuraScript();
        }
};

// -48496 - Living Seed
class spell_dru_living_seed : public SpellScriptLoader
{
    public:
        spell_dru_living_seed() : SpellScriptLoader("spell_dru_living_seed") { }

        class spell_dru_living_seed_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_living_seed_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_LIVING_SEED_PROC))
                    return false;
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 amount = CalculatePct(eventInfo.GetHealInfo()->GetHeal(), aurEff->GetAmount());
                GetTarget()->CastCustomSpell(SPELL_DRUID_LIVING_SEED_PROC, SPELLVALUE_BASE_POINT0, amount, eventInfo.GetProcTarget(), true, NULL, aurEff);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_dru_living_seed_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_living_seed_AuraScript();
        }
};

// 48504 - Living Seed (Proc)
class spell_dru_living_seed_proc : public SpellScriptLoader
{
    public:
        spell_dru_living_seed_proc() : SpellScriptLoader("spell_dru_living_seed_proc") { }

        class spell_dru_living_seed_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_living_seed_proc_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_LIVING_SEED_HEAL))
                    return false;
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastCustomSpell(SPELL_DRUID_LIVING_SEED_HEAL, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetTarget(), true, NULL, aurEff);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_dru_living_seed_proc_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_living_seed_proc_AuraScript();
        }
};

// -48492 King of the Jungle
class spell_dru_king_of_the_jungle : public SpellScriptLoader
{
    public:
        spell_dru_king_of_the_jungle() : SpellScriptLoader("spell_dru_king_of_the_jungle") { }

        class spell_dru_king_of_the_jungle_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_king_of_the_jungle_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetSpellInfo();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                uint32 triggered_spell_id = 0;
                // Effect 0 - mod damage while having Enrage
                if (aurEff->GetEffIndex() == EFFECT_0)
                {
                    if (eventInfo.GetSpellInfo()->Id != 5229)
                        return;
                    triggered_spell_id = SPELL_DRUID_ENRAGE_MOD_DAMAGE;
                }
                // Effect 1 - Tiger's Fury restore energy
                else if (aurEff->GetEffIndex() == EFFECT_1)
                {
                    if (eventInfo.GetSpellInfo()->Id != 5217)
                        return;
                    triggered_spell_id = SPELL_DRUID_TIGER_S_FURY_ENERGIZE;
                }
                if (triggered_spell_id)
                    GetUnitOwner()->CastCustomSpell(triggered_spell_id, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), GetUnitOwner(), true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dru_king_of_the_jungle_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dru_king_of_the_jungle_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectProc += AuraEffectProcFn(spell_dru_king_of_the_jungle_AuraScript::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dru_king_of_the_jungle_AuraScript();
        }
};

// -33881 Nature's Ward
class spell_dru_natures_ward : public SpellScriptLoader
{
    public:
        spell_dru_natures_ward() : SpellScriptLoader("spell_dru_natures_ward") { }

        class spell_dru_natures_ward_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_natures_ward_AuraScript);

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                Player* const player = GetUnitOwner()->ToPlayer();
                if (!player)
                    return false;

                if (player->HasSpellCooldown(GetAura()->GetId()))
                    return false;

                if (player->GetHealthPct() > 50.0f)
                    return false;

                return roll_chance_i(GetEffect(EFFECT_0)->GetAmount());
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                // Free Rejuvenation
                GetUnitOwner()->CastSpell(GetUnitOwner(), 45281, true);
                GetUnitOwner()->CastSpell(GetUnitOwner(), 774, true);

                // Add 6 seconds CD on ability
                GetUnitOwner()->ToPlayer()->AddSpellCooldown(GetId(), 0, 6 * IN_MILLISECONDS);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_dru_natures_ward_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_dru_natures_ward_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_dru_natures_ward_AuraScript();
        }
};

// -16972 - Predatory Strikes
class spell_dru_predatory_strikes : public SpellScriptLoader
{
    public:
        spell_dru_predatory_strikes() : SpellScriptLoader("spell_dru_predatory_strikes") { }

        class spell_dru_predatory_strikes_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_predatory_strikes_AuraScript);

            void UpdateAmount(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Player* target = GetTarget()->ToPlayer())
                    target->UpdateAttackPowerAndDamage();
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(spell_dru_predatory_strikes_AuraScript::UpdateAmount, EFFECT_ALL, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
                AfterEffectRemove += AuraEffectRemoveFn(spell_dru_predatory_strikes_AuraScript::UpdateAmount, EFFECT_ALL, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_predatory_strikes_AuraScript();
        }
};

// 1079 - Rip
class spell_dru_rip : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
        {
            canBeRecalculated = false;

            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            // 0.0207 * $AP * cp
            uint8 cp = caster->ToPlayer()->GetComboPoints();
            amount += 0.0207f * cp * caster->GetTotalAttackPowerValue(BASE_ATTACK);
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

public:
    spell_dru_rip()
        : SpellScriptLoader("spell_dru_rip")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl();
    }
};

// 52610 - Savage Roar
class spell_dru_savage_roar : public SpellScriptLoader
{
    public:
        spell_dru_savage_roar() : SpellScriptLoader("spell_dru_savage_roar") { }

        class spell_dru_savage_roar_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_savage_roar_SpellScript);

            SpellCastResult CheckCast()
            {
                Unit* caster = GetCaster();
                if (caster->GetShapeshiftForm() != FORM_CAT)
                    return SPELL_FAILED_ONLY_SHAPESHIFT;

                return SPELL_CAST_OK;
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_dru_savage_roar_SpellScript::CheckCast);
            }
        };

        class spell_dru_savage_roar_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_savage_roar_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_DRUID_SAVAGE_ROAR))
                    return false;
                return true;
            }

            void AfterApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                target->CastSpell(target, SPELL_DRUID_SAVAGE_ROAR, true, NULL, aurEff, GetCasterGUID());
            }

            void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->RemoveAurasDueToSpell(SPELL_DRUID_SAVAGE_ROAR);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(spell_dru_savage_roar_AuraScript::AfterApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(spell_dru_savage_roar_AuraScript::AfterRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dru_savage_roar_SpellScript();
        }

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_savage_roar_AuraScript();
        }
};

// 80964, 80965 - Skull Bash
class spell_dru_skull_bash : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        SpellCastResult CheckCast()
        {
            Player const* const caster = GetCaster()->ToPlayer();
            if (!caster)
                return SPELL_FAILED_DONT_REPORT;

            Unit const* const target = GetExplTargetUnit();
            if (!target)
                return SPELL_FAILED_DONT_REPORT;

            // Only unfriendly targets
            if (caster->IsFriendlyTo(target))
                return SPELL_FAILED_TARGET_FRIENDLY;

            // Only while not rooted
            if (caster->HasUnitState(UNIT_STATE_ROOT) && !caster->IsWithinMeleeRange(target))
                return SPELL_FAILED_ROOTED;

            // Only while not stunned
            if (caster->HasUnitState(UNIT_STATE_STUNNED))
                return SPELL_FAILED_STUNNED;

            return SPELL_CAST_OK;
        }

        void OnHitTarget(SpellEffIndex /*effIndex*/)
        {
            if (AuraEffect const* const aurEff = GetCaster()->GetAuraEffectOfRankedSpell(SPELL_DRUID_BRUTAL_IMPACT, EFFECT_2))
                GetCaster()->CastSpell(GetHitUnit(), sSpellMgr->GetSpellWithRank(SPELL_DRUID_SKULL_BASH, sSpellMgr->GetSpellRank(aurEff->GetId())), true);
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(script_impl::OnHitTarget, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_dru_skull_bash()
        : SpellScriptLoader("spell_dru_skull_bash")
    {
    }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 78674 - Starsurge
class spell_dru_starsurge : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum { SHOOTING_STARS_PROC = 93400 };

        void HandleAfterHit()
        {
            Unit* const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            Spell::UsedSpellMods const &mods = appliedSpellMods();
            Aura * const aur = caster->GetAura(SHOOTING_STARS_PROC);
            if (!aur || mods.find(aur) != mods.end())
                return;

            caster->ToPlayer()->RemoveSpellCooldown(GetSpellInfo()->Id, true);
        }

        void Register()
        {
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_dru_starsurge()
        : SpellScriptLoader("spell_dru_starsurge")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 61336 - Survival Instincts
class spell_dru_survival_instincts : public SpellScriptLoader
{
    enum
    {
        SURVIVAL_INSTINCTS = 50322
    };

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (!GetCaster()->IsInFeralForm())
                return SPELL_FAILED_ONLY_SHAPESHIFT;
            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl)

        bool Validate(SpellInfo const *)
        {
            if (!sSpellMgr->GetSpellInfo(SURVIVAL_INSTINCTS))
                return false;
            return true;
        }

        void AfterApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            target->CastSpell(target, SURVIVAL_INSTINCTS, true);
        }

        void AfterRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            GetTarget()->RemoveAurasDueToSpell(SURVIVAL_INSTINCTS);
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(aura_script_impl::AfterApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
            AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::AfterRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
        }
    };

public:
    spell_dru_survival_instincts()
        : SpellScriptLoader("spell_dru_survival_instincts")
    { }

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

// 40121 - Swift Flight Form (Passive)
class spell_dru_swift_flight_passive : public SpellScriptLoader
{
    public:
        spell_dru_swift_flight_passive() : SpellScriptLoader("spell_dru_swift_flight_passive") { }

        class spell_dru_swift_flight_passive_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_dru_swift_flight_passive_AuraScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                if (Player* caster = GetCaster()->ToPlayer())
                    if (caster->GetSkillValue(SKILL_RIDING) >= 375)
                        amount = 310;
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_swift_flight_passive_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_INCREASE_VEHICLE_FLIGHT_SPEED);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_dru_swift_flight_passive_AuraScript();
        }
};

// -61391 - Typhoon
class spell_dru_typhoon : public SpellScriptLoader
{
    public:
        spell_dru_typhoon() : SpellScriptLoader("spell_dru_typhoon") { }

        class spell_dru_typhoon_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_typhoon_SpellScript);

            void HandleKnockBack(SpellEffIndex effIndex)
            {
                // Glyph of Typhoon
                if (GetCaster()->HasAura(SPELL_DRUID_GLYPH_OF_TYPHOON))
                    PreventHitDefaultEffect(effIndex);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_dru_typhoon_SpellScript::HandleKnockBack, EFFECT_0, SPELL_EFFECT_KNOCK_BACK);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dru_typhoon_SpellScript();
        }
};

// 70691 - Item T10 Restoration 4P Bonus
class spell_dru_t10_restoration_4p_bonus : public SpellScriptLoader
{
    public:
        spell_dru_t10_restoration_4p_bonus() : SpellScriptLoader("spell_dru_t10_restoration_4p_bonus") { }

        class spell_dru_t10_restoration_4p_bonus_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_t10_restoration_4p_bonus_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void FilterTargets(WorldObjectList& targets)
            {
                if (!GetCaster()->ToPlayer()->GetGroup())
                {
                    targets.clear();
                    targets.push_back(GetCaster());
                }
                else
                {
                    targets.remove(GetExplTargetUnit());
                    std::list<Unit*> tempTargets;
                    for (WorldObjectList::const_iterator itr = targets.begin(); itr != targets.end(); ++itr)
                        if ((*itr)->GetTypeId() == TYPEID_PLAYER && GetCaster()->IsInRaidWith((*itr)->ToUnit()))
                            tempTargets.push_back((*itr)->ToUnit());

                    if (tempTargets.empty())
                    {
                        targets.clear();
                        FinishCast(SPELL_FAILED_DONT_REPORT);
                        return;
                    }

                    Unit* target = Trinity::Containers::SelectRandomContainerElement(tempTargets);
                    targets.clear();
                    targets.push_back(target);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dru_t10_restoration_4p_bonus_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ALLY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dru_t10_restoration_4p_bonus_SpellScript();
        }
};

// 94338 - Sunfire
class spell_dru_sunfire : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_AURA_SUNFIRE      = 93401,
            SPELL_SUNFIRE           = 93402,
            SPELL_MOONFIRE          = 8921
        };

        void CalculateAmount(AuraEffect const*, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;

            Unit const* const caster = GetCaster();
            amount = (caster && caster->HasAura(SPELL_AURA_SUNFIRE)) ? SPELL_SUNFIRE : SPELL_MOONFIRE;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_OVERRIDE_ACTIONBAR_SPELLS);
        }
    };

public:
    spell_dru_sunfire()
        : SpellScriptLoader("spell_dru_sunfire")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl();
    }
};

// 81262 - Efflorescence
class spell_druid_efflorescence : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { TRIGGERED_HEAL = 81269 };

        Position m_center;

        bool Load()
        {
            WorldObject * const owner = GetOwner();
            if (!owner || owner->GetTypeId() == TYPEID_DYNAMICOBJECT)
                return false;

            DynamicObject const * const obj = owner->ToUnit()->GetDynObject(GetId());
            if (!obj)
                return false;

            obj->GetPosition(&m_center);
            return true;
        }

        void HandlePeriodic(AuraEffect const *eff)
        {
            PreventDefaultAction();
            if (Unit* const caster = GetCaster())
            {
                int32 const bp0 = eff->GetBaseAmount();
                caster->CastCustomSpell(m_center, TRIGGERED_HEAL, &bp0, NULL, NULL, true);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_druid_efflorescence()
        : SpellScriptLoader("spell_druid_efflorescence")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

class spell_dru_wild_mushroom_detonate : public SpellScriptLoader
{
    enum
    {
        SPELL_DETONATE_DMG              = 78777,
        SPELL_FUNGAL_GROWTH_R1          = 78788,
        SPELL_FUNGAL_GROWTH_SUMMON_R1   = 81289,
        SPELL_FUNGAL_GROWTH_SUMMON_R2   = 81283,
        SPELL_DETONATE_VISUAL           = 92701,
        SPELL_DETONATE_SUIDICE          = 92853,
        SPELL_MUSHROOM_CUSTOM           = 300000,
        MAX_MUSHROOMS                   = 3
    };

    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        void HandleScript(SpellEffIndex effIdx)
        {
            PreventHitDefaultEffect(effIdx);

            Unit* caster = GetCaster();
            Position pos = {0.0f, 0.0f, 0.0f, 0.0f};
            if(!caster)
                return;

            // Fungal Growth
            uint32 fungalGrowthSpellId = 0;
            if (Aura const * const aur = caster->GetAuraOfRankedSpell(SPELL_FUNGAL_GROWTH_R1))
            {
                fungalGrowthSpellId = (aur->GetId() == SPELL_FUNGAL_GROWTH_R1)
                        ? SPELL_FUNGAL_GROWTH_SUMMON_R1
                        : SPELL_FUNGAL_GROWTH_SUMMON_R2;
            }

            uint32 count = 0;
            Unit::AuraEffectList LAuras = caster->GetAuraEffectsByType(SPELL_AURA_DUMMY);
            for (Unit::AuraEffectList::iterator itr = LAuras.begin(); itr != LAuras.end(); ++itr)
            {
                if((*itr)->GetSpellInfo()->Id == SPELL_MUSHROOM_CUSTOM)
                {
                    if(Unit* aurCaster = (*itr)->GetCaster())
                    {
                        aurCaster->GetPosition(&pos);

                        caster->CastSpell(pos, SPELL_DETONATE_DMG, true);
                        if (fungalGrowthSpellId != 0)
                            caster->CastSpell(pos, fungalGrowthSpellId, true);

                        aurCaster->CastSpell(aurCaster, SPELL_DETONATE_VISUAL, true);
                        aurCaster->CastSpell(aurCaster, SPELL_DETONATE_SUIDICE, true);
                        aurCaster->ToCreature()->DespawnOrUnsummon(5000);
                        ++count;
                        if (count >= MAX_MUSHROOMS)
                            return;
                    }
                    else // something weird happened
                        (*itr)->GetBase()->Remove();
                }
            }
        }

        SpellCastResult CheckCast()
        {
            Unit* caster = GetCaster();
            bool found = false;
            Unit::AuraEffectList LAuras = caster->GetAuraEffectsByType(SPELL_AURA_DUMMY);
            for (Unit::AuraEffectList::iterator itr = LAuras.begin(); itr != LAuras.end(); ++itr)
            {
                if((*itr)->GetSpellInfo()->Id == SPELL_MUSHROOM_CUSTOM)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_dru_wild_mushroom_detonate() : SpellScriptLoader("spell_dru_wild_mushroom_detonate") { }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 774 - Rejuvenation
class spell_druid_rejuvenation : public SpellScriptLoader
{
    enum
    {
        SPELL_NATURES_BOUNTY          = 17074,
        SPELL_NATURES_BOUNTY_TRIGGER  = 96206,
        REQUIRED_REJUVENATION_TARGETS = 3
    };

    class script_impl_aura : public AuraScript
    {
        PrepareAuraScript(script_impl_aura)

        void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes mode)
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetTarget();
            if (!caster || !target || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            if (AuraEffect const* const rej = caster->GetAuraEffectOfRankedSpell(SPELL_DRUID_GIFT_OF_EARTHMOTHER, EFFECT_1))
            {
                int32 damage = aurEff->GetAmount();
                damage = target->SpellDamageBonusTaken(caster, aurEff->GetSpellInfo(), aurEff->GetEffIndex(), damage, DOT);

                int32 const heal = damage * aurEff->GetTotalTicks() * rej->GetAmount() / 100.0f;
                caster->CastCustomSpell(target, SPELL_DRUID_REJUVENTAION_INSTANT_HEAL, &heal, NULL, NULL, true);
            }

            // Druid T8 Restoration 4P Bonus
            if (caster->HasAura(64760))
            {
                int32 heal = GetEffect(EFFECT_0)->GetAmount();
                caster->CastCustomSpell(target, SPELL_DRUID_REJUVENTAION_INSTANT_HEAL, &heal, NULL, NULL, true, NULL, GetEffect(EFFECT_0));
            }

            if (mode != AURA_EFFECT_HANDLE_REAL)
                return;

            if (AuraEffect * const eff = caster->GetAuraEffectOfRankedSpell(SPELL_NATURES_BOUNTY, EFFECT_0))
            {
                int32 const affectedTargets = eff->userData() + 1;
                eff->setUserData(affectedTargets);

                if (affectedTargets >= REQUIRED_REJUVENATION_TARGETS
                        && !caster->HasAura(SPELL_NATURES_BOUNTY_TRIGGER))
                {
                    // Reduce cast time of Nourish by X%
                    int32 const bp0 = -eff->GetSpellInfo()->Effects[EFFECT_1].BasePoints;
                    caster->CastCustomSpell(caster, SPELL_NATURES_BOUNTY_TRIGGER, &bp0, NULL, NULL, true);
                }
            }
        }

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return;

            if (AuraEffect * const eff = caster->GetAuraEffectOfRankedSpell(SPELL_NATURES_BOUNTY, EFFECT_0))
            {
                int32 const affectedTargets = eff->userData() - 1;
                eff->setUserData(affectedTargets);

                if (affectedTargets < REQUIRED_REJUVENATION_TARGETS)
                    caster->RemoveAurasDueToSpell(SPELL_NATURES_BOUNTY_TRIGGER);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl_aura::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_HEAL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            OnEffectRemove += AuraEffectRemoveFn(script_impl_aura::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_HEAL, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_druid_rejuvenation()
        : SpellScriptLoader("spell_druid_rejuvenation")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl_aura();
    }
};

class spell_druid_primal_madness : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        AuraType m_auraType;

        enum
        {
            SPELL_AURA_PRIMAL_MADNESS       = 80316,
            SPELL_PRIMAL_MADNESS_CAT_PROC   = 80879
        };

    public:
        script_impl(AuraType auraType)
            : m_auraType(auraType)
        { }

    private:
        void HandleEffectApply(AuraEffect const*, AuraEffectHandleModes)
        {
            // Target is same as caster, but target is never NULL in AuraScript
            Unit* const target = GetTarget();
            if (target->GetShapeshiftForm() != FORM_CAT)
                return;

            Aura const * const aura = target->GetAuraOfRankedSpell(SPELL_AURA_PRIMAL_MADNESS);
            if (!aura)
                return;

            uint8 const rank = aura->GetSpellInfo()->GetRank();
            uint32 const spellId = sSpellMgr->GetSpellWithRank(SPELL_PRIMAL_MADNESS_CAT_PROC, rank);

            bool hasAura = target->HasAura(spellId);
            target->CastSpell(target, spellId, true);
            // Increase current pool by addinional value, check for previous aura existance to prevent double energize
            if (!hasAura)
                target->ModifyPower(POWER_ENERGY, sSpellMgr->GetSpellInfo(spellId)->Effects[0].BasePoints);
        }

        void HandleEffectRemove(AuraEffect const*, AuraEffectHandleModes)
        {
            // Target is same as caster, but target is never NULL in AuraScript
            Unit* const target = GetTarget();

            Aura const * const aura = target->GetAuraOfRankedSpell(SPELL_AURA_PRIMAL_MADNESS);
            if (!aura)
                return;

            // Do not remove aura if bonus from other is still active
            if ((GetId() == 5217 && target->HasAura(50334)) ||
                (GetId() == 50334 && target->HasAura(5217)))
            {
                return;
            }

            uint8 const rank = aura->GetSpellInfo()->GetRank();
            uint32 const spellId = sSpellMgr->GetSpellWithRank(SPELL_PRIMAL_MADNESS_CAT_PROC, rank);
            target->RemoveAurasDueToSpell(spellId);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, m_auraType, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, m_auraType, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraType m_auraType;

public:
    spell_druid_primal_madness(char const* name, AuraType auraType)
        : SpellScriptLoader(name)
        , m_auraType(auraType)
    {
    }

    AuraScript* GetAuraScript() const
    {
        return new script_impl(m_auraType);
    }
};

// - Rake
class spell_dru_rake : public SpellScriptLoader
{
public:
    spell_dru_rake() : SpellScriptLoader("spell_dru_rake") { }

    class spell_dru_rake_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dru_rake_AuraScript);

        void CalculateAmount(AuraEffect const* aurEff, int32& amount, bool& canBeRecalculated)
        {
            canBeRecalculated = false;

            if (Unit* caster = GetCaster())
            {
                // Ap modifier based on talent - 0.147 per talent point
                float coeff = 0.441f;
                if (AuraEffect* carnage = caster->GetAuraEffect(SPELL_AURA_ADD_FLAT_MODIFIER, SPELLFAMILY_DRUID, 2725, EFFECT_0))
                    coeff += 0.147f * (carnage->GetAmount() / 3000);
                amount += int32(caster->GetTotalAttackPowerValue(BASE_ATTACK) * coeff) / aurEff->GetTotalTicks();
            }
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_rake_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dru_rake_AuraScript();
    }
};

// 50286 - Starfall (dummy selector)
class spell_dru_starfall_trigger : public SpellScriptLoader
{
    public:
        spell_dru_starfall_trigger() : SpellScriptLoader("spell_dru_starfall_trigger") { }

        class spell_dru_starfall_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_dru_starfall_trigger_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                // Remove creatures caster is not in combat with
                if (Unit* caster = GetCaster())
                {
                    for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end();)
                    {
                        if ((*itr)->ToUnit() && (*itr)->ToUnit()->HasBreakableByDamageCrowdControlAura())
                            itr = targets.erase(itr);
                        else if (Creature* creature = (*itr)->ToCreature())
                        {
                            if (creature->getThreatManager().getOnlineContainer().getReferenceByTarget(caster) || (creature->IsTargetDummy() && creature->IsInCombat()))
                                ++itr;
                            else
                                itr = targets.erase(itr);
                        }
                        else
                            ++itr;
                    }
                }

                Trinity::Containers::RandomResizeList(targets, 2);
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                // Shapeshifting into an animal form or mounting cancels the effect
                if (caster->GetCreatureType() == CREATURE_TYPE_BEAST || caster->IsMounted())
                {
                    if (SpellInfo const* spellInfo = GetTriggeringSpell())
                        caster->RemoveAurasDueToSpell(spellInfo->Id);
                    return;
                }

                // Any effect which causes you to lose control of your character will supress the starfall effect.
                if (caster->HasUnitState(UNIT_STATE_CONTROLLED))
                    return;

                caster->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_dru_starfall_trigger_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_dru_starfall_trigger_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_dru_starfall_trigger_SpellScript();
        }
};

// 2p PvP Set Bonus - Feral/Guardian Druid
class spell_dru_shapeshift_speed : public SpellScriptLoader
{
public:
    spell_dru_shapeshift_speed() : SpellScriptLoader("spell_dru_shapeshift_speed") { }

    class spell_dru_shapeshift_speed_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_dru_shapeshift_speed_AuraScript);

        void CalculateAmount(AuraEffect const * /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
        {
            if (!GetCaster())
                return;

            if (Player* caster = GetCaster()->ToPlayer())
                if (!caster->GetMap()->IsOutdoors(caster->GetPositionX(), caster->GetPositionY(), caster->GetPositionZ()))
                    amount = 0;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_dru_shapeshift_speed_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_SPEED_ALWAYS);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_dru_shapeshift_speed_AuraScript();
    }
};

// 52610 - Savage Roar
class spell_dru_berserk : public SpellScriptLoader
{
public:
    spell_dru_berserk() : SpellScriptLoader("spell_dru_berserk") { }

    class spell_dru_berserk_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_dru_berserk_SpellScript);

        SpellCastResult CheckCast()
        {
            Unit* caster = GetCaster();
            if (caster->GetShapeshiftForm() != FORM_CAT && caster->GetShapeshiftForm() != FORM_BEAR)
            {
                SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_MUST_BE_IN_FERAL_FORM);
                return SPELL_FAILED_CUSTOM_ERROR;
            }

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_dru_berserk_SpellScript::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_dru_berserk_SpellScript();
    }
};  


void AddSC_druid_spell_scripts()
{
    new spell_dru_blood_in_the_water();
    new spell_dru_dash();
    new spell_dru_eclipse_energize("spell_dru_eclipse_energize_type_1", SPELL_EFFECT_SCHOOL_DAMAGE, EFFECT_0);
    new spell_dru_eclipse_energize("spell_dru_eclipse_energize_type_2", SPELL_EFFECT_SCHOOL_DAMAGE, EFFECT_1);
    new spell_dru_eclipse_energize("spell_dru_eclipse_energize_type_3", SPELL_EFFECT_ENERGIZE, EFFECT_0);
    new spell_dru_empowered_touch_proc();
    new spell_dru_faerie_fire_feral();
    new spell_dru_feral_aggression();
    new spell_dru_frenzied_regeneration();
    new spell_dru_fury_swipes();
    new spell_dru_glyph_of_blodletting();
    new spell_dru_glyph_of_innervate();
    new spell_dru_glyph_of_starfire();
    new spell_dru_glyph_of_starfire_proc();
    new spell_dru_innervate();
    new spell_dru_insect_swarm();
    new spell_dru_lifebloom();
    new spell_dru_living_seed();
    new spell_dru_living_seed_proc();
    new spell_dru_king_of_the_jungle();
    new spell_dru_natures_ward();
    new spell_dru_predatory_strikes();
    new spell_dru_rip();
    new spell_dru_savage_roar();
    new spell_dru_skull_bash();
    new spell_dru_starsurge();
    new spell_dru_survival_instincts();
    new spell_dru_swift_flight_passive();
    new spell_dru_typhoon();
    new spell_dru_t10_restoration_4p_bonus();
    new spell_dru_sunfire();
    new spell_druid_efflorescence();
    new spell_dru_wild_mushroom_detonate();
    new spell_druid_rejuvenation();
    new spell_druid_primal_madness("spell_druid_berserk_primal_madness", SPELL_AURA_ADD_PCT_MODIFIER);
    new spell_druid_primal_madness("spell_dru_tiger_s_fury", SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
    new spell_dru_rake();
    new spell_dru_starfall_trigger();
    new spell_dru_shapeshift_speed();
    new spell_dru_berserk();
}
