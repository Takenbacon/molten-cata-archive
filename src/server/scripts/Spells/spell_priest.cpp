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
 * Scripts for spells with SPELLFAMILY_PRIEST and SPELLFAMILY_GENERIC spells used by priest players.
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "spell_pri_".
 */

#include "Player.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "GridNotifiers.h"
#include "Unit.h"

enum PriestSpells
{
    SPELL_PRIEST_ABSOLUTION                         = 33167,
    SPELL_PRIEST_BODY_AND_SOUL_DISPEL               = 64136,
    SPELL_PRIEST_BODY_AND_SOUL_SPEED                = 65081,
    SPELL_PRIEST_CURE_DISEASE                       = 528,
    SPELL_PRIEST_DISPEL_MAGIC_FRIENDLY              = 97690,
    SPELL_PRIEST_DISPEL_MAGIC_HOSTILE               = 97691,
    SPELL_PRIEST_DIVINE_AEGIS                       = 47753,
    SPELL_PRIEST_DIVINE_TOUCH                       = 63544,
    SPELL_PRIEST_GLYPH_OF_DISPEL_MAGIC              = 55677,
    SPELL_PRIEST_GLYPH_OF_DISPEL_MAGIC_HEAL         = 56131,
    SPELL_PRIEST_GLYPH_OF_LIGHTWELL                 = 55673,
    SPELL_PRIEST_GLYPH_OF_PRAYER_OF_HEALING_HEAL    = 56161,
    SPELL_PRIEST_GLYPH_OF_SHADOW                    = 107906,
    SPELL_PRIEST_GUARDIAN_SPIRIT_HEAL               = 48153,
    SPELL_PRIEST_LEAP_OF_FAITH                      = 73325,
    SPELL_PRIEST_LEAP_OF_FAITH_EFFECT               = 92832,
    SPELL_PRIEST_LEAP_OF_FAITH_EFFECT_TRIGGER       = 92833,
    SPELL_PRIEST_LEAP_OF_FAITH_TRIGGERED            = 92572,
    SPELL_PRIEST_MANA_LEECH_PROC                    = 34650,
    SPELL_PRIEST_PENANCE_R1                         = 47540,
    SPELL_PRIEST_PENANCE_R1_DAMAGE                  = 47758,
    SPELL_PRIEST_PENANCE_R1_HEAL                    = 47757,
    SPELL_PRIEST_SHADOWFORM_VISUAL_WITHOUT_GLYPH    = 107903,
    SPELL_PRIEST_SHADOWFORM_VISUAL_WITH_GLYPH       = 107904,
    SPELL_PRIEST_SHADOW_WORD_DEATH                  = 32409,
    SPELL_PRIEST_SHIELD_DISCIPLINE                  = 77484,
    SPELL_PRIEST_T9_HEALING_2P                      = 67201,
    SPELL_PRIEST_VAMPIRIC_EMBRACE_HEAL              = 15290,
};

enum PriestSpellIcons
{
    PRIEST_ICON_ID_BORROWED_TIME                    = 2899,
    PRIEST_ICON_ID_DIVINE_TOUCH_TALENT              = 3021,
    PRIEST_ICON_ID_PAIN_AND_SUFFERING               = 2874,
};

// 87151 - Archangel
class spell_pri_archangel : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_ARCHANGEL              = 87151,
            SPELL_MANA_RESTORE           = 87152,
            SPELL_ARCHANGEL_TRIGGER      = 81700,
            SPELL_DARK_ARCHANGEL_TRIGGER = 87153,
            SPELL_EVANGELISM_R1          = 81660,
            SPELL_DARK_EVANGELISM_R1     = 87117
        };

        int32 m_mana_bp, m_arch_bp;
        uint32 m_archangelTriggerId, m_evangelismTriggerId;
        uint32 m_cooldown;

        bool Load()
        {
            Unit const * const caster = GetCaster();
            if (!caster || caster->GetTypeId() != TYPEID_PLAYER)
                return false;

            AuraEffect const *evangelism = caster->GetAuraEffectOfRankedSpell(SPELL_EVANGELISM_R1, EFFECT_0);
            AuraEffect const *darkEvangelism = caster->GetAuraEffectOfRankedSpell(SPELL_DARK_EVANGELISM_R1, EFFECT_0);
            if (!evangelism && !darkEvangelism)
                return false;

            if (evangelism)
            {
                int32 const stacks = evangelism->GetBase()->GetStackAmount();
                m_mana_bp = sSpellMgr->GetSpellInfo(SPELL_MANA_RESTORE)->Effects[EFFECT_0].BasePoints * stacks;
                m_arch_bp = sSpellMgr->GetSpellInfo(SPELL_ARCHANGEL_TRIGGER)->Effects[EFFECT_0].BasePoints * stacks;
                m_archangelTriggerId = SPELL_ARCHANGEL_TRIGGER;
                m_evangelismTriggerId = evangelism->GetId();
                m_cooldown = GetSpellInfo()->Effects[EFFECT_1].BasePoints * IN_MILLISECONDS;
            }
            else
            {
                int32 const stacks = darkEvangelism->GetBase()->GetStackAmount();
                SpellInfo const * const darkArchangel = sSpellMgr->GetSpellInfo(SPELL_DARK_ARCHANGEL_TRIGGER);
                m_mana_bp = darkArchangel->Effects[EFFECT_2].BasePoints * stacks;
                m_arch_bp = darkArchangel->Effects[EFFECT_0].BasePoints * stacks;
                m_archangelTriggerId = SPELL_DARK_ARCHANGEL_TRIGGER;
                m_evangelismTriggerId = darkEvangelism->GetId();
                m_cooldown = GetSpellInfo()->Effects[EFFECT_2].BasePoints * IN_MILLISECONDS;
            }

            return true;
        }

        void HandleScript(SpellEffIndex)
        {
            Player * const caster = GetCaster()->ToPlayer();

            caster->CastCustomSpell(caster, SPELL_MANA_RESTORE, &m_mana_bp, NULL, NULL, true);
            caster->CastCustomSpell(caster, m_archangelTriggerId, &m_arch_bp, &m_arch_bp, NULL, true);

            caster->AddSpellCooldown(SPELL_ARCHANGEL, 0, m_cooldown);

            WorldPacket data(SMSG_SPELL_COOLDOWN, 8+1+4+4);
            data << caster->GetGUID() << uint8(0) << uint32(SPELL_ARCHANGEL) << m_cooldown;
            caster->SendDirectMessage(&data);

            caster->RemoveAurasDueToSpell(m_evangelismTriggerId);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_pri_archangel()
        : SpellScriptLoader("spell_pri_archangel")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 14523, 81749 - Atonement
class spell_pri_atonement : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ATONEMENT_PROC = 94472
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

            int32 const damage = eventInfo.GetDamageInfo()->GetDamage();
            int32 bp = damage * aurEff->GetAmount() / 100.0f + 0.5f - caster->getLevel();
            caster->CastCustomSpell(target, ATONEMENT_PROC, &bp, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_atonement()
        : SpellScriptLoader("spell_pri_atonement")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 94472 - Atonement (procced)
class spell_pri_atonement_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        static bool removePredicate(WorldObject const *obj)
        {
            return !obj->isType(TYPEMASK_UNIT);
        }

        static bool sortPredicate(WorldObject const *a, WorldObject const *b)
        {
            return Trinity::HealthPctOrderPred()(static_cast<Unit const *>(a),
                                                 static_cast<Unit const *>(b));
        }

        void FilterTargets(WorldObjectList &targets)
        {
            if (targets.empty())
                return;

            targets.remove_if(removePredicate);
            targets.sort(sortPredicate);

            WorldObject * const injured = targets.front();
            targets.clear();
            targets.push_back(injured);
        }

        void ChangeHeal(SpellEffIndex)
        {
            if (GetCaster() == GetHitUnit())
                SetHitHeal(GetHitHeal() / 2);
        }

        void Register()
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ALLY);
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeHeal, EFFECT_0, SPELL_EFFECT_HEAL);
        }
    };

public:
    spell_pri_atonement_proc()
        : SpellScriptLoader("spell_pri_atonement_proc")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// -64127 - Body and Soul
class spell_pri_body_and_soul : public SpellScriptLoader
{
    public:
        spell_pri_body_and_soul() : SpellScriptLoader("spell_pri_body_and_soul") { }

        class spell_pri_body_and_soul_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_body_and_soul_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_CURE_DISEASE) ||
                    !sSpellMgr->GetSpellInfo(SPELL_PRIEST_BODY_AND_SOUL_DISPEL))
                    return false;
                return true;
            }

            void HandleEffectSpeedProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                // Proc only with Power Word: Shield or Leap of Faith
                if (!(eventInfo.GetDamageInfo()->GetSpellInfo()->SpellFamilyFlags[0] & 0x1 || eventInfo.GetDamageInfo()->GetSpellInfo()->SpellFamilyFlags[2] & 0x80000))
                    return;

                GetTarget()->CastCustomSpell(SPELL_PRIEST_BODY_AND_SOUL_SPEED, SPELLVALUE_BASE_POINT0, aurEff->GetAmount(), eventInfo.GetProcTarget(), true, NULL, aurEff);
            }

            void HandleEffectDispelProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                // Proc only with Cure Disease
                if (eventInfo.GetDamageInfo()->GetSpellInfo()->Id != SPELL_PRIEST_CURE_DISEASE || eventInfo.GetProcTarget() != GetTarget())
                    return;

                if (roll_chance_i(aurEff->GetAmount()))
                    GetTarget()->CastSpell(eventInfo.GetProcTarget(), SPELL_PRIEST_BODY_AND_SOUL_DISPEL, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_pri_body_and_soul_AuraScript::HandleEffectSpeedProc, EFFECT_0, SPELL_AURA_DUMMY);
                OnEffectProc += AuraEffectProcFn(spell_pri_body_and_soul_AuraScript::HandleEffectDispelProc, EFFECT_1, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_body_and_soul_AuraScript();
        }
};

// 81585 - Chakra: Serenity
class spell_pri_chakra_serenity : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_RENEW = 139
        };

        void HandleScript(SpellEffIndex)
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (!caster || !target)
                return;

            if (Aura * const aur = target->GetAura(SPELL_RENEW, caster->GetGUID()))
                aur->RefreshDuration();
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_pri_chakra_serenity()
        : SpellScriptLoader("spell_pri_chakra_serenity")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 527 - Dispel magic
class spell_pri_dispel_magic : public SpellScriptLoader
{
public:
    spell_pri_dispel_magic() : SpellScriptLoader("spell_pri_dispel_magic") { }

    class spell_pri_dispel_magic_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_pri_dispel_magic_SpellScript);

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_ABSOLUTION))
                return false;
            if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_GLYPH_OF_DISPEL_MAGIC_HEAL))
                return false;
            if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_GLYPH_OF_DISPEL_MAGIC))
                return false;
            return true;
        }

        SpellCastResult CheckCast()
        {
            Unit* caster = GetCaster();
            Unit* target = GetExplTargetUnit();

            if (!target || (!caster->HasAura(SPELL_PRIEST_ABSOLUTION) && caster != target && target->IsFriendlyTo(caster)))
                return SPELL_FAILED_BAD_TARGETS;
            return SPELL_CAST_OK;
        }

        void AfterEffectHit(SpellEffIndex /*effIndex*/)
        {
            if (GetHitUnit()->IsFriendlyTo(GetCaster()))
                GetCaster()->CastSpell(GetHitUnit(), SPELL_PRIEST_DISPEL_MAGIC_FRIENDLY, true);
            else
                GetCaster()->CastSpell(GetHitUnit(), SPELL_PRIEST_DISPEL_MAGIC_HOSTILE, true);
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_pri_dispel_magic_SpellScript::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_pri_dispel_magic_SpellScript::AfterEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_pri_dispel_magic_SpellScript();
    }
};

// -47509 - Divine Aegis
class spell_pri_divine_aegis : public SpellScriptLoader
{
    public:
        spell_pri_divine_aegis() : SpellScriptLoader("spell_pri_divine_aegis") { }

        class spell_pri_divine_aegis_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_divine_aegis_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_DIVINE_AEGIS))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                return eventInfo.GetProcTarget();
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                if (!eventInfo.GetActor() || !eventInfo.GetSpellInfo() || (eventInfo.GetSpellInfo()->Id != 596 && eventInfo.GetHitMask() & PROC_EX_NORMAL_HIT))
                    return;

                int32 absorb = CalculatePct(int32(eventInfo.GetHealInfo()->GetHeal()), aurEff->GetAmount());

                // Mastery must be handled here to prevent double absorb bonus
                if (AuraEffect const * const eff = GetTarget()->GetAuraEffect(SPELL_PRIEST_SHIELD_DISCIPLINE, EFFECT_0))
                    absorb *= (eff->GetAmount() + 100.0f) / 100.0f;

                // Multiple effects stack, so let's try to find this aura.
                if (AuraEffect const* aegis = eventInfo.GetProcTarget()->GetAuraEffect(SPELL_PRIEST_DIVINE_AEGIS, EFFECT_0, eventInfo.GetActor()->GetGUID()))
                    absorb += aegis->GetAmount();

                absorb = std::min<int32>(absorb, eventInfo.GetActor()->CountPctFromMaxHealth(40));

                GetTarget()->CastCustomSpell(SPELL_PRIEST_DIVINE_AEGIS, SPELLVALUE_BASE_POINT0, absorb, eventInfo.GetProcTarget(), true, NULL, aurEff, eventInfo.GetActor()->GetGUID());
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_pri_divine_aegis_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_pri_divine_aegis_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pri_divine_aegis_AuraScript();
        }
};

// 77485 - Echo of Light
class spell_pri_echo_of_light : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ECHO_OF_LIGHT_PROC = 77489
        };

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

            SpellInfo const * const spell = sSpellMgr->GetSpellInfo(ECHO_OF_LIGHT_PROC);

            // Total damage must be converted to per tick damage
            int32 bp0 = eventInfo.GetHealInfo()->GetHeal() * aurEff->GetAmount() / 100.0f;
            bp0 /= spell->GetMaxDuration() / spell->Effects[EFFECT_0].Amplitude;
            bp0 += target->GetRemainingPeriodicAmount(caster->GetGUID(), spell->Id, SPELL_AURA_PERIODIC_HEAL);

            caster->CastCustomSpell(target, spell->Id, &bp0, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_echo_of_light()
        : SpellScriptLoader("spell_pri_echo_of_light")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 81659, 81662 - Evangelism
class spell_pri_evangelism : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            MIND_FLAY = 15407,
            DARK_EVANGELISM_PROC_R1 = 87117,
            EVANGELISM_PROC_R1 = 81660
        };

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            // Don't proc from Holy Fire periodic
            if (eventInfo.GetSpellInfo()->Id != MIND_FLAY && (eventInfo.GetTypeMask() & PROC_FLAG_DONE_PERIODIC))
                return;

            uint32 spellId = (eventInfo.GetSpellInfo()->Id == MIND_FLAY)
                    ? DARK_EVANGELISM_PROC_R1
                    : EVANGELISM_PROC_R1;
            spellId = sSpellMgr->GetSpellWithRank(spellId, aurEff->GetSpellInfo()->GetRank());

            Unit* const caster = eventInfo.GetActor();
            caster->CastSpell(caster, spellId, true);
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_evangelism()
        : SpellScriptLoader("spell_pri_evangelism")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// -81660 - Evangelism (procced)
class spell_pri_evangelism_proc : public SpellScriptLoader
{
    uint32 const m_otherEvangelismSpell;

    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            ARCHANGEL_ENABLER = 87154
        };

        uint32 const m_otherEvangelismSpell;

    public:
        script_impl(uint32 otherEvangelismSpell)
            : m_otherEvangelismSpell(otherEvangelismSpell)
        { }

    private:
        void HandleEffectApply(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            if (Aura * const aur = target->GetAura(ARCHANGEL_ENABLER))
                aur->RefreshDuration();
            else
                target->CastSpell(target, ARCHANGEL_ENABLER, true);

            if (AuraEffect const * const eff = target->GetAuraEffectOfRankedSpell(m_otherEvangelismSpell, EFFECT_0))
                target->RemoveAurasDueToSpell(eff->GetId());
        }

        void HandleEffectRemove(AuraEffect const *, AuraEffectHandleModes)
        {
            Unit* const target = GetTarget();
            if (!target->GetAuraEffectOfRankedSpell(m_otherEvangelismSpell, EFFECT_0))
                target->RemoveAura(ARCHANGEL_ENABLER);
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            OnEffectRemove += AuraEffectRemoveFn(script_impl::HandleEffectRemove, EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_pri_evangelism_proc(char const *name, uint32 otherEvangelismSpell)
        : SpellScriptLoader(name)
        , m_otherEvangelismSpell(otherEvangelismSpell)
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl(m_otherEvangelismSpell);
    }
};

// 55680 - Glyph of Prayer of Healing
class spell_pri_glyph_of_prayer_of_healing : public SpellScriptLoader
{
    public:
        spell_pri_glyph_of_prayer_of_healing() : SpellScriptLoader("spell_pri_glyph_of_prayer_of_healing") { }

        class spell_pri_glyph_of_prayer_of_healing_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_glyph_of_prayer_of_healing_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_GLYPH_OF_PRAYER_OF_HEALING_HEAL))
                    return false;
                return true;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();

                SpellInfo const* triggeredSpellInfo = sSpellMgr->GetSpellInfo(SPELL_PRIEST_GLYPH_OF_PRAYER_OF_HEALING_HEAL);
                int32 heal = int32(CalculatePct(int32(eventInfo.GetHealInfo()->GetHeal()), aurEff->GetAmount()) / triggeredSpellInfo->GetMaxTicks());
                GetTarget()->CastCustomSpell(SPELL_PRIEST_GLYPH_OF_PRAYER_OF_HEALING_HEAL, SPELLVALUE_BASE_POINT0, heal, eventInfo.GetProcTarget(), true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_pri_glyph_of_prayer_of_healing_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_glyph_of_prayer_of_healing_AuraScript();
        }
};

// 47788 - Guardian Spirit
class spell_pri_guardian_spirit : public SpellScriptLoader
{
    public:
        spell_pri_guardian_spirit() : SpellScriptLoader("spell_pri_guardian_spirit") { }

        class spell_pri_guardian_spirit_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_guardian_spirit_AuraScript);

            uint32 healPct;

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_GUARDIAN_SPIRIT_HEAL))
                    return false;
                return true;
            }

            bool Load()
            {
                healPct = GetSpellInfo()->Effects[EFFECT_1].CalcValue();
                return true;
            }

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32 & amount, bool & /*canBeRecalculated*/)
            {
                // Set absorbtion amount to unlimited
                amount = -1;
            }

            void Absorb(AuraEffect* /*aurEff*/, DamageInfo & dmgInfo, uint32& absorbAmount)
            {
                Unit* target = GetTarget();
                if (dmgInfo.GetDamage() < target->GetHealth())
                    return;

                int32 healAmount = int32(target->CountPctFromMaxHealth(healPct));
                // remove the aura now, we don't want 40% healing bonus
                Remove(AURA_REMOVE_BY_ENEMY_SPELL);
                target->CastCustomSpell(target, SPELL_PRIEST_GUARDIAN_SPIRIT_HEAL, &healAmount, NULL, NULL, true);
                absorbAmount = dmgInfo.GetDamage();
            }

            void Register()
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_pri_guardian_spirit_AuraScript::CalculateAmount, EFFECT_1, SPELL_AURA_SCHOOL_ABSORB);
                OnEffectAbsorb += AuraEffectAbsorbFn(spell_pri_guardian_spirit_AuraScript::Absorb, EFFECT_1);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pri_guardian_spirit_AuraScript();
        }
};

// 88685 - Holy Word: Sanctuary
class spell_pri_holy_word_sanctuary : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum { TRIGGERED_HEAL = 88686 };

        Position m_center;

        bool Load()
        {
            WorldObject  * const owner = GetOwner();
            if (!owner || owner->GetTypeId() == TYPEID_DYNAMICOBJECT)
                return false;

            DynamicObject const * const obj = owner->ToUnit()->GetDynObject(GetId());
            if (!obj)
                return false;

            obj->GetPosition(&m_center);
            return true;
        }

        void HandlePeriodic(AuraEffect const *)
        {
            PreventDefaultAction();
            if (Unit* const caster = GetCaster())
                caster->CastSpell(m_center, TRIGGERED_HEAL, true);
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(script_impl::HandlePeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
        }
    };

public:
    spell_pri_holy_word_sanctuary()
        : SpellScriptLoader("spell_pri_holy_word_sanctuary")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 596, 2060, 2061, 32546 - Spells to remove Inner Focus
class spell_pri_inner_focus_remove : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            INNER_FOCUS = 89485
        };

        void HandleAfterHit()
        {
            GetCaster()->RemoveAurasDueToSpell(INNER_FOCUS);
        }

        void Register()
        {
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_pri_inner_focus_remove()
        : SpellScriptLoader("spell_pri_inner_focus_remove")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// -14747 - Inner Sanctum
class spell_pri_inner_sanctum : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SPELL_WARDING = 91724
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

            int32 bp = -aurEff->GetAmount();
            caster->CastCustomSpell(target, SPELL_WARDING, &bp, NULL, NULL, true);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_inner_sanctum()
        : SpellScriptLoader("spell_pri_inner_sanctum")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 92833 - Leap of Faith
class spell_pri_leap_of_faith_effect_trigger : public SpellScriptLoader
{
    public:
        spell_pri_leap_of_faith_effect_trigger() : SpellScriptLoader("spell_pri_leap_of_faith_effect_trigger") { }

        class spell_pri_leap_of_faith_effect_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_leap_of_faith_effect_trigger_SpellScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_LEAP_OF_FAITH_EFFECT))
                    return false;
                return true;
            }

            void HandleEffectDummy(SpellEffIndex /*effIndex*/)
            {
                Position destPos;
                GetHitDest()->GetPosition(&destPos);

                SpellCastTargets targets;
                targets.SetDst(destPos);
                targets.SetUnitTarget(GetCaster());
                GetHitUnit()->CastSpell(targets, sSpellMgr->GetSpellInfo(GetEffectValue()), NULL);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_pri_leap_of_faith_effect_trigger_SpellScript::HandleEffectDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_pri_leap_of_faith_effect_trigger_SpellScript();
        }
};

// 8129 - Mana Burn
class spell_pri_mana_burn : public SpellScriptLoader
{
    public:
        spell_pri_mana_burn() : SpellScriptLoader("spell_pri_mana_burn") { }

        class spell_pri_mana_burn_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_mana_burn_SpellScript);

            void HandleAfterHit()
            {
                if (Unit* unitTarget = GetHitUnit())
                    unitTarget->RemoveAurasWithMechanic((1 << MECHANIC_FEAR) | (1 << MECHANIC_POLYMORPH));
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_pri_mana_burn_SpellScript::HandleAfterHit);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pri_mana_burn_SpellScript;
        }
};

// 28305 - Mana Leech (Passive) (Priest Pet Aura)
class spell_pri_mana_leech : public SpellScriptLoader
{
    public:
        spell_pri_mana_leech() : SpellScriptLoader("spell_pri_mana_leech") { }

        class spell_pri_mana_leech_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_mana_leech_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_MANA_LEECH_PROC))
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
                _procTarget = GetTarget()->GetOwner();
                return _procTarget;
            }

            void HandleProc(AuraEffect const* aurEff, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell(_procTarget, SPELL_PRIEST_MANA_LEECH_PROC, true, NULL, aurEff);
            }

            void Register()
            {
                DoCheckProc += AuraCheckProcFn(spell_pri_mana_leech_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_pri_mana_leech_AuraScript::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }

        private:
            Unit* _procTarget;
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pri_mana_leech_AuraScript();
        }
};

// 88994, 88995 - Masochism
class spell_pri_masochism : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SHADOW_WORD_DEATH = 32409
        };

        void HandleProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            if (spell && spell->Id == SHADOW_WORD_DEATH)
                return;

            Unit const * const caster = GetTarget();
            int32 const pct = aurEff->GetSpellInfo()->Effects[EFFECT_1].BasePoints;
            uint32 const health = caster->CountPctFromMaxHealth(pct);

            DamageInfo const * const dmgInfo = eventInfo.GetDamageInfo();
            if (health > dmgInfo->GetAbsorb() + dmgInfo->GetDamage())
                PreventDefaultAction();
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL_WITH_VALUE);
        }
    };

public:
    spell_pri_masochism()
        : SpellScriptLoader("spell_pri_masochism")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 49821 - Mind Sear
class spell_pri_mind_sear : public SpellScriptLoader
{
    public:
        spell_pri_mind_sear() : SpellScriptLoader("spell_pri_mind_sear") { }

        class spell_pri_mind_sear_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_mind_sear_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove_if(Trinity::ObjectGUIDCheck(GetCaster()->GetGuidValue(UNIT_FIELD_CHANNEL_OBJECT)));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pri_mind_sear_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pri_mind_sear_SpellScript();
        }
};

// 87178 - Mind Spike
class spell_pri_mind_spike : public SpellScriptLoader
{
public:
    spell_pri_mind_spike() : SpellScriptLoader("spell_pri_mind_spike") { }

    class spell_pri_mind_spike_AuraScript : public AuraScript
    {
        PrepareAuraScript(spell_pri_mind_spike_AuraScript);

        bool Load()
        {
            return GetCaster() && GetCaster()->GetTypeId() == TYPEID_PLAYER;
        }

        void HandleApplyEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* target = GetTarget();
            Unit* caster = GetCaster();

            if (!target || !caster)
                return;

            target->RemoveAurasByTypeAndSchool(SPELL_AURA_PERIODIC_DAMAGE, SPELL_SCHOOL_MASK_SHADOW, caster->GetGUID());
            target->RemoveAurasByTypeAndSchool(SPELL_AURA_PERIODIC_DAMAGE_PERCENT, SPELL_SCHOOL_MASK_SHADOW, caster->GetGUID());
            target->RemoveAurasByTypeAndSchool(SPELL_AURA_PERIODIC_LEECH, SPELL_SCHOOL_MASK_SHADOW, caster->GetGUID());
        }

        void Register()
        {
            OnEffectApply += AuraEffectApplyFn(spell_pri_mind_spike_AuraScript::HandleApplyEffect, EFFECT_0, SPELL_AURA_MOD_CRIT_CHANCE_FOR_CASTER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new spell_pri_mind_spike_AuraScript();
    }
};

// 47948 - Pain and Suffering (Proc)
class spell_pri_pain_and_suffering_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SHADOW_WORD_PAIN = 589
        };

        void HandleEffectScriptEffect(SpellEffIndex)
        {
            if (Unit* const target = GetHitUnit())
                if (Aura * const aur = target->GetAura(SHADOW_WORD_PAIN, GetCaster()->GetGUID()))
                {
                    aur->RefreshDuration();
                    aur->RecalculateAmountOfEffects();
                }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleEffectScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_pri_pain_and_suffering_proc()
        : SpellScriptLoader("spell_pri_pain_and_suffering_proc")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 47540 - Penance
class spell_pri_penance : public SpellScriptLoader
{
    public:
        spell_pri_penance() : SpellScriptLoader("spell_pri_penance") { }

        class spell_pri_penance_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_penance_SpellScript);

            bool Load()
            {
                return GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            bool Validate(SpellInfo const* spellInfo)
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_PENANCE_R1))
                    return false;
                // can't use other spell than this penance due to spell_ranks dependency
                if (sSpellMgr->GetFirstSpellInChain(SPELL_PRIEST_PENANCE_R1) != sSpellMgr->GetFirstSpellInChain(spellInfo->Id))
                    return false;

                uint8 rank = sSpellMgr->GetSpellRank(spellInfo->Id);
                if (!sSpellMgr->GetSpellWithRank(SPELL_PRIEST_PENANCE_R1_DAMAGE, rank, true))
                    return false;
                if (!sSpellMgr->GetSpellWithRank(SPELL_PRIEST_PENANCE_R1_HEAL, rank, true))
                    return false;

                return true;
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                if (Unit* unitTarget = GetHitUnit())
                {
                    if (!unitTarget->IsAlive())
                        return;

                    uint8 rank = sSpellMgr->GetSpellRank(GetSpellInfo()->Id);

                    if (caster->IsFriendlyTo(unitTarget))
                    {
                        caster->CastSpell(unitTarget, sSpellMgr->GetSpellWithRank(SPELL_PRIEST_PENANCE_R1_HEAL, rank), false, 0);
                        // Item - Priest T11 Healer 4P Bonus
                        if (caster->HasAura(89911))
                            caster->CastSpell(caster, 89913, true);
                    }
                    else
                        caster->CastSpell(unitTarget, sSpellMgr->GetSpellWithRank(SPELL_PRIEST_PENANCE_R1_DAMAGE, rank), false, 0);
                }
            }

            SpellCastResult CheckCast()
            {
                Player* caster = GetCaster()->ToPlayer();
                if (Unit* target = GetExplTargetUnit())
                    if (!caster->IsFriendlyTo(target) && !caster->IsValidAttackTarget(target))
                        return SPELL_FAILED_BAD_TARGETS;
                return SPELL_CAST_OK;
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_pri_penance_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
                OnCheckCast += SpellCheckCastFn(spell_pri_penance_SpellScript::CheckCast);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pri_penance_SpellScript;
        }
};

// -47569 - Phantasm
class spell_pri_phantasm : public SpellScriptLoader
{
    public:
        spell_pri_phantasm() : SpellScriptLoader("spell_pri_phantasm") { }

        class spell_pri_phantasm_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_phantasm_AuraScript);

            void HandleEffectProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                GetTarget()->RemoveMovementImpairingAuras();
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(spell_pri_phantasm_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_phantasm_AuraScript();
        }
};

// 81781 - Power Word: Barrier
class spell_pri_power_word_barrier : public SpellScriptLoader
{
    public:
        spell_pri_power_word_barrier() : SpellScriptLoader("spell_priest_power_word_barrier") { }

        class spell_pri_power_word_barrier_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_power_word_barrier_AuraScript);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                Unit const * const caster = GetCaster();
                {
                    if (caster && caster->GetOwner() && !caster->GetOwner()->HasAura(55689))
                        PreventDefaultAction();
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_pri_power_word_barrier_AuraScript::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }

        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pri_power_word_barrier_AuraScript();
        }
};

// -17 - Power Word: Shield
class spell_pri_power_word_shield : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            IMPROVED_PWS_R1             = 14748,
            REFLECTIVE_SHIELD_R1        = 33201,
            REFLECTIVE_SHIELD_TRIGGERED = 33619,
            TWIN_DISCIPLINES_R1         = 47586,
            SPIRITUAL_HEALING           = 87336,
            GLYPH_OF_PWS                = 55672,
            GLYPH_OF_PWS_HEAL           = 56160,
            HOLY_WALK                   = 33333,
            HOLY_WALK_BONUS             = 96219,
            RAPTURE_TALENT              = 47535,
            RAPTURE_ENERGIZE            = 47755,
            RAPTURE_MARKER              = 63853,
        };

        bool Validate(SpellInfo const* /*spellInfo*/)
        {
            return sSpellMgr->GetSpellInfo(REFLECTIVE_SHIELD_TRIGGERED)
                    && sSpellMgr->GetSpellInfo(REFLECTIVE_SHIELD_R1);
        }

        void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* const caster = GetCaster();
            if (!caster)
                return;

            // Glyph of Power Word: Shield
            if (AuraEffect const * const glyph = caster->GetAuraEffect(GLYPH_OF_PWS, EFFECT_0))
            {
                // instantly heal m_amount% of the absorb-value
                int32 const heal = CalculatePct(GetEffect(EFFECT_0)->GetAmount(), glyph->GetAmount());
                caster->CastCustomSpell(GetUnitOwner(), GLYPH_OF_PWS_HEAL, &heal, NULL, NULL, true, NULL, GetEffect(EFFECT_0));
            }
            // Holy Walk
            if (caster->HasAura(HOLY_WALK) && caster == GetTarget())
                caster->CastSpell(caster, HOLY_WALK_BONUS, true);
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &canBeRecalculated)
        {
            canBeRecalculated = false;

            Unit* caster = GetCaster();
            if (!caster)
                return;

            // +87% from sp bonus
            amount += 0.87f * caster->SpellBaseHealingBonusDone(GetSpellInfo()->GetSchoolMask());

            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(IMPROVED_PWS_R1, EFFECT_0))
                amount *= (eff->GetAmount() + 100.0f) / 100.0f;
            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(TWIN_DISCIPLINES_R1, EFFECT_0))
                amount *= (eff->GetAmount() + 100.0f) / 100.0f;
            if (AuraEffect const * const eff = caster->GetAuraEffect(SPIRITUAL_HEALING, EFFECT_0))
                amount *= (eff->GetAmount() + 100.0f) / 100.0f;

            // Priest T13 Healer 4P Bonus - chance to increase absorb by 100%
            if (AuraEffect const * const eff = caster->GetAuraEffect(105832, EFFECT_0))
                if (roll_chance_i(eff->GetAmount()))
                    amount *= 2;
        }

        void ReflectDamage(AuraEffect *aurEff, DamageInfo &dmgInfo, uint32& absorbAmount)
        {
            Unit* const target = GetTarget();
            if (dmgInfo.GetAttacker() == target)
                return;

            Unit* const caster = GetCaster();
            if (!caster)
                return;

            if (AuraEffect const * const talentAurEff = caster->GetAuraEffectOfRankedSpell(REFLECTIVE_SHIELD_R1, EFFECT_0))
            {
                int32 bp = CalculatePct(absorbAmount, talentAurEff->GetAmount());
                target->CastCustomSpell(dmgInfo.GetAttacker(), REFLECTIVE_SHIELD_TRIGGERED, &bp, NULL, NULL, true, NULL, aurEff);
            }
        }

        void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Unit* const caster = GetCaster();
            if (caster && GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
            {
                // Rapture
                if (AuraEffect const * const raptureEff = caster->GetAuraEffectOfRankedSpell(RAPTURE_TALENT, EFFECT_0))
                {
                    if (!caster->HasAura(RAPTURE_MARKER))
                    {
                        int32 basepoints0 = CalculatePct(caster->GetMaxPower(POWER_MANA), raptureEff->GetAmount());
                        // Priest T13 Healer 4P Bonus - Increase mana granted from Rapture by 100%
                        if (AuraEffect const * const eff = caster->GetAuraEffect(105832, EFFECT_1))
                            AddPct(basepoints0, eff->GetAmount());

                        caster->CastCustomSpell(caster, RAPTURE_ENERGIZE, &basepoints0, NULL, NULL, true);
                        caster->CastSpell(caster, RAPTURE_MARKER, true);
                    }
                }
            }
        }

        void Register()
        {
            AfterEffectApply += AuraEffectApplyFn(script_impl::HandleApply, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
            AfterEffectAbsorb += AuraEffectAbsorbFn(script_impl::ReflectDamage, EFFECT_0);
            AfterEffectRemove += AuraEffectRemoveFn(script_impl::AfterRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
        }
    };

public:
    spell_pri_power_word_shield()
        : SpellScriptLoader("spell_pri_power_word_shield")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl();
    }
};

// 8122 - Psychic Scream
class spell_pri_psychic_scream : public SpellScriptLoader
{
    public:
        spell_pri_psychic_scream() : SpellScriptLoader("spell_priest_psychic_scream") { }

        class spell_pri_psychic_scream_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_psychic_scream_AuraScript);

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit const * const caster = GetCaster();
                {
                    if (caster && !caster->HasAura(55676))
                        PreventDefaultAction();
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_pri_psychic_scream_AuraScript::HandleApply, EFFECT_2, SPELL_AURA_MOD_ROOT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }

        };

        AuraScript* GetAuraScript() const
        {
            return new spell_pri_psychic_scream_AuraScript();
        }
};

// 33110 - Prayer of Mending Heal
class spell_pri_prayer_of_mending_heal : public SpellScriptLoader
{
    public:
        spell_pri_prayer_of_mending_heal() : SpellScriptLoader("spell_pri_prayer_of_mending_heal") { }

        class spell_pri_prayer_of_mending_heal_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_prayer_of_mending_heal_SpellScript);

            void HandleHeal(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetOriginalCaster())
                {
                    if (AuraEffect* aurEff = caster->GetAuraEffect(SPELL_PRIEST_T9_HEALING_2P, EFFECT_0))
                    {
                        int32 heal = GetHitHeal();
                        AddPct(heal, aurEff->GetAmount());
                        SetHitHeal(heal);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_pri_prayer_of_mending_heal_SpellScript::HandleHeal, EFFECT_0, SPELL_EFFECT_HEAL);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_pri_prayer_of_mending_heal_SpellScript();
        }
};

// 139 - Renew
class spell_pri_renew : public SpellScriptLoader
{
    public:
        spell_pri_renew() : SpellScriptLoader("spell_pri_renew") { }

        class spell_pri_renew_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_renew_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_DIVINE_TOUCH))
                    return false;
                return true;
            }

            bool Load() override
            {
                return GetCaster() && GetCaster()->GetTypeId() == TYPEID_PLAYER;
            }

            void HandleApplyEffect(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                {
                    // Divine Touch
                    if (AuraEffect const* empoweredRenewAurEff = caster->GetDummyAuraEffect(SPELLFAMILY_PRIEST, PRIEST_ICON_ID_DIVINE_TOUCH_TALENT, EFFECT_0))
                    {
                        uint32 heal = caster->SpellHealingBonusDone(GetTarget(), GetSpellInfo(), aurEff->GetEffIndex(), aurEff->GetAmount(), DOT);
                        heal = GetTarget()->SpellHealingBonusTaken(caster, GetSpellInfo(), aurEff->GetEffIndex(), heal, DOT);
                        int32 basepoints0 = CalculatePct(int32(heal) * aurEff->GetTotalTicks(), empoweredRenewAurEff->GetAmount());
                        caster->CastCustomSpell(GetTarget(), SPELL_PRIEST_DIVINE_TOUCH, &basepoints0, NULL, NULL, true, NULL, aurEff);
                    }
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(spell_pri_renew_AuraScript::HandleApplyEffect, EFFECT_0, SPELL_AURA_PERIODIC_HEAL, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_renew_AuraScript();
        }
};

// -63730 - Serendipity
class spell_pri_serendipity : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            BINDING_HEAL = 32546
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            SpellInfo const * const spell = eventInfo.GetSpellInfo();
            Unit const * const caster = eventInfo.GetActor();
            Unit const * const target = eventInfo.GetActionTarget();

            return !(spell->Id == BINDING_HEAL && caster == target);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
        }
    };

public:
    spell_pri_serendipity()
        : SpellScriptLoader("spell_pri_serendipity")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 77487 - Shadow Orb
class spell_pri_shadow_orb : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SHADOW_ORB_POWER = 77486,
            SHADOW_ORBS = 95740,
            EMPOWERED_SHADOW = 95799
        };

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Unit* const caster = eventInfo.GetActor();

            AuraEffect const * const orbPower = caster->GetAuraEffect(SHADOW_ORB_POWER, EFFECT_0);
            if (!orbPower)
                return;

            SpellInfo const * const orbTalent = sSpellMgr->GetSpellInfo(SHADOW_ORBS);
            int32 const bp0 = orbTalent->Effects[EFFECT_1].BasePoints + orbPower->GetAmount();
            caster->CastCustomSpell(caster, EMPOWERED_SHADOW, &bp0, &bp0, NULL, true);

            caster->RemoveAurasDueToSpell(aurEff->GetId());
        }

        void Register()
        {
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_shadow_orb()
        : SpellScriptLoader("spell_pri_shadow_orb")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 8092, 73510 - Shadow Orb (bonus)
class spell_pri_shadow_orb_benefit : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SHADOW_ORB_POWER = 77486,
            SHADOW_ORB = 77487,
            SHADOW_ORBS = 95740
        };

        void ChangeDamage(SpellEffIndex)
        {
            Unit const * const caster = GetCaster();
            if (!caster)
                return;

            Aura const * const orb = caster->GetAura(SHADOW_ORB);
            AuraEffect const * const orbPower = caster->GetAuraEffect(SHADOW_ORB_POWER, EFFECT_0);
            if (!orb || !orbPower)
                return;

            SpellInfo const * const orbTalent = sSpellMgr->GetSpellInfo(SHADOW_ORBS);
            int32 const pctBonus = orbTalent->Effects[EFFECT_1].BasePoints + orbPower->GetAmount();

            int32 damage = GetHitDamage();
            damage *= (pctBonus * orb->GetStackAmount() + 100.0f) / 100.0f;
            SetHitDamage(damage);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::ChangeDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };

public:
    spell_pri_shadow_orb_benefit()
        : SpellScriptLoader("spell_pri_shadow_orb_benefit")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 32379 - Shadow Word Death
class spell_pri_shadow_word_death : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_SHADOW_WORD_DEATH                 = 32379,
            SPELL_GLYPH_OF_SHADOW_WORD_DEATH        = 55682,
            SPELL_GLYPH_OF_SHADOW_WORD_DEATH_MARKER = 95652,
            SPELL_BACKFIRE_DAMAGE                   = 32409,
            SPELL_MIND_MELT_R1                      = 14910,
            SPELL_PAIN_AND_SUFFERING_R1             = 47580
        };

        bool m_damageIncreased;

    public:
        script_impl()
            : m_damageIncreased(false)
        { }

    private:
        void HandleBeforeHit()
        {
            Unit const * const caster = GetCaster();
            Unit const * const target = GetHitUnit();
            if (!caster || !target)
                return;

            if (target->HealthBelowPct(25))
            {
                m_damageIncreased = true;
                AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(SPELL_MIND_MELT_R1, EFFECT_0);
                float const mindMeltMod = eff ? (eff->GetAmount() + 100.0f) / 100.0f : 1.0f;
                SetHitDamage(GetHitDamage() * 3.0f * mindMeltMod);
            }
        }

        void HandleAfterHit()
        {
            Unit* const caster = GetCaster();
            Unit* const target = GetHitUnit();
            if (!caster || !target || !target->IsAlive())
                return;

            int32 backfireDamage = GetTrueDamage();
            if (AuraEffect const * const eff = caster->GetAuraEffectOfRankedSpell(SPELL_PAIN_AND_SUFFERING_R1, EFFECT_1))
                backfireDamage *= (eff->GetAmount() + 100.0f) / 100.0f;

            // Priest T13 Shadow 2P Bonus
            if (AuraEffect const * const eff = caster->GetAuraEffect(105843, EFFECT_1))
                backfireDamage -= CalculatePct(backfireDamage, eff->GetAmount());

            caster->CastCustomSpell(caster, SPELL_BACKFIRE_DAMAGE, &backfireDamage, NULL, NULL, true);

            if (m_damageIncreased
                    && caster->HasAura(SPELL_GLYPH_OF_SHADOW_WORD_DEATH)
                    && !caster->HasAura(SPELL_GLYPH_OF_SHADOW_WORD_DEATH_MARKER))
            {
                caster->ToPlayer()->RemoveSpellCooldown(SPELL_SHADOW_WORD_DEATH, true);
                caster->CastSpell(caster, SPELL_GLYPH_OF_SHADOW_WORD_DEATH_MARKER, true);
            }
        }

        void Register()
        {
            BeforeHit += SpellHitFn(script_impl::HandleBeforeHit);
            AfterHit += SpellHitFn(script_impl::HandleAfterHit);
        }
    };

public:
    spell_pri_shadow_word_death()
        : SpellScriptLoader("spell_pri_shadow_word_death")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 15473 - Shadowform
class spell_pri_shadowform : public SpellScriptLoader
{
    public:
        spell_pri_shadowform() : SpellScriptLoader("spell_pri_shadowform") { }

        class spell_pri_shadowform_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_shadowform_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_SHADOWFORM_VISUAL_WITHOUT_GLYPH) ||
                    !sSpellMgr->GetSpellInfo(SPELL_PRIEST_SHADOWFORM_VISUAL_WITH_GLYPH))
                    return false;
                return true;
            }

            void HandleEffectApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->CastSpell(GetTarget(), GetTarget()->HasAura(SPELL_PRIEST_GLYPH_OF_SHADOW) ? SPELL_PRIEST_SHADOWFORM_VISUAL_WITH_GLYPH : SPELL_PRIEST_SHADOWFORM_VISUAL_WITHOUT_GLYPH, true);
            }

            void HandleEffectRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->RemoveAurasDueToSpell(SPELL_PRIEST_SHADOWFORM_VISUAL_WITHOUT_GLYPH);
                GetTarget()->RemoveAurasDueToSpell(SPELL_PRIEST_SHADOWFORM_VISUAL_WITH_GLYPH);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(spell_pri_shadowform_AuraScript::HandleEffectApply, EFFECT_0, SPELL_AURA_MOD_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
                AfterEffectRemove += AuraEffectRemoveFn(spell_pri_shadowform_AuraScript::HandleEffectRemove, EFFECT_0, SPELL_AURA_MOD_SHAPESHIFT, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_shadowform_AuraScript();
        }
};

// 17 - Shield Discipline (Mastery)
class spell_pri_shield_discipline : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        bool Load()
        {
            Unit const * const caster = GetCaster();
            return caster && caster->HasAura(SPELL_PRIEST_SHIELD_DISCIPLINE);
        }

        void CalculateAmount(AuraEffect const *, int32 &amount, bool &)
        {
            if (AuraEffect const * const eff = GetCaster()->GetAuraEffect(SPELL_PRIEST_SHIELD_DISCIPLINE, EFFECT_0))
                amount *= (eff->GetAmount() + 100.0f) / 100.0f;
        }

        void Register()
        {
            DoEffectCalcAmount += AuraEffectCalcAmountFn(script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB);
        }
    };

public:
    spell_pri_shield_discipline()
        : SpellScriptLoader("spell_pri_shield_discipline")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 89488, 89489 - Strength of Soul
class spell_pri_strength_of_soul : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            INNER_FOCUS = 89485,
            STRENGTH_OF_SOUL_R1 = 89488,
            STRENGTH_OF_SOUL_PROC_R1 = 96266,
            STRENGTH_OF_SOUL_PROC_R2 = 96267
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

            if (eventInfo.GetSpellInfo()->Id == INNER_FOCUS)
            {
                uint32 const spellId = (aurEff->GetId() == STRENGTH_OF_SOUL_R1)
                        ? STRENGTH_OF_SOUL_PROC_R1
                        : STRENGTH_OF_SOUL_PROC_R2;
                caster->CastSpell(caster, spellId, true);
            }
            else
            {
                uint32 const spellId = GetSpellInfo()->Effects[EFFECT_0].TriggerSpell;
                Unit* const target = eventInfo.GetActionTarget();
                int32 const bp = aurEff->GetAmount() * IN_MILLISECONDS;
                caster->CastCustomSpell(target, spellId, &bp, NULL, NULL, true);
            }
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

public:
    spell_pri_strength_of_soul()
        : SpellScriptLoader("spell_pri_strength_of_soul")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 89490 - Strength of Soul (procced)
class spell_pri_strength_of_soul_proc : public SpellScriptLoader
{
    class script_impl : public SpellScript
    {
        PrepareSpellScript(script_impl)

        enum
        {
            SPELL_WEAKENED_SOUL = 6788
        };

        void HandleScript(SpellEffIndex)
        {
            if (Aura * const aur = GetHitUnit()->GetAura(SPELL_WEAKENED_SOUL))
                aur->SetDuration(std::max(0, aur->GetDuration() - GetEffectValue()));
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

public:
    spell_pri_strength_of_soul_proc()
        : SpellScriptLoader("spell_pri_strength_of_soul_proc")
    { }

    SpellScript * GetSpellScript() const
    {
        return new script_impl;
    }
};

// 92295, 92297 - Train of Thought
class spell_pri_train_of_thought : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            GREATER_HEAL = 2060,
            INNER_FOCUS = 89485,
            PENANCE = 47540
        };

        bool CheckProc(ProcEventInfo &eventInfo)
        {
            Unit const * const caster = eventInfo.GetActor();
            return caster && caster->GetTypeId() == TYPEID_PLAYER;
        }

        void OnProc(AuraEffect const *aurEff, ProcEventInfo &eventInfo)
        {
            PreventDefaultAction();

            Player * const caster = eventInfo.GetActor()->ToPlayer();
            int32 const cd = aurEff->GetAmount() * IN_MILLISECONDS;

            if (eventInfo.GetSpellInfo()->Id == GREATER_HEAL)
                caster->ReduceSpellCooldown(INNER_FOCUS, cd);
            else
                caster->ReduceSpellCooldown(PENANCE, cd / 10);
        }

        void Register()
        {
            DoCheckProc += AuraCheckProcFn(script_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
        }
    };

public:
    spell_pri_train_of_thought()
        : SpellScriptLoader("spell_pri_train_of_thought")
    { }

    AuraScript * GetAuraScript() const
    {
        return new script_impl;
    }
};

// 15286 - Vampiric Embrace
class spell_pri_vampiric_embrace : public SpellScriptLoader
{
    public:
        spell_pri_vampiric_embrace() : SpellScriptLoader("spell_pri_vampiric_embrace") { }

        class spell_pri_vampiric_embrace_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_pri_vampiric_embrace_AuraScript);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_PRIEST_VAMPIRIC_EMBRACE_HEAL))
                    return false;
                return true;
            }

            bool CheckProc(ProcEventInfo& eventInfo)
            {
                // Not proc from Mind Sear
                return !(eventInfo.GetDamageInfo()->GetSpellInfo()->SpellFamilyFlags[1] & 0x80000);
            }

            void HandleEffectProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                int32 self = int32(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount()));
                int32 team = int32(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), aurEff->GetAmount() / 2));

                GetTarget()->CastCustomSpell((Unit*)NULL, SPELL_PRIEST_VAMPIRIC_EMBRACE_HEAL, &team, &self, NULL, true, NULL, aurEff);
            }

            void Register() override
            {
                DoCheckProc += AuraCheckProcFn(spell_pri_vampiric_embrace_AuraScript::CheckProc);
                OnEffectProc += AuraEffectProcFn(spell_pri_vampiric_embrace_AuraScript::HandleEffectProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_pri_vampiric_embrace_AuraScript();
        }
};

// 15290 - Vampiric Embrace (heal)
class spell_pri_vampiric_embrace_target : public SpellScriptLoader
{
    public:
        spell_pri_vampiric_embrace_target() : SpellScriptLoader("spell_pri_vampiric_embrace_target") { }

        class spell_pri_vampiric_embrace_target_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_pri_vampiric_embrace_target_SpellScript);

            void FilterTargets(WorldObjectList& unitList)
            {
                unitList.remove(GetCaster());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_pri_vampiric_embrace_target_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_CASTER_AREA_PARTY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_pri_vampiric_embrace_target_SpellScript();
        }
};

// 34914 - Vampiric Touch
class spell_pri_vampiric_touch : public SpellScriptLoader
{
    class script_impl : public AuraScript
    {
        PrepareAuraScript(script_impl)

        enum
        {
            SIN_AND_PUNISHMENT_R1 = 87099,
            SIN_AND_PUNISHMENT_PROC = 87204
        };

        void HandleDispel(DispelInfo *dispelInfo)
        {
            Unit const * const caster = GetCaster();
            Unit* const dispeller = dispelInfo->GetDispeller();
            if (!caster || !dispeller)
                return;

            Aura const * const aur = caster->GetAuraOfRankedSpell(SIN_AND_PUNISHMENT_R1);
            if (aur && roll_chance_i(aur->GetSpellInfo()->Effects[EFFECT_0].BasePoints))
                dispeller->CastSpell(dispeller, SIN_AND_PUNISHMENT_PROC, true, NULL, NULL, caster->GetGUID());
        }

        void Register()
        {
            AfterDispel += AuraDispelFn(script_impl::HandleDispel);
        }
    };

public:
    spell_pri_vampiric_touch()
        : SpellScriptLoader("spell_pri_vampiric_touch")
    { }

    AuraScript* GetAuraScript() const
    {
        return new script_impl;
    }
};

// 48045 Mind Sear
class spell_pri_mind_sear_spell : public SpellScriptLoader
{
public:
    spell_pri_mind_sear_spell() : SpellScriptLoader("spell_pri_mind_sear_spell") { }

    class spell_pri_mind_sear_spell_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_pri_mind_sear_spell_SpellScript);

        SpellCastResult CheckCast()
        {
            if (GetCaster() == GetExplTargetUnit())
                return SPELL_FAILED_BAD_TARGETS;

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_pri_mind_sear_spell_SpellScript::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_pri_mind_sear_spell_SpellScript();
    }
};

void AddSC_priest_spell_scripts()
{
    new spell_pri_archangel();
    new spell_pri_atonement();
    new spell_pri_atonement_proc();
    new spell_pri_body_and_soul();
    new spell_pri_chakra_serenity();
    new spell_pri_dispel_magic();
    new spell_pri_divine_aegis();
    new spell_pri_echo_of_light();
    new spell_pri_evangelism();
    new spell_pri_evangelism_proc("spell_pri_evangelism_proc", 87117);
    new spell_pri_evangelism_proc("spell_pri_dark_evangelism_proc", 81660);
    new spell_pri_glyph_of_prayer_of_healing();
    new spell_pri_guardian_spirit();
    new spell_pri_holy_word_sanctuary();
    new spell_pri_inner_focus_remove();
    new spell_pri_inner_sanctum();
    new spell_pri_mana_burn();
    new spell_pri_mana_leech();
    new spell_pri_masochism();
    new spell_pri_mind_sear();
    new spell_pri_mind_spike();
    new spell_pri_pain_and_suffering_proc();
    new spell_pri_penance();
    new spell_pri_phantasm();
    new spell_pri_power_word_barrier();
    new spell_pri_power_word_shield();
    new spell_pri_prayer_of_mending_heal();
    new spell_pri_psychic_scream();
    new spell_pri_renew();
    new spell_pri_serendipity();
    new spell_pri_shadow_orb();
    new spell_pri_shadow_orb_benefit();
    new spell_pri_shadow_word_death();
    new spell_pri_shadowform();
    new spell_pri_shield_discipline();
    new spell_pri_strength_of_soul();
    new spell_pri_strength_of_soul_proc();
    new spell_pri_train_of_thought();
    new spell_pri_vampiric_embrace();
    new spell_pri_vampiric_embrace_target();
    new spell_pri_vampiric_touch();
    new spell_pri_mind_sear_spell();
}
