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
    { 5492.91f, -2404.61f, 1462.63f },
    { 5531.76f, -2460.87f, 1469.55f },
    { 5554.58f, -2514.66f, 1476.12f },
    { 5554.16f, -2567.23f, 1479.90f },
    { 5540.67f, -2625.99f, 1480.89f },
    { 5508.16f, -2659.20f, 1480.15f },
    { 5489.62f, -2704.05f, 1482.18f },
    { 5457.04f, -2726.26f, 1485.10f },
};

class boss_azgalor : public CreatureScript
{
    public:
        boss_azgalor() : CreatureScript("boss_azgalor") { }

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
                EVENT_RESET_ANTISPAM    = 1,
                EVENT_RAIN_OF_FIRE      = 2,
                EVENT_DOOM              = 3,
                EVENT_HOWL_OF_AZGALOR   = 4,
                EVENT_CLEAVE            = 5,
                EVENT_BERSERK           = 6,

                SPELL_RAIN_OF_FIRE      = 31340,
                SPELL_DOOM              = 31347,
                SPELL_HOWL_OF_AZGALOR   = 31344,
                SPELL_CLEAVE            = 31345,
                SPELL_BERSERK           = 26662,

                SAY_ONDEATH             = 0,
                SAY_ONSLAY              = 1,
                SAY_DOOM                = 2, // Not used?
                SAY_ONAGGRO             = 3,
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
                instance->SetBossState(BOSS_AZGALOR, NOT_STARTED);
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
                instance->SetBossState(BOSS_AZGALOR, IN_PROGRESS);
                events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_RAIN_OF_FIRE, 20000);
                events.ScheduleEvent(EVENT_HOWL_OF_AZGALOR, 30000);
                events.ScheduleEvent(EVENT_DOOM, 50000);
                events.ScheduleEvent(EVENT_BERSERK, 600000);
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
                instance->SetBossState(BOSS_AZGALOR, DONE);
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
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 10000));
                            break;
                        case EVENT_RAIN_OF_FIRE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true))
                                    DoCast(target, SPELL_RAIN_OF_FIRE);

                                events.ScheduleEvent(EVENT_RAIN_OF_FIRE, urand(20000, 30000));
                            }
                            break;
                        case EVENT_HOWL_OF_AZGALOR:
                            DoCastAOE(SPELL_HOWL_OF_AZGALOR);
                            events.ScheduleEvent(EVENT_HOWL_OF_AZGALOR, 30000);
                            break;
                        case EVENT_DOOM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100, true))
                                    DoCast(target, SPELL_DOOM);

                                events.ScheduleEvent(EVENT_DOOM, urand(45000, 50000));
                            }
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK, true);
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

void AddSC_boss_azgalor()
{
    new boss_azgalor();
}
