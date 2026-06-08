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
#include "ScriptedCreature.h"

enum Spells
{
    SPELL_HEAL                                             = 15586,
    SPELL_RENEW                                            = 8362,
    SPELL_MINDBLAST                                        = 15587,
};

enum Events
{
    EVENT_HEAL                                             = 1,
    EVENT_RENEW_ME                                         = 2,
	EVENT_RENEW_THAURISSAN								   = 3,
    EVENT_MINDBLAST                                        = 4
};

class boss_moira_bronzebeard : public CreatureScript
{
    public:
        boss_moira_bronzebeard() : CreatureScript("boss_moira_bronzebeard") { }

        struct boss_moira_bronzebeardAI : public ScriptedAI
        {
            boss_moira_bronzebeardAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                _events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _events.ScheduleEvent(EVENT_HEAL, 20000);
                _events.ScheduleEvent(EVENT_MINDBLAST, 5000);
				_events.ScheduleEvent(EVENT_RENEW_ME, 8000);
				_events.ScheduleEvent(EVENT_RENEW_THAURISSAN, 9000);
			}

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
						case EVENT_HEAL:
							if (Creature* Thaurissan = me->FindNearestCreature(9019, 40.0f))  // Dragan Thaurissan.
							{
								if (Thaurissan->GetHealthPct() <= me->GetHealthPct())
									DoCast(Thaurissan, SPELL_HEAL);
                                else DoCast(me, SPELL_HEAL);
							}
                            else DoCast(me, SPELL_HEAL);
							_events.ScheduleEvent(EVENT_HEAL, 20000);
							break;
                        case EVENT_MINDBLAST:
                            DoCastVictim(SPELL_MINDBLAST);
                            _events.ScheduleEvent(EVENT_MINDBLAST, 14000);
                            break;
						case EVENT_RENEW_ME:
							DoCast(me, SPELL_RENEW);
							_events.ScheduleEvent(EVENT_RENEW_ME, 22000);
							break;
						case EVENT_RENEW_THAURISSAN:
							if (Creature* Thaurissan = me->FindNearestCreature(9019, 40.0f))  // Dragan Thaurissan.
								DoCast(Thaurissan, SPELL_RENEW);
							_events.ScheduleEvent(EVENT_RENEW_THAURISSAN, 23000);
							break;
						default:
                            break;
                    }
                }

				DoMeleeAttackIfReady();
            }

        private:
            EventMap _events;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_moira_bronzebeardAI(creature);
        }
};

void AddSC_boss_moira_bronzebeard()
{
    new boss_moira_bronzebeard();
}
