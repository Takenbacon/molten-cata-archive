#include "ScriptedCreature.h"
#include "ScriptedFollowerAI.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"

class npc_maelstorm_first_wyvern_qdre : public CreatureScript
{
    public:
        npc_maelstorm_first_wyvern_qdre() : CreatureScript("npc_maelstorm_first_wyvern_qdre") {}

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature)  { }

            enum
            {
                ACTION_START_FLYING         = 1,
                ACTION_FINISH_FLYING        = 2,

                SPELL_FORCECAST_TELEPORT    = 84093,
                SPELL_EJECT_ALL_PASSENGERS  = 50630,

                NPC_AGGRA                   = 45028,

                SPELL_DEEPHOLM_INTRO_TAXI   = 84101,
                SPELL_CAMERA                = 84364,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                if (Unit* aggra = summoner->SummonCreature(NPC_AGGRA, *me))
                    aggra->EnterVehicle(me, 0);

                summoner->EnterVehicle(me, 2);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FLYING), me->m_Events.CalculateTime(1000));
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply && who->GetTypeId() == TYPEID_PLAYER)
                    who->m_Events.AddEvent(new DelayEventCastSpell(who, SPELL_DEEPHOLM_INTRO_TAXI, who->GetGUID()), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FLYING:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 35.0f);
                        me->CastSpell((Unit*)NULL, SPELL_CAMERA, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_FLYING), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_FINISH_FLYING:
                        me->CastSpell((Unit*)NULL, 86968, false);
                        me->CastSpell((Unit*)NULL, SPELL_FORCECAST_TELEPORT, false);
                        me->DespawnOrUnsummon();
                        break;
                }
            }
        };
};

class npc_maelstorm_second_wyvern_qdre : public CreatureScript
{
    public:
        npc_maelstorm_second_wyvern_qdre() : CreatureScript("npc_maelstorm_second_wyvern_qdre") {}

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                ACTION_START_FLYING         = 1,
                ACTION_FINISH_FLYING        = 2,

                NPC_AGGRA                   = 45027,
            };

            void IsSummonedBy(Unit* summoner)
            {
                if (Unit* aggra = summoner->SummonCreature(NPC_AGGRA, *me))
                    aggra->EnterVehicle(me, 0);

                summoner->EnterVehicle(me, 1);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FLYING), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FLYING:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 15.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_FLYING), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_FINISH_FLYING:
                        me->CastSpell(me, 62539, false);
                        me->DespawnOrUnsummon();
                        break;
                }
            }
        };
};

class npc_maelstorm_first_aggra_qdre: public CreatureScript
{
    public:
        npc_maelstorm_first_aggra_qdre() : CreatureScript("npc_maelstorm_first_aggra_qdre") {}

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                EVENT_TALK_1 = 6,
                EVENT_TALK_2 = 7,
                EVENT_TALK_3 = 8,
                EVENT_TALK_4 = 9,

                TALK_AGGRA_INTRO = 0,
                TALK_AGGRA_INTRO_1 = 1,
                TALK_AGGRA_INTRO_2 = 2,
                TALK_AGGRA_INTRO_3 = 3,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                events.ScheduleEvent(EVENT_TALK_1, 1000);
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    me->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TALK_1:
                            Talk(TALK_AGGRA_INTRO, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_2, 10000);
                            break;
                        case EVENT_TALK_2:
                            Talk(TALK_AGGRA_INTRO_1, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_3, 10000);
                            break;
                        case EVENT_TALK_3:
                            Talk(TALK_AGGRA_INTRO_2, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_4, 10000);
                            break;
                        case EVENT_TALK_4:
                            Talk(TALK_AGGRA_INTRO_3, me->ToTempSummon()->GetSummonerGUID(), true);
                            break;
                    }
                }
            }
        };
};

class npc_maelstorm_second_aggra_qdre : public CreatureScript
{
    public:
        npc_maelstorm_second_aggra_qdre() : CreatureScript("npc_maelstorm_second_aggra_qdre") {}

    private:
        CreatureAI * GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) {}

            enum
            {
                EVENT_TALK_0    = 1,
                EVENT_TALK_1    = 2,
                EVENT_TALK_2    = 3,
                EVENT_TALK_3    = 4,
                EVENT_TALK_4    = 5,
                EVENT_TALK_5    = 6,
                EVENT_TALK_6    = 7,

                TALK_AGGRA_0    = 0,
                TALK_AGGRA_1    = 1,
                TALK_AGGRA_2    = 2,
                TALK_AGGRA_3    = 3,
                TALK_AGGRA_4    = 4,
                TALK_AGGRA_5    = 5,
                TALK_AGGRA_6    = 6,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* summoner)
            {
                events.ScheduleEvent(EVENT_TALK_0, 1000);
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    me->DespawnOrUnsummon();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                while (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TALK_0:
                            Talk(TALK_AGGRA_0, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_1, 5000);
                            break;
                        case EVENT_TALK_1:
                            Talk(TALK_AGGRA_1, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_2, 6000);
                            break;
                        case EVENT_TALK_2:
                            Talk(TALK_AGGRA_2, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_3, 13000);
                            break;
                        case EVENT_TALK_3:
                            Talk(TALK_AGGRA_3, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_4, 14000);
                            break;
                        case EVENT_TALK_4:
                            Talk(TALK_AGGRA_4, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_5, 10000);
                            break;
                        case EVENT_TALK_5:
                            Talk(TALK_AGGRA_5, me->ToTempSummon()->GetSummonerGUID(), true);
                            events.ScheduleEvent(EVENT_TALK_6, 9000);
                            break;
                        case EVENT_TALK_6:
                            Talk(TALK_AGGRA_6, me->ToTempSummon()->GetSummonerGUID(), true);
                            break;
                    }
                }
            }
        };
};

void AddSC_maelstorm()
{
    new npc_maelstorm_first_wyvern_qdre();
    new npc_maelstorm_second_wyvern_qdre();
    new npc_maelstorm_first_aggra_qdre();
    new npc_maelstorm_second_aggra_qdre();
}
