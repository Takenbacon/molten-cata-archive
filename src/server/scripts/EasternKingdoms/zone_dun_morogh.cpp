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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "Player.h"
#include "Vehicle.h"

class npc_dun_morogh_sanitron_500 : public CreatureScript
{
    public:
        npc_dun_morogh_sanitron_500() : CreatureScript("npc_dun_morogh_sanitron_500") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) {}
    
            enum Enums
            {
                EVENT_MOVE_TO_FIRST_POINT   = 1,
                EVENT_FIRST_POINT           = 2,
                EVENT_MOVE_TO_SECOND_POINT  = 3,
                EVENT_SECOND_POINT          = 4,
                EVENT_MOVE_TO_THIRD_POINT   = 5,
                EVENT_THIRD_POINT           = 6,
                EVENT_MOVE_EXIT             = 7,
                EVENT_EXIT                  = 8,

                NPC_TESLA                   = 46165,
                NPC_CANNON                  = 46208,

                SPELL_DECONTAMINATE_STAGE_1     = 86075,
                SPELL_DECONTAMINATE_STAGE_2_0   = 86084,
                SPELL_DECONTAMINATE_STAGE_2_1   = 86098,
                SPELL_DECONTAMINATE_STAGE_3     = 86086,
                SPELL_CLEAN_CANNON              = 86080,
                SPELL_IRRIDATION                = 80653
            };

            EventMap events;
            Position nextPos;

            void Reset()
            {
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                events.Reset();
            }

            void PassengerBoarded(Unit* passenger, int8 seat, bool apply)
            {
                if (apply)
                {
                    events.ScheduleEvent(EVENT_MOVE_TO_FIRST_POINT, 1);
                    passenger->ToPlayer()->CompleteQuest(27635);
                }
            }
    
            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                switch (events.ExecuteEvent())
                {
                    case EVENT_MOVE_TO_FIRST_POINT:
                        Talk(0);
                        nextPos.SetPositionX(-5173.f);
                        nextPos.SetPositionY(me->GetPositionY() - 9);
                        nextPos.SetPositionZ(290.8398f);
                        me->GetMotionMaster()->MoveSplinePoint(nextPos);
                        events.ScheduleEvent(EVENT_FIRST_POINT, me->GetSplineDuration());
                        break;
                    case EVENT_FIRST_POINT:
                    {
                         std::list<Creature*> teslas;
                         me->GetCreatureListWithEntryInGrid(teslas, NPC_TESLA, 40.0f);

                         if (teslas.size() > 2)
                         {
                             teslas.sort(Trinity::ObjectDistanceOrderPred(me, true));
                             teslas.resize(2);
                         }

                         for (auto tesla : teslas)
                         {
                             tesla->CastSpell(me, SPELL_DECONTAMINATE_STAGE_1);
                         }

                         events.ScheduleEvent(EVENT_MOVE_TO_SECOND_POINT, 2 * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_MOVE_TO_SECOND_POINT:
                        nextPos.SetPositionX(me->GetPositionX()-1);
                        nextPos.SetPositionY(me->GetPositionY() - 12);
                        nextPos.SetPositionZ(290.8398f);
                        me->GetMotionMaster()->MoveSplinePoint(nextPos);
                        events.ScheduleEvent(EVENT_SECOND_POINT, me->GetSplineDuration());
                        break;
                    case EVENT_SECOND_POINT:
                    {
                         std::list<Creature*> cannons;
                         me->GetCreatureListWithEntryInGrid(cannons, NPC_CANNON, 40.0f);
                         for (auto cannon : cannons)
                         {
                             cannon->CastSpell(me, SPELL_CLEAN_CANNON);
                         }

                         std::list<Creature*> teslas;
                         me->GetCreatureListWithEntryInGrid(teslas, NPC_TESLA, 40.0f);

                         if (teslas.size() > 2)
                         {
                             teslas.sort(Trinity::ObjectDistanceOrderPred(me, true));
                             teslas.resize(2);
                         }

                         for (auto tesla : teslas)
                         {
                             tesla->CastSpell(me, RAND(SPELL_DECONTAMINATE_STAGE_2_0, SPELL_DECONTAMINATE_STAGE_2_1));
                         }
                         events.ScheduleEvent(EVENT_MOVE_TO_THIRD_POINT, 5 * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_MOVE_TO_THIRD_POINT:
                        nextPos.SetPositionX(me->GetPositionX()-1);
                        nextPos.SetPositionY(me->GetPositionY() - 9);
                        nextPos.SetPositionZ(290.8398f);
                        me->GetMotionMaster()->MoveSplinePoint(nextPos);
                        events.ScheduleEvent(EVENT_THIRD_POINT, me->GetSplineDuration());
                        break;
                    case EVENT_THIRD_POINT:
                    {
                         std::list<Creature*> teslas;
                         me->GetCreatureListWithEntryInGrid(teslas, NPC_TESLA, 40.0f);

                         if (teslas.size() > 2)
                         {
                             teslas.sort(Trinity::ObjectDistanceOrderPred(me, true));
                             teslas.resize(2);
                         }

                         for (auto tesla : teslas)
                         {
                             tesla->CastSpell(me, SPELL_DECONTAMINATE_STAGE_3);
                         }

                         events.ScheduleEvent(EVENT_MOVE_EXIT, 2 * IN_MILLISECONDS);
                    }
                        break;
                    case EVENT_MOVE_EXIT:
                        Talk(1);
                        if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                            passenger->RemoveAurasDueToSpell(SPELL_IRRIDATION);
                        nextPos.SetPositionX(me->GetPositionX());
                        nextPos.SetPositionY(me->GetPositionY() - 9);
                        nextPos.SetPositionZ(290.8398f);
                        me->GetMotionMaster()->MoveSplinePoint(nextPos);
                        events.ScheduleEvent(EVENT_EXIT, me->GetSplineDuration());
                        break;
                    case EVENT_EXIT:
                        Talk(2);
                        me->SetRespawnDelay(0);
                        me->SetCorpseDelay(5);
                        me->SetRespawnTime(10);
                        me->Kill(me);
                        break;
                }
            }
        };
};

class npc_dun_morogh_toxic_sludge : public CreatureScript
{
    public:
        npc_dun_morogh_toxic_sludge() : CreatureScript("npc_dun_morogh_toxic_sludge") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
    
            void Reset()
            {
                me->CastSpell(me, RAND(78783, 78779));//Add visual
            }
    
            void JustDied(Unit* /*who*/)
            {
                me->CastSpell(me, 84150); //Poison boom at the death
            }
        };
};

void AddSC_dun_morogh()
{
    new npc_dun_morogh_sanitron_500();
    new npc_dun_morogh_toxic_sludge();
}
