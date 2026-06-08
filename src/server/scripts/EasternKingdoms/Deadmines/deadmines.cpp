#include "ScriptMgr.h"
#include "Vehicle.h"
#include "SpellScript.h"
#include "ScriptedGossip.h"
#include "CreatureTextMgr.h"
#include "ScriptedSmoothEscortAI.h"
#include "deadmines.h"

enum
{
    ACTION_FREE = -1,
};

class npc_nightmares_event_note_from_vanessa : public CreatureScript
{
    public:
        npc_nightmares_event_note_from_vanessa() : CreatureScript("npc_nightmares_event_note_from_vanessa") { }

    private:
        enum
        {
            MENU_ID_VANESSAS_INTRO  = 12504,
            ACTION_START_EVENT      = 1,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (action == GOSSIP_ACTION_INFO_DEF + ACTION_START_EVENT)
            {
                if (InstanceScript* instance = player->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_NIGHTMARES_EVENT) == NIGHTMARES_EVENT_NOT_STARTED)
                    {
                        instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_INTRO);
                        creature->DespawnOrUnsummon();
                    }
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (instance->GetBossState(TYPE_CAPTAIN_COOKIE) == DONE && instance->GetData(TYPE_NIGHTMARES_EVENT) == NIGHTMARES_EVENT_NOT_STARTED)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_VANESSAS_INTRO, ACTION_START_EVENT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + ACTION_START_EVENT);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

const float ShipWP[2][3]=
{
    { -65.4138f, -819.954f, 41.0384f },
    { -66.7813f, -837.863f, 41.0630f },
};

class npc_nightmares_event_vanessa_stage_one : public CreatureScript
{
    public:
        npc_nightmares_event_vanessa_stage_one() : CreatureScript("npc_nightmares_event_vanessa_stage_one") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_HELLO_EMOTE   = 1,
                EVENT_SAY_INTRO_1   = 2,
                EVENT_SAY_INTRO_2   = 3,
                EVENT_SAY_INTRO_3   = 4,
                EVENT_SAY_INTRO_4   = 5,
                EVENT_SAY_INTRO_5   = 6,
                EVENT_JUMP          = 7,
                EVENT_CAST_POISON   = 8,
                EVENT_ELIXIR        = 9,

                EMOTE_NOISE         = 1,
                SAY_INTRO_1         = 2,
                SAY_INTRO_2         = 3,
                SAY_INTRO_3         = 4,
                SAY_INTRO_4         = 5,
                SAY_INTRO_5         = 6,
                EMOTE_ELIXIR        = 7,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetVisible(false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_INTRO)
                {
                    me->CastSpell(me, 89279, false);
                    me->SetVisible(true);
                    events.ScheduleEvent(EVENT_HELLO_EMOTE, 500);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HELLO_EMOTE:
                            sCreatureTextMgr->SendChat(me, EMOTE_NOISE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_INTRO_1, 3000);
                            break;
                        case EVENT_SAY_INTRO_1:
                            sCreatureTextMgr->SendChat(me, SAY_INTRO_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_JUMP, 1000);
                            break;
                        case EVENT_JUMP:
                            me->RemoveAura(89279);
                            me->GetMotionMaster()->MoveJump(ShipWP[0][0], ShipWP[0][1], ShipWP[0][2], 10.0f, 10.0f);
                            events.ScheduleEvent(EVENT_SAY_INTRO_2, 5000);
                            break;
                        case EVENT_SAY_INTRO_2:
                            me->GetMotionMaster()->MoveSplinePoint(ShipWP[1][0], ShipWP[1][1], ShipWP[1][2]);
                            sCreatureTextMgr->SendChat(me, SAY_INTRO_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_INTRO_3, 10000);
                            break;
                        case EVENT_SAY_INTRO_3:
                            sCreatureTextMgr->SendChat(me, SAY_INTRO_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_INTRO_4, 11000);
                            break;
                        case EVENT_SAY_INTRO_4:
                            me->SetFacingTo(1.48f);
                            sCreatureTextMgr->SendChat(me, SAY_INTRO_4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_CAST_POISON, 3000);
                            break;
                        case EVENT_CAST_POISON:
                            me->CastSpell((Unit*)NULL, 92100, false);
                            events.ScheduleEvent(EVENT_SAY_INTRO_5, 2000);
                            break;
                        case EVENT_SAY_INTRO_5:
                            sCreatureTextMgr->SendChat(me, SAY_INTRO_5, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_ELIXIR, 5000);
                            break;
                        case EVENT_ELIXIR:
                            sCreatureTextMgr->SendChat(me, EMOTE_ELIXIR, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell((Unit*)NULL, 92113, true);
                            me->CastSpell((Unit*)NULL, 92120, true);
                            me->DespawnOrUnsummon(2000);
                            instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_INTRO_DONE);
                            break;
                    }
                }
            }
        };
};

class npc_nightmares_event_trap : public CreatureScript
{
    public:
        npc_nightmares_event_trap() : CreatureScript("npc_nightmares_event_trap") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.2f, 0.2f, -1.f);
                        enterPos.Relocate(-0.2f, 0.2f, -1.f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.2f, -0.2f, -1.f);
                        enterPos.Relocate(-0.2f, -0.2f, -1.f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(0.2f, 0.2f, -1.f);
                        enterPos.Relocate(0.2f, 0.2f, -1.f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(0.2f, -0.2f, -1.f);
                        enterPos.Relocate(0.2f, -0.2f, -1.f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(0.3f, 0.f, -1.f);
                        enterPos.Relocate(0.3f, 0.f, -1.f);
                        break;
                }
            }
        };
};

class npc_nightmares_event_steam_valve : public CreatureScript
{
    public:
        npc_nightmares_event_steam_valve() : CreatureScript("npc_nightmares_event_steam_valve") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void OnSpellClick(Unit* /*player*/, bool& result)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_STEAM_VALVE_ACTIVATED);
            }
        };
};

class npc_nightmares_event_vanessa_stage_two : public CreatureScript
{
    public:
        npc_nightmares_event_vanessa_stage_two() : CreatureScript("npc_nightmares_event_vanessa_stage_two") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_SAY_GLUBTOK_1         = 1,
                EVENT_SAY_GLUBTOK_2         = 2,
                EVENT_GLUBTOK_NIGHTMARE     = 3,
                EVENT_SAY_HELIX_1           = 4,
                EVENT_SAY_HELIX_2           = 5,
                EVENT_HELIX_NIGHTMARE       = 6,
                EVENT_SAY_REAPER_1          = 7,
                EVENT_SAY_REAPER_2          = 8,
                EVENT_REAPER_NIGHTMARE      = 9,
                EVENT_SAY_RIPSNARL_1        = 10,
                EVENT_SAY_RIPSNARL_2        = 11,
                EVENT_RIPSNARL_NIGHTMARE    = 12,
                EVENT_ADRENALINE            = 13,

                // Glibtok Nightmare
                SAY_GLUBTOK_1               = 1,
                SAY_GLUBTOK_2               = 2,
                EMOTE_GLUBTOK_NIGHTMARE     = 3,

                // Helix Nightmare
                SAY_HELIX_1                 = 4,
                SAY_HELIX_2                 = 5,

                // Foe Reaper 5000 Nightmare
                SAY_FOE_REAPER_1            = 6,
                SAY_FOE_REAPER_2            = 7,
                EMOTE_FOE_REAPER_NIGHTMARE  = 8,

                // Ripsnarl Nightmare
                SAY_RIPSNARL_1              = 9,
                SAY_RIPSNARL_2              = 10,
                EMOTE_RIPSNARL_NIGHTMARE    = 11,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT)
                {
                    switch (data)
                    {
                        case NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE:
                            events.ScheduleEvent(EVENT_SAY_GLUBTOK_1, 1000);
                            break;
                        case NIGHTMARES_EVENT_HELIX_NIGHTMARE:
                            events.ScheduleEvent(EVENT_SAY_HELIX_1, 5000);
                            break;
                        case NIGHTMARES_EVENT_REAPER_NIGHTMARE:
                            events.ScheduleEvent(EVENT_SAY_REAPER_1, 4000);
                            break;
                        case NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE:
                            events.ScheduleEvent(EVENT_SAY_RIPSNARL_1, 3000);
                            break;
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SAY_GLUBTOK_1:
                            sCreatureTextMgr->SendChat(me, SAY_GLUBTOK_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_GLUBTOK_2, 8000);
                            break;
                        case EVENT_SAY_GLUBTOK_2:
                            sCreatureTextMgr->SendChat(me, SAY_GLUBTOK_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_GLUBTOK_NIGHTMARE, 4000);
                            break;
                        case EVENT_GLUBTOK_NIGHTMARE:
                            instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_SPEACH_DONE);
                            sCreatureTextMgr->SendChat(me, EMOTE_GLUBTOK_NIGHTMARE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            me->CastSpell((Unit*)NULL, 92583, true);
                            me->CastSpell((Unit*)NULL, 92565, true);
                            me->DespawnOrUnsummon(2000);
                            break;
                        case EVENT_SAY_HELIX_1:
                            sCreatureTextMgr->SendChat(me, SAY_HELIX_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_HELIX_2, 7000);
                            break;
                        case EVENT_SAY_HELIX_2:
                            sCreatureTextMgr->SendChat(me, SAY_HELIX_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_HELIX_NIGHTMARE, 5000);
                            break;
                        case EVENT_HELIX_NIGHTMARE:
                            me->CastSpell((Unit*)NULL, 92583, true);
                            me->CastSpell((Unit*)NULL, 92566, true);
                            instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_HELIX_NIGHTMARE_SPEACH_DONE);
                            me->DespawnOrUnsummon(2000);
                            break;
                        case EVENT_SAY_REAPER_1:
                            sCreatureTextMgr->SendChat(me, SAY_FOE_REAPER_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_REAPER_2, 4000);
                            break;
                        case EVENT_SAY_REAPER_2:
                            sCreatureTextMgr->SendChat(me, SAY_FOE_REAPER_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_REAPER_NIGHTMARE, 7000);
                            break;
                        case EVENT_REAPER_NIGHTMARE:
                            me->CastSpell((Unit*)NULL, 92583, true);
                            me->CastSpell((Unit*)NULL, 92567, true);
                            sCreatureTextMgr->SendChat(me, EMOTE_FOE_REAPER_NIGHTMARE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            me->DespawnOrUnsummon(2000);
                            break;
                        case EVENT_SAY_RIPSNARL_1:
                            sCreatureTextMgr->SendChat(me, SAY_RIPSNARL_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_SAY_RIPSNARL_2, 7000);
                            break;
                        case EVENT_SAY_RIPSNARL_2:
                            sCreatureTextMgr->SendChat(me, SAY_RIPSNARL_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            events.ScheduleEvent(EVENT_RIPSNARL_NIGHTMARE, 7000);
                            break;
                        case EVENT_RIPSNARL_NIGHTMARE:
                            me->CastSpell((Unit*)NULL, 92583, false);
                            me->CastSpell((Unit*)NULL, 92568, false);
                            sCreatureTextMgr->SendChat(me, EMOTE_RIPSNARL_NIGHTMARE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            events.ScheduleEvent(EVENT_ADRENALINE, 3000);
                            break;
                        case EVENT_ADRENALINE:
                            me->CastSpell((Unit*)NULL, 92604, false);
                            instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_SPEACH_DONE);
                            me->DespawnOrUnsummon(2000);
                            break;
                    }
                }
            }
        };
};

class npc_nightmares_event_icicle : public CreatureScript
{
    public:
        npc_nightmares_event_icicle() : CreatureScript("npc_nightmares_event_icicle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_ICICLE   = 1,
            };

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ICICLE), me->m_Events.CalculateTime(4000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ICICLE)
                {
                    me->CastSpell(me, 92201, false);
                    me->CastSpell(me, 92202, false);
                }
            }
        };
};

class npc_nightmares_event_glubtok : public CreatureScript
{
    public:
        npc_nightmares_event_glubtok() : CreatureScript("npc_nightmares_event_glubtok") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SPIRIT_STRIKE = 1,
            };

            EventMap events;

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SPIRIT_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), 59304, false);
                    events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_nightmares_event_helix : public CreatureScript
{
    public:
        npc_nightmares_event_helix() : CreatureScript("npc_nightmares_event_helix") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HELIX_EMOTE_SPIDER    = 1,
                EVENT_HELIX_RIDE            = 2,
                EVENT_SPIRIT_STRIKE         = 3,

                ACTION_START_EVENT          = 1,

                EMOTE_HELIX_NIGHTMARE_1     = 1,
                EMOTE_HELIX_NIGHTMARE_2     = 2,

                SPELL_HELIX_RIDE            = 88337,
                SPELL_RIDE_FACE_TARGETTING  = 88349,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_HELIX_NIGHTMARE)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_EVENT), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_EVENT)
                {
                    Talk(EMOTE_HELIX_NIGHTMARE_1);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->SetInCombatWithZone();
                    events.ScheduleEvent(EVENT_HELIX_EMOTE_SPIDER, 3000);
                }
            }

            void OnExitVehicle(Unit* /*vehicle*/, uint32 /*seatId*/)
            {
                events.ScheduleEvent(EVENT_HELIX_RIDE, urand(2000, 7000));
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
                events.ScheduleEvent(EVENT_HELIX_RIDE, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_HELIX_NIGHTMARE_DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SPIRIT_STRIKE:
                            {
                                Unit* target = me->GetVehicleBase();

                                if (!target)
                                    target = me->GetVictim();

                                me->CastSpell(target, 59304, false);
                                events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
                            }
                            break;
                        case EVENT_HELIX_EMOTE_SPIDER:
                            Talk(EMOTE_HELIX_NIGHTMARE_2);
                            break;
                        case EVENT_HELIX_RIDE:
                            me->CastSpell(me, SPELL_HELIX_RIDE, false);
                            me->CastSpell(me, SPELL_RIDE_FACE_TARGETTING, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_nightmares_event_lightning_platter : public CreatureScript
{
    public:
        npc_nightmares_event_lightning_platter() : CreatureScript("npc_nightmares_event_lightning_platter") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_INSTALL = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INSTALL)
                    for (int i = 0; i < 8; ++i)
                        if (Creature* wall = me->SummonCreature(49521, *me))
                            wall->EnterVehicle(me, i);

                me->CastSpell(me, 95519, false);
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class npc_nightmares_event_foe_reaper_5000 : public CreatureScript
{
    public:
        npc_nightmares_event_foe_reaper_5000() : CreatureScript("npc_nightmares_event_foe_reaper_5000") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SPIRIT_STRIKE = 1,
            };

            EventMap events;

            void Reset()
            {
                me->CastSpell(me, 24263, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_REAPER_NIGHTMARE_DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SPIRIT_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), 59304, false);
                    events.ScheduleEvent(EVENT_SPIRIT_STRIKE, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

const Position EmmeWorgensSP[3] =
{
    { -101.917f, -718.755f, 8.72638f, 5.51524f },
    { -94.4028f, -719.727f, 8.59865f, 3.56047f },
    { -97.7917f, -717.854f, 8.66809f, 4.52040f },
};

class npc_nightmares_event_emme_harrington : public CreatureScript
{
    public:
        npc_nightmares_event_emme_harrington() : CreatureScript("npc_nightmares_event_emme_harrington") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , activeWorgenCount(0)
            { }

            enum
            {
                EVENT_TAUNT = 1,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 activeWorgenCount;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_RIPSNARL_EMME)
                {
                    for (int i = 0; i < 3; ++i)
                    {
                        if (Creature* worgen = me->SummonCreature(49532, EmmeWorgensSP[i]))
                        {
                            worgen->CombatStart(me, true);
                            worgen->AddThreat(me, 0.f);
                            me->AddThreat(worgen, 0.f);
                        }
                    }

                    activeWorgenCount = 3;
                    me->CastSpell((Unit*)NULL, 92308, false);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
                    events.ScheduleEvent(EVENT_TAUNT, urand(7000, 14000));
                }
            }

            void BeforeDied(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, 92603, false);
                instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_FAIL);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                if (summoned->GetEntry() == 49532)
                {
                    --activeWorgenCount;

                    if (!activeWorgenCount)
                    {
                        me->DespawnOrUnsummon(10000);
                        me->CastSpell((Unit*)NULL, 92604, false);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_EMME_DONE);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TAUNT)
                {
                    me->CastSpell((Unit*)NULL, 92308, false);
                    events.ScheduleEvent(EVENT_TAUNT, urand(7000, 14000));
                }
            }
        };
};

const Position ErikWorgensSP[3] =
{
    { 3.13715f, -760.031f, 9.72600f, 5.39307f },
    { 4.04340f, -767.278f, 9.82791f, 1.43117f },
    { 9.17882f, -762.134f, 9.54959f, 3.38594f },
};

class npc_nightmares_event_erik_harrington : public CreatureScript
{
    public:
        npc_nightmares_event_erik_harrington() : CreatureScript("npc_nightmares_event_erik_harrington") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , activeWorgenCount(0)
            { }

            enum
            {
                EVENT_TAUNT = 1,
            };

            InstanceScript* instance;
            EventMap events;
            uint8 activeWorgenCount;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_RIPSNARL_ERIK)
                {
                    for (int i = 0; i < 3; ++i)
                    {
                        if (Creature* worgen = me->SummonCreature(49532, ErikWorgensSP[i]))
                        {
                            worgen->CombatStart(me, true);
                            worgen->AddThreat(me, 0.f);
                            me->AddThreat(worgen, 0.f);
                        }
                    }

                    activeWorgenCount = 3;
                    me->CastSpell((Unit*)NULL, 92308, false);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
                    events.ScheduleEvent(EVENT_TAUNT, urand(7000, 14000));
                }
            }

            void BeforeDied(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, 92603, false);
                instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_FAIL);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                if (summoned->GetEntry() == 49532)
                {
                    --activeWorgenCount;

                    if (!activeWorgenCount)
                    {
                        me->DespawnOrUnsummon(10000);
                        me->CastSpell((Unit*)NULL, 92604, false);
                        instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_ERIK_DONE);
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TAUNT)
                {
                    me->CastSpell((Unit*)NULL, 92308, false);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                    events.ScheduleEvent(EVENT_TAUNT, urand(7000, 14000));
                }
            }
        };
};

class npc_nightmares_event_calissa_harrington : public CreatureScript
{
    public:
        npc_nightmares_event_calissa_harrington() : CreatureScript("npc_nightmares_event_calissa_harrington") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)  : ScriptedAI(creature) { }

            enum
            {
                ACTION_TALK         = 1,

                CALISSA_SAY_I_LOVE  = 0,
                CALISSA_DYING       = 1,
            };

            EventMap events;
            bool dying;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                dying = false;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_RIPSNARL_ERIK)
                {
                    me->CastSpell(me, 92608, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK), me->m_Events.CalculateTime(12000));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_TALK)
                    sCreatureTextMgr->SendChat(me, CALISSA_SAY_I_LOVE, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!dying && me->HealthBelowPctDamaged(30, damage))
                {
                    dying = true;
                    sCreatureTextMgr->SendChat(me, CALISSA_DYING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                }
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply && me->IsAlive())
                    me->RemoveAllAuras();
            }

            void BeforeDied(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, 92603, false);

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_FAIL);
            }
        };
};

class npc_nightmares_event_james_harrington : public CreatureScript
{
    public:
        npc_nightmares_event_james_harrington() : CreatureScript("npc_nightmares_event_james_harrington") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_TALK         = 1,

                RIPSNARL_SAY_SORRY  = 0,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_NIGHTMARES_EVENT && data == NIGHTMARES_EVENT_RIPSNARL_ERIK)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK), me->m_Events.CalculateTime(10000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_TALK)
                    sCreatureTextMgr->SendChat(me, RIPSNARL_SAY_SORRY, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                passenger->m_movementInfo.transport.pos.Relocate(-0.21945f, 0.7386f, 1.47555f);
                enterPos.Relocate(-0.21945f, 0.7386f, 1.47555f);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_DONE);
            }
        };
};

class spell_nightmares_event_ride_magma_vehicle : public SpellScriptLoader
{
    public:
        spell_nightmares_event_ride_magma_vehicle() : SpellScriptLoader("spell_nightmares_event_ride_magma_vehicle") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_nightmares_event_icicle_targeting : public SpellScriptLoader
{
    public:
        spell_nightmares_event_icicle_targeting() : SpellScriptLoader("spell_nightmares_event_icicle_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

struct CannonCoord
{
    const Position CannonSP;
    const Position TargetSP;
};

const CannonCoord Coords[8] =
{
    { { -122.9f, -388.81f, 59.076f, 0.0f }, { -90.43f, -375.74f, 58.016f, 0.0f } },
    { { -82.31f, -775.50f, 26.893f, 0.0f }, { -88.42f, -724.72f, 8.6750f, 0.0f } },
    { { -89.25f, -782.52f, 17.256f, 0.0f }, { -100.8f, -703.77f, 9.2940f, 0.0f } },
    { { -72.10f, -786.89f, 39.553f, 0.0f }, { -72.55f, -731.22f, 8.5869f, 0.0f } },
    { { -46.81f, -783.19f, 18.493f, 0.0f }, { -30.63f, -727.73f, 8.5210f, 0.0f } },
    { { -58.64f, -787.13f, 39.350f, 0.0f }, { -49.32f, -730.05f, 9.3204f, 0.0f } },
    { { -40.00f, -793.30f, 39.475f, 0.0f }, { -12.05f, -740.25f, 9.1094f, 0.0f } },
    { { -30.26f, -793.06f, 19.237f, 0.0f }, { 0.5121f, -768.22f, 9.8013f, 0.0f } },
};

class npc_deadmines_defias_cannon : public CreatureScript
{
    public:
        npc_deadmines_defias_cannon() : CreatureScript("npc_deadmines_defias_cannon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                EVENT_INSTALL_PASSENGER = 1,
                EVENT_SHOOT             = 2,
            };

            EventMap events;
            ObjectGuid targetGUID;
            ObjectGuid markGUID;

            void InitializeAI()
            {
                targetGUID.Clear();
                markGUID.Clear();
                me->SetReactState(REACT_PASSIVE);
                me->SetControlled(true, UNIT_STATE_ROOT);
                events.ScheduleEvent(EVENT_INSTALL_PASSENGER, 100);
            }

            void ResetVehicle()
            {
                if (Creature* target = Unit::GetCreature(*me, targetGUID))
                    target->DespawnOrUnsummon();

                markGUID.Clear();
                targetGUID.Clear();
                me->CastStop();
                events.Reset();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                summoned->ExitVehicle();
                ResetVehicle();
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (apply)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);

                    if (who->ToCreature())
                        events.ScheduleEvent(EVENT_SHOOT, 1000);
                    else
                    {
                        events.Reset();
                        me->CastStop();

                        if (InstanceScript* instance = me->GetInstanceScript())
                        {
                            if (instance->IsEncounterInProgress())
                            {
                                who->ExitVehicle();
                                who->Kill(me);
                            }
                        }
                    }
                }
                else if (who->ToCreature())
                    ResetVehicle();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 event_id = events.ExecuteEvent())
                {
                    switch (event_id)
                    {
                        case EVENT_INSTALL_PASSENGER:
                            {
                                int cannonId = -1;
                                float dist = std::numeric_limits<float>::max();

                                for (int i = 0; i < 8; ++i)
                                {
                                    float dist_ = me->GetExactDist(&Coords[i].CannonSP);

                                    if (dist > dist_ && dist_ < 10.0f)
                                    {
                                        dist = dist_;
                                        cannonId = i;
                                    }
                                }

                                if (cannonId >= 0)
                                {
                                    float x, y;
                                    me->GetNearPoint2D(x, y, 2.5f, me->GetOrientation() + M_PI);
                                    uint32 driverEntry = (cannonId ? 48522 : 48230);

                                    if (Creature* driver = me->SummonCreature(driverEntry, x, y, me->GetPositionZ(), me->GetOrientation()))
                                        driver->EnterVehicle(me);

                                    if (Creature* target = me->SummonCreature(45979, Coords[cannonId].TargetSP))
                                    {
                                        targetGUID = target->GetGUID();
                                        me->SetFacingTo(me->GetAngle(target));
                                    }

                                    if (Creature* mark = me->SummonCreature(48446, Coords[cannonId].TargetSP))
                                    {
                                        markGUID = mark->GetGUID();
                                        mark->CastSpell(mark, 90101, false);
                                    }
                                }
                            }
                            break;
                        case EVENT_SHOOT:
                            {
                                if (Creature* target = Unit::GetCreature(*me, targetGUID))
                                    me->CastSpell(target, 91065, false);

                                events.ScheduleEvent(EVENT_SHOOT, urand(2000, 5000));
                            }
                            break;
                    }
                }
            }
        };
};

class npc_deadmines_mining_powder : public CreatureScript
{
    public:
        npc_deadmines_mining_powder() : CreatureScript("npc_deadmines_mining_powder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool boom;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                Reset();
            }

            void Reset()
            {
                boom = false;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (!boom)
                    {
                        boom = true;
                        me->SetDisplayId(11686);
                        me->CastSpell((Unit*)NULL, 90096, false);
                        me->CastSpell((Unit*)NULL, 89769, false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->DespawnOrUnsummon(1000);
                    }
                }
            }
        };
};

class go_deadmines_teleporter : public GameObjectScript
{
    public:
        go_deadmines_teleporter() : GameObjectScript("go_deadmines_teleporter") { }

    private:
        enum
        {
            MENU_ID_TELEPORTER      = 12691,

            OPTION_MAST_ROOM        = 1,
            OPTION_GOBLIN_FOUNDRY   = 2,
            OPTION_SHIP             = 3,
        };

        bool OnGossipSelect(Player* player, GameObject* /*gameObject*/, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + OPTION_MAST_ROOM:
                    player->CastSpell(player, 95770, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_GOBLIN_FOUNDRY:
                    player->CastSpell(player, 95771, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_SHIP:
                    player->CastSpell(player, 95772, false);
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, GameObject* gameObject)
        {
            if (player->IsInCombat())
                return true;

            if (InstanceScript* instance = gameObject->GetInstanceScript())
            {
                if (instance->GetBossState(TYPE_GLUBTOK) == DONE && instance->GetBossState(TYPE_HELIX_GEARBREAKER) == DONE)
                {
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_MAST_ROOM, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_MAST_ROOM);

                    if (instance->GetBossState(TYPE_FOE_REAPER_5000) == DONE)
                    {
                        player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_GOBLIN_FOUNDRY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_GOBLIN_FOUNDRY);

                        if (instance->GetBossState(TYPE_ADMIRA_RIPSNARL) == DONE)
                            player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_SHIP, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_SHIP);
                    }
                }
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(gameObject), gameObject->GetGUID());
            return true;
        }
};

class go_deadmines_defias_cannon : public GameObjectScript
{
    public:
        go_deadmines_defias_cannon() : GameObjectScript("go_deadmines_defias_cannon") { }
        
    private:
        bool OnGossipHello(Player* player, GameObject* go)
        {
            enum
            {
                INFORM_BOOM = 3,
            };

            if (InstanceScript* instance = go->GetInstanceScript())
                for (int data = TYPE_GLUBTOK; data <= TYPE_FOE_REAPER_5000; ++data)
                    if (instance->GetBossState(data) != DONE)
                        return true;

            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
            go->SetGoState(GO_STATE_ACTIVE);
            go->PlayDirectSound(1400);

            if (Creature* bomb = go->SummonCreature(45979, -106.967f, -660.372f, 7.505134f, 0.0f, TEMPSUMMON_TIMED_DESPAWN, 2000))
            {
                if (bomb->IsAIEnabled())
                    sCreatureTextMgr->SendChat(bomb, INFORM_BOOM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                bomb->CastSpell((Unit*)NULL, 92074, false);
            }

            if (GameObject* door = player->FindNearestGameObject(16397, 30.0f))
            {
                door->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);
                door->PlayDirectSound(3079);
            }

            return true;
        }
};

class spell_deadmines_eject_all_passengers : public SpellScriptLoader
{
    public:
        spell_deadmines_eject_all_passengers() : SpellScriptLoader("spell_deadmines_eject_all_passengers") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            bool Load()
            {
                return GetCaster()->IsVehicle();
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->GetVehicleKit()->RemoveAllPassengers();
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class go_deadmines_ball_and_chain : public GameObjectScript
{
    public:
        go_deadmines_ball_and_chain() : GameObjectScript("go_deadmines_ball_and_chain") { }
        
    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            static const uint32 MonkeyEntry[4] = { 48278, 48440, 48441, 48442 };
            for (int i = 0; i < 4; ++i)
                if (Creature* monkey = go->FindNearestCreature(MonkeyEntry[i], 3.0f))
                    if (monkey->IsAIEnabled())
                        monkey->AI()->DoAction(ACTION_FREE);

            return true;
        }
};

class npc_deadmines_mining_monkey : public CreatureScript
{
    public:
        npc_deadmines_mining_monkey() : CreatureScript("npc_deadmines_mining_monkey") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_TROWN = 1,
            };

            EventMap events;
            bool isFree;

            void InitializeAI()
            {
                isFree = false;
                events.ScheduleEvent(EVENT_TROWN, 500);
                Reset();
            }

            void Reset()
            {
                if (!isFree)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 233);
                }
                else
                {
                    me->SetControlled(false, UNIT_STATE_ROOT);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                    me->GetMotionMaster()->MoveRandom(10.0f);
                    me->setFaction(1665);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FREE)
                {
                    isFree = true;
                    me->DeleteThreatList();
                    me->CombatStop();
                    Reset();
                    me->DespawnOrUnsummon(25000);
                }
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TROWN)
                {
                    me->CastSpell(me->GetVictim(), 91038, false);
                    events.ScheduleEvent(EVENT_TROWN, 1500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

const Position CraftsmanSP[2]=
{
    { -211.553f, -602.541f, 26.577f, 6.104f },
    { -212.877f, -610.480f, 27.111f, 6.104f },
};

class npc_deadmines_goblin_engineer : public CreatureScript
{
    public:
        npc_deadmines_goblin_engineer() : CreatureScript("npc_deadmines_goblin_engineer") { }
        
    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) 
                : ScriptedAI(creature)
                , summons(me)
            { }

            enum
            {
                ACTION_CRAFTSMAN_SAY_1  = 1,
                ACTION_CRAFTSMAN_SAY_2  = 2,
                ACTION_CRAFTSMAN_SAY_3  = 3,
                ACTION_ENGINEER_SAY_1   = 4,

                CRAFTSMAN_SAY_1         = 0,
                CRAFTSMAN_SAY_2         = 1,
                CRAFTSMAN_SAY_3         = 2,
                ENGINEER_SAY_1          = 0,
            };

            SummonList summons;

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ENGINEER_START_RUN:
                        {
                            float x, y, z, angle = M_PI / 2;
                            me->GetPosition(x, y, z);

                            for (int i = 0; i < 2; ++i)
                            {
                                if (Creature* craftsman = me->SummonCreature(48280, CraftsmanSP[i]))
                                {
                                    craftsman->GetMotionMaster()->MoveSplinePath(i, false, false, 7.5f);
                                    craftsman->DespawnOrUnsummon(craftsman->GetSplineDuration());
                                    summons.Summon(craftsman);
                                }
                            }

                            me->GetMotionMaster()->MoveSplinePath(1), false, false, 7.5f;
                            me->DespawnOrUnsummon(me->GetSplineDuration());

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CRAFTSMAN_SAY_1), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_CRAFTSMAN_SAY_1:
                        {
                            auto itr = summons.begin();

                            if (Creature* craftsman = Unit::GetCreature(*me, *itr))
                                sCreatureTextMgr->SendChat(craftsman, CRAFTSMAN_SAY_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGINEER_SAY_1), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_ENGINEER_SAY_1:
                        sCreatureTextMgr->SendChat(me, ENGINEER_SAY_1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CRAFTSMAN_SAY_2), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_CRAFTSMAN_SAY_2:
                        {
                            auto itr = summons.begin();
                            ++itr;

                            if (Creature* craftsman = Unit::GetCreature(*me, *itr))
                                sCreatureTextMgr->SendChat(craftsman, CRAFTSMAN_SAY_2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CRAFTSMAN_SAY_3), me->m_Events.CalculateTime(2000));
                        }
                        break;
                    case ACTION_CRAFTSMAN_SAY_3:
                        {
                            auto itr = summons.begin();

                            if (Creature* craftsman = Unit::GetCreature(*me, *itr))
                                sCreatureTextMgr->SendChat(craftsman, CRAFTSMAN_SAY_3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                        }
                        break;
                }
            }
        };
};

class at_reaper_room_enter : public AreaTriggerScript
{
    public:
        at_reaper_room_enter() : AreaTriggerScript("at_reaper_room_enter") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(TYPE_ENGINEER_RUN, DONE);

            return false;
        }
};

class npc_deadmines_lieutenant_horatio_laine : public CreatureScript
{
    public:
        npc_deadmines_lieutenant_horatio_laine() : CreatureScript("npc_deadmines_lieutenant_horatio_laine") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDeadminesAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_SAY_DEADMINES_DONE_1 = 1,
                ACTION_SAY_DEADMINES_DONE_2 = 2,
                ACTION_SAY_DEADMINES_DONE_3 = 3,
                ACTION_SAY_DEADMINES_DONE_4 = 4,
                ACTION_SAY_DEADMINES_DONE_5 = 5,
                ACTION_MOVE_TO_COOCKIE      = 6,
                ACTION_KNEEL                = 7,
                ACTION_SUNGLASSES           = 8,
                ACTION_ON_POSITION          = 9,

                SAY_DEADMINES_DONE_1        = 1,
                SAY_DEADMINES_DONE_2        = 2,
                SAY_DEADMINES_DONE_3        = 3,
                SAY_DEADMINES_DONE_4        = 4,
                SAY_DEADMINES_DONE_5        = 5,
            };

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CAPTAIN_COOKIE && data == DONE)
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->GetMotionMaster()->MoveSplinePath(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_1), me->m_Events.CalculateTime(30000));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ON_POSITION:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                    case ACTION_SAY_DEADMINES_DONE_1:
                        Talk(SAY_DEADMINES_DONE_1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_2), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_SAY_DEADMINES_DONE_2:
                        Talk(SAY_DEADMINES_DONE_2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_3), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_SAY_DEADMINES_DONE_3:
                        Talk(SAY_DEADMINES_DONE_3);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_COOCKIE), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_MOVE_TO_COOCKIE:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        me->GetMotionMaster()->MoveSplinePath(2, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KNEEL), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                        break;
                    case ACTION_KNEEL:
                        me->SetStandState(UNIT_STAND_STATE_KNEEL);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_4), me->m_Events.CalculateTime(2500));
                        break;
                    case ACTION_SAY_DEADMINES_DONE_4:
                        Talk(SAY_DEADMINES_DONE_4);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUNGLASSES), me->m_Events.CalculateTime(3500));
                        break;
                    case ACTION_SUNGLASSES:
                        me->CastSpell(me, 78935, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_5), me->m_Events.CalculateTime(2500));
                        break;
                    case ACTION_SAY_DEADMINES_DONE_5:
                        Talk(SAY_DEADMINES_DONE_5);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                }
            }
        };
};

class npc_deadmines_stormwind_investigator : public CreatureScript
{
    public:
        npc_deadmines_stormwind_investigator() : CreatureScript("npc_deadmines_stormwind_investigator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_ON_POSITION = 1,
            };

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_INVESTIGATOR_ID)
                {
                    me->GetMotionMaster()->MoveSplinePath(data);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_POSITION)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
            }
        };
};

class npc_deadmines_kagtha : public CreatureScript
{
    public:
        npc_deadmines_kagtha() : CreatureScript("npc_deadmines_kagtha") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_SAY_DEADMINES_DONE_2 = 1,
                ACTION_SAY_DEADMINES_DONE_3 = 2,
                ACTION_FACING               = 3,

                SAY_DEADMINES_DONE_1        = 1,
                SAY_DEADMINES_DONE_2        = 2,
                SAY_DEADMINES_DONE_3        = 3,
            };

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CAPTAIN_COOKIE && data == DONE)
                {
                    Talk(SAY_DEADMINES_DONE_1);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->GetMotionMaster()->MoveSplinePath(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_2), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SAY_DEADMINES_DONE_2:
                        Talk(SAY_DEADMINES_DONE_2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_DEADMINES_DONE_3), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_SAY_DEADMINES_DONE_3:
                        Talk(SAY_DEADMINES_DONE_3);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FACING), me->m_Events.CalculateTime(2500));
                        break;
                    case ACTION_FACING:
                        me->SetFacingTo(1.618f);
                        break;
                }
            }
        };
};

class npc_deadmines_miss_mayhem : public CreatureScript
{
    public:
        npc_deadmines_miss_mayhem() : CreatureScript("npc_deadmines_miss_mayhem") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_ON_POSITION = 1,
            };

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CAPTAIN_COOKIE && data == DONE)
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                    me->GetMotionMaster()->MoveSplinePath(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ON_POSITION)
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            }
        };
};

void AddSC_deadmines()
{
    new npc_nightmares_event_note_from_vanessa();
    new npc_nightmares_event_vanessa_stage_one();
    new npc_nightmares_event_trap();
    new npc_nightmares_event_steam_valve();
    new npc_nightmares_event_vanessa_stage_two();
    new npc_nightmares_event_icicle();
    new npc_nightmares_event_glubtok();
    new npc_nightmares_event_helix();
    new npc_nightmares_event_lightning_platter();
    new npc_nightmares_event_foe_reaper_5000();
    new npc_nightmares_event_emme_harrington();
    new npc_nightmares_event_erik_harrington();
    new npc_nightmares_event_calissa_harrington();
    new npc_nightmares_event_james_harrington();
    new npc_deadmines_defias_cannon();
    new npc_deadmines_mining_powder();
    new npc_deadmines_mining_monkey();
    new npc_deadmines_goblin_engineer();
    new npc_deadmines_lieutenant_horatio_laine();
    new npc_deadmines_stormwind_investigator();
    new npc_deadmines_kagtha();
    new npc_deadmines_miss_mayhem();

    new go_deadmines_teleporter();
    new go_deadmines_defias_cannon();
    new go_deadmines_ball_and_chain();

    new at_reaper_room_enter();

    new spell_nightmares_event_ride_magma_vehicle();
    new spell_nightmares_event_icicle_targeting();
    new spell_deadmines_eject_all_passengers();
}
