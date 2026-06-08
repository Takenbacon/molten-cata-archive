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
#include "violet_hold.h"

class boss_lavanthor : public CreatureScript
{
    public:
        boss_lavanthor() : CreatureScript("boss_lavanthor") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_LAVANTHOR) { }

            enum Spells
            {
                SPELL_FIREBOLT                      = 54235,
                SPELL_FLAME_BREATH                  = 54282,
                SPELL_LAVA_BURN                     = 54249,
                SPELL_CAUTERIZING_FLAMES            = 59466,

                EVENT_FIREBOLT                      = 1,
                EVENT_FLAME_BREATH                  = 2,
                EVENT_LAVA_BURN                     = 3,
                EVENT_CAUTERIZING_FLAMES            = 4,
            };

            void JustReachedHome() override
            {
                BossAI::JustReachedHome();
                instance->SetData(DATA_HANDLE_CELLS, DATA_LAVANTHOR);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();

                events.ScheduleEvent(EVENT_FIREBOLT, 1000);
                events.ScheduleEvent(EVENT_FLAME_BREATH, 5000);
                events.ScheduleEvent(EVENT_LAVA_BURN, 10000);

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_CAUTERIZING_FLAMES, 3000);
            }

            void ExecuteEvent(uint32 eventId) override
            {
                switch (eventId)
                {
                    case EVENT_FIREBOLT:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true), SPELL_FIREBOLT);
                        events.ScheduleEvent(EVENT_FIREBOLT, urand(5000, 13000));
                        break;
                    case EVENT_FLAME_BREATH:
                        DoCastVictim(SPELL_FLAME_BREATH);
                        events.ScheduleEvent(EVENT_FLAME_BREATH, urand(10000, 15000));
                        break;
                    case EVENT_LAVA_BURN:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f), SPELL_LAVA_BURN);
                        events.ScheduleEvent(EVENT_LAVA_BURN, urand(15000, 23000));
                        break;
                    case EVENT_CAUTERIZING_FLAMES:
                        DoCastAOE(SPELL_CAUTERIZING_FLAMES);
                        events.ScheduleEvent(EVENT_CAUTERIZING_FLAMES, urand(10000, 16000));
                        break;
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

void AddSC_boss_lavanthor()
{
    new boss_lavanthor();
}
