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

/* ScriptData
SDName: Boss_Death_knight_darkreaver
SD%Complete: 100
SDComment:
SDCategory: Scholomance
EndScriptData */

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum Spells
{
    SPELL_SHADOW_BOLT       = 17393,
    SPELL_CLEAVE            = 15284,
    SPELL_BLOOD_LEECH       = 22644
};

enum Events
{
    EVENT_SHADOW_BOLT    = 1,
    EVENT_CLEAVE         = 2,
    EVENT_BLOOD_LEECH    = 3
};

class boss_death_knight_darkreaver : public CreatureScript
{
public:
    boss_death_knight_darkreaver() : CreatureScript("boss_death_knight_darkreaver") { }

    struct boss_death_knight_darkreaverAI : public ScriptedAI
    {
        boss_death_knight_darkreaverAI(Creature* creature) : ScriptedAI(creature)
        {
            Initialize();
        }

        void Initialize()
        {
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 9000);
            events.ScheduleEvent(EVENT_CLEAVE, 5000);
            events.ScheduleEvent(EVENT_BLOOD_LEECH, 30000);
        }

        void Reset() override
        {
            Initialize();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealth() <= damage)
                DoCast(me, 23261, true);   //Summon Darkreaver's Fallen Charger
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SHADOW_BOLT:
                    DoCastVictim(SPELL_SHADOW_BOLT, true);
                    events.ScheduleEvent(EVENT_SHADOW_BOLT, 10000);
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE, true);
                    events.ScheduleEvent(EVENT_CLEAVE, 8000);
                    break;
                case EVENT_BLOOD_LEECH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true), SPELL_BLOOD_LEECH, true);
                    events.ScheduleEvent(EVENT_BLOOD_LEECH, 30000);
                    break;
                default:
                    break;
                }
            }
        }

        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_death_knight_darkreaverAI(creature);
    }

};

void AddSC_boss_death_knight_darkreaver()
{
    new boss_death_knight_darkreaver();
}
