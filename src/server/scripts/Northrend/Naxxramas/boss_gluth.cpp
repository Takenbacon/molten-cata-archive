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
#include "naxxramas.h"

enum
{
    ACTION_DECIMATE = -1,
};

Position const ZombieSP[3] =
{
    { 3270.129883f, -3169.949951f, 297.506012f, 5.8817f },
    { 3255.709961f, -3135.679932f, 297.506012f, 1.8675f },
    { 3307.300049f, -3183.449951f, 297.506012f, 5.7421f },
};

class boss_gluth : public CreatureScript
{
    public:
        boss_gluth() : CreatureScript("boss_gluth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_GLUTH) { }

            enum
            {
                EVENT_WOUND             = 1,
                EVENT_ENRAGE            = 2,
                EVENT_DECIMATE          = 3,
                EVENT_BERSERK           = 4,
                EVENT_SUMMON            = 5,

                SPELL_MORTAL_WOUND      = 25646,
                SPELL_ENRAGE            = 28371,
                SPELL_DECIMATE          = 28374,
                SPELL_BERSERK           = 26662,
                SPELL_INFECTED_WOUND    = 29306,

                NPC_ZOMBIE              = 16360,

                WARNING_ZOMBIE_FOUND    = 1,
                WARNING_ENRAGE          = 2,

                ACTION_CHASE_ZOMBIE     = 1,
                ACTION_RETURN_TO_FIGHT  = 2,
            };

            ObjectGuid zombieGUID;

            void InitializeAI()
            {
                Reset();
                me->SetSightDistance(30.f);
                me->SetCombatDistance(30.f);
            }

            void Reset()
            {
                _Reset();
                zombieGUID.Clear();
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (who->GetEntry() == NPC_ZOMBIE && who->ToCreature()->GetReactState() == REACT_AGGRESSIVE && who->GetExactDist2d(me) < 10.f)
                {
                    Talk(WARNING_ZOMBIE_FOUND);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();

                    zombieGUID = who->GetGUID();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHASE_ZOMBIE), me->m_Events.CalculateTime(0), true, DEFAULT_BASIC_EVENT_ID);
                }
                else
                    BossAI::MoveInLineOfSight(who);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CHASE_ZOMBIE:
                        {
                            if (Creature* zombie = ObjectAccessor::GetCreature(*me, zombieGUID))
                            {
                                if (zombie->IsAlive())
                                {
                                    if (me->GetExactDist2d(zombie) <= 7.f)
                                    {
                                        me->SetFacingToObject(zombie);
                                        me->CastSpell(zombie, 28239, false);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_TO_FIGHT), me->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                                    }
                                    else
                                    {
                                        float x, y, z;
                                        zombie->GetNearPoint2D(x, y, 1.f, zombie->GetAngle(me));
                                        z = me->GetMap()->GetHeight(x, y, zombie->GetPositionZ());

                                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 10.f, false, false, zombie);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHASE_ZOMBIE), me->m_Events.CalculateTime(250), true, DEFAULT_BASIC_EVENT_ID);
                                    }

                                    return;
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_TO_FIGHT), me->m_Events.CalculateTime(0), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_RETURN_TO_FIGHT:
                        zombieGUID.Clear();
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_WOUND, 10000);
                events.ScheduleEvent(EVENT_ENRAGE, 15000);
                events.ScheduleEvent(EVENT_DECIMATE, 105000);
                events.ScheduleEvent(EVENT_BERSERK, 8*60000);
                events.ScheduleEvent(EVENT_SUMMON, 15000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->GetReactState() != REACT_AGGRESSIVE)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WOUND:
                            DoCastVictim(SPELL_MORTAL_WOUND);
                            events.ScheduleEvent(EVENT_WOUND, 10000);
                            break;
                        case EVENT_ENRAGE:
                            Talk(WARNING_ENRAGE);
                            DoCast(me, SPELL_ENRAGE);
                            events.ScheduleEvent(EVENT_ENRAGE, 15000);
                            break;
                        case EVENT_DECIMATE:
                            DoCastAOE(SPELL_DECIMATE);
                            events.ScheduleEvent(EVENT_DECIMATE, 105000);
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK);
                            events.ScheduleEvent(EVENT_BERSERK, 5*60000);
                            break;
                        case EVENT_SUMMON:
                            {
                                if (Is25ManRaid())
                                {
                                    uint8 index[] = { 0, 1, 2 };
                                    std::random_shuffle(index, index + 3);

                                    for (int32 i = 0; i < 2; ++i)
                                        me->SummonCreature(NPC_ZOMBIE, ZombieSP[index[i]],TEMPSUMMON_CORPSE_TIMED_DESPAWN, 500);
                                }
                                else
                                    me->SummonCreature(NPC_ZOMBIE, ZombieSP[urand(0, 2)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 500);

                                events.ScheduleEvent(EVENT_SUMMON, 10000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_gluth_zombie_chow : public CreatureScript
{
    public:
        npc_gluth_zombie_chow() : CreatureScript("npc_gluth_zombie_chow") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RUN_TO_GLUTH  = 1,
            };

            EventMap events;

            void DoAction(int32 action)
            {
                if (action == ACTION_DECIMATE)
                {
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        me->GetMotionMaster()->MoveFollow(summoner, 0.f, 0.f, MOTION_SLOT_ACTIVE, 0, true);

                    events.ScheduleEvent(EVENT_RUN_TO_GLUTH, 0);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_CASTING | UNIT_STATE_POSSESSED))
                    return;

                if (events.ExecuteEvent() == EVENT_RUN_TO_GLUTH)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        if (me->GetExactDist2d(summoner) <= 7.f)
                        {
                            me->StopMovingAndDisableMovementGenerators();
                            summoner->SetFacingToObject(me);
                            summoner->CastSpell(me, 28239, false);
                            return;
                        }
                    }

                    events.ScheduleEvent(EVENT_RUN_TO_GLUTH, 500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_gluth_decimate : public SpellScriptLoader
{
    public:
        spell_gluth_decimate() : SpellScriptLoader("spell_gluth_decimate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    int32 damage = int32(target->GetHealth()) - int32(target->CountPctFromMaxHealth(5));

                    if (damage > 0)
                        caster->CastCustomSpell(28375, SPELLVALUE_BASE_POINT0, damage, target);

                    if (target->GetTypeId() == TYPEID_UNIT && !target->IsPet() && target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_DECIMATE);
                }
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

class spell_gluth_zombie_chow_search : public SpellScriptLoader
{
    public:
        spell_gluth_zombie_chow_search() : SpellScriptLoader("spell_gluth_zombie_chow_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleHit()
            {
                if (Creature* target = GetHitCreature())
                {
                    if (Unit* caster = GetCaster())
                        caster->ModifyHealth(int32(caster->CountPctFromMaxHealth(5)));

                    target->DespawnOrUnsummon(500);
                }
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleHit);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_gluth()
{
    new boss_gluth();
    new npc_gluth_zombie_chow();

    new spell_gluth_decimate();
    new spell_gluth_zombie_chow_search();
}
