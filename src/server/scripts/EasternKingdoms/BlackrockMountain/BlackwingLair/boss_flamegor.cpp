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

class boss_flamegor : public CreatureScript
{
    public:
        boss_flamegor() : CreatureScript("boss_flamegor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_FLAMEGOR) { }

            enum
            {
                EMOTE_FRENZY        = 0,

                SPELL_SHADOWFLAME   = 22539,
                SPELL_WINGBUFFET    = 23339,
                SPELL_FRENZY        = 23342,  //This spell periodically triggers fire nova

                EVENT_SHADOWFLAME   = 1,
                EVENT_WINGBUFFET    = 2,
                EVENT_FRENZY        = 3,
                EVENT_SUMMON_PLAYER = 4,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SHADOWFLAME, urand(10000, 20000));
                events.ScheduleEvent(EVENT_WINGBUFFET, 30000);
                events.ScheduleEvent(EVENT_FRENZY, 10000);
                events.ScheduleEvent(EVENT_SUMMON_PLAYER, 1000);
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
                        case EVENT_SHADOWFLAME:
                            DoCastVictim(SPELL_SHADOWFLAME);
                            events.ScheduleEvent(EVENT_SHADOWFLAME, urand(10000, 20000));
                            break;
                        case EVENT_WINGBUFFET:
                            DoCastVictim(SPELL_WINGBUFFET);
                            DoModifyThreatPercent(me->GetVictim(), -75);
                            events.ScheduleEvent(EVENT_WINGBUFFET, 30000);
                            break;
                        case EVENT_FRENZY:
                            Talk(EMOTE_FRENZY);
                            DoCast(me, SPELL_FRENZY);
                            events.ScheduleEvent(EVENT_FRENZY, urand(8000, 10000));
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

void AddSC_boss_flamegor()
{
    new boss_flamegor();
}
