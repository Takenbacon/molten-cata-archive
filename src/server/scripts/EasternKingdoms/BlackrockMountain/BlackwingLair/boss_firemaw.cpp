/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "blackwing_lair.h"

class boss_firemaw : public CreatureScript
{
    public:
        boss_firemaw() : CreatureScript("boss_firemaw") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_FIREMAW) { }

            enum
            {
                EVENT_SHADOWFLAME       = 1,
                EVENT_WINGBUFFET        = 2,
                EVENT_FLAMEBUFFET       = 3,
                EVENT_SUMMON_PLAYER     = 4,

                SPELL_SHADOWFLAME       = 22539,
                SPELL_WINGBUFFET        = 23339,
                SPELL_FLAMEBUFFET       = 23341,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHADOWFLAME, urand(10000, 20000));
                events.ScheduleEvent(EVENT_WINGBUFFET, 30000);
                events.ScheduleEvent(EVENT_FLAMEBUFFET, 5000);
                events.ScheduleEvent(EVENT_SUMMON_PLAYER, 1000);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOWFLAME:
                            DoCastVictim(SPELL_SHADOWFLAME);
                            events.ScheduleEvent(EVENT_SHADOWFLAME, urand(10000, 20000));
                            break;
                            case EVENT_WINGBUFFET:
                            DoCastVictim(SPELL_WINGBUFFET);
                            DoModifyThreatPercent(me->GetVictim(), -75);
                            events.ScheduleEvent(EVENT_WINGBUFFET, 30000);
                            break;
                        case EVENT_FLAMEBUFFET:
                            DoCastVictim(SPELL_FLAMEBUFFET);
                            events.ScheduleEvent(EVENT_FLAMEBUFFET, 5000);
                            break;
                        case EVENT_SUMMON_PLAYER:
                            {
                                if (Unit* target = me->GetVictim())
                                    if (me->GetDistance(target) > 50.f)
                                        me->CastSpell(target, 20279, false);

                                events.ScheduleEvent(EVENT_SUMMON_PLAYER, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_firemaw()
{
    new boss_firemaw();
}
