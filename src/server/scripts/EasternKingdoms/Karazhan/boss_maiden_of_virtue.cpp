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
#include "karazhan.h"

class boss_maiden_of_virtue : public CreatureScript
{
    public:
        boss_maiden_of_virtue() : CreatureScript("boss_maiden_of_virtue") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_MAIDEN) { }

            enum
            {
                EVENT_REPENTANCE        = 1,
                EVENT_HOLYFIRE          = 2,
                EVENT_HOLYWRATH         = 3,
                EVENT_HOLYGROUND        = 4,
                EVENT_ENRAGE            = 5,
                EVENT_RESET_ANTISPAM    = 6,

                SPELL_REPENTANCE        = 29511,
                SPELL_HOLYFIRE          = 29522,
                SPELL_HOLYWRATH         = 32445,
                SPELL_HOLYGROUND        = 29512,
                SPELL_BERSERK           = 26662,

                SAY_AGGRO               = 0,
                SAY_SLAY                = 1,
                SAY_REPENTANCE          = 2,
                SAY_DEATH               = 3,
            };

            bool slayAntiSpam;

            void Reset() override
            {
                _Reset();
                slayAntiSpam = false;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_HOLYGROUND, 3000);
                events.ScheduleEvent(EVENT_HOLYFIRE, 12000);
                events.ScheduleEvent(EVENT_HOLYWRATH, urand(15000, 25000));
                events.ScheduleEvent(EVENT_REPENTANCE, urand(33000, 45000));
                events.ScheduleEvent(EVENT_ENRAGE, 600000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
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

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_REPENTANCE:
                            DoCastVictim(SPELL_REPENTANCE);
                            Talk(SAY_REPENTANCE);
                            events.ScheduleEvent(EVENT_REPENTANCE, urand(33000, 45000));
                            break;
                        case EVENT_HOLYFIRE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50, true))
                                    DoCast(target, SPELL_HOLYFIRE);

                                events.ScheduleEvent(EVENT_HOLYFIRE, 12000);
                            }
                            break;
                        case EVENT_HOLYWRATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 80, true))
                                    DoCast(target, SPELL_HOLYWRATH);

                                events.ScheduleEvent(EVENT_HOLYWRATH, urand(15000, 25000));
                            }
                            break;
                        case EVENT_HOLYGROUND:
                            DoCast(me, SPELL_HOLYGROUND, true);
                            events.ScheduleEvent(EVENT_HOLYGROUND, 3000);
                            break;
                        case EVENT_ENRAGE:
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

void AddSC_boss_maiden_of_virtue()
{
    new boss_maiden_of_virtue();
}
