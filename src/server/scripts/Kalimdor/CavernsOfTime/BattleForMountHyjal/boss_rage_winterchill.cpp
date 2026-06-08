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

class boss_rage_winterchill : public CreatureScript
{
    public:
        boss_rage_winterchill() : CreatureScript("boss_rage_winterchill") { }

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
            { }

            enum
            {
                EVENT_RESET_ANTISPAM    = 1,
                EVENT_FROST_ARMOR       = 2,
                EVENT_DEATH_AND_DECAY   = 3,
                EVENT_FROST_NOVA        = 4,
                EVENT_ICEBOLT           = 5,

                SPELL_FROST_ARMOR       = 31256,
                SPELL_DEATH_AND_DECAY   = 31258,
                SPELL_FROST_NOVA        = 31250,
                SPELL_ICEBOLT           = 31249,

                SAY_ONDEATH             = 0,
                SAY_ONSLAY              = 1,
                SAY_DECAY               = 2,
                SAY_NOVA                = 3,
                SAY_ONAPPEAR            = 4
            };

            InstanceScript* instance;
            EventMap events;
            bool slayAntiSpam;

            void InitializeAI() override
            {
                ASSERT(instance);
                Talk(SAY_ONAPPEAR);

                for (uint8 i = 0; i < 8; ++i)
                    AddWaypoint(i, PathWP[i][0], PathWP[i][1], PathWP[i][2]);

                Start(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                slayAntiSpam = false;
                instance->SetBossState(BOSS_RAGE_WINTERCHILL, NOT_STARTED);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                instance->SetBossState(BOSS_RAGE_WINTERCHILL, IN_PROGRESS);
                events.ScheduleEvent(EVENT_ICEBOLT, urand(2500, 5000));
                events.ScheduleEvent(EVENT_FROST_NOVA, 15000);
                events.ScheduleEvent(EVENT_FROST_ARMOR, 37000);
                events.ScheduleEvent(EVENT_DEATH_AND_DECAY, 45000);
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
                instance->SetBossState(BOSS_RAGE_WINTERCHILL, DONE);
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
                        case EVENT_ICEBOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40, true))
                                    me->CastSpell(target, SPELL_ICEBOLT, false);

                                events.ScheduleEvent(EVENT_ICEBOLT, urand(2500, 5000));
                            }
                            break;
                        case EVENT_FROST_NOVA:
                            Talk(SAY_NOVA);
                            DoCastVictim(SPELL_FROST_NOVA);
                            events.ScheduleEvent(EVENT_FROST_NOVA, urand(30000, 45000));
                            break;
                        case EVENT_FROST_ARMOR:
                            DoCast(me, SPELL_FROST_ARMOR);
                            events.ScheduleEvent(EVENT_FROST_ARMOR, urand(40000, 60000));
                            break;
                        case EVENT_DEATH_AND_DECAY:
                            Talk(SAY_DECAY);
                            DoCastVictim(SPELL_DEATH_AND_DECAY);
                            events.ScheduleEvent(EVENT_DEATH_AND_DECAY, urand(60000, 80000));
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

void AddSC_boss_rage_winterchill()
{
    new boss_rage_winterchill();
}
