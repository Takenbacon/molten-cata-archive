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
#include "ScriptedSmoothEscortAI.h"
#include "hyjal_summit.h"

const float PathWP[8][3] =
{
    { 4896.08f, -1576.35f, 1333.65f },
    { 4898.68f, -1615.02f, 1329.48f },
    { 4907.12f, -1667.08f, 1321.00f },
    { 4963.18f, -1699.35f, 1340.51f },
    { 4989.16f, -1716.67f, 1335.74f },
    { 5026.27f, -1736.89f, 1323.02f },
    { 5037.77f, -1770.56f, 1324.36f },
    { 5067.23f, -1789.95f, 1321.17f },
};

class boss_anetheron : public CreatureScript
{
    public:
        boss_anetheron() : CreatureScript("boss_anetheron") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public SmoothEscortAI
        {
            creature_script_impl(Creature* creature)
                : SmoothEscortAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
            { }

            enum
            {
                EVENT_RESET_ANTISPAM        = 1,
                EVENT_CARRION_SWARM_START   = 2,
                EVENT_CARRION_SWARM_DONE    = 3,
                EVENT_SLEEP                 = 4,
                EVENT_INFERNO               = 5,

                SPELL_CARRION_SWARM         = 31306,
                SPELL_SLEEP                 = 31298,
                SPELL_INFERNO               = 31299,

                SAY_ONDEATH                 = 0,
                SAY_ONSLAY                  = 1,
                SAY_SWARM                   = 2,
                SAY_SLEEP                   = 3,
                SAY_INFERNO                 = 4,
                SAY_ONAGGRO                 = 5,
            };

            InstanceScript* instance;
            SummonList summons;
            EventMap events;
            bool slayAntiSpam;

            void InitializeAI()
            {
                ASSERT(instance);

                for (uint8 i = 0; i < 8; ++i)
                    AddWaypoint(i, PathWP[i][0], PathWP[i][1], PathWP[i][2]);

                Start(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                instance->SetBossState(BOSS_ANETHERON, NOT_STARTED);
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_ONAGGRO);
                instance->SetBossState(BOSS_ANETHERON, IN_PROGRESS);
                events.ScheduleEvent(EVENT_CARRION_SWARM_START, 15000);
                events.ScheduleEvent(EVENT_INFERNO, 45000);
                events.ScheduleEvent(EVENT_SLEEP, 60000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_ONSLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* killer) override
            {
                Talk(SAY_ONDEATH);
                events.Reset();
                summons.DespawnAll();
                instance->SetBossState(BOSS_ANETHERON, DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CARRION_SWARM_START:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 60.f);

                                if (!target)
                                    target = me->GetVictim();

                                if (target)
                                {
                                    Talk(SAY_SWARM);
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    me->SetTarget(target->GetGUID());
                                    me->SetFacingTo(me->GetAngle(target));
                                    DoCast(target, SPELL_CARRION_SWARM);
                                    events.DelayEvents(1000);
                                    events.ScheduleEvent(EVENT_CARRION_SWARM_DONE, 1000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_CARRION_SWARM_START, 2000);
                            }
                            break;
                        case EVENT_CARRION_SWARM_DONE:
                            me->SetTarget(ObjectGuid::Empty);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_CARRION_SWARM_START, urand(15000, 20000));
                            break;
                        case EVENT_INFERNO:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_INFERNO);

                                Talk(SAY_INFERNO);
                                events.ScheduleEvent(EVENT_INFERNO, 45000);
                            }
                            break;
                        case EVENT_SLEEP:
                            Talk(SAY_SLEEP);
                            DoCastAOE(SPELL_SLEEP);
                            events.ScheduleEvent(EVENT_SLEEP, 60000);
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_anetheron_towering_infernal : public CreatureScript
{
    public:
        npc_anetheron_towering_infernal() : CreatureScript("npc_anetheron_towering_infernal") { }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<npc_anetheron_towering_infernalAI>(creature);
        }

        struct npc_anetheron_towering_infernalAI : public ScriptedAI
        {
            npc_anetheron_towering_infernalAI(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_INFERNO_EFFECT    = 31302,

                ACTION_APPEAR           = 1,
            };

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetVisible(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_APPEAR), me->m_Events.CalculateTime(1300));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_APPEAR)
                {
                    me->SetVisible(true);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    DoCastAOE(SPELL_INFERNO_EFFECT);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_anetheron()
{
    new boss_anetheron();
    new npc_anetheron_towering_infernal();
}
