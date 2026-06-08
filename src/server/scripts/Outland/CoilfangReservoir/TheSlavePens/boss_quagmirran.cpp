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

#include "ScriptedCreature.h"
#include "the_slave_pens.h"

enum Spells
{
    SPELL_ACID_SPRAY                = 38153,
    SPELL_CLEAVE                    = 40504,
    SPELL_UPPERCUT                  = 32055,
    SPELL_POISON_BOLT_VOLLEY        = 34780 // 39340
};

enum Events
{
    EVENT_ACID_SPRAY                = 1,
    EVENT_CLEAVE                    = 2,
    EVENT_UPPERCUT                  = 3,
    EVENT_POISON_BOLT_VOLLEY        = 4
};

class boss_quagmirran : public CreatureScript
{
public:
    boss_quagmirran() : CreatureScript("boss_quagmirran") { }

    struct boss_quagmirranAI : public BossAI
    {
        boss_quagmirranAI(Creature* creature) : BossAI(creature, DATA_QUAGMIRRAN) { }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();

            events.ScheduleEvent(EVENT_ACID_SPRAY, 25000);
            events.ScheduleEvent(EVENT_CLEAVE, 9000);
            events.ScheduleEvent(EVENT_UPPERCUT, 20000);
            events.ScheduleEvent(EVENT_POISON_BOLT_VOLLEY, 31000);
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_ACID_SPRAY:
                    DoCastAOE(SPELL_ACID_SPRAY);
                    events.ScheduleEvent(EVENT_ACID_SPRAY, urand(20000, 25000));
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, urand(18000, 34000));
                    break;
                case EVENT_UPPERCUT:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 10.0f))
                        DoCast(target, SPELL_UPPERCUT);
                    else
                        DoCastVictim(SPELL_UPPERCUT);
                    events.ScheduleEvent(EVENT_UPPERCUT, 22000);
                    break;
                case EVENT_POISON_BOLT_VOLLEY:
                    DoCast(me, SPELL_POISON_BOLT_VOLLEY);
                    events.ScheduleEvent(EVENT_POISON_BOLT_VOLLEY, 24000);
                    break;
                default:
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_quagmirranAI(creature);
    }
};

void AddSC_boss_quagmirran()
{
    new boss_quagmirran();
}
