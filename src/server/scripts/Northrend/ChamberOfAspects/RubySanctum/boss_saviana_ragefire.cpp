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

#include "ScriptMgr.h"
#include "ruby_sanctum.h"

enum Texts
{
    SAY_AGGRO                       = 0, // You will sssuffer for this intrusion! (17528)
    SAY_CONFLAGRATION               = 1, // Burn in the master's flame! (17532)
    EMOTE_ENRAGED                   = 2, // %s becomes enraged!
    SAY_KILL                        = 3, // Halion will be pleased. (17530) - As it should be.... (17529)
};

enum Spells
{
    SPELL_CONFLAGRATION             = 74452,
    SPELL_FLAME_BEACON              = 74453,
    SPELL_CONFLAGRATION_2           = 74454, // Unknown dummy effect
    SPELL_ENRAGE                    = 78722,
    SPELL_FLAME_BREATH              = 74403,
};

enum Events
{
    EVENT_ENRAGE                    = 1,
    EVENT_FLIGHT                    = 2,
    EVENT_FLAME_BREATH              = 3,

    EVENT_PHASE_LAND                = 1,
    EVENT_PHASE_AIR                 = 2,
};

enum MovementPoints
{
    ACTION_AT_POINT_FLIGHT          = 1,
    ACTION_AT_POINT_LAND            = 2,
    ACTION_AT_POINT_TAKEOFF         = 3,
    ACTION_AT_POINT_LAND_GROUND     = 4,
    ACTION_CONFLAGRATION            = 5,
    ACTION_CONFLAGRATION_THROWBACK  = 6,
};

enum Misc
{
    SOUND_ID_DEATH                  = 17531,
};

const Position SavianaRagefireFlyOutPos = { 3155.51f, 683.844f, 95.0f,   4.69f };

const Position SavianaRagefireFlyInPos = { 3151.07f, 636.443f, 79.540f, 4.69f };

const Position SavianaRagefireLandPos = { 3151.07f, 636.443f, 78.649f, 4.69f };

class boss_saviana_ragefire : public CreatureScript
{
    public:
        boss_saviana_ragefire() : CreatureScript("boss_saviana_ragefire") { }

        struct boss_saviana_ragefireAI : public BossAI
        {
            boss_saviana_ragefireAI(Creature* creature) : BossAI(creature, DATA_SAVIANA_RAGEFIRE) { }

            void Reset() override
            {
                _Reset();
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_AT_POINT_FLIGHT:
                        Talk(SAY_CONFLAGRATION);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CONFLAGRATION), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_CONFLAGRATION:
                        DoCast(me, SPELL_CONFLAGRATION, true);
                        break;
                    case ACTION_AT_POINT_LAND:
                        me->GetMotionMaster()->MoveSplinePoint(SavianaRagefireLandPos, 0.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LAND_GROUND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_AT_POINT_LAND_GROUND:
                        me->SetCanFly(false);
                        me->SetDisableGravity(false);
                        me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.SetPhase(EVENT_PHASE_LAND);
                        break;
                    case ACTION_AT_POINT_TAKEOFF:
                        me->GetMotionMaster()->MoveSplinePoint(SavianaRagefireFlyOutPos, 0.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FLIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_CONFLAGRATION_THROWBACK:
                        me->GetMotionMaster()->MoveSplinePoint(SavianaRagefireFlyInPos, 0.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void JustReachedHome() override
            {
                me->SetCanFly(false);
                me->SetDisableGravity(false);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.SetPhase(EVENT_PHASE_LAND);
                events.ScheduleEvent(EVENT_ENRAGE, 20000);
                events.ScheduleEvent(EVENT_FLAME_BREATH, 14000);
                events.ScheduleEvent(EVENT_FLIGHT, 6000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_KILL);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->PlayDirectSound(SOUND_ID_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (events.IsInPhase(EVENT_PHASE_AIR))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLIGHT:
                            {
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                me->SetCanFly(true);
                                me->SetDisableGravity(true);
                                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);

                                Position pos;
                                pos.Relocate(me);
                                pos.m_positionZ += 10.0f;

                                me->GetMotionMaster()->MoveTakeoff(ACTION_AT_POINT_TAKEOFF, pos);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_TAKEOFF), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);

                                events.SetPhase(EVENT_PHASE_AIR);
                                events.ScheduleEvent(EVENT_FLIGHT, 50000);
                            }
                            break;
                        case EVENT_ENRAGE:
                            DoCast(me, SPELL_ENRAGE);
                            Talk(EMOTE_ENRAGED);
                            events.ScheduleEvent(EVENT_ENRAGE, urand(15000, 20000));
                            break;
                        case EVENT_FLAME_BREATH:
                            DoCastVictim(SPELL_FLAME_BREATH);
                            events.ScheduleEvent(EVENT_FLAME_BREATH, urand(20000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetRubySanctumAI<boss_saviana_ragefireAI>(creature);
        }
};

class spell_saviana_conflagration_init : public SpellScriptLoader
{
    public:
        spell_saviana_conflagration_init() : SpellScriptLoader("spell_saviana_conflagration_init") { }

        class spell_saviana_conflagration_init_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_saviana_conflagration_init_SpellScript);

            class ConflagrationTargetSelector
            {
                public:
                    ConflagrationTargetSelector() { }

                    bool operator()(WorldObject* unit) const
                    {
                        return unit->GetTypeId() != TYPEID_PLAYER;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(ConflagrationTargetSelector());
                uint8 maxSize = uint8(GetCaster()->GetMap()->GetSpawnMode() & 1 ? 6 : 3);

                if (targets.size() > maxSize)
                    Trinity::Containers::RandomResizeList(targets, maxSize);
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->CastSpell(GetHitUnit(), SPELL_FLAME_BEACON, true);
                GetCaster()->CastSpell(GetHitUnit(), SPELL_CONFLAGRATION_2, false);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_saviana_conflagration_init_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_saviana_conflagration_init_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_saviana_conflagration_init_SpellScript();
        }
};

class spell_saviana_conflagration_throwback : public SpellScriptLoader
{
    public:
        spell_saviana_conflagration_throwback() : SpellScriptLoader("spell_saviana_conflagration_throwback") { }

        class spell_saviana_conflagration_throwback_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_saviana_conflagration_throwback_SpellScript);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    target->CastSpell(caster, uint32(GetEffectValue()), true);

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_CONFLAGRATION_THROWBACK);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_saviana_conflagration_throwback_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_saviana_conflagration_throwback_SpellScript();
        }
};

void AddSC_boss_saviana_ragefire()
{
    new boss_saviana_ragefire();

    new spell_saviana_conflagration_init();
    new spell_saviana_conflagration_throwback();
}
