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
    SPELL_BURNING_SPIRIT                                   = 13489,
	SPELL_BURNING_SPIRIT_BUFF                              = 14744,
    SPELL_FIRE_BLAST                                        = 10199
};

enum Events
{
    EVENT_SUMMON_SPIRITS                                   = 1,
    EVENT_FIRE_BLAST                                       = 2
};

enum Texts
{
	SAY_AGGRO                                              = 0
};

class boss_ambassador_flamelash : public CreatureScript
{
    public:
        boss_ambassador_flamelash() : CreatureScript("boss_ambassador_flamelash") { }

        struct boss_ambassador_flamelashAI : public ScriptedAI
        {
            boss_ambassador_flamelashAI(Creature* creature) : ScriptedAI(creature) { }

            void Reset() override
            {
                DespawnSpirits();

				if (GameObject* go = me->FindNearestGameObject(170581, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170578, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170579, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170580, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170582, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170583, 100))
					go->ResetDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170584, 100))
					go->ResetDoorOrButton();

                _events.Reset();
            }

            void JustDied(Unit* /*killer*/) override 
            {
                DespawnSpirits();
            }
			
            void EnterCombat(Unit* /*who*/) override
            {
				// GOs surrounding him, cosmetic.	
				if (GameObject* go = me->FindNearestGameObject(170581, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170578, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170579, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170580, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170582, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170583, 100))
					go->UseDoorOrButton();
				if (GameObject* go = me->FindNearestGameObject(170584, 100))
					go->UseDoorOrButton();

				Talk(SAY_AGGRO);
				
                _events.ScheduleEvent(EVENT_SUMMON_SPIRITS, 1000);
                _events.ScheduleEvent(EVENT_SUMMON_SPIRITS, 15000);
            }

            void DespawnSpirits()
            {
                std::list<Creature*> Spirits;
                me->GetCreatureListWithEntryInGrid(Spirits, 9178, 100.0f);

                if (Spirits.empty())
                    return;

                for (std::list<Creature*>::const_iterator itr = Spirits.begin(); itr != Spirits.end(); ++itr)
                    (*itr)->DespawnOrUnsummon();
            }

            void SummonSpirits()
            {
                DespawnSpirits();
				me->SummonCreatureGroup(0);
            }

			void SpellHit(Unit* caster, const SpellInfo* spell) override
			{
				if (spell->Id == SPELL_BURNING_SPIRIT)
				{
					DoCast(me, SPELL_BURNING_SPIRIT_BUFF);
				}
			}

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

				if (Creature* spirit = me->FindNearestCreature(9178, 3)) // Burning Spirits
				{
					if (!spirit->IsInCombat())
					{
						spirit->CastSpell(spirit, SPELL_BURNING_SPIRIT);
					}
				}

                _events.Update(diff);

                while (uint32 eventId = _events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_SPIRITS:
                            SummonSpirits();
                            _events.ScheduleEvent(EVENT_SUMMON_SPIRITS, 30000);
                            break;
                        case EVENT_FIRE_BLAST:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_FIRE_BLAST);
                            _events.ScheduleEvent(EVENT_SUMMON_SPIRITS, 15000);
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
            return new boss_ambassador_flamelashAI(creature);
        }
};

void AddSC_boss_ambassador_flamelash()
{
    new boss_ambassador_flamelash();
}
