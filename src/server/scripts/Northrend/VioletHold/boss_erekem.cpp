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
#include "violet_hold.h"

class boss_erekem : public CreatureScript
{
    public:
        boss_erekem() : CreatureScript("boss_erekem") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_EREKEM) { }

            enum
            {
                EVENT_EARTH_SHIELD      = 1,
                EVENT_BLOODLUST         = 2,
                EVENT_LIGHTNING_BOLT    = 3,
                EVENT_CHAIN_HEAL        = 4,
                EVENT_EARTH_SHOCK       = 5,
                EVENT_BREAK_BONDS       = 6,

                SPELL_BLOODLUST         = 54516,
                SPELL_BREAK_BONDS       = 59463,
                SPELL_CHAIN_HEAL        = 54481,
                SPELL_EARTH_SHIELD      = 54479,
                SPELL_EARTH_SHOCK       = 54511,
                SPELL_LIGHTNING_BOLT    = 53044,
                SPELL_STORMSTRIKE       = 51876,
                SPELL_WINDFURY          = 54493,

                SAY_AGGRO               = 0,
                SAY_SLAY                = 1,
                SAY_DEATH               = 2,
                SAY_SPAWN               = 3,
                SAY_ADD_KILLED          = 4,
                SAY_BOTH_ADDS_KILLED    = 5,
            };

            uint8 phase;

            void Reset() override
            {
                _Reset();
                phase = 0;
                me->SetCanDualWield(false);
            }

            void JustReachedHome() override
            {
                instance->SetData(DATA_HANDLE_CELLS, DATA_EREKEM);
            }

            void MovementInform(uint32 type, uint32 pointId) override
            {
                if (type == EFFECT_MOTION_TYPE && pointId == PATH_INTRO)
                    me->SetFacingTo(4.921828f);
            }

            bool CheckGuardAuras(Creature* guard) const
            {
                static uint32 const MechanicImmunityList =
                      (1 << MECHANIC_SNARE)
                    | (1 << MECHANIC_ROOT)
                    | (1 << MECHANIC_FEAR)
                    | (1 << MECHANIC_STUN)
                    | (1 << MECHANIC_SLEEP)
                    | (1 << MECHANIC_CHARM)
                    | (1 << MECHANIC_SAPPED)
                    | (1 << MECHANIC_HORROR)
                    | (1 << MECHANIC_POLYMORPH)
                    | (1 << MECHANIC_DISORIENTED)
                    | (1 << MECHANIC_FREEZE)
                    | (1 << MECHANIC_TURN);

                static std::list<AuraType> const AuraImmunityList =
                {
                    SPELL_AURA_MOD_STUN,
                    SPELL_AURA_MOD_DECREASE_SPEED,
                    SPELL_AURA_MOD_ROOT,
                    SPELL_AURA_MOD_CONFUSE,
                    SPELL_AURA_MOD_FEAR
                };

                if (guard->HasAuraWithMechanic(MechanicImmunityList))
                    return true;

                for (AuraType type : AuraImmunityList)
                    if (guard->HasAuraType(type))
                        return true;

                return false;
            }

            bool CheckGuardAlive() const
            {
                for (uint32 i = DATA_EREKEM_GUARD_1; i <= DATA_EREKEM_GUARD_2; ++i)
                    if (Creature* guard = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i)))
                        if (guard->IsAlive())
                            return true;

                return false;
            }

            Unit* GetChainHealTarget() const
            {
                if (HealthBelowPct(85))
                    return me;

                for (uint32 i = DATA_EREKEM_GUARD_1; i <= DATA_EREKEM_GUARD_2; ++i)
                    if (Creature* guard = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i)))
                        if (guard->IsAlive() && !guard->HealthAbovePct(75))
                            return guard;

                return nullptr;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                DoCast(me, SPELL_EARTH_SHIELD);
                events.ScheduleEvent(EVENT_BREAK_BONDS, 500);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 2000);
                events.ScheduleEvent(EVENT_EARTH_SHOCK, 2000);
                events.ScheduleEvent(EVENT_BLOODLUST, 2000);
                events.ScheduleEvent(EVENT_CHAIN_HEAL, 10000);
                events.ScheduleEvent(EVENT_EARTH_SHIELD, 20000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (phase == 0 && !CheckGuardAlive())
                {
                    phase = 1;
                    me->SetCanDualWield(true);
                    DoCast(me, SPELL_WINDFURY, true);
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_EARTH_SHIELD:
                            {
                                if (Unit* ally = DoSelectLowestHpFriendly(30.0f))
                                    DoCast(ally, SPELL_EARTH_SHIELD);

                                events.Repeat(20000);
                            }
                            break;
                        case EVENT_BLOODLUST:
                            DoCast(SPELL_BLOODLUST);
                            events.Repeat(35000, 45000);
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f))
                                    DoCast(target, SPELL_LIGHTNING_BOLT);

                                events.Repeat(2500);
                            }
                            break;
                        case EVENT_CHAIN_HEAL:
                            {
                                if (Unit* ally = DoSelectLowestHpFriendly(40.0f))
                                    DoCast(ally, SPELL_CHAIN_HEAL);

                                if (!CheckGuardAlive())
                                    events.Repeat(3000);
                                else
                                    events.Repeat(8000, 11000);
                            }
                            break;
                        case EVENT_EARTH_SHOCK:
                            DoCastVictim(SPELL_EARTH_SHOCK);
                            events.Repeat(8000, 13000);
                            break;
                        case EVENT_BREAK_BONDS:
                            {
                                for (uint32 i = DATA_EREKEM_GUARD_1; i <= DATA_EREKEM_GUARD_2; ++i)
                                {
                                    Creature* guard = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i));

                                    if (guard && guard->IsAlive() && CheckGuardAuras(guard))
                                    {
                                        DoCastAOE(SPELL_BREAK_BONDS);
                                        events.Repeat(10000);
                                        return;
                                    }
                                }

                                events.Repeat(500);
                            }
                            break;
                    }
                }

                if (phase == 1)
                    DoSpellAttackIfReady(SPELL_STORMSTRIKE);
                else
                    DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_erekem_guard : public CreatureScript
{
    public:
        npc_erekem_guard() : CreatureScript("npc_erekem_guard") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_STRIKE            = 1,
                EVENT_HOWLING_SCREECH   = 2,
                EVENT_GUSHING_WOUND     = 3,

                SPELL_GUSHING_WOUND     = 39215,
                SPELL_HOWLING_SCREECH   = 54462,
                SPELL_STRIKE            = 14516,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                me->SetInCombatWithZone();
                events.ScheduleEvent(EVENT_GUSHING_WOUND, 1000);
                events.ScheduleEvent(EVENT_STRIKE, 4000);
                events.ScheduleEvent(EVENT_HOWLING_SCREECH, 8000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_STRIKE:
                            DoCastVictim(SPELL_STRIKE);
                            events.Repeat(4000, 8000);
                            break;
                        case EVENT_HOWLING_SCREECH:
                            DoCastAOE(SPELL_HOWLING_SCREECH);
                            events.Repeat(8000, 13000);
                            break;
                        case EVENT_GUSHING_WOUND:
                            DoCastVictim(SPELL_GUSHING_WOUND);
                            events.Repeat(7000, 12000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

void AddSC_boss_erekem()
{
    new boss_erekem();
    new npc_erekem_guard();
}
