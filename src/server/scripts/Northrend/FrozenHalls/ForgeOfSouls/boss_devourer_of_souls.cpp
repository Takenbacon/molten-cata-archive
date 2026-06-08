/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#include "ScriptedCreature.h"
#include "forge_of_souls.h"

enum Yells
{
    SAY_FACE_AGGRO                              = 0,
    SAY_FACE_ANGER_SLAY                         = 1,
    SAY_FACE_SORROW_SLAY                        = 2,
    SAY_FACE_DESIRE_SLAY                        = 3,
    SAY_FACE_DEATH                              = 4,
    EMOTE_MIRRORED_SOUL                         = 5,
    EMOTE_UNLEASH_SOUL                          = 6,
    SAY_FACE_UNLEASH_SOUL                       = 7,
    EMOTE_WAILING_SOUL                          = 8,
    SAY_FACE_WAILING_SOUL                       = 9
};

enum Spells
{
    SPELL_PHANTOM_BLAST                         = 68982,
    H_SPELL_PHANTOM_BLAST                       = 70322,
    SPELL_MIRRORED_SOUL_PROC_AURA               = 69023,
    SPELL_MIRRORED_SOUL_DAMAGE                  = 69034,
    SPELL_MIRRORED_SOUL_TARGET_SELECTOR         = 69048,
    SPELL_MIRRORED_SOUL_BUFF                    = 69051,
    SPELL_WELL_OF_SOULS                         = 68820,
    SPELL_UNLEASHED_SOULS                       = 68939,
    SPELL_WAILING_SOULS_TRANSFORM               = 68899,
    SPELL_WAILING_SOULS_STARTING                = 68912,  // Initial spell cast at begining of wailing souls phase
    SPELL_WAILING_SOULS_BEAM                    = 68875,  // the beam visual
    SPELL_WAILING_SOULS                         = 68873   // the actual spell
};

enum Events
{
    EVENT_PHANTOM_BLAST         = 1,
    EVENT_MIRRORED_SOUL         = 2,
    EVENT_WELL_OF_SOULS         = 3,
    EVENT_UNLEASHED_SOULS       = 4,
    EVENT_WAILING_SOULS_1       = 5,
    EVENT_WAILING_SOULS_2       = 6,
    EVENT_WAILING_SOULS_TICK    = 7
};

enum Models
{
    DISPLAY_ANGER               = 30148,
    DISPLAY_SORROW              = 30149,
    DISPLAY_DESIRE              = 30150,
};

Position const CrucibleSummonPos = {5672.294f, 2520.686f, 713.4386f, 0.9599311f};

enum Misc
{
    DATA_THREE_FACED                = 1
};

class boss_devourer_of_souls : public CreatureScript
{
public:
    boss_devourer_of_souls() : CreatureScript("boss_devourer_of_souls") { }

    struct boss_devourer_of_soulsAI : public BossAI
    {
        boss_devourer_of_soulsAI(Creature* creature) : BossAI(creature, DATA_DEVOURER_OF_SOULS)
        {
            threeFaced = true;
            beamAngle = 0.f;
            beamAngleDiff = 0.f;
            wailingSoulTick = 16;
        }

        void Reset() override
        {
            _Reset();
            me->SetReactState(REACT_AGGRESSIVE);
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
            threeFaced = true;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            Talk(SAY_FACE_AGGRO);

            events.ScheduleEvent(EVENT_PHANTOM_BLAST, 5000);
            events.ScheduleEvent(EVENT_MIRRORED_SOUL, 8000);
            events.ScheduleEvent(EVENT_WELL_OF_SOULS, 30000);
            events.ScheduleEvent(EVENT_UNLEASHED_SOULS, 20000);
            events.ScheduleEvent(EVENT_WAILING_SOULS_1, urand(60000, 70000));
        }

        void KilledUnit(Unit* victim) override
        {
            if (victim->GetTypeId() != TYPEID_PLAYER)
                return;

            switch (me->GetDisplayId())
            {
                case DISPLAY_ANGER:
                    Talk(SAY_FACE_ANGER_SLAY);
                    break;
                case DISPLAY_SORROW:
                    Talk(SAY_FACE_SORROW_SLAY);
                    break;
                case DISPLAY_DESIRE:
                    Talk(SAY_FACE_DESIRE_SLAY);
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            Talk(SAY_FACE_DEATH);
        }

        void SpellHitTarget(Unit* /*target*/, const SpellInfo* spell) override
        {
            if (spell->Id == H_SPELL_PHANTOM_BLAST)
                threeFaced = false;
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == DATA_THREE_FACED)
                return threeFaced;

            return 0;
        }

        void JustSummoned(Creature* summoned) override
        {
            if (Unit* target = summoned->SelectNearestPlayer(100.0f))
            {
                summoned->AI()->SetTauntImmune(true);
                summoned->AI()->AttackStart(target);
                summoned->AddThreat(target, 1000000.0f);
            }

            summons.Summon(summoned);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_PHANTOM_BLAST:
                    DoCastVictim(SPELL_PHANTOM_BLAST);
                    events.ScheduleEvent(EVENT_PHANTOM_BLAST, 5000);
                    break;
                case EVENT_MIRRORED_SOUL:
                    DoCast(SPELL_MIRRORED_SOUL_TARGET_SELECTOR);
                    Talk(EMOTE_MIRRORED_SOUL);
                    break;
                case EVENT_WELL_OF_SOULS:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_WELL_OF_SOULS);
                    events.ScheduleEvent(EVENT_WELL_OF_SOULS, 20000);
                    events.ScheduleEvent(EVENT_MIRRORED_SOUL, urand(5000, 12000));  // Mirrored Soul gets canceled by Well of Souls, so it's scheduled this way for better time management
                    break;
                case EVENT_UNLEASHED_SOULS:
                    DoCast(SPELL_UNLEASHED_SOULS);
                    Talk(SAY_FACE_UNLEASH_SOUL);
                    Talk(EMOTE_UNLEASH_SOUL);
                    events.ScheduleEvent(EVENT_UNLEASHED_SOULS, 30000);
                    break;
                case EVENT_WAILING_SOULS_1:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                    {
                        me->SetFacingToObject(target);
                        beamAngle = me->GetAngle(target);
                    }

                    beamAngleDiff = RAND(0.1047f, -0.1047f);                        // PI/30 per tick
                    wailingSoulTick = 16;

                    DoCast(me, SPELL_WAILING_SOULS_STARTING, true);
                    DoCast(SPELL_WAILING_SOULS_TRANSFORM);

                    me->SetReactState(REACT_PASSIVE);
                    me->GetMotionMaster()->Clear();
                    me->StopMoving();
                    me->SetTarget(ObjectGuid::Empty);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);

                    Talk(EMOTE_WAILING_SOUL);
                    events.DelayEvents(21000);                                      // No other events during wailing souls
                    events.ScheduleEvent(EVENT_WAILING_SOULS_2, 3100);
                    break;
                case EVENT_WAILING_SOULS_2:
                    Talk(SAY_FACE_WAILING_SOUL);
                    events.ScheduleEvent(EVENT_WAILING_SOULS_TICK, 1000);
                    break;
                case EVENT_WAILING_SOULS_TICK:
                    if (wailingSoulTick)
                    {
                        wailingSoulTick--;

                        beamAngle += beamAngleDiff;
                        me->SetFacingTo(beamAngle);

                        DoCast(me, SPELL_WAILING_SOULS);

                        events.ScheduleEvent(EVENT_WAILING_SOULS_TICK, 1000);
                    }
                    else
                    {
                        me->RemoveAurasDueToSpell(SPELL_WAILING_SOULS_TRANSFORM);
                        me->RemoveAurasDueToSpell(SPELL_WAILING_SOULS_BEAM);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_DISABLE_MOVE);
                        me->SetReactState(REACT_AGGRESSIVE);

                        if (Unit* target = me->GetVictim())
                        {
                            me->GetMotionMaster()->MoveChase(target);
                            me->SetTarget(target->GetGUID());
                        }

                        events.ScheduleEvent(EVENT_WAILING_SOULS_1, urand(60000, 70000));
                    }
                    break;
            }
        }

    private:
        bool threeFaced;

        // Wailing Soul
        float beamAngle;
        float beamAngleDiff;
        uint8 wailingSoulTick;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_devourer_of_soulsAI>(creature, FoSScriptName);
    }
};

// 69051 - Mirrored Soul
class spell_devourer_of_souls_mirrored_soul : public SpellScriptLoader
{
public:
    spell_devourer_of_souls_mirrored_soul() : SpellScriptLoader("spell_devourer_of_souls_mirrored_soul") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (Unit* target = GetHitUnit())
                target->CastSpell(GetCaster(), SPELL_MIRRORED_SOUL_PROC_AURA, true);
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

// 69023 - Mirrored Soul (Proc)
class spell_devourer_of_souls_mirrored_soul_proc : public SpellScriptLoader
{
public:
    spell_devourer_of_souls_mirrored_soul_proc() : SpellScriptLoader("spell_devourer_of_souls_mirrored_soul_proc") { }

    class aura_scripl_impl : public AuraScript
    {
        PrepareAuraScript(aura_scripl_impl);

        bool CheckProc(ProcEventInfo& /*eventInfo*/)
        {
            return GetCaster() && GetCaster()->IsAlive();
        }

        void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
        {
            PreventDefaultAction();
            int32 damage = int32(CalculatePct(eventInfo.GetDamageInfo()->GetDamage(), 45));
            GetTarget()->CastCustomSpell(SPELL_MIRRORED_SOUL_DAMAGE, SPELLVALUE_BASE_POINT0, damage, GetCaster(), true);
        }

        void Register() override
        {
            DoCheckProc += AuraCheckProcFn(aura_scripl_impl::CheckProc);
            OnEffectProc += AuraEffectProcFn(aura_scripl_impl::HandleProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const override
    {
        return new aura_scripl_impl();
    }
};

// 69048 - Mirrored Soul (Target Selector)
class spell_devourer_of_souls_mirrored_soul_target_selector : public SpellScriptLoader
{
public:
    spell_devourer_of_souls_mirrored_soul_target_selector() : SpellScriptLoader("spell_devourer_of_souls_mirrored_soul_target_selector") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void FilterTargets(WorldObjectList& targets)
        {
            if (targets.empty())
                return;

            WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
            targets.clear();
            targets.push_back(target);
        }

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (Unit* target = GetHitUnit())
                GetCaster()->CastSpell(target, SPELL_MIRRORED_SOUL_BUFF, false);
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class achievement_three_faced : public AchievementCriteriaScript
{
public:
    achievement_three_faced() : AchievementCriteriaScript("achievement_three_faced") { }

    bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
    {
        if (!target)
            return false;

        if (Creature* Devourer = target->ToCreature())
            if (Devourer->AI()->GetData(DATA_THREE_FACED))
                return true;

        return false;
    }
};

void AddSC_boss_devourer_of_souls()
{
    new boss_devourer_of_souls();
    new spell_devourer_of_souls_mirrored_soul();
    new spell_devourer_of_souls_mirrored_soul_proc();
    new spell_devourer_of_souls_mirrored_soul_target_selector();
    new achievement_three_faced();
}
