/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

/*
 * Ordered alphabetically using scriptname.
 * Scriptnames of files in this file should be prefixed with "npc_pet_sha_".
 */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_pet_shaman_earth_elemental : public CreatureScript
{
    class ai_impl : public ScriptedAI
    {
        enum
        {
            EVENT_ANGERED_EARTH = 1,
            SPELL_ANGERED_EARTH = 36213
        };

        EventMap _events;

    public:
        ai_impl(Creature* creature)
            : ScriptedAI(creature)
        { }

        void Reset() override
        {
            _events.Reset();
            _events.ScheduleEvent(EVENT_ANGERED_EARTH, 0);
            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_NATURE, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            _events.Update(diff);

            if (_events.ExecuteEvent() == EVENT_ANGERED_EARTH)
            {
                DoCastVictim(SPELL_ANGERED_EARTH);
                _events.ScheduleEvent(EVENT_ANGERED_EARTH, urand(5000, 20000));
            }

            DoMeleeAttackIfReady();
        }
    };

public:
    npc_pet_shaman_earth_elemental()
        : CreatureScript("npc_pet_shaman_earth_elemental")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

class npc_pet_shaman_fire_elemental : public CreatureScript
{
    class ai_impl : public ScriptedAI
    {
        enum
        {
            SPELL_FIRE_NOVA   = 12470,
            SPELL_FIRE_SHIELD = 13376,
            SPELL_FIRE_BLAST  = 57984,

            EVENT_FIRE_NOVA   = 1,
            EVENT_FIRE_SHIELD = 2,
            EVENT_FIRE_BLAST  = 3
        };

        EventMap _events;

    public:
        ai_impl(Creature* creature)
            : ScriptedAI(creature)
        { }

        void Reset() override
        {
            _events.Reset();
            _events.ScheduleEvent(EVENT_FIRE_NOVA, urand(5000, 20000));
            _events.ScheduleEvent(EVENT_FIRE_BLAST, urand(5000, 20000));
            _events.ScheduleEvent(EVENT_FIRE_SHIELD, 0);
            me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FIRE, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            _events.Update(diff);

            while (uint32 eventId = _events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_FIRE_NOVA:
                        DoCastVictim(SPELL_FIRE_NOVA);
                        _events.ScheduleEvent(EVENT_FIRE_NOVA, urand(5000, 20000));
                        break;
                    case EVENT_FIRE_SHIELD:
                        DoCastVictim(SPELL_FIRE_SHIELD);
                        _events.ScheduleEvent(EVENT_FIRE_SHIELD, 2000);
                        break;
                    case EVENT_FIRE_BLAST:
                        DoCastVictim(SPELL_FIRE_BLAST);
                        _events.ScheduleEvent(EVENT_FIRE_BLAST, urand(5000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };

public:
    npc_pet_shaman_fire_elemental()
        : CreatureScript("npc_pet_shaman_fire_elemental")
    { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new ai_impl(creature);
    }
};

void AddSC_shaman_pet_scripts()
{
    new npc_pet_shaman_earth_elemental();
    new npc_pet_shaman_fire_elemental();
}
