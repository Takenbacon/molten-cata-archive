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

#include "baradin_hold.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Player.h"
#include "ObjectAccessor.h"
#include "SpellAuraEffects.h"

enum Texts
{
    SAY_INTRO               = 1,
    SAY_AGGRO               = 2,
    SAY_HATE                = 3,
    SAY_SKEWER              = 4,
    SAY_SKEWER_ANNOUNCE     = 5,
    SAY_BLADE_STORM         = 6,
    SAY_SLAY                = 7,
    SAY_DEATH               = 8,
    SAY_WIPE                = 9
};

enum Spells
{
    SPELL_BLADE_DANCE_CHARGE    = 105726,
    SPELL_BLADE_DANCE_TARGET    = 106248,
    SPELL_BLADE_DANCE_VISUAL    = 105828,
    SPELL_BLADE_DANCE_DMG       = 105784,
    SPELL_SEETHING_HATE         = 105067,
    SPELL_SKEWER                = 104936,
    SPELL_BERSERK               = 47008
};

enum Actions
{
    ACTION_INTRO            = 1
};

    enum Points
{
    POINT_STORM             = 1
};

enum Events
{
    EVENT_NONE,
    EVENT_SKEWER,           // Do not change
    EVENT_SEETHING_HATE,    // Do not change
    EVENT_CAST_RANDOM,
    EVENT_DANCE_START,
    EVENT_DANCE_END,
    EVENT_DANCE_NEXT,
    EVENT_DANCE_CAST,
    EVENT_BERSERK
};

class at_alizabal_intro : public AreaTriggerScript
{
    public:
        at_alizabal_intro() : AreaTriggerScript("at_alizabal_intro") { }

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* alizabal = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_ALIZABAL)))
                    alizabal->AI()->DoAction(ACTION_INTRO);
            return true;
        }
};

class boss_alizabal : public CreatureScript
{
    public:
        boss_alizabal() : CreatureScript("boss_alizabal") { }

        struct boss_alizabalAI : public BossAI
        {
            boss_alizabalAI(Creature* creature) : BossAI(creature, DATA_ALIZABAL)
            {
                _intro = false;
            }

            void Reset() override
            {
                _Reset();
                _danceCnt = 0;
                SetCombatMovement(true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);

                events.ScheduleEvent(EVENT_SEETHING_HATE, 8000);
                events.ScheduleEvent(EVENT_SKEWER, 18000);
                events.ScheduleEvent(EVENT_DANCE_START, 30000);
                //events.ScheduleEvent(EVENT_CAST_RANDOM, 10000);
                events.ScheduleEvent(EVENT_BERSERK, 5 * MINUTE * 1000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    if (SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true)) // use the wipe text instead
                        Talk(SAY_SLAY);
            }

            void EnterEvadeMode() override
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                Talk(SAY_WIPE);
                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_INTRO:
                        if (!_intro)
                        {
                            Talk(SAY_INTRO);
                            _intro = true;
                        }
                        break;
                }
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type != POINT_MOTION_TYPE)
                    return;

                switch (pointId)
                {
                    case EVENT_CHARGE:
                        events.ScheduleEvent(EVENT_DANCE_CAST, 300);
                        break;
                }
            }

            /*void SpellHitTarget(Unit* victim, const SpellInfo * spell)
            {
                if (spell->Id == SPELL_BLADE_DANCE_TARGET)
                    DoCast(victim, SPELL_BLADE_DANCE_CHARGE, true);
            }*/

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_DANCE_START:
                        Talk(SAY_BLADE_STORM);
                        events.CancelEvent(EVENT_SEETHING_HATE);
                        events.CancelEvent(EVENT_SKEWER);
                        SetCombatMovement(false);
                        me->GetMotionMaster()->Clear();
                        me->GetMotionMaster()->MoveIdle();

                        DoCast(me, SPELL_BLADE_DANCE_VISUAL, true);
                        events.ScheduleEvent(EVENT_DANCE_NEXT, 0);
                        events.ScheduleEvent(EVENT_CAST_RANDOM, 14000);
                        events.ScheduleEvent(EVENT_DANCE_END, 13500);
                        break;
                    case EVENT_DANCE_CAST:
                        DoCast(SPELL_BLADE_DANCE_DMG);
                        if (_danceCnt < 3)
                            events.ScheduleEvent(EVENT_DANCE_NEXT, 4050);
                        else
                            _danceCnt = 0;
                        break;
                    case EVENT_DANCE_END:
                        SetCombatMovement(true);
                        if (Unit* victim = me->GetVictim())
                            DoStartMovement(victim);
                        break;
                    case EVENT_DANCE_NEXT:
                        {
                            Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, -10.0f, true);
                            if (!target)
                                target = SelectTarget(SELECT_TARGET_RANDOM, 0, -10.0f, true);
                            if (!target)
                                target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true);

                            if (target)
                                DoCast(target, SPELL_BLADE_DANCE_CHARGE, false);
                        ++_danceCnt;
                        }
                        break;
                    case EVENT_SEETHING_HATE:
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM,0, 0.0f, true))
                        {
                            DoCast(target, SPELL_SEETHING_HATE, true);
                            Talk(SAY_HATE);
                        }
                        events.ScheduleEvent(EVENT_SEETHING_HATE, 20000);
                        break;
                    case EVENT_SKEWER:
                        if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0))
                        {
                            DoCast(target, SPELL_SKEWER, true);
                            Talk(SAY_SKEWER);
                            Talk(SAY_SKEWER_ANNOUNCE, target->GetGUID());
                            events.ScheduleEvent(EVENT_SKEWER, 20000);
                        }
                        break;
                    case EVENT_CAST_RANDOM:
                        {
                            bool _randCast = urand(0, 1);
                            events.ScheduleEvent(_randCast ? EVENT_SEETHING_HATE : EVENT_SKEWER, 8000);
                            events.ScheduleEvent(_randCast ? EVENT_SKEWER : EVENT_SEETHING_HATE, 18000);
                            events.ScheduleEvent(EVENT_DANCE_START, 60000);
                        }
                        break;
                    case EVENT_BERSERK:
                        DoCast(me, SPELL_BERSERK, true);
                        break;
                    default:
                        break;
                    }
                }

                if (!me->HasAura(SPELL_BLADE_DANCE_VISUAL))
                    DoMeleeAttackIfReady();
            }

        private:
            int8 _danceCnt;
            bool _intro;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetBaradinHoldAI<boss_alizabalAI>(creature);
        }
};

class spell_alizabal_blade_dance_eff : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void HandleEffect(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
                if (AuraEffect * eff = caster->GetAuraEffect(104995, EFFECT_0))
                    if (float tickNumber = float(eff->GetTickNumber()) * 1.8f)
                        SetHitDamage(GetHitDamage() * tickNumber);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleEffect, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        }
    };
public:
    spell_alizabal_blade_dance_eff() : SpellScriptLoader("spell_alizabal_blade_dance_eff") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

void AddSC_boss_alizabal()
{
    new boss_alizabal();
    new at_alizabal_intro();
    new spell_alizabal_blade_dance_eff();
}
