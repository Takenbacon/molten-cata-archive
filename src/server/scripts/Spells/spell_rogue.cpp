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
 * Scripts for spells with SPELLFAMILY_ROGUE and SPELLFAMILY_GENERIC spells used by rogue players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_rog_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "ArraySize.h"

enum RogueSpells
{
    SPELL_ROGUE_BLADE_FLURRY_EXTRA_ATTACK        = 22482,
    SPELL_ROGUE_CHEAT_DEATH_COOLDOWN             = 31231,
    SPELL_ROGUE_GLYPH_OF_PREPARATION             = 56819,
    SPELL_ROGUE_PREY_ON_THE_WEAK                 = 58670,
    SPELL_ROGUE_SHIV_TRIGGERED                   = 5940,
    SPELL_ROGUE_SILCE_AND_DICE                   = 5171,
    SPELL_ROGUE_TRICKS_OF_THE_TRADE_DMG_BOOST    = 57933,
    SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC         = 59628,
};

enum RogueSpellIcons
{
    ICON_ROGUE_IMPROVED_RECUPERATE               = 4819
};

// -84652 Bandit's Guile
class spell_rog_bandits_guile : public SpellScriptLoader
{
    public:
        spell_rog_bandits_guile() : SpellScriptLoader("spell_rog_bandits_guile") { }

        class spell_rog_bandits_guile_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_bandits_guile_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetProcTarget();
            }

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                Unit* const victim = eventInfo.GetProcTarget();
                Unit* const caster = GetUnitOwner();
                AuraEffect * const insight = caster->GetAuraEffectOfRankedSpell(84745, EFFECT_0);

                // Note: it is a singletarget spell
                AuraEffect * const guileCounter = victim->GetAuraEffect(84748, EFFECT_1, caster->GetGUID());

                if (!guileCounter)
                {
                    if (insight) caster->RemoveAurasDueToSpell(insight->GetId());
                    caster->CastCustomSpell(victim, 84748, NULL, NULL, NULL, true);
                    if (AuraEffect* aurEff = victim->GetAuraEffect(84748, EFFECT_1, caster->GetGUID()))
                        aurEff->setUserData(1);
                    return;
                }

                if (insight && insight->GetId() == 84747)
                    return;

                int32 const newAmount = guileCounter->userData() + 1;

                if (newAmount != 4)
                {
                    guileCounter->setUserData(newAmount);
                    guileCounter->GetBase()->RefreshDuration();
                    if (insight) insight->GetBase()->RefreshDuration();
                        return;
                }

                uint32 const nextInsightId = insight ? sSpellMgr->GetNextSpellInChain(insight->GetId()) : 84745;
                SpellInfo const * const nextInsightSpell = sSpellMgr->GetSpellInfo(nextInsightId);
                int32 const damageIncreasePct = nextInsightSpell->Effects[EFFECT_0].BasePoints;

                caster->CastCustomSpell(victim, 84748, &damageIncreasePct, &damageIncreasePct, NULL, true);
                caster->CastSpell(caster, nextInsightSpell, true);
                if (AuraEffect* aurEff = victim->GetAuraEffect(84748, EFFECT_1, caster->GetGUID()))
                    aurEff->setUserData(0);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_rog_bandits_guile_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_bandits_guile_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_bandits_guile_AuraScript();
        }
};

// 13877, 33735, (check 51211, 65956) - Blade Flurry
class spell_rog_blade_flurry : public SpellScriptLoader
{
    public:
        spell_rog_blade_flurry(const char* scriptName, AuraType effect)
            : SpellScriptLoader(scriptName)
            , m_effect(effect)
        { }

        AuraType m_effect;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl(AuraType effect)
                : m_effect(effect)
            { }

            AuraType m_effect;

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_BLADE_FLURRY_EXTRA_ATTACK))
                    return false;
                return true;
            }

            bool Load() override
            {
                _procTarget = NULL;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                _procTarget = eventInfo.GetActor()->SelectNearbyTarget(eventInfo.GetProcTarget());
                return _procTarget;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                if (eventInfo.GetDamageInfo())
                {
                    int32 damage = eventInfo.GetDamageInfo()->GetDamage();
                    GetTarget()->CastCustomSpell(SPELL_ROGUE_BLADE_FLURRY_EXTRA_ATTACK, SPELLVALUE_BASE_POINT0, damage, _procTarget, true, NULL, aurEff);
                }
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(aura_script_impl::CheckProc);
                OnEffectProc += AuraEffectProcFn(aura_script_impl::HandleProc, EFFECT_0, m_effect);
            }

        private:
            Unit* _procTarget;
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl(m_effect);
        }
};

// 99174 - Burning Wounds
class spell_rog_burning_wounds : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_ROGUE_BURNING_WOUNDS = 99173
        };

        bool Validate(SpellInfo const *)
        {
            return sSpellMgr->GetSpellInfo(SPELL_ROGUE_BURNING_WOUNDS) != NULL;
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

            SpellInfo const * const burningDot = sSpellMgr->GetSpellInfo(SPELL_ROGUE_BURNING_WOUNDS);
            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            int32 amount = CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), burningDot->Effects[0].BasePoints);
            uint32 totalTicks = burningDot->GetMaxTicks();
            if (AuraEffect* auraEff = target->GetAuraEffect(SPELL_ROGUE_BURNING_WOUNDS, EFFECT_0, caster->GetGUID()))
            {
                // Increasing total ticks of next ignite debuff
                totalTicks += 1;
                // Now we should calculate remaining total damage from old ignite debuff
                int32 remainingTicks = (auraEff->GetBase()->GetDuration() + 2000) / 2000;
                amount += auraEff->GetBaseAmount() * remainingTicks;
            }
            amount /= totalTicks;
            caster->CastCustomSpell(SPELL_ROGUE_BURNING_WOUNDS, SPELLVALUE_BASE_POINT0, amount, target, true, NULL, aurEff);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_rog_burning_wounds()
        : SpellScriptLoader("spell_rog_burning_wounds")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

// 31228 - Cheat Death
class spell_rog_cheat_death : public SpellScriptLoader
{
    public:
        spell_rog_cheat_death() : SpellScriptLoader("spell_rog_cheat_death") { }

        class spell_rog_cheat_death_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_cheat_death_AuraScript);

            uint32 absorbChance;

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_CHEAT_DEATH_COOLDOWN))
                    return false;
                return true;
            }

            bool Load() override
            {
                absorbChance = GetSpellInfo()->Effects[EFFECT_0].CalcValue();
                return GetUnitOwner()->ToPlayer();
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                // Set absorbtion amount to unlimited
                amount = -1;
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                Player* target = GetTarget()->ToPlayer();
                if (dmgInfo.GetDamage() < target->GetHealth() || target->HasSpellCooldown(SPELL_ROGUE_CHEAT_DEATH_COOLDOWN) ||  !roll_chance_i(absorbChance))
                    return;

                target->CastSpell(target, SPELL_ROGUE_CHEAT_DEATH_COOLDOWN, true);
                target->AddSpellCooldown(SPELL_ROGUE_CHEAT_DEATH_COOLDOWN, 0, 60 * IN_MILLISECONDS);

                uint32 health10 = target->CountPctFromMaxHealth(10);

                // hp > 10% - absorb hp till 10%
                if (target->GetHealth() > health10)
                    absorbAmount = dmgInfo.GetDamage() - target->GetHealth() + health10;
                // hp lower than 10% - absorb everything
                else
                    absorbAmount = dmgInfo.GetDamage();
            }

            void Register() override
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_cheat_death_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                OnEffectAbsorb += AuraEffectAbsorbFn(spell_rog_cheat_death_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_cheat_death_AuraScript();
        }
};

// -51664 - Cut to the Chase
class spell_rog_cut_to_the_chase : public SpellScriptLoader
{
    public:
        spell_rog_cut_to_the_chase () : SpellScriptLoader("spell_rog_cut_to_the_chase") { }

        class spell_rog_cut_to_the_chase_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_cut_to_the_chase_AuraScript);

            void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                if (Aura* aur = GetTarget()->GetAura(SPELL_ROGUE_SILCE_AND_DICE))
                    aur->SetDuration(aur->GetSpellInfo()->GetMaxDuration(), true);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_rog_cut_to_the_chase_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_cut_to_the_chase_AuraScript();
        }
};

// 2818 - Deadly Poison
class spell_rog_deadly_poison : public SpellScriptLoader
{
    public:
        spell_rog_deadly_poison() : SpellScriptLoader("spell_rog_deadly_poison") { }

        class spell_rog_deadly_poison_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rog_deadly_poison_SpellScript);

            bool Load() override
            {
                _stackAmount = 0;
                // at this point CastItem must already be initialized
                return GetCaster()->GetTypeId() == TYPEID_PLAYER && GetCastItem();
            }

            void HandleBeforeHit()
            {
                if (Unit* target = GetHitUnit())
                    // Deadly Poison
                    if (AuraEffect const* aurEff = target->GetAuraEffect(SPELL_AURA_PERIODIC_DAMAGE, SPELLFAMILY_ROGUE, 0x10000, 0x80000, 0, GetCaster()->GetGUID()))
                        _stackAmount = aurEff->GetBase()->GetStackAmount();
            }

            void HandleAfterHit()
            {
                if (_stackAmount < 5)
                    return;

                Player* player = GetCaster()->ToPlayer();

                if (Unit* target = GetHitUnit())
                {
                    Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND);

                    if (item == GetCastItem())
                        item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_OFFHAND);

                    if (!item)
                        return;

                    // item combat enchantments
                    for (uint8 slot = 0; slot < MAX_ENCHANTMENT_SLOT; ++slot)
                    {
                        if (slot > PRISMATIC_ENCHANTMENT_SLOT && slot < PROP_ENCHANTMENT_SLOT_0)    // not holding enchantment id
                            continue;

                        SpellItemEnchantmentEntry const* enchant = sSpellItemEnchantmentStore.LookupEntry(item->GetEnchantmentId(EnchantmentSlot(slot)));
                        if (!enchant)
                            continue;

                        for (uint8 s = 0; s < 3; ++s)
                        {
                            if (enchant->type[s] != ITEM_ENCHANTMENT_TYPE_COMBAT_SPELL)
                                continue;

                            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(enchant->spellid[s]);
                            if (!spellInfo)
                            {
                                TC_LOG_ERROR("spells", "Player::CastItemCombatSpell Enchant %i, player (Name: %s, GUID: %u) cast unknown spell %i", enchant->ID, player->GetName().c_str(), player->GetGUID().GetCounter(), enchant->spellid[s]);
                                continue;
                            }

                            // Proc only rogue poisons
                            if (spellInfo->SpellFamilyName != SPELLFAMILY_ROGUE || spellInfo->Dispel != DISPEL_POISON)
                                continue;

                            // Do not reproc deadly
                            if (spellInfo->SpellFamilyFlags.IsEqual(0x10000, 0x80000, 0))
                                continue;

                            if (spellInfo->IsPositive())
                                player->CastSpell(player, enchant->spellid[s], true, item);
                            else
                                player->CastSpell(target, enchant->spellid[s], true, item);
                        }
                    }
                }
            }

            void Register() override
            {
                BeforeHit += SpellHitFn(spell_rog_deadly_poison_SpellScript::HandleBeforeHit);
                AfterHit += SpellHitFn(spell_rog_deadly_poison_SpellScript::HandleAfterHit);
            }

            uint8 _stackAmount;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_rog_deadly_poison_SpellScript();
        }
};

// -51698 - Honor Among Thieves
class spell_rog_honor_among_thieves : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            HONOR_AMONG_THIEVES_PROC = 51699
        };

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &)
        {
            PreventDefaultAction();

            uint32 const fakeCooldownId = std::numeric_limits<uint32>::max() - aurEff->GetId();

            Player * const caster = aurEff->GetCaster()->ToPlayer();
            if (!caster || caster->HasSpellCooldown(fakeCooldownId))
                return;

            Unit *target = NULL;
            if (ObjectGuid guid = caster->GetComboTarget())
            {
                target = ObjectAccessor::GetUnit(*caster, guid);
            }
            else
            {
                Unit* const selected = caster->GetSelectedUnit();
                if (selected && caster->IsValidAttackTarget(selected))
                    target = selected;
            }

            if (!target)
                return;

            caster->CastSpell(target, HONOR_AMONG_THIEVES_PROC, true);

            if (SpellProcEventEntry const *ev = sSpellMgr->GetSpellProcEvent(aurEff->GetId()))
                caster->AddSpellCooldown(fakeCooldownId, 0, ev->cooldown * IN_MILLISECONDS);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_rog_honor_among_thieves()
        : SpellScriptLoader("spell_rog_honor_among_thieves")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 76806 - Mastery: Main Gauche
class spell_rog_main_gauche : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            MAIN_GAUCHE_PROC = 86392,
            GOUGE            = 1776
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            uint32 const procFlags = eventInfo.GetTypeMask();
            uint32 const procEx = eventInfo.GetHitMask();
            SpellInfo const * const procSpell = eventInfo.GetSpellInfo();

            // Proc from mainhand abilities and don't proc from triggered abilities
            return (procFlags & PROC_FLAG_DONE_MAINHAND_ATTACK) != 0 && !(procEx & PROC_EX_INTERNAL_TRIGGERED)
                    && (!procSpell || (procSpell->Id != MAIN_GAUCHE_PROC && procSpell->Id != GOUGE));
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            if (!roll_chance_i(aurEff->GetAmount()))
                return;

            Unit* const caster = eventInfo.GetActor();
            Unit* const target = eventInfo.GetActionTarget();

            if (caster && target)
                caster->CastSpell(target, MAIN_GAUCHE_PROC, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_rog_main_gauche()
        : SpellScriptLoader("spell_rog_main_gauche")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 31130 - Nerves of Steel
class spell_rog_nerves_of_steel : public SpellScriptLoader
{
    public:
        spell_rog_nerves_of_steel() : SpellScriptLoader("spell_rog_nerves_of_steel") { }

        class spell_rog_nerves_of_steel_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_nerves_of_steel_AuraScript);

            uint32 absorbPct;

            bool Load() override
            {
                absorbPct = GetSpellInfo()->Effects[EFFECT_0].CalcValue(GetCaster());
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                // Set absorbtion amount to unlimited
                amount = -1;
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                // reduces all damage taken while stun or fear
                if (GetTarget()->GetUInt32Value(UNIT_FIELD_FLAGS) & (UNIT_FLAG_FLEEING) || (GetTarget()->GetUInt32Value(UNIT_FIELD_FLAGS) & (UNIT_FLAG_STUNNED) && GetTarget()->HasAuraWithMechanic(1<<MECHANIC_STUN)))
                    absorbAmount = CalculatePct(dmgInfo.GetDamage(), absorbPct);
            }

            void Register() override
            {
                 DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_nerves_of_steel_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
                 OnEffectAbsorb += AuraEffectAbsorbFn(spell_rog_nerves_of_steel_AuraScript::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_nerves_of_steel_AuraScript();
        }
};

// 14185 - Preparation
class spell_rog_preparation : public SpellScriptLoader
{
    public:
        spell_rog_preparation() : SpellScriptLoader("spell_rog_preparation") { }

        class spell_rog_preparation_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rog_preparation_SpellScript);

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_GLYPH_OF_PREPARATION))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Player * const caster = GetCaster()->ToPlayer();
                if (!caster)
                    return;

                bool const hasGlyph = caster->HasAura(SPELL_ROGUE_GLYPH_OF_PREPARATION);

                SpellCooldowns const &cm = caster->GetSpellCooldownMap();

                SpellCooldowns::const_iterator i = cm.begin();
                SpellCooldowns::const_iterator next = i;

                for (; i != cm.end(); i = next)
                {
                    ++next;

                    SpellInfo const * const spellInfo = sSpellMgr->GetSpellInfo(i->first);
                    if (!spellInfo)
                        continue;

                    switch (spellInfo->Id)
                    {
                        case 1766:  // Kick
                        case 51722: // Dismantle
                        case 76577: // Smoke Bomb
                            if (!hasGlyph)
                                break;
                        case 2983:  // Sprint
                        case 1856:  // Vanish
                        case 36554: // Shadowstep
                            caster->RemoveSpellCooldown(spellInfo->Id, true);
                            break;
                    }
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_rog_preparation_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_rog_preparation_SpellScript();
        }
};

// 51685 - Prey on the Weak
class spell_rog_prey_on_the_weak : public SpellScriptLoader
{
    public:
        spell_rog_prey_on_the_weak() : SpellScriptLoader("spell_rog_prey_on_the_weak") { }

        class spell_rog_prey_on_the_weak_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_prey_on_the_weak_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_PREY_ON_THE_WEAK))
                    return false;
                return true;
            }

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                Unit* target = GetTarget();
                Unit* victim = target->GetVictim();
                if (victim && (target->GetHealthPct() > victim->GetHealthPct()))
                {
                    if (!target->HasAura(SPELL_ROGUE_PREY_ON_THE_WEAK))
                    {
                        int32 bp = GetSpellInfo()->Effects[EFFECT_0].CalcValue();
                        target->CastCustomSpell(target, SPELL_ROGUE_PREY_ON_THE_WEAK, &bp, 0, 0, true);
                    }
                }
                else
                    target->RemoveAurasDueToSpell(SPELL_ROGUE_PREY_ON_THE_WEAK);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_prey_on_the_weak_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_prey_on_the_weak_AuraScript();
        }
};

// 73651 - Recuperate
class spell_rog_recuperate : public SpellScriptLoader
{
    public:
        spell_rog_recuperate() : SpellScriptLoader("spell_rog_recuperate") { }

        class spell_rog_recuperate_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_recuperate_AuraScript);

            bool Load() override
            {
                Unit const * const caster = GetCaster();
                return caster && caster->GetTypeId() == TYPEID_PLAYER;
            }

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                    if (AuraEffect* effect = GetAura()->GetEffect(EFFECT_0))
                        effect->RecalculateAmount(caster);
            }

            void CalculateBonus(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                canBeRecalculated = false;
                if (Unit* caster = GetCaster())
                {
                    int32 baseAmount = GetSpellInfo()->Effects[EFFECT_0].CalcValue(caster) * 1000;
                    // Improved Recuperate
                    if (AuraEffect const* auraEffect = caster->GetDummyAuraEffect(SPELLFAMILY_ROGUE, ICON_ROGUE_IMPROVED_RECUPERATE, EFFECT_0))
                        baseAmount += auraEffect->GetAmount();

                    amount = CalculatePct(caster->GetMaxHealth(), float(baseAmount) / 1000.0f);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_rog_recuperate_AuraScript::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_HEAL);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_recuperate_AuraScript::CalculateBonus, EFFECT_0, SPELL_AURA_PERIODIC_HEAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_recuperate_AuraScript();
        }
};

// -30299 Restless Blades
class spell_rog_restless_blades : public SpellScriptLoader
{
    public:
        spell_rog_restless_blades() : SpellScriptLoader("spell_rog_restless_blades") { }

        class spell_rog_restless_blades_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_restless_blades_AuraScript);

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetUnitOwner()->GetTypeId() == TYPEID_PLAYER;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                Player* player = GetUnitOwner()->ToPlayer();
                int32 cooldownReduction = aurEff->GetAmount() * player->GetComboPoints();

                if (eventInfo.GetSpellInfo()->Id == 32645)
                    cooldownReduction /= 2;

                // Adrenaline Rush, Killing Spree, Redirect, Sprint
                uint32 const affectedSpells[] = { 13750, 51690, 73981, 2983 };
                size_t const affectedSpellsSz = TC_ARRAY_SIZE(affectedSpells);

                for (size_t i = 0; i < affectedSpellsSz; ++i)
                    player->ReduceSpellCooldown(affectedSpells[i], cooldownReduction);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_rog_restless_blades_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_restless_blades_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_restless_blades_AuraScript();
        }
};

// -1943 - Rupture
class spell_rog_rupture : public SpellScriptLoader
{
    public:
        spell_rog_rupture() : SpellScriptLoader("spell_rog_rupture") { }

        class spell_rog_rupture_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_rupture_AuraScript);

            bool Load() override
            {
                Unit* caster = GetCaster();
                return caster && caster->GetTypeId() == TYPEID_PLAYER;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& canBeRecalculated)
            {
                if (Unit* caster = GetCaster())
                {
                    canBeRecalculated = false;

                    float const attackpowerPerCombo[6] =
                    {
                        0.0f,
                        0.015f,         // 1 point:  ${($m1 + $b1*1 + 0.015 * $AP) * 4} damage over 8 secs
                        0.024f,         // 2 points: ${($m1 + $b1*2 + 0.024 * $AP) * 5} damage over 10 secs
                        0.03f,          // 3 points: ${($m1 + $b1*3 + 0.03 * $AP) * 6} damage over 12 secs
                        0.03428571f,    // 4 points: ${($m1 + $b1*4 + 0.03428571 * $AP) * 7} damage over 14 secs
                        0.0375f         // 5 points: ${($m1 + $b1*5 + 0.0375 * $AP) * 8} damage over 16 secs
                    };

                    uint8 cp = caster->ToPlayer()->GetComboPoints();
                    if (cp > 5)
                        cp = 5;

                    amount += int32(caster->GetTotalAttackPowerValue(BASE_ATTACK) * attackpowerPerCombo[cp]);

                    // Revealing Strike
                    if (AuraEffect * strike = GetUnitOwner()->GetAuraEffect(84617, EFFECT_2, caster->GetGUID()))
                        AddPct(amount, strike->GetAmount());
                }
            }

            void OnRemove(AuraEffect const *, AuraEffectHandleModes)
            {
                Unit* caster = GetCaster();
                Unit * const target = GetTarget();
                if (!caster || !target)
                    return;

                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEATH)
                    return;

                if (AuraEffect* aurEff = caster->GetDummyAuraEffect(SPELLFAMILY_ROGUE, 4888, EFFECT_0))
                {
                    int32 energy = (GetDuration() / 1000) * 5;
                    caster->CastCustomSpell(caster, 51637, &energy, NULL, NULL, true);
                }
            }

            void Register() override
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_rog_rupture_AuraScript::CalculateAmount, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
                OnEffectRemove += AuraEffectRemoveFn(spell_rog_rupture_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_rupture_AuraScript();
        }
};

// -14171 Serrated Blades
class spell_rog_serrated_blades : public SpellScriptLoader
{
    public:
        spell_rog_serrated_blades() : SpellScriptLoader("spell_rog_serrated_blades") { }

        class spell_rog_serrated_blades_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_serrated_blades_AuraScript);

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                return GetUnitOwner()->GetTypeId() == TYPEID_PLAYER;
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                if (!roll_chance_i(GetUnitOwner()->ToPlayer()->GetComboPoints() * aurEff->GetAmount()))
                    return;

                if (Aura * const aur = eventInfo.GetProcTarget()->GetAura(1943, GetUnitOwner()->GetGUID()))
                    aur->RefreshDuration();
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_rog_serrated_blades_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_serrated_blades_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_serrated_blades_AuraScript();
        }
};

// 36554 - Shadowstep
class spell_rog_shadowstep : public SpellScriptLoader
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
            if (caster->HasUnitState(UNIT_STATE_ROOT))
                return SPELL_FAILED_ROOTED;

            // Only while not stunned
            if (caster->HasUnitState(UNIT_STATE_STUNNED))
                return SPELL_FAILED_STUNNED;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(script_impl::CheckCast);
        }
    };

public:
    spell_rog_shadowstep()
        : SpellScriptLoader("spell_rog_shadowstep")
    {
    }

    SpellScript* GetSpellScript() const
    {
        return new script_impl;
    }
};

// 5938 - Shiv
class spell_rog_shiv : public SpellScriptLoader
{
    public:
        spell_rog_shiv() : SpellScriptLoader("spell_rog_shiv") { }

        class spell_rog_shiv_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_rog_shiv_SpellScript);

            bool Load() override
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_SHIV_TRIGGERED))
                    return false;
                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Unit* unitTarget = GetHitUnit())
                    caster->CastSpell(unitTarget, SPELL_ROGUE_SHIV_TRIGGERED, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_rog_shiv_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_rog_shiv_SpellScript();
        }
};

// 76577 Smoke Bomb
class spell_rog_smoke_bomb : public SpellScriptLoader
{
    class aura_impl : public AuraScript
    {
        PrepareAuraScript(aura_impl)

        void HandleEffectPeriodic(AuraEffect const* aurEff)
        {
            if (DynamicObject* dyn = GetTarget()->GetDynObject(aurEff->GetId()))
                GetTarget()->CastSpell(dyn->GetPositionX(), dyn->GetPositionY(), dyn->GetPositionZ(), 88611, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_impl::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_rog_smoke_bomb() : SpellScriptLoader("spell_rog_smoke_bomb") { }

    AuraScript* GetAuraScript() const
    {
        return new aura_impl();
    }
};

// 99175 - Rogue T12 4P Bonus
class spell_rog_t12_4p_bonus : public SpellScriptLoader
{
    enum
    {
        FUTURE_ON_FIRE       = 99186,
        FIERY_DEVASTATION    = 99187,
        MASTER_OF_THE_FLAMES = 99188
    };

    struct BuffRatingPair
    {
        uint32 first;
        CombatRating second;
    };

    static BuffRatingPair const buffs_[3];

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        uint32 buffId_;

    public:
        script_impl() : buffId_() { }

    private:
        bool checkProc(ProcEventInfo &eventInfo)
        {
            Player const * const caster = eventInfo.GetActor()->ToPlayer();
            return caster && (!buffId_ || !caster->HasAura(buffId_));
        }

        void onProc(AuraEffect const *eff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            BuffRatingPair const *nextBuff;
            switch (buffId_)
            {
                case FUTURE_ON_FIRE:
                    nextBuff = &buffs_[urand(0, 1) ? 1 : 2];
                    break;
                case FIERY_DEVASTATION:
                    nextBuff = &buffs_[urand(0, 1) ? 0 : 2];
                    break;
                case MASTER_OF_THE_FLAMES:
                    nextBuff = &buffs_[urand(0, 1) ? 0 : 1];
                    break;
                default:
                    nextBuff = &buffs_[urand(0, 2)];
                    break;
            }

            buffId_ = nextBuff->first;
            Player * const caster = eventInfo.GetActor()->ToPlayer();

            int32 const bp = CalculatePct(caster->GetCombatRating(nextBuff->second), eff->GetAmount());
            caster->CastCustomSpell(caster, buffId_, &bp, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::checkProc);
            OnEffectProc += AuraEffectProcFn(script_impl::onProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_rog_t12_4p_bonus()
        : SpellScriptLoader("spell_rog_t12_4p_bonus")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

spell_rog_t12_4p_bonus::BuffRatingPair const spell_rog_t12_4p_bonus::buffs_[] = {
    { spell_rog_t12_4p_bonus::FUTURE_ON_FIRE, CR_HASTE_MELEE },
    { spell_rog_t12_4p_bonus::FIERY_DEVASTATION, CR_CRIT_MELEE },
    { spell_rog_t12_4p_bonus::MASTER_OF_THE_FLAMES, CR_MASTERY }
};

// 57934 - Tricks of the Trade
class spell_rog_tricks_of_the_trade : public SpellScriptLoader
{
    public:
        spell_rog_tricks_of_the_trade() : SpellScriptLoader("spell_rog_tricks_of_the_trade") { }

        class spell_rog_tricks_of_the_trade_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_tricks_of_the_trade_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_TRICKS_OF_THE_TRADE_DMG_BOOST))
                    return false;
                if (!sSpellMgr->GetSpellInfo(SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC))
                    return false;
                return true;
            }

            bool Load() override
            {
                _redirectTarget = NULL;
                return true;
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_DEFAULT)
                    GetTarget()->ResetRedirectThreat();
            }

            bool CheckProc(ProcEventInfo& /*eventInfo*/)
            {
                _redirectTarget = GetTarget()->GetRedirectThreatTarget();
                return _redirectTarget;
            }

            void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();

                Unit* target = GetTarget();
                target->CastSpell(_redirectTarget, SPELL_ROGUE_TRICKS_OF_THE_TRADE_DMG_BOOST, true);
                target->CastSpell(target, SPELL_ROGUE_TRICKS_OF_THE_TRADE_PROC, true);
                // Item - Rogue T13 2P Bonus
                if (target->HasAura(105849))
                    target->CastSpell(target, 105864, true);
                Remove(AURA_REMOVE_BY_DEFAULT); // maybe handle by proc charges
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(spell_rog_tricks_of_the_trade_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                DoCheckProc += AuraCheckProcFn(spell_rog_tricks_of_the_trade_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_tricks_of_the_trade_AuraScript::HandleProc, EFFECT_1, SPELL_AURA_DUMMY);
            }

        private:
            Unit* _redirectTarget;
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_tricks_of_the_trade_AuraScript();
        }
};

// 59628 - Tricks of the Trade (Proc)
class spell_rog_tricks_of_the_trade_proc : public SpellScriptLoader
{
    public:
        spell_rog_tricks_of_the_trade_proc() : SpellScriptLoader("spell_rog_tricks_of_the_trade_proc") { }

        class spell_rog_tricks_of_the_trade_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_tricks_of_the_trade_proc_AuraScript);

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->ResetRedirectThreat();
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(spell_rog_tricks_of_the_trade_proc_AuraScript::HandleRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_tricks_of_the_trade_proc_AuraScript();
        }
};

// 11327 - Vanish
class spell_rog_vanish : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_STEALTH = 1784
        };

        void OnRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            if (!target || target->GetTypeId() != TYPEID_PLAYER || target->HasAura(SPELL_STEALTH))
                return;

            if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                return;

            // Reset cooldown on stealth if needed
            if (target->ToPlayer()->HasSpellCooldown(SPELL_STEALTH))
                target->ToPlayer()->RemoveSpellCooldown(SPELL_STEALTH);

            target->CastSpell(target, SPELL_STEALTH, true);
        }

        void HandleVanish(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if(Unit* caster = GetCaster())
            {
                caster->RemoveMovementImpairingAuras();
                caster->RemoveAurasByType(SPELL_AURA_MOD_STALKED);
                caster->CombatStop();

                // Overkill
                if (caster->HasAura(58426))
                    caster->CastSpell(caster, 58427, true);
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(script_impl::OnRemove, EFFECT_0, SPELL_AURA_MOD_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL);
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleVanish, EFFECT_0, SPELL_AURA_MOD_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_rog_vanish()
        : SpellScriptLoader("spell_rog_vanish")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl();
    }
};

// -79133 Venomous Wounds
class spell_rog_venomous_wounds : public SpellScriptLoader
{
    public:
        spell_rog_venomous_wounds() : SpellScriptLoader("spell_rog_venomous_wounds") { }

        class spell_rog_venomous_wounds_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_venomous_wounds_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                static uint32 const poisons[] = { 2818, 3409, 5760, 13218 };
                bool poisoned = false;

                // Target must be poisoned
                for (uint32 i = 0; i < TC_ARRAY_SIZE(poisons); ++i)
                    if (eventInfo.GetProcTarget()->HasAura(poisons[i], GetUnitOwner()->GetGUID()))
                        poisoned = true;

                return poisoned && eventInfo.GetSpellInfo();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                switch (aurEff->GetEffIndex())
                {
                    case EFFECT_0:
                        GetUnitOwner()->CastSpell(eventInfo.GetProcTarget(), 79136, true);
                        break;
                    case EFFECT_1:
                    {
                        int32 basepoints0 = aurEff->GetAmount();
                        GetUnitOwner()->CastCustomSpell(GetUnitOwner(), 51637, &basepoints0, NULL, NULL, true);
                        break;
                    }
                    default:
                        return;
                }
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_rog_venomous_wounds_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_venomous_wounds_AuraScript::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectProc += AuraEffectProcFn(spell_rog_venomous_wounds_AuraScript::OnProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_venomous_wounds_AuraScript();
        }
};

// -16513 Vile Poisons
class spell_rog_vile_poisons : public SpellScriptLoader
{
    public:
        spell_rog_vile_poisons() : SpellScriptLoader("spell_rog_vile_poisons") { }

        class spell_rog_vile_poisons_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_rog_vile_poisons_AuraScript);

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetSpellInfo() && GetUnitOwner()->ToPlayer();
            }

            void OnProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                Player * player = GetUnitOwner()->ToPlayer();

                // item combat enchantments
                for (uint8 i = 0; i < 2; ++i)
                {
                    if(Item * item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, EQUIPMENT_SLOT_MAINHAND + i))
                    {
                        for (uint8 e_slot = 0; e_slot < MAX_ENCHANTMENT_SLOT; ++e_slot)
                        {
                            uint32 enchant_id = item->GetEnchantmentId(EnchantmentSlot(e_slot));
                            SpellItemEnchantmentEntry const* pEnchant = sSpellItemEnchantmentStore.LookupEntry(enchant_id);

                            if (!pEnchant)
                                continue;

                            for (uint8 s = 0; s < 3; ++s)
                            {
                                if (pEnchant->type[s] != ITEM_ENCHANTMENT_TYPE_COMBAT_SPELL)
                                    continue;

                                SpellInfo const* enchantInfo = sSpellMgr->GetSpellInfo(pEnchant->spellid[s]);

                                if (!enchantInfo)
                                {
                                    TC_LOG_ERROR("spells", "Player::CastItemCombatSpell Enchant %i, cast unknown spell %i", pEnchant->ID, pEnchant->spellid[s]);
                                    continue;
                                }

                                // Proc only rogue poisons
                                if ((enchantInfo->SpellFamilyName != SPELLFAMILY_ROGUE) || (enchantInfo->Dispel != DISPEL_POISON))
                                    continue;

                                // Get the original proc-chance of poison
                                float chance = pEnchant->amount[s] != 0 ? float(pEnchant->amount[s]) : player->GetWeaponProcChance();
                                SpellEnchantProcEntry const* entry = sSpellMgr->GetSpellEnchantProcEvent(enchant_id);
                                if (entry)
                                {
                                    if (entry->PPMChance)
                                        chance = player->GetPPMProcChance(item->GetTemplate()->Delay, entry->PPMChance, enchantInfo);
                                    else if (entry->customChance)
                                        chance = (float)entry->customChance;
                                }

                                // Apply spell mods
                                player->ApplySpellMod(pEnchant->spellid[s], SPELLMOD_CHANCE_OF_SUCCESS, chance);
                                // Apply talent-based chance
                                chance = CalculatePct(chance, aurEff->GetAmount());

                                if (roll_chance_f(chance))
                                {
                                    if (enchantInfo->IsPositive())
                                        player->CastSpell(player, pEnchant->spellid[s], true, item);
                                    else
                                        player->CastSpell(eventInfo.GetProcTarget(), pEnchant->spellid[s], true, item);
                                }
                            }
                        }
                    }
                }
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_rog_vile_poisons_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_rog_vile_poisons_AuraScript::OnProc, EFFECT_2, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_rog_vile_poisons_AuraScript();
        }
};

void AddSC_rogue_spell_scripts()
{
    new spell_rog_bandits_guile();
    new spell_rog_blade_flurry("spell_rog_blade_flurry_from_haste", SPELL_AURA_MOD_MELEE_HASTE);
    new spell_rog_blade_flurry("spell_rog_blade_flurry_from_power_regen", SPELL_AURA_MOD_POWER_REGEN_PERCENT);
    new spell_rog_burning_wounds();
    new spell_rog_cheat_death();
    new spell_rog_cut_to_the_chase();
    new spell_rog_deadly_poison();
    new spell_rog_honor_among_thieves();
    new spell_rog_main_gauche();
    new spell_rog_nerves_of_steel();
    new spell_rog_preparation();
    new spell_rog_prey_on_the_weak();
    new spell_rog_recuperate();
    new spell_rog_restless_blades();
    new spell_rog_rupture();
    new spell_rog_serrated_blades();
    new spell_rog_shadowstep();
    new spell_rog_shiv();
    new spell_rog_smoke_bomb();
    new spell_rog_t12_4p_bonus();
    new spell_rog_tricks_of_the_trade();
    new spell_rog_tricks_of_the_trade_proc();
    new spell_rog_vanish();
    new spell_rog_venomous_wounds();
    new spell_rog_vile_poisons();
}
