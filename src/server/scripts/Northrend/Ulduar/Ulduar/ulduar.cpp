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

#include "Vehicle.h"
#include "ScriptMgr.h"
#include "Transport.h"
#include "TransportMgr.h"
#include "MoveSplineInit.h"
#include "CreatureTextMgr.h"
#include "GameObjectAI.h"
#include "ulduar.h"

class npc_ulduar_mechanolift : public CreatureScript
{
    public:
        npc_ulduar_mechanolift() : CreatureScript("npc_ulduar_mechanolift") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        enum
        {
            ACTION_INSTALL_CONTAINER    = 1,

            SPELL_DUSTY_EXPLOSION       = 63360,
            SPELL_DUST_CLOUD_IMPACT     = 54740,
            SPELL_PARACHUTE             = 56093,

            NPC_PYRITE_CONTAINER        = 33218,
        };

        class SummonPyriteEvent : public BasicEvent
        {
            public:
                SummonPyriteEvent(Creature* container)
                    : m_container(container)
                { }

                bool Execute(uint64 execTime, uint32 /*diff*/)
                {
                    m_container->RemoveAllAurasOnEvade();
                    m_container->SummonCreature(NPC_PYRITE, *m_container);
                    m_container->CastSpell(m_container, SPELL_DUSTY_EXPLOSION, false);
                    m_container->CastSpell(m_container, SPELL_DUST_CLOUD_IMPACT, false);
                    m_container->DespawnOrUnsummon(1000);
                    return true;
                }

            private:
                Creature* m_container;
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            ObjectGuid containerGUID;

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL_CONTAINER), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INSTALL_CONTAINER)
                {
                    Creature* container = NULL;

                    if (me->IsSummon())
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            container = summoner->SummonCreature(NPC_PYRITE_CONTAINER, *me);

                    if (!container)
                        container = me->SummonCreature(NPC_PYRITE_CONTAINER, *me);

                    if (container)
                    {
                        containerGUID = container->GetGUID();
                        container->EnterVehicle(me, 1);
                        container->m_Events.AddEvent(new DelayEventCastSpell(container, 63605, me->GetGUID()), container->m_Events.CalculateTime(250));
                    }
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 62987), me->m_Events.CalculateTime(50));
                me->SetDisplayId(11686);
                me->DespawnOrUnsummon(2000);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if (Creature* container = ObjectAccessor::GetCreature(*me, containerGUID))
                {
                    container->CastSpell(container, SPELL_PARACHUTE, false);
                    container->GetMotionMaster()->MoveFall();
                    container->m_Events.AddEvent(new SummonPyriteEvent(container), container->m_Events.CalculateTime(container->GetSplineDuration() + 250));
                }
            }

            void UpdateAI(uint32 diff) override { }
        };
};

struct ulduar_colossus_ai : public ScriptedAI
{
    ulduar_colossus_ai(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        EVENT_GROUND_SLAM   = 1,

        SPELL_GROUND_SLAM   = 62625,
    };

    EventMap events;

    void Reset()
    {
        events.Reset();
    }

    void EnterCombat(Unit* /*who*/)
    {
        events.ScheduleEvent(EVENT_GROUND_SLAM, urand(2500, 5000));
    }

    void JustDied(Unit* /*killer*/)
    {
        events.Reset();
    }

    void UpdateAI(uint32 diff)
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (events.ExecuteEvent() == EVENT_GROUND_SLAM)
        {
            me->CastSpell((Unit*)NULL, SPELL_GROUND_SLAM, false);
            events.ScheduleEvent(EVENT_GROUND_SLAM, urand(10000, 20000));
        }

        DoMeleeAttackIfReady();
    }
};

class npc_ulduar_colossus : public CreatureScript
{
    public:
        npc_ulduar_colossus() : CreatureScript("npc_ulduar_colossus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<ulduar_colossus_ai>(creature);
        }
};

class npc_ulduar_colossus_at_leviathan_gates : public CreatureScript
{
    public:
        npc_ulduar_colossus_at_leviathan_gates() : CreatureScript("npc_ulduar_colossus_at_leviathan_gates") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ulduar_colossus_ai
        {
            creature_script_impl(Creature* creature) : ulduar_colossus_ai(creature) { }

            void JustDied(Unit* killer) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_COLOSSUS_DIED, 1);

                ulduar_colossus_ai::JustDied(killer);
            }
        };
};

class at_ulduar_base_camp : public AreaTriggerScript
{
    public:
        at_ulduar_base_camp() : AreaTriggerScript("at_ulduar_base_camp") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_INTRO);

            return false;
        }
};

enum
{
    TYPE_HARD_MODE_INITIATOR    = 100,
};

class npc_ulduar_base_camp_high_explorer_dellorah : public CreatureScript
{
    public:
        npc_ulduar_base_camp_high_explorer_dellorah() : CreatureScript("npc_ulduar_base_camp_high_explorer_dellorah") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_SAY_1                = 1,
                ACTION_SAY_2                = 2,
                ACTION_SAY_3                = 3,
                ACTION_SAY_4                = 4,
                ACTION_SAY_5                = 5,
                ACTION_SAY_6                = 6,
                ACTION_LORE_KEEPER_SAY_0    = 7,
                ACTION_LORE_KEEPER_SAY_1    = 8,
                ACTION_LORE_KEEPER_SAY_2    = 9,
                ACTION_LORE_KEEPER_SAY_3    = 10,
                ACTION_INFORM_RHYDIAN       = 11,
                ACTION_SAY_HADRMODE         = 12,

                SAY_INTRO_0                 = 0,
                SAY_INTRO_1                 = 1,
                SAY_INTRO_2                 = 2,
                SAY_INTRO_3                 = 3,
                SAY_INTRO_4                 = 4,
                SAY_INTRO_5                 = 5,
                SAY_INTRO_6                 = 6,
                SAY_HARDMODE_1              = 7,
                SAY_HARDMODE_2              = 8,
                LORE_KEEPER_SAY_0           = 0,
                LORE_KEEPER_SAY_1           = 1,
                LORE_KEEPER_SAY_2           = 2,
                LORE_KEEPER_SAY_3           = 3,
            };

            InstanceScript* instance;
            ObjectGuid hardmodeInitiator;

            void InitializeAI()
            {
                ASSERT(instance);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        Talk(SAY_INTRO_0);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LORE_KEEPER_SAY_0), me->m_Events.CalculateTime(9000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_LORE_KEEPER_SAY_0:
                        {
                            if (Creature* lorekeeper = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LOREKEEPER_BASE_CAMP)))
                                if (lorekeeper->IsAIEnabled())
                                    lorekeeper->AI()->Talk(LORE_KEEPER_SAY_0);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_1), me->m_Events.CalculateTime(13000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_1:
                        Talk(SAY_INTRO_1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_2), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_2:
                        Talk(SAY_INTRO_2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LORE_KEEPER_SAY_1), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_LORE_KEEPER_SAY_1:
                        {
                            if (Creature* lorekeeper = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LOREKEEPER_BASE_CAMP)))
                                if (lorekeeper->IsAIEnabled())
                                    lorekeeper->AI()->Talk(LORE_KEEPER_SAY_1);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LORE_KEEPER_SAY_2), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_LORE_KEEPER_SAY_2:
                        {
                            if (Creature* lorekeeper = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LOREKEEPER_BASE_CAMP)))
                                if (lorekeeper->IsAIEnabled())
                                    lorekeeper->AI()->Talk(LORE_KEEPER_SAY_2);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_3), me->m_Events.CalculateTime(12000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_3:
                        Talk(SAY_INTRO_3);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_4), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_4:
                        Talk(SAY_INTRO_4);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_5), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SAY_5:
                        Talk(SAY_INTRO_5);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INFORM_RHYDIAN), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_INFORM_RHYDIAN:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->DoAction(ACTION_START_ENCOUNTER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LORE_KEEPER_SAY_3), me->m_Events.CalculateTime(9000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_LORE_KEEPER_SAY_3:
                        {
                            if (Creature* lorekeeper = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LOREKEEPER_BASE_CAMP)))
                                if (lorekeeper->IsAIEnabled())
                                    lorekeeper->AI()->Talk(LORE_KEEPER_SAY_3);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_6), me->m_Events.CalculateTime(13000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SAY_6:
                        Talk(SAY_INTRO_6);
                        break;
                    case ACTION_SAY_HADRMODE:
                        Talk(SAY_HARDMODE_2, hardmodeInitiator);
                        break;
                    case ACTION_PROCESS_ENCOUNTER_SPECIAL:
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_HARD_MODE_INITIATOR)
                {
                    hardmodeInitiator = guid;
                    Talk(SAY_HARDMODE_1, hardmodeInitiator);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                    me->GetMotionMaster()->MoveSplinePoint(-720.104f, -58.9556f, 429.841f, 0.f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_HADRMODE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }
        };
};

class npc_ulduar_base_camp_archmage_rhydian : public CreatureScript
{
    public:
        npc_ulduar_base_camp_archmage_rhydian() : CreatureScript("npc_ulduar_base_camp_archmage_rhydian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_RUN_TO_BRANN     = 1,
                ACTION_TALK_TO_BRANN    = 2,

                SAY_INTRO_0             = 0,
                SAY_INTRO_1             = 1,
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        Talk(SAY_INTRO_0);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RUN_TO_BRANN), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_RUN_TO_BRANN:
                        me->GetMotionMaster()->MoveSplinePath(1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK_TO_BRANN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_TALK_TO_BRANN:
                        Talk(SAY_INTRO_1);
                        me->SetFacingTo(5.544f);
                        break;
                }
            }
        };
};

class npc_ulduar_base_camp_lorekeeper : public CreatureScript
{
    public:
        npc_ulduar_base_camp_lorekeeper() : CreatureScript("npc_ulduar_base_camp_lorekeeper") { }

    private:
        enum
        {
            MENU_ID_LOREKEEPER          = 10366,

            OPTION_ACTIVATE_HARD_MODE   = 1,
            OPTION_CONFIRMED            = 2,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + OPTION_ACTIVATE_HARD_MODE:
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_LOREKEEPER, OPTION_CONFIRMED, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_CONFIRMED);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_CONFIRMED:
                    {
                        if (InstanceScript* instance = creature->GetInstanceScript())
                        {
                            if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                            {
                                instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_ACTIVATED);

                                if (Creature* dellorah = ObjectAccessor::GetCreature(*creature, instance->GetGuidData(DATA_DELLORAH_BASE_CAMP)))
                                    if (dellorah->IsAIEnabled())
                                        dellorah->AI()->SetGUID(player->GetGUID(), TYPE_HARD_MODE_INITIATOR);
                            }
                        }

                        player->CLOSE_GOSSIP_MENU();
                    }
                    return true;
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_LOREKEEPER, OPTION_ACTIVATE_HARD_MODE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_ACTIVATE_HARD_MODE);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

class npc_ulduar_base_camp_brann_bronzebeard : public CreatureScript
{
    public:
        npc_ulduar_base_camp_brann_bronzebeard() : CreatureScript("npc_ulduar_base_camp_brann_bronzebeard") { }

    private:
        enum
        {
            ACTION_INFORM_PENTARUS      = 1,
            ACTION_SAY_LETS_MOVE        = 2,
            ACTION_START_MOVEMENT       = 3,
            ACTION_SAY_ALLIES_ARE_READY = 4,
            ACTION_SAY_IRON_DWARVES     = 5,

            SAY_START_1                 = 1,
            SAY_START_2                 = 2,
            SAY_START_3                 = 3,
            SAY_START_4                 = 4,

            MENU_ID_BRANN               = 10355,

            OPTION_START_ENCOUNTER      = 1,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action) override
        {
            if (action == GOSSIP_ACTION_INFO_DEF + OPTION_START_ENCOUNTER)
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_MACHINES_ACTIVATED))
                    {
                        instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_MACHINES_ACTIVATED);

                        if (creature->IsAIEnabled())
                        {
                            creature->AI()->Talk(SAY_START_1, player->GetGUID());
                            creature->AI()->DoAction(ACTION_START_ENCOUNTER);
                        }
                    }
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_MACHINES_ACTIVATED))
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_BRANN, OPTION_START_ENCOUNTER, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_START_ENCOUNTER);

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INFORM_PENTARUS), me->m_Events.CalculateTime(9000));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_LETS_MOVE), me->m_Events.CalculateTime(18000));
                        break;
                    case ACTION_INFORM_PENTARUS:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (Creature* pentarus = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_PENTARUS_BASE_CAMP)))
                                    if (pentarus->IsAIEnabled())
                                        pentarus->AI()->DoAction(ACTION_START_ENCOUNTER);
                        }
                        break;
                    case ACTION_SAY_LETS_MOVE:
                        Talk(SAY_START_2);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_START_MOVEMENT:
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false, false, false, 0.12f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_ALLIES_ARE_READY), me->m_Events.CalculateTime(25000));
                        break;
                    case ACTION_SAY_ALLIES_ARE_READY:
                        Talk(SAY_START_3);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_IRON_DWARVES), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_SAY_IRON_DWARVES:
                        Talk(SAY_START_4);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                }
            }
        };
};

class npc_ulduar_base_camp_archmage_pentarus : public CreatureScript
{
    public:
        npc_ulduar_base_camp_archmage_pentarus() : CreatureScript("npc_ulduar_base_camp_archmage_pentarus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_START_MOVEMENT       = 1,
                ACTION_SAY_REMOVE_SHIELD    = 2,

                SAY_START_1                 = 1,
                SAY_START_2                 = 2,
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        Talk(SAY_START_1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_MOVEMENT), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_START_MOVEMENT:
                        {
                            me->GetMotionMaster()->MoveSplinePath(1, false, true);

                            if (Creature* mage = me->FindNearestCreature(33662, 10.f))
                                mage->GetMotionMaster()->MoveSplinePath(1, false, true);

                            if (Creature* mage = me->FindNearestCreature(33672, 10.f))
                                mage->GetMotionMaster()->MoveSplinePath(1, false, true);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_REMOVE_SHIELD), me->m_Events.CalculateTime(23000));
                        }
                        break;
                    case ACTION_SAY_REMOVE_SHIELD:
                        {
                            Talk(SAY_START_2);

                            if (InstanceScript* instance = me->GetInstanceScript())
                                instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_REMOVE_SHIELD);
                        }
                        break;
                }
            }
        };
};

class npc_ulduar_base_camp_siege_engine : public CreatureScript
{
    public:
        npc_ulduar_base_camp_siege_engine() : CreatureScript("npc_ulduar_base_camp_siege_engine") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void VehicleInstall(Vehicle* /*vehicle*/, bool /*install*/) override
            {
                Powers power = me->getPowerType();
                me->SetPower(power, me->GetMaxPower(power));
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-3.99782f, 0.73745f, 1.51754f);
                        enterPos.Relocate(-3.99782f, 0.73745f, 1.51754f);
                        break;
                    case 7:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.79118f, -0.0168424f, 4.82355f);
                        enterPos.Relocate(-1.79118f, -0.0168424f, 4.82355f);
                        break;
                }
            }

            void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply) override
            {
                if (apply && unit->GetTypeId() == TYPEID_PLAYER)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_RESISTANCE, false);
                }
            }

            bool CanBeTargetedBySpell(Unit const* caster, SpellInfo const* spellInfo, bool /*implicit*/) const override
            {
                if (spellInfo->IsPositive() && caster->ToPlayer() && caster->ToPlayer()->HasSpell(spellInfo->Id))
                    return false;

                return true;
            }

            void OnSpellClick(Unit* clicker, bool& result) override
            {
                if (!result)
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* seat = vehicle->GetPassenger(7))
                            if (Vehicle* seatVehicle = seat->GetVehicleKit())
                                if (seatVehicle->HasEmptySeat(0))
                                    seat->HandleSpellClick(clicker);
            }
        };
};

class npc_ulduar_base_camp_chopper : public CreatureScript
{
    public:
        npc_ulduar_base_camp_chopper() : CreatureScript("npc_ulduar_base_camp_chopper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }

            void VehicleInstall(Vehicle* /*vehicle*/, bool /*install*/) override
            {
                Powers power = me->getPowerType();
                me->SetPower(power, me->GetMaxPower(power));
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.0019f, 0.5135f, 0.8144f);
                        enterPos.Relocate(-0.0019f, 0.5135f, 0.8144f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-0.7925f, -0.6007f, 0.8237f);
                        enterPos.Relocate(-0.7925f, -0.6007f, 0.8237f);
                        break;
                }
            }

            void PassengerBoarded(Unit* unit, int8 seat, bool apply) override
            {
                if (apply)
                {
                    if (unit->GetTypeId() == TYPEID_PLAYER)
                    {
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_RESISTANCE, false);
                    }

                    if (seat == 1)
                    {
                        me->SetCreatureSpell(3, 67393);

                        if (Player* rider = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                            rider->VehicleSpellInitialize();
                    }
                }
                else if (seat == 1)
                {
                    me->SetCreatureSpell(3, 67372);

                    if (Player* rider = me->GetCharmerOrOwnerPlayerOrPlayerItself())
                        rider->VehicleSpellInitialize();

                    if (unit->GetEntry() == NPC_PYRITE)
                        unit->CastSpell(unit, 62495, false);
                }
            }

            bool CanBeTargetedBySpell(Unit const* caster, SpellInfo const* spellInfo, bool /*implicit*/) const override
            {
                if (spellInfo->IsPositive() && caster->ToPlayer() && caster->ToPlayer()->HasSpell(spellInfo->Id))
                    return false;

                return true;
            }
        };
};

class npc_ulduar_base_camp_demolisher : public CreatureScript
{
    public:
        npc_ulduar_base_camp_demolisher() : CreatureScript("npc_ulduar_base_camp_demolisher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                ACTION_INSTALL = 1,
            };

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INSTALL), me->m_Events.CalculateTime(250));
            }

            void VehicleInstall(Vehicle* /*vehicle*/, bool /*install*/) override
            {
                Powers power = me->getPowerType();
                me->SetPower(power, me->GetMaxPower(power));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_INSTALL)
                {
                    Powers power = me->getPowerType();
                    uint32 maxPower = me->GetMaxPower(power);
                    me->SetPower(power, maxPower);
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-2.882025f, 0.f, 4.844025f);
                        enterPos.Relocate(-2.882025f, 0.f, 4.844025f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(1.541775f, -2.485725f, 3.411675f);
                        enterPos.Relocate(1.541775f, -2.485725f, 3.411675f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(1.461975f, 2.443725f, 3.409725f);
                        enterPos.Relocate(1.461975f, 2.443725f, 3.409725f);
                        break;
                }
            }

            void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply) override
            {
                if (apply && unit->GetTypeId() == TYPEID_PLAYER)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_RESISTANCE, false);
                }
            }

            bool CanBeTargetedBySpell(Unit const* caster, SpellInfo const* spellInfo, bool /*implicit*/) const override
            {
                if (spellInfo->IsPositive() && caster->ToPlayer() && caster->ToPlayer()->HasSpell(spellInfo->Id))
                    return false;

                return true;
            }

            void OnSpellClick(Unit* clicker, bool& result) override
            {
                if (!result)
                    if (Vehicle* vehicle = me->GetVehicleKit())
                        if (Unit* seat = vehicle->GetPassenger(1))
                            if (Vehicle* seatVehicle = seat->GetVehicleKit())
                                if (seatVehicle->HasEmptySeat(0))
                                    seat->HandleSpellClick(clicker);
            }
        };
};

class npc_ulduar_base_camp_demolisher_seat : public CreatureScript
{
    public:
        npc_ulduar_base_camp_demolisher_seat() : CreatureScript("npc_ulduar_base_camp_demolisher_seat") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void VehicleInstall(Vehicle* /*vehicle*/, bool /*install*/) override
            {
                Powers power = me->getPowerType();
                me->SetPower(power, me->GetMaxPower(power));
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                if (seatId == 1)
                {
                    passenger->m_movementInfo.transport.pos.Relocate(1.65f, 0.f, 0.f);
                    enterPos.Relocate(1.65f, 0.f, 0.f);
                }
            }
        };
};

class condition_ulduar_demolisher_spellclick : public ConditionScript
{
    public:
        condition_ulduar_demolisher_spellclick() : ConditionScript("condition_ulduar_demolisher_spellclick") { }

    private:
        bool OnConditionCheck(Condition* /*condition*/, ConditionSourceInfo& sourceInfo)
        {
            const Player* player = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToPlayer() : NULL;
            const Creature* demolisher = sourceInfo.mConditionTargets[1] ? sourceInfo.mConditionTargets[1]->ToCreature() : NULL;

            if (player && demolisher)
            {
                if (Vehicle* vehicle = demolisher->GetVehicleKit())
                {
                    if (vehicle->HasEmptySeat(0))
                        return true;

                    if (Unit* seat = vehicle->GetPassenger(1))
                        if (Vehicle* seatVehicle = seat->GetVehicleKit())
                            if (seatVehicle->HasEmptySeat(0))
                                return true;

                    return false;
                }
            }

            return true;
        }
};

class condition_ulduar_siege_engine_spellclick : public ConditionScript
{
    public:
        condition_ulduar_siege_engine_spellclick() : ConditionScript("condition_ulduar_siege_engine_spellclick") { }

    private:
        bool OnConditionCheck(Condition* /*condition*/, ConditionSourceInfo& sourceInfo)
        {
            const Player* player = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToPlayer() : NULL;
            const Creature* engine = sourceInfo.mConditionTargets[1] ? sourceInfo.mConditionTargets[1]->ToCreature() : NULL;

            if (player && engine)
            {
                if (Vehicle* vehicle = engine->GetVehicleKit())
                {
                    if (vehicle->HasEmptySeat(0))
                        return true;

                    if (Unit* seat = vehicle->GetPassenger(7))
                        if (Vehicle* seatVehicle = seat->GetVehicleKit())
                            if (seatVehicle->HasEmptySeat(0))
                                return true;

                    return false;
                }
            }

            return true;
        }
};

class condition_ulduar_flames : public ConditionScript
{
    public:
        condition_ulduar_flames() : ConditionScript("condition_ulduar_flames") { }

    private:
        bool OnConditionCheck(Condition* /*condition*/, ConditionSourceInfo& sourceInfo)
        {
            const Player* player = sourceInfo.mConditionTargets[0] ? sourceInfo.mConditionTargets[0]->ToPlayer() : NULL;

            if (player && !player->GetVehicle())
                return true;

            return false;
        }
};

class npc_ulduar_pool_of_tar : public CreatureScript
{
    public:
        npc_ulduar_pool_of_tar() : CreatureScript("npc_ulduar_pool_of_tar") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void UpdateAI(uint32 /*diff*/) override { }
        };
};

class npc_ulduar_mechanostriker_54_a : public CreatureScript
{
    public:
        npc_ulduar_mechanostriker_54_a() : CreatureScript("npc_ulduar_mechanostriker_54_a") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_TARGET  = 1,
                EVENT_LASER_BARRAGE = 2,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if ((who->GetTypeId() == TYPEID_PLAYER
                    || who->GetEntry() == NPC_SALVAGED_DEMOLISHER
                    || who->GetEntry() == NPC_SALVAGED_SIEGE_ENGINE
                    || who->GetEntry() == NPC_SALVAGED_CHOPPER) && me->GetExactDist2dSq(who) < 2000.f)
                    AttackStart(who);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_TARGET, 0);
                events.ScheduleEvent(EVENT_LASER_BARRAGE, 0);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!me->IsInCombat())
                {
                    if (Unit* vehicle = attacker->GetVehicleBase())
                        AttackStart(vehicle);
                    else
                        AttackStart(attacker);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->SetDisplayId(11686);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 62987), me->m_Events.CalculateTime(50));
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_CHASE_TARGET:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    if (me->GetExactDistSq(target) > 2500.f)
                                    {
                                        float x, y, z;
                                        target->GetNearPoint2D(x, y, 30.f, target->GetAngle(me));
                                        float groundZ = me->GetMap()->GetHeight(x, y, me->GetPositionZ());
                                        float currHeight = me->GetPositionZ() - groundZ;
                                        z = target->GetPositionZ() + (currHeight > 25.f ? 25.f : currHeight);
                                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 15.f, false, true);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_TARGET, 250);
                            }
                            break;
                        case EVENT_LASER_BARRAGE:
                            {
                                if (Unit* target = me->GetVictim())
                                    if (me->GetExactDistSq(target) < 2500.f)
                                        me->CastSpell(target, 64766, false);

                                events.ScheduleEvent(EVENT_LASER_BARRAGE, 1000);
                            }
                            break;
                    }
                }
            }
        };
};

class go_ulduar_teleporter : public GameObjectScript
{
    public:
        go_ulduar_teleporter() : GameObjectScript("go_ulduar_teleporter") { }

    private:
        enum
        {
            MENU_ID_TELEPORTER          = 10389,

            OPTION_BASE_CAMP            = 0,
            OPTION_GROUNDS              = 1,
            OPTION_FORGE                = 2,
            OPTION_SCRAPYARD            = 3,
            OPTION_ANTECHAMBER          = 4,
            OPTION_WALKWAY              = 5,
            OPTION_CONSERVATORY         = 6,
            OPTION_SPARK_IMAGINATION    = 7,
            OPTION_PRISON               = 8,
        };

        bool OnGossipSelect(Player* player, GameObject* /*go*/, uint32 sender, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (player->IsInCombat())
                return true;

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + OPTION_BASE_CAMP:
                    player->CastSpell(player, 64014, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_GROUNDS:
                    player->CastSpell(player, 64032, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_FORGE:
                    player->CastSpell(player, 64028, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_SCRAPYARD:
                    player->CastSpell(player, 64031, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_ANTECHAMBER:
                    player->CastSpell(player, 64030, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_WALKWAY:
                    player->CastSpell(player, 64029, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_CONSERVATORY:
                    player->CastSpell(player, 64024, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_SPARK_IMAGINATION:
                    player->CastSpell(player, 64025, false);
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_PRISON:
                    player->CastSpell(player, 65042, false);
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (player->IsInCombat())
                return true;

            player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_BASE_CAMP, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_BASE_CAMP);

            if (InstanceScript* instance = go->GetInstanceScript())
            {
                if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_GROUNDS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_GROUNDS);

                if (instance->GetBossState(BOSS_LEVIATHAN) == DONE)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_FORGE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_FORGE);

                if (instance->GetBossState(BOSS_XT002) == DONE)
                {
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_SCRAPYARD, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_SCRAPYARD);
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_ANTECHAMBER, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_ANTECHAMBER);
                }

                if (instance->GetBossState(BOSS_KOLOGARN) == DONE)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_WALKWAY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_WALKWAY);

                if (instance->GetBossState(BOSS_AURIAYA) == DONE)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_CONSERVATORY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_CONSERVATORY);

                if (instance->GetBossState(BOSS_MIMIRON) == DONE || instance->GetData(DATA_MIMIRON_TRAIN_ACTIVATED))
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_SPARK_IMAGINATION, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_SPARK_IMAGINATION);

                if (instance->GetBossState(BOSS_VEZAX) == DONE)
                    player->ADD_GOSSIP_ITEM_DB(MENU_ID_TELEPORTER, OPTION_PRISON, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_PRISON);
            }

            player->SEND_GOSSIP_MENU(go->GetGOInfo()->GetGossipMenuId(), go->GetGUID());
            return true;
        }
};

enum
{
    TYPE_TOWER_ATTACKER = 100,
};

class npc_ulduar_gauntlet_generator : public CreatureScript
{
    public:
        npc_ulduar_gauntlet_generator(const char* scriptName, uint32 reactDist)
            : CreatureScript(scriptName)
            , m_reactDist(reactDist)
        { }

    private:
        uint32 m_reactDist;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature, m_reactDist);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 reactDist)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
                , m_reactDist(reactDist)
            { }

            enum
            {
                EVENT_CHECK_NEAREST_TARGET  = 1,
                EVENT_SUMMON_DWARF          = 2,
                EVENT_CLEAR_ATTACKERS       = 3,

                AREA_FORMATION_GROUNDS      = 4652,
            };

            InstanceScript* instance;
            EventMap events;
            GuidSet attackers;
            SummonList summons;
            float m_reactDist;

            void InitializeAI()
            {
                ASSERT(instance);
                SetCombatMovement(false);
                me->SetSightDistance(m_reactDist);
                me->SetCombatDistance(m_reactDist);
            }

            void Reset()
            {
                events.Reset();
                attackers.clear();
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_TOWER_ATTACKER)
                {
                    if (attackers.find(guid) == attackers.end())
                    {
                        if (Unit* attacker = ObjectAccessor::GetUnit(*me, guid))
                        {
                            me->CombatStart(attacker);
                            me->AddThreat(attacker, 0.f);
                            attacker->AddThreat(me, 0.f);
                        }

                        attackers.insert(guid);
                    }

                    events.RescheduleEvent(EVENT_CLEAR_ATTACKERS, 60000);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                {
                    auto const& threatlist = me->getThreatManager().getThreatList();

                    for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                    {
                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                        {
                            summoned->CombatStart(target);
                            summoned->AddThreat(target, 0.f);
                            target->AddThreat(summoned, 0.f);
                        }
                    }
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                summons.Despawn(summoned);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if ((who->GetTypeId() == TYPEID_PLAYER
                    || who->GetEntry() == NPC_SALVAGED_DEMOLISHER
                    || who->GetEntry() == NPC_SALVAGED_SIEGE_ENGINE
                    || who->GetEntry() == NPC_SALVAGED_CHOPPER)
                    && (instance->GetBossState(BOSS_LEVIATHAN) != DONE
                    && (instance->GetBossState(BOSS_LEVIATHAN) == NOT_STARTED
                    || who->GetAreaId() != AREA_FORMATION_GROUNDS))
                    && me->GetExactDist2d(who) < m_reactDist)
                    AttackStart(who);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SUMMON_DWARF, 0);
                events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                attackers.clear();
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
                        case EVENT_CHECK_NEAREST_TARGET:
                            {
                                if (!attackers.empty())
                                {
                                    events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                    return;
                                }

                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true))
                                {
                                    if (me->GetExactDist2d(target) < (m_reactDist + 20.f))
                                    {
                                        events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                        return;
                                    }
                                }

                                EnterEvadeMode();
                            }
                            break;
                        case EVENT_SUMMON_DWARF:
                            {
                                if (summons.size() < 100 && instance->GetData(TYPE_STEELFORGED_DEFENDER_COUNT) < 300)
                                {
                                    float x, y, z, o;
                                    me->GetHomePosition(x, y, z, o);
                                    me->SummonCreature(33236, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 1000);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_DWARF, 1000);
                            }
                            break;
                        case EVENT_CLEAR_ATTACKERS:
                            attackers.clear();
                            break;
                    }
                }
            }
        };
};

class go_ulduar_storm_beacon : public GameObjectScript
{
    public:
        go_ulduar_storm_beacon() : GameObjectScript("go_ulduar_storm_beacon") { }

    private:
        enum
        {
            NPC_ULDUAR_GAUNTLET_GENERATOR = 33571,
        };

        void OnDestroyed(GameObject* go, Player* /*player*/) override
        {
            if (Creature* trigger = go->FindNearestCreature(NPC_ULDUAR_GAUNTLET_GENERATOR, 15.0f, true))
                trigger->Kill(trigger);
        }

        GameObjectAI* GetAI(GameObject* go) const override
        {
            return GetInstanceAI<go_script_impl>(go);
        }

        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* go) : GameObjectAI(go) { }

            void OnModifyHealth(Unit* attacker, int32& /*damage*/, uint32 /*spellId*/) override
            {
                if (Creature* trigger = go->FindNearestCreature(NPC_ULDUAR_GAUNTLET_GENERATOR, 15.0f, true))
                    if (trigger->IsAIEnabled())
                        trigger->AI()->SetGUID(attacker->GetGUID(), TYPE_TOWER_ATTACKER);
            }
        };
};

class go_ulduar_tower : public GameObjectScript
{
    public:
        go_ulduar_tower() : GameObjectScript("go_ulduar_tower") { }

    private:
        enum
        {
            GO_TOWER_OF_STORMS              = 194377,
            GO_TOWER_OF_FLAMES              = 194371,
            GO_TOWER_OF_FROST               = 194370,
            GO_TOWER_OF_LIFE                = 194375,
            NPC_ULDUAR_GAUNTLET_GENERATOR   = 34159,
            NPC_IRONWORK_CANNON             = 33264,
        };

        void OnDestroyed(GameObject* go, Player* /*player*/) override
        {
            if (InstanceScript* instance = go->GetInstanceScript())
            {
                switch (go->GetEntry())
                {
                    case GO_TOWER_OF_STORMS:
                        instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED);
                        break;
                    case GO_TOWER_OF_FLAMES:
                        instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED);
                        break;
                    case GO_TOWER_OF_FROST:
                        instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED);
                        break;
                    case GO_TOWER_OF_LIFE:
                        instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED);
                        break;
                }
            }

            std::list<Creature*> gauntletList;
            std::list<Creature*> cannonList;
            go->GetCreatureListWithEntryInGrid(gauntletList, NPC_ULDUAR_GAUNTLET_GENERATOR, 50.f);
            go->GetCreatureListWithEntryInGrid(cannonList, NPC_IRONWORK_CANNON, 50.f);

            for (auto gauntlet : gauntletList)
                gauntlet->Kill(gauntlet);

            for (auto cannon : cannonList)
                cannon->Kill(cannon);
        }

        GameObjectAI* GetAI(GameObject* go) const override
        {
            return GetInstanceAI<go_script_impl>(go);
        }

        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* go) : GameObjectAI(go) { }

            void OnModifyHealth(Unit* attacker, int32& /*damage*/, uint32 /*spellId*/) override
            {
                std::list<Creature*> gauntletList;
                go->GetCreatureListWithEntryInGrid(gauntletList, NPC_ULDUAR_GAUNTLET_GENERATOR, 50.f);

                for (auto gauntlet : gauntletList)
                    if (gauntlet->IsAIEnabled())
                        gauntlet->AI()->SetGUID(attacker->GetGUID(), TYPE_TOWER_ATTACKER);

                std::list<Creature*> cannonList;
                go->GetCreatureListWithEntryInGrid(cannonList, NPC_IRONWORK_CANNON, 50.f);

                for (auto gauntlet : cannonList)
                    if (gauntlet->IsAIEnabled())
                        gauntlet->AI()->SetGUID(attacker->GetGUID(), TYPE_TOWER_ATTACKER);
            }
        };
};

class npc_ulduar_ironwork_cannon : public CreatureScript
{
    public:
        npc_ulduar_ironwork_cannon() : CreatureScript("npc_ulduar_ironwork_cannon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHECK_NEAREST_TARGET  = 1,
                EVENT_FLAME_CANNON          = 2,
                EVENT_CLEAR_ATTACKERS       = 3,
            };

            EventMap events;
            GuidSet attackers;

            void InitializeAI()
            {
                SetCombatMovement(false);
                me->SetSightDistance(50.f);
                me->SetCombatDistance(50.f);
            }

            void Reset()
            {
                events.Reset();
                attackers.clear();
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_TOWER_ATTACKER)
                {
                    if (attackers.find(guid) == attackers.end())
                    {
                        if (Unit* attacker = ObjectAccessor::GetUnit(*me, guid))
                        {
                            me->CombatStart(attacker);
                            me->AddThreat(attacker, 0.f);
                            attacker->AddThreat(me, 0.f);
                        }

                        attackers.insert(guid);
                    }

                    events.RescheduleEvent(EVENT_CLEAR_ATTACKERS, 60000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                events.ScheduleEvent(EVENT_FLAME_CANNON, 1000);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                attackers.clear();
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
                        case EVENT_CHECK_NEAREST_TARGET:
                            {
                                if (!attackers.empty())
                                {
                                    events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                    return;
                                }

                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true))
                                {
                                    if (me->GetExactDist2dSq(target) < 5000.f)
                                    {
                                        events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                        return;
                                    }
                                }

                                EnterEvadeMode();
                            }
                            break;
                        case EVENT_FLAME_CANNON:
                            {
                                auto const& threatlist = me->getThreatManager().getThreatList();

                                for (auto itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                                {
                                    if (me->IsWithinLOSInMap((*itr)->getTarget()))
                                    {
                                        me->CastSpell((*itr)->getTarget(), 62395, false);
                                        break;
                                    }
                                }

                                events.ScheduleEvent(EVENT_FLAME_CANNON, 1000);
                            }
                            break;
                        case EVENT_CLEAR_ATTACKERS:
                            attackers.clear();
                            break;
                    }
                }
            }
        };
};

class npc_ulduar_steelforged_defender : public CreatureScript
{
    public:
        npc_ulduar_steelforged_defender() : CreatureScript("npc_ulduar_steelforged_defender") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHECK_NEAREST_TARGET  = 1,
                EVENT_HAMSTRING             = 2,
                EVENT_SUNDER_ARMOR          = 3,
                EVENT_LIGHTNING_BOLT        = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(TYPE_STEELFORGED_DEFENDER_COUNT, DATA_SUMMONED);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                events.ScheduleEvent(EVENT_HAMSTRING, urand(1000, 2500));
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(2500, 5000));
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, 65387, false);

                if (me->IsSummon())
                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetData(TYPE_STEELFORGED_DEFENDER_COUNT, DATA_DIED);
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_CHECK_NEAREST_TARGET:
                            {
                                if (me->IsSummon())
                                {
                                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    {
                                        if (summoner->IsInCombat() || !summoner->IsAlive())
                                        {
                                            events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                            return;
                                        }
                                    }
                                }

                                if (Unit* target = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true))
                                {
                                    if (me->GetExactDist2dSq(target) < 20000.f)
                                    {
                                        events.ScheduleEvent(EVENT_CHECK_NEAREST_TARGET, 1000);
                                        return;
                                    }
                                }

                                EnterEvadeMode();
                            }
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 57780, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(13000, 14000));
                            break;
                        case EVENT_HAMSTRING:
                            me->CastSpell(me->GetVictim(), 62845, false);
                            events.ScheduleEvent(EVENT_HAMSTRING, urand(9000, 12000));
                            break;
                        case EVENT_SUNDER_ARMOR:
                            me->CastSpell(me->GetVictim(), 50370, false);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(4500, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    RADIO_SAY_FOUR_GENERATORS   = 1,
    RADIO_SAY_FREYAS_TOWER      = 2,
    RADIO_SAY_MIMIRONS_TOWER    = 3,
    RADIO_SAY_THORIMS_TOWER     = 4,
    RADIO_SAY_HODIRS_TOWER      = 5,
    RADIO_SAY_REPAIR_STATION    = 6,
};

class at_ulduar_radio_towers : public AreaTriggerScript
{
    public:
        at_ulduar_radio_towers() : AreaTriggerScript("at_ulduar_radio_towers") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_RADIO_INTRO))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_RADIO_INTRO);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_FOUR_GENERATORS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            return false;
        }
};

class at_ulduar_radio_tower_of_storm : public AreaTriggerScript
{
    public:
        at_ulduar_radio_tower_of_storm() : AreaTriggerScript("at_ulduar_radio_tower_of_storm") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DISCOVERED))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DISCOVERED);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_THORIMS_TOWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            return false;
        }
};

class at_ulduar_radio_tower_of_life : public AreaTriggerScript
{
    public:
        at_ulduar_radio_tower_of_life() : AreaTriggerScript("at_ulduar_radio_tower_of_life") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DISCOVERED))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DISCOVERED);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_FREYAS_TOWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            return false;
        }
};

class at_ulduar_radio_tower_of_flames : public AreaTriggerScript
{
    public:
        at_ulduar_radio_tower_of_flames() : AreaTriggerScript("at_ulduar_radio_tower_of_flames") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DISCOVERED))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DISCOVERED);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_MIMIRONS_TOWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            return false;
        }
};

class at_ulduar_radio_tower_of_frost : public AreaTriggerScript
{
    public:
        at_ulduar_radio_tower_of_frost() : AreaTriggerScript("at_ulduar_radio_tower_of_frost") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DISCOVERED))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_TOWER_OF_FROST_DISCOVERED);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_HODIRS_TOWER, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            return false;
        }
};

class at_ulduar_radio_repair_station : public AreaTriggerScript
{
    public:
        at_ulduar_radio_repair_station() : AreaTriggerScript("at_ulduar_radio_repair_station") { }

    private:
        enum
        {
            SPELL_AUTO_REPAIR = 62705,
        };

        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                    return false;

                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_RADIO_INTRO))
                {
                    instance->SetData(TYPE_ULDUAR_GENERAL_EVENT, DATA_GENERAL_EVENTS_RADIO_INTRO);

                    if (Creature* radio = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_BRANN_RADIO)))
                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_REPAIR_STATION, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            if (Creature* vehicle = player->GetVehicleCreatureBase())
                if (!vehicle->HasAura(SPELL_AUTO_REPAIR) && !player->IsInCombat())
                    player->CastSpell(vehicle, SPELL_AUTO_REPAIR, true);

            return false;
        }
};

class spell_ulduar_auto_repair : public SpellScriptLoader
{
    public:
        spell_ulduar_auto_repair() : SpellScriptLoader("spell_ulduar_auto_repair") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*eff*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    target->SetFullHealth();

                    if (InstanceScript* instance = target->GetInstanceScript())
                        instance->SetData(DATA_UNBROKEN, 0);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_ulduar_flames : public SpellScriptLoader
{
    public:
        spell_ulduar_flames() : SpellScriptLoader("spell_ulduar_flames") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_BLAZE         = 62292,
                SPELL_TAR_PASSIVE   = 62288,
                SPELL_ICE_BLOCK     = 62297,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    if (target->HasAura(SPELL_TAR_PASSIVE) && !target->HasAura(SPELL_BLAZE))
                        target->CastSpell(target, SPELL_BLAZE, true);

                    if (target->HasAura(SPELL_ICE_BLOCK))
                        target->RemoveAura(SPELL_ICE_BLOCK);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_ulduar_grab_crate : public SpellScriptLoader
{
    public:
        spell_ulduar_grab_crate() : SpellScriptLoader("spell_ulduar_grab_crate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_LIQUID_PYRITE = 62496,
            };

            class UsePyriteEvent : public BasicEvent
            {
                public:
                    UsePyriteEvent(Creature* container)
                        : m_container(container)
                    { }

                    bool Execute(uint64 execTime, uint32 /*diff*/)
                    {
                        m_container->CastSpell((Unit*)NULL, SPELL_LIQUID_PYRITE, true);
                        m_container->DespawnOrUnsummon(2000);
                        return true;
                    }

                private:
                    Creature* m_container;
            };

            SpellCastResult CheckRequirement()
            {
                if (Vehicle* vehicle = GetCaster() ? GetCaster()->GetVehicle() : NULL)
                    if (!vehicle->HasEmptySeat(1))
                        return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

                return SPELL_CAST_OK;
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Creature* target = GetHitCreature();
                Unit* vehicle = GetCaster() ? GetCaster()->GetVehicleBase() : NULL;

                if (target && vehicle)
                {
                    target->RemoveAllAurasOnEvade();
                    target->CastSpell(vehicle, GetSpellInfo()->Effects[effIndex].CalcValue(), false);
                    target->m_Events.AddEvent(new UsePyriteEvent(target), target->m_Events.CalculateTime(2000));
                }
            }

            void Register() override
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckRequirement);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_ulduar_grab_crate_chopper : public SpellScriptLoader
{
    public:
        spell_ulduar_grab_crate_chopper() : SpellScriptLoader("spell_ulduar_grab_crate_chopper") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            SpellCastResult CheckRequirement()
            {
                if (Vehicle* vehicle = GetCaster() ? GetCaster()->GetVehicle() : NULL)
                    if (!vehicle->HasEmptySeat(1))
                        return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;

                return SPELL_CAST_OK;
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Creature* target = GetHitCreature();
                Unit* vehicle = GetCaster() ? GetCaster()->GetVehicleBase() : NULL;

                if (target && vehicle)
                {
                    target->RemoveAllAurasOnEvade();
                    target->CastSpell(vehicle, GetSpellInfo()->Effects[effIndex].CalcValue(), false);
                }
            }

            void Register() override
            {
                OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckRequirement);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_ulduar_vehicle_gear_scaling : public SpellScriptLoader
{
    public:
        spell_ulduar_vehicle_gear_scaling() : SpellScriptLoader("spell_ulduar_vehicle_gear_scaling") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
            {
                Unit* caster = GetCaster();
                Player* player = caster ? caster->ToPlayer() : NULL;

                if (player)
                {
                    float avgILvl = player->GetAverageItemLevel();

                    if (avgILvl <= 170)
                    {
                        amount = -90;
                    }
                    else if (avgILvl <= 180)
                    {
                        float amountPerLevel = 1.f;
                        amount = -90 + int32(amountPerLevel * (avgILvl - 170));
                    }
                    else if (avgILvl <= 190)
                    {
                        float amountPerLevel = 2.f;
                        amount = -70 + int32(amountPerLevel * (avgILvl - 180));
                    }
                    else if (avgILvl <= 210)
                    {
                        float amountPerLevel = 2.5f;
                        amount = -50 + int32(amountPerLevel * (avgILvl - 190));
                    }
                    else if (avgILvl <= 215)
                    {
                        float amountPerLevel = 1.f;
                        amount = int32(amountPerLevel * (avgILvl - 210));
                    }
                    else if (avgILvl <= 220)
                    {
                        float amountPerLevel = 2.f;
                        amount = 5 + int32(amountPerLevel * (avgILvl - 215));
                    }
                    else if (avgILvl > 220)
                    {
                        float amountPerLevel = 3.f;
                        amount = 15 + int32(amountPerLevel * (avgILvl - 220));
                    }

                    if (amount > 50)
                        amount = 50;
                }
            }

            void Register() override
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_HEALING_PCT);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_2, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

enum
{
    ACTION_START_ARCHIVUM_DATA_DISC_EVENT       = -1,
    ACTION_START_CELESTIAL_PLANETARIUM_EVENT    = -2,
    ACTION_START_ANCIENT_HISTORY_EVENT          = -3,
    ACTION_START_WATCHER_ANALYSIS_FREYA_EVENT   = -4,
    ACTION_START_WATCHER_ANALYSIS_HODIR_EVENT   = -5,
    ACTION_START_WATCHER_ANALYSIS_THORIM_EVENT  = -6,
    ACTION_START_WATCHER_ANALYSIS_MIMIRON_EVENT = -7,
};

class go_ulduar_archivum_console : public GameObjectScript
{
    public:
        go_ulduar_archivum_console() : GameObjectScript("go_ulduar_archivum_console") { }

    private:
        enum
        {
            QUEST_ARCHIVUM_DATA_DISC            = 13604,
            QUEST_ARCHIVUM_DATA_DISC_25         = 13817,
            QUEST_THE_CELESTIAL_PLANETARIUM     = 13607,
            QUEST_THE_CELESTIAL_PLANETARIUM_25  = 13816,
            QUEST_ANCIENT_HISTORY               = 13622,

            MENU_ID_CONSOLE                     = 10368,

            OPTION_WATCHER_ANALYSIS_FREYA       = 0,
            OPTION_WATCHER_ANALYSIS_HODIR       = 1,
            OPTION_WATCHER_ANALYSIS_THORIM      = 2,
            OPTION_WATCHER_ANALYSIS_MIMIRON     = 3,
        };

        bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            if (player->IsInCombat())
                return true;

            switch (action)
            {
                case GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_FREYA:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_WATCHER_ANALYSIS_FREYA_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_HODIR:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_WATCHER_ANALYSIS_HODIR_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_THORIM:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_WATCHER_ANALYSIS_THORIM_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
                case GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_MIMIRON:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_WATCHER_ANALYSIS_MIMIRON_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (player->IsInCombat())
                return true;

            player->PrepareQuestMenu(go->GetGUID());

            if ((player->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL
                && player->GetQuestStatus(QUEST_THE_CELESTIAL_PLANETARIUM) == QUEST_STATUS_REWARDED)
                || (player->GetMap()->GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL
                && player->GetQuestStatus(QUEST_THE_CELESTIAL_PLANETARIUM_25) == QUEST_STATUS_REWARDED))
            {

                player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONSOLE, OPTION_WATCHER_ANALYSIS_FREYA, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_FREYA);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONSOLE, OPTION_WATCHER_ANALYSIS_HODIR, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_HODIR);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONSOLE, OPTION_WATCHER_ANALYSIS_THORIM, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_THORIM);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_CONSOLE, OPTION_WATCHER_ANALYSIS_MIMIRON, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + OPTION_WATCHER_ANALYSIS_MIMIRON);
            }

            player->SEND_GOSSIP_MENU(go->GetGOInfo()->GetGossipMenuId(), go->GetGUID());
            return true;
        }

        bool OnQuestReward(Player* /*player*/, GameObject* go, Quest const* quest, uint32 /*opt*/) override
        {
            switch (quest->GetQuestId())
            {
                case QUEST_ARCHIVUM_DATA_DISC:
                case QUEST_ARCHIVUM_DATA_DISC_25:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_ARCHIVUM_DATA_DISC_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
                case QUEST_ANCIENT_HISTORY:
                    {
                        if (InstanceScript* instance = go->GetInstanceScript())
                            if (Creature* system = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                if (system->IsAIEnabled())
                                    system->AI()->DoAction(ACTION_START_ANCIENT_HISTORY_EVENT);

                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                    break;
            }

            return false;
        }
};

const Position ImageSP[] =
{
    // Freya and Elders
    { 1438.32f, 118.523f, 425.434f, 0.00f },
    { 1435.80f, 118.855f, 425.881f, 0.00f },
    { 1435.71f, 120.410f, 425.823f, 0.00f },
    { 1435.77f, 117.288f, 425.838f, 0.00f },
    // Hodir and Cache
    { 1435.85f, 117.998f, 425.582f, 0.00f },
    { 1436.11f, 119.336f, 425.667f, 0.00f },
    // Mimiron and Button
    { 1436.27f, 118.341f, 425.814f, 0.00f },
    { 1436.13f, 119.267f, 426.094f, 0.00f },
    // Thorim and Sif
    { 1436.22f, 118.364f, 425.789f, 0.00f },
    { 1436.14f, 120.300f, 425.839f, 4.95f },
    // Uwel Stoneheart
    { 1435.80f, 118.855f, 425.881f, 0.00f },
};

class npc_ulduar_archivum_system : public CreatureScript
{
    public:
        npc_ulduar_archivum_system() : CreatureScript("npc_ulduar_archivum_system") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_DATA_DISC_BRANN_SAY_NICE_FIND                        = 1,
                ACTION_DATA_DISC_SYSTEM_SAY_ENTRY_DENIED                    = 2,
                ACTION_DATA_DISC_BRANN_SAY_WRETCHED_MACHINE                 = 3,
                ACTION_DATA_DISC_SYSTEM_SAY_ACCESS_GRANTED                  = 4,
                ACTION_DATA_DISC_BRANN_SAY_OLDER_AND_BIGGER                 = 5,
                ACTION_DATA_DISC_BRANN_SAY_WAIT_A_SECOND                    = 6,
                ACTION_DATA_DISC_SYSTEM_SAY_INITIATING_QUERY                = 7,
                ACTION_DATA_DISC_BRANN_SAY_PRIME_DESIGATE                   = 8,
                ACTION_DATA_DISC_SYSTEM_SAY_AFFIRMATIVE                     = 9,
                ACTION_DATA_DISC_BRANN_SAY_SIGNAL                           = 10,
                ACTION_DATA_DISC_SYSTEM_SAY_SEARCHING                       = 11,
                ACTION_DATA_DISC_BRANN_SAY_PLANETARY_RE_ORIGINATION         = 12,
                ACTION_DATA_DISC_SYSTEM_SAY_DECOMPOSITION                   = 13,
                ACTION_DATA_DISC_BRANN_SAY_REPLY_CODE_ALPHA                 = 14,
                ACTION_DATA_DISC_SYSTEM_SAY_REQUEST_DENIED                  = 15,
                ACTION_DATA_DISC_BRANN_SAY_CHANCES                          = 16,
                ACTION_DATA_DISC_SYSTEM_SAY_ALGALON_DIAGNOSTICS             = 17,
                ACTION_DATA_DISC_SYSTEM_SAY_NINETY_NINE_PERCENT             = 18,
                ACTION_DATA_DISC_SYSTEM_SAY_REPEATING                       = 19,
                ACTION_DATA_DISC_BRANN_SAY_BLAST_IT                         = 20,

                ACTION_PLANETARIUM_BRANN_SAY_NEW_ORDERS                     = 21,
                ACTION_PLANETARIUM_SYSTEM_SAY_REQUEST_DENIED                = 22,
                ACTION_PLANETARIUM_BRANN_SAY_FOUR_WATCHERS                  = 23,
                ACTION_PLANETARIUM_SYSTEM_SAY_FOUR_WATCHERS                 = 24,
                ACTION_PLANETARIUM_BRANN_SAY_SIGILS                         = 25,
                ACTION_PLANETARIUM_SYSTEM_SAY_ANALYZING_WATCHERS            = 26,
                ACTION_PLANETARIUM_SYSTEM_SAY_CORRUPTION_FOUND              = 27,
                ACTION_PLANETARIUM_BRANN_SAY_UN_COMPROMISE                  = 28,
                ACTION_PLANETARIUM_SYSTEM_SAY_SUFFICIENT_FORCE              = 29,
                ACTION_PLANETARIUM_SYSTEM_SAY_CALCULATIONS                  = 30,
                ACTION_PLANETARIUM_BRANN_SAY_TITANS                         = 31,

                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS        = 32,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_SERVANTS             = 33,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_BRIGHTLEAF           = 34,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_STONEBARK            = 35,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_IRONBRANCH           = 36,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_IN_ADDITION                = 37,
                ACTION_FREYA_ANALYSIS_SYSTEM_SAY_DESTRUCTION_OF_ELDERS      = 38,

                ACTION_HODIR_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS        = 39,
                ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_SIGIL               = 40,
                ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_TEMPERAMENT         = 41,
                ACTION_HODIR_ANALYSIS_SYSTEM_SAY_ALLIES_IMPRISONED          = 42,
                ACTION_HODIR_ANALYSIS_SYSTEM_SAY_PRESERVATION_OF_CACHE      = 43,

                ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS      = 44,
                ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_SIGIL                    = 45,
                ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_BIG_RED_BUTTON           = 46,
                ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_TO_RETRIEVE_SIGIL        = 47,

                ACTION_THORIM_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS       = 48,
                ACTION_THORIM_ANALYSIS_SYSTEM_SAY_EXTERNAL_INFLUENCE        = 49,
                ACTION_THORIM_ANALYSIS_SIF_CAST_MINDCONTROLL                = 50,
                ACTION_THORIM_ANALYSIS_SYSTEM_SAY_MENTAL_INTERFERENCE       = 51,
                ACTION_THORIM_ANALYSIS_SYSTEM_SAY_TACTICAL_ANALYSIS         = 52,

                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_FRAGMENT_ANALYSIS        = 53,
                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_OBJECT_IDENTIFIED        = 54,
                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_CREATED_BY_THE_TITANS    = 55,
                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_VALANYR_WAS_SHATTERED    = 56,
                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_REPAIR                   = 57,
                ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_YOGG_SARON               = 58,

                ACTION_EVENT_DONE                                           = 59,

                DATA_DISC_BRANN_SAY_NICE_FIND                               = 1,
                DATA_DISC_SYSTEM_SAY_ENTRY_DENIED                           = 2,
                DATA_DISC_BRANN_SAY_WRETCHED_MACHINE                        = 3,
                DATA_DISC_SYSTEM_SAY_ACCESS_GRANTED                         = 4,
                DATA_DISC_BRANN_SAY_OLDER_AND_BIGGER                        = 5,
                DATA_DISC_BRANN_SAY_WAIT_A_SECOND                           = 6,
                DATA_DISC_SYSTEM_SAY_INITIATING_QUERY                       = 7,
                DATA_DISC_BRANN_SAY_PRIME_DESIGATE                          = 8,
                DATA_DISC_SYSTEM_SAY_AFFIRMATIVE                            = 9,
                DATA_DISC_BRANN_SAY_SIGNAL                                  = 10,
                DATA_DISC_SYSTEM_SAY_SEARCHING                              = 11,
                DATA_DISC_BRANN_SAY_PLANETARY_RE_ORIGINATION                = 12,
                DATA_DISC_SYSTEM_SAY_DECOMPOSITION                          = 13,
                DATA_DISC_BRANN_SAY_REPLY_CODE_ALPHA                        = 14,
                DATA_DISC_SYSTEM_SAY_REQUEST_DENIED                         = 15,
                DATA_DISC_BRANN_SAY_CHANCES                                 = 16,
                DATA_DISC_SYSTEM_SAY_ALGALON_DIAGNOSTICS                    = 17,
                DATA_DISC_SYSTEM_SAY_NINETY_NINE_PERCENT                    = 18,
                DATA_DISC_SYSTEM_SAY_REPEATING                              = 19,
                DATA_DISC_BRANN_SAY_BLAST_IT                                = 20,

                PLANETARIUM_BRANN_SAY_NEW_ORDERS                            = 21,
                PLANETARIUM_SYSTEM_SAY_REQUEST_DENIED                       = 22,
                PLANETARIUM_BRANN_SAY_FOUR_WATCHERS                         = 23,
                PLANETARIUM_SYSTEM_SAY_FOUR_WATCHERS                        = 24,
                PLANETARIUM_BRANN_SAY_SIGILS                                = 25,
                PLANETARIUM_SYSTEM_SAY_ANALYZING_WATCHERS                   = 26,
                PLANETARIUM_SYSTEM_SAY_CORRUPTION_FOUND                     = 27,
                PLANETARIUM_BRANN_SAY_UN_COMPROMISE                         = 28,
                PLANETARIUM_SYSTEM_SAY_SUFFICIENT_FORCE                     = 29,
                PLANETARIUM_SYSTEM_SAY_CALCULATIONS                         = 30,
                PLANETARIUM_BRANN_SAY_TITANS                                = 31,

                FREYA_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS               = 32,
                FREYA_ANALYSIS_SYSTEM_SAY_ELDER_SERVANTS                    = 33,
                FREYA_ANALYSIS_SYSTEM_SAY_ELDER_BRIGHTLEAF                  = 34,
                FREYA_ANALYSIS_SYSTEM_SAY_ELDER_STONEBARK                   = 35,
                FREYA_ANALYSIS_SYSTEM_SAY_ELDER_IRONBRANCH                  = 36,
                FREYA_ANALYSIS_SYSTEM_SAY_IN_ADDITION                       = 37,
                FREYA_ANALYSIS_SYSTEM_SAY_DESTRUCTION_OF_ELDERS             = 38,

                HODIR_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS               = 39,
                HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_SIGIL                      = 40,
                HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_TEMPERAMENT                = 41,
                HODIR_ANALYSIS_SYSTEM_SAY_ALLIES_IMPRISONED                 = 42,
                HODIR_ANALYSIS_SYSTEM_SAY_PRESERVATION_OF_CACHE             = 43,

                MIMIRON_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS             = 44,
                MIMIRON_ANALYSIS_SYSTEM_SAY_SIGIL                           = 45,
                MIMIRON_ANALYSIS_SYSTEM_SAY_BIG_RED_BUTTON                  = 46,
                MIMIRON_ANALYSIS_SYSTEM_SAY_TO_RETRIEVE_SIGIL               = 47,

                THORIM_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS              = 48,
                THORIM_ANALYSIS_SYSTEM_SAY_EXTERNAL_INFLUENCE               = 49,
                THORIM_ANALYSIS_SYSTEM_SAY_MENTAL_INTERFERENCE              = 50,
                THORIM_ANALYSIS_SYSTEM_SAY_TACTICAL_ANALYSIS                = 51,

                VALANYR_ANALYSIS_SYSTEM_SAY_FRAGMENT_ANALYSIS               = 52,
                VALANYR_ANALYSIS_SYSTEM_SAY_OBJECT_IDENTIFIED               = 53,
                VALANYR_ANALYSIS_SYSTEM_SAY_CREATED_BY_THE_TITANS           = 54,
                VALANYR_ANALYSIS_SYSTEM_SAY_VALANYR_WAS_SHATTERED           = 55,
                VALANYR_ANALYSIS_SYSTEM_SAY_REPAIR                          = 56,
                VALANYR_ANALYSIS_SYSTEM_SAY_YOGG_SARON                      = 57,

                NPC_FREYA_IMAGE                                             = 33876,
                NPC_ELDER_IRONBRANCH_IMAGE                                  = 33861,
                NPC_ELDER_STONEBARK_IMAGE                                   = 33862,
                NPC_ELDER_BRIGHTLEAF_IMAGE                                  = 33761,
                NPC_HODIR_IMAGE                                             = 33879,
                NPC_HODIR_CACHE_IMAGE                                       = 34032,
                NPC_MIMIRON_IMAGE                                           = 33880,
                NPC_BIG_RED_BUTTON_IMAGE                                    = 34011,
                NPC_THORIM_IMAGE                                            = 33878,
                NPC_SIF_IMAGE                                               = 33877,
                NPC_UWEL_STONEHEART_IMAGE                                   = 34070,
            };

            InstanceScript* instance;
            GuidVector imageGUID;

            void InitializeAI()
            {
                ASSERT(instance);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EVENT_DONE:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);

                            if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_ARCHIVUM_CONSOLE)))
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                            DespawnCreatureContainer(imageGUID);
                        }
                        break;
                    case ACTION_START_ARCHIVUM_DATA_DISC_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_NICE_FIND), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_NICE_FIND:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_NICE_FIND);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_ENTRY_DENIED), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_ENTRY_DENIED:
                        Talk(DATA_DISC_SYSTEM_SAY_ENTRY_DENIED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_WRETCHED_MACHINE), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_WRETCHED_MACHINE:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_WRETCHED_MACHINE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_ACCESS_GRANTED), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_ACCESS_GRANTED:
                        Talk(DATA_DISC_SYSTEM_SAY_ACCESS_GRANTED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_OLDER_AND_BIGGER), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_OLDER_AND_BIGGER:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_OLDER_AND_BIGGER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_WAIT_A_SECOND), me->m_Events.CalculateTime(11000));
                        }
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_WAIT_A_SECOND:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_WAIT_A_SECOND);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_INITIATING_QUERY), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_INITIATING_QUERY:
                        Talk(DATA_DISC_SYSTEM_SAY_INITIATING_QUERY);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_PRIME_DESIGATE), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_PRIME_DESIGATE:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_PRIME_DESIGATE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_AFFIRMATIVE), me->m_Events.CalculateTime(12000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_AFFIRMATIVE:
                        Talk(DATA_DISC_SYSTEM_SAY_AFFIRMATIVE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_SIGNAL), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_SIGNAL:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_SIGNAL);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_SEARCHING), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_SEARCHING:
                        Talk(DATA_DISC_SYSTEM_SAY_SEARCHING);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_PLANETARY_RE_ORIGINATION), me->m_Events.CalculateTime(24000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_PLANETARY_RE_ORIGINATION:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_PLANETARY_RE_ORIGINATION);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_DECOMPOSITION), me->m_Events.CalculateTime(7500));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_DECOMPOSITION:
                        Talk(DATA_DISC_SYSTEM_SAY_DECOMPOSITION);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_REPLY_CODE_ALPHA), me->m_Events.CalculateTime(14000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_REPLY_CODE_ALPHA:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_REPLY_CODE_ALPHA);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_REQUEST_DENIED), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_REQUEST_DENIED:
                        Talk(DATA_DISC_SYSTEM_SAY_REQUEST_DENIED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_CHANCES), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_CHANCES:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_CHANCES);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_ALGALON_DIAGNOSTICS), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_ALGALON_DIAGNOSTICS:
                        Talk(DATA_DISC_SYSTEM_SAY_ALGALON_DIAGNOSTICS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_NINETY_NINE_PERCENT), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_NINETY_NINE_PERCENT:
                        Talk(DATA_DISC_SYSTEM_SAY_NINETY_NINE_PERCENT);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_SYSTEM_SAY_REPEATING), me->m_Events.CalculateTime(4500));
                        break;
                    case ACTION_DATA_DISC_SYSTEM_SAY_REPEATING:
                        Talk(DATA_DISC_SYSTEM_SAY_REPEATING);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DATA_DISC_BRANN_SAY_BLAST_IT), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_DATA_DISC_BRANN_SAY_BLAST_IT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(DATA_DISC_BRANN_SAY_BLAST_IT);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_START_CELESTIAL_PLANETARIUM_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_ARCHIVUM_CONSOLE)))
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_BRANN_SAY_NEW_ORDERS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_PLANETARIUM_BRANN_SAY_NEW_ORDERS:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(PLANETARIUM_BRANN_SAY_NEW_ORDERS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_REQUEST_DENIED), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_REQUEST_DENIED:
                        Talk(PLANETARIUM_SYSTEM_SAY_REQUEST_DENIED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_BRANN_SAY_FOUR_WATCHERS), me->m_Events.CalculateTime(6000));
                        break;
                    case ACTION_PLANETARIUM_BRANN_SAY_FOUR_WATCHERS:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(PLANETARIUM_BRANN_SAY_FOUR_WATCHERS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_FOUR_WATCHERS), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_FOUR_WATCHERS:
                        Talk(PLANETARIUM_SYSTEM_SAY_FOUR_WATCHERS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_BRANN_SAY_SIGILS), me->m_Events.CalculateTime(18000));
                        break;
                    case ACTION_PLANETARIUM_BRANN_SAY_SIGILS:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(PLANETARIUM_BRANN_SAY_SIGILS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_ANALYZING_WATCHERS), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_ANALYZING_WATCHERS:
                        Talk(PLANETARIUM_SYSTEM_SAY_ANALYZING_WATCHERS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_CORRUPTION_FOUND), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_CORRUPTION_FOUND:
                        Talk(PLANETARIUM_SYSTEM_SAY_CORRUPTION_FOUND);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_BRANN_SAY_UN_COMPROMISE), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_PLANETARIUM_BRANN_SAY_UN_COMPROMISE:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(PLANETARIUM_BRANN_SAY_UN_COMPROMISE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_SUFFICIENT_FORCE), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_SUFFICIENT_FORCE:
                        Talk(PLANETARIUM_SYSTEM_SAY_SUFFICIENT_FORCE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_SYSTEM_SAY_CALCULATIONS), me->m_Events.CalculateTime(8000));
                        break;
                    case ACTION_PLANETARIUM_SYSTEM_SAY_CALCULATIONS:
                        Talk(PLANETARIUM_SYSTEM_SAY_CALCULATIONS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PLANETARIUM_BRANN_SAY_TITANS), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_PLANETARIUM_BRANN_SAY_TITANS:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                if (brann->IsAIEnabled())
                                    brann->AI()->Talk(PLANETARIUM_BRANN_SAY_TITANS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_START_WATCHER_ANALYSIS_FREYA_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            imageGUID.resize(4);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_FREYA_IMAGE, ImageSP[0]))
                                imageGUID[0] = image->GetGUID();

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_SERVANTS), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_SERVANTS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_ELDER_IRONBRANCH_IMAGE, ImageSP[1]))
                                imageGUID[1] = image->GetGUID();

                            if (Creature* image = me->SummonCreature(NPC_ELDER_STONEBARK_IMAGE, ImageSP[2]))
                                imageGUID[2] = image->GetGUID();

                            if (Creature* image = me->SummonCreature(NPC_ELDER_BRIGHTLEAF_IMAGE, ImageSP[3]))
                                imageGUID[3] = image->GetGUID();

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_ELDER_SERVANTS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_BRIGHTLEAF), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_BRIGHTLEAF:
                        {
                            if (Creature* brightleaf = ObjectAccessor::GetCreature(*me, imageGUID[3]))
                                brightleaf->CastSpell((Unit*)NULL, 64201, false);

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_ELDER_BRIGHTLEAF);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_STONEBARK), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_STONEBARK:
                        {
                            if (Creature* stonebark = ObjectAccessor::GetCreature(*me, imageGUID[2]))
                                stonebark->CastSpell((Unit*)NULL, 64228, false);

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_ELDER_STONEBARK);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_IRONBRANCH), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_ELDER_IRONBRANCH:
                        {
                            if (Creature* ironbranch = ObjectAccessor::GetCreature(*me, imageGUID[1]))
                                ironbranch->CastSpell((Unit*)NULL, 64229, false);

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_ELDER_IRONBRANCH);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_IN_ADDITION), me->m_Events.CalculateTime(7000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_IN_ADDITION:
                        {
                            Creature* freya = ObjectAccessor::GetCreature(*me, imageGUID[0]);
                            Creature* brightleaf = ObjectAccessor::GetCreature(*me, imageGUID[3]);
                            Creature* stonebark = ObjectAccessor::GetCreature(*me, imageGUID[2]);
                            Creature* ironbranch = ObjectAccessor::GetCreature(*me, imageGUID[1]);

                            if (freya && ironbranch && stonebark && brightleaf)
                            {
                                brightleaf->CastSpell(freya, 64269, false);
                                stonebark->CastSpell(freya, 64269, false);
                                ironbranch->CastSpell(freya, 64269, false);
                            }

                            Talk(FREYA_ANALYSIS_SYSTEM_SAY_IN_ADDITION);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYA_ANALYSIS_SYSTEM_SAY_DESTRUCTION_OF_ELDERS), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_FREYA_ANALYSIS_SYSTEM_SAY_DESTRUCTION_OF_ELDERS:
                        Talk(FREYA_ANALYSIS_SYSTEM_SAY_DESTRUCTION_OF_ELDERS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(14000));
                        break;
                    case ACTION_START_WATCHER_ANALYSIS_HODIR_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            imageGUID.resize(2);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIR_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_HODIR_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_HODIR_IMAGE, ImageSP[4]))
                                imageGUID[0] = image->GetGUID();

                            Talk(HODIR_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_SIGIL), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_SIGIL:
                        {
                            if (Creature* image = me->SummonCreature(NPC_HODIR_CACHE_IMAGE, ImageSP[5]))
                                imageGUID[1] = image->GetGUID();

                            Talk(HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_SIGIL);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_TEMPERAMENT), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_TEMPERAMENT:
                        {
                            if (Creature* hodir = ObjectAccessor::GetCreature(*me, imageGUID[0]))
                                hodir->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);

                            Talk(HODIR_ANALYSIS_SYSTEM_SAY_HODIRS_TEMPERAMENT);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIR_ANALYSIS_SYSTEM_SAY_ALLIES_IMPRISONED), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_HODIR_ANALYSIS_SYSTEM_SAY_ALLIES_IMPRISONED:
                        Talk(HODIR_ANALYSIS_SYSTEM_SAY_ALLIES_IMPRISONED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIR_ANALYSIS_SYSTEM_SAY_PRESERVATION_OF_CACHE), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_HODIR_ANALYSIS_SYSTEM_SAY_PRESERVATION_OF_CACHE:
                        Talk(HODIR_ANALYSIS_SYSTEM_SAY_PRESERVATION_OF_CACHE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_START_WATCHER_ANALYSIS_MIMIRON_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            imageGUID.resize(2);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_MIMIRON_IMAGE, ImageSP[6]))
                                imageGUID[0] = image->GetGUID();

                            Talk(MIMIRON_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_SIGIL), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_SIGIL:
                        {
                            if (Creature* image = me->SummonCreature(NPC_BIG_RED_BUTTON_IMAGE, ImageSP[7]))
                                imageGUID[1] = image->GetGUID();

                            Talk(MIMIRON_ANALYSIS_SYSTEM_SAY_SIGIL);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_BIG_RED_BUTTON), me->m_Events.CalculateTime(9000));
                        }
                        break;
                    case ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_BIG_RED_BUTTON:
                        Talk(MIMIRON_ANALYSIS_SYSTEM_SAY_BIG_RED_BUTTON);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_TO_RETRIEVE_SIGIL), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_MIMIRON_ANALYSIS_SYSTEM_SAY_TO_RETRIEVE_SIGIL:
                        Talk(MIMIRON_ANALYSIS_SYSTEM_SAY_TO_RETRIEVE_SIGIL);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_START_WATCHER_ANALYSIS_THORIM_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            imageGUID.resize(2);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIM_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_THORIM_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_THORIM_IMAGE, ImageSP[8]))
                                imageGUID[0] = image->GetGUID();

                            Talk(THORIM_ANALYSIS_SYSTEM_SAY_COMMENCING_ANALYSIS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIM_ANALYSIS_SYSTEM_SAY_EXTERNAL_INFLUENCE), me->m_Events.CalculateTime(6000));
                        }
                        break;
                    case ACTION_THORIM_ANALYSIS_SYSTEM_SAY_EXTERNAL_INFLUENCE:
                        {
                            if (Creature* image = me->SummonCreature(NPC_SIF_IMAGE, ImageSP[9]))
                                imageGUID[1] = image->GetGUID();

                            Talk(THORIM_ANALYSIS_SYSTEM_SAY_EXTERNAL_INFLUENCE);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIM_ANALYSIS_SIF_CAST_MINDCONTROLL), me->m_Events.CalculateTime(4000));
                        }
                        break;
                    case ACTION_THORIM_ANALYSIS_SIF_CAST_MINDCONTROLL:
                        {
                            Creature* thorim = ObjectAccessor::GetCreature(*me, imageGUID[0]);
                            Creature* sif = ObjectAccessor::GetCreature(*me, imageGUID[1]);

                            if (thorim && sif)
                                sif->CastSpell(thorim, 64324, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIM_ANALYSIS_SYSTEM_SAY_MENTAL_INTERFERENCE), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_THORIM_ANALYSIS_SYSTEM_SAY_MENTAL_INTERFERENCE:
                        Talk(THORIM_ANALYSIS_SYSTEM_SAY_MENTAL_INTERFERENCE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIM_ANALYSIS_SYSTEM_SAY_TACTICAL_ANALYSIS), me->m_Events.CalculateTime(9000));
                        break;
                    case ACTION_THORIM_ANALYSIS_SYSTEM_SAY_TACTICAL_ANALYSIS:
                        Talk(THORIM_ANALYSIS_SYSTEM_SAY_TACTICAL_ANALYSIS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(14000));
                        break;
                    case ACTION_START_ANCIENT_HISTORY_EVENT:
                        {
                            if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_BRANN)))
                                brann->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            if (Creature* prospector = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_PROSPECTOR)))
                                prospector->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);

                            imageGUID.resize(1);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_FRAGMENT_ANALYSIS), me->m_Events.CalculateTime(3000));
                        }
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_FRAGMENT_ANALYSIS:
                        {
                            if (Creature* image = me->SummonCreature(NPC_UWEL_STONEHEART_IMAGE, ImageSP[10]))
                                imageGUID[0] = image->GetGUID();

                            Talk(VALANYR_ANALYSIS_SYSTEM_SAY_FRAGMENT_ANALYSIS);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_OBJECT_IDENTIFIED), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_OBJECT_IDENTIFIED:
                        Talk(VALANYR_ANALYSIS_SYSTEM_SAY_OBJECT_IDENTIFIED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_CREATED_BY_THE_TITANS), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_CREATED_BY_THE_TITANS:
                        Talk(VALANYR_ANALYSIS_SYSTEM_SAY_CREATED_BY_THE_TITANS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_VALANYR_WAS_SHATTERED), me->m_Events.CalculateTime(12000));
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_VALANYR_WAS_SHATTERED:
                        Talk(VALANYR_ANALYSIS_SYSTEM_SAY_VALANYR_WAS_SHATTERED);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_REPAIR), me->m_Events.CalculateTime(10000));
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_REPAIR:
                        Talk(VALANYR_ANALYSIS_SYSTEM_SAY_REPAIR);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_YOGG_SARON), me->m_Events.CalculateTime(13000));
                        break;
                    case ACTION_VALANYR_ANALYSIS_SYSTEM_SAY_YOGG_SARON:
                        Talk(VALANYR_ANALYSIS_SYSTEM_SAY_YOGG_SARON);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EVENT_DONE), me->m_Events.CalculateTime(8000));
                        break;
                }
            }
        };
};

class npc_ulduar_archivum_brann : public CreatureScript
{
    public:
        npc_ulduar_archivum_brann() : CreatureScript("npc_ulduar_archivum_brann") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_AT_ARCHIVUM          = 1,
                ACTION_SAY_COUNCIL_DEFEATED = 2,

                BRANN_SAY_COUNCIL_DEFEATED = 0,
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_COUNCIL_DEFEATED), me->m_Events.CalculateTime(5000));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_ARCHIVUM), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_SAY_COUNCIL_DEFEATED:
                        Talk(BRANN_SAY_COUNCIL_DEFEATED);
                        break;
                    case ACTION_AT_ARCHIVUM:
                        me->SetHomePosition(*me);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                    case ACTION_PROCESS_ENCOUNTER_SPECIAL:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        break;
                }
            }
        };
};

class npc_ulduar_archivum_prospector : public CreatureScript
{
    public:
        npc_ulduar_archivum_prospector() : CreatureScript("npc_ulduar_archivum_prospector") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                QUEST_THE_CELESTIAL_PLANETARIUM     = 13607,
                QUEST_THE_CELESTIAL_PLANETARIUM_25  = 13816,

                ACTION_AT_ARCHIVUM                  = 1,
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_ARCHIVUM), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_AT_ARCHIVUM:
                        me->SetHomePosition(*me);
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                    case ACTION_PROCESS_ENCOUNTER_SPECIAL:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                        break;
                }
            }

            void sQuestReward(Player* /*player*/, Quest const* quest, uint32 /*opt*/)
            {
                switch (quest->GetQuestId())
                {
                    case QUEST_THE_CELESTIAL_PLANETARIUM:
                    case QUEST_THE_CELESTIAL_PLANETARIUM_25:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (Creature* system = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ARCHIVUM_SYSTEM)))
                                    if (system->IsAIEnabled())
                                        system->AI()->DoAction(ACTION_START_CELESTIAL_PLANETARIUM_EVENT);

                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        }
                        break;
                }
            }
        };
};

const Position MachineLandPos = { 246.4216f, -80.03793f, 409.8195f };

class npc_ulduar_branns_flying_machine : public CreatureScript
{
    public:
        npc_ulduar_branns_flying_machine() : CreatureScript("npc_ulduar_branns_flying_machine") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_MOVE_LAND    = 1,
                ACTION_REMOVE_BRANN = 2,
            };

            void InitializeAI()
            {
                me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetCanFly(true);
                        me->SetDisableGravity(true);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 33554432);
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 20.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_MOVE_LAND:
                        me->GetMotionMaster()->MoveLand(0, MachineLandPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_BRANN), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_REMOVE_BRANN:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                if (Creature* brann = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_BRANN_BASE_CAMP)))
                                    if (brann->IsAIEnabled())
                                        brann->AI()->DoAction(ACTION_START_ENCOUNTER);

                            me->SetCanFly(false);
                            me->SetDisableGravity(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        }
                        break;
                }
            }
        };
};

const Position BrannLandingPos = { 243.9319f, -78.46848f, 409.7794f, 4.208384f };

class npc_ulduar_brann_leviathan_outro : public CreatureScript
{
    public:
        npc_ulduar_brann_leviathan_outro() : CreatureScript("npc_ulduar_brann_leviathan_outro") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_MOVE_TO_RHYDIAN              = 1,
                ACTION_BRANN_SAY_WHAT_A_BATTLE      = 2,
                ACTION_RHYDIAN_SAY_OUR_FRIENDS      = 3,
                ACTION_BRANN_SAY_PERHAPS            = 4,
                ACTION_RHYDIAN_SAY_NONE_AT_ALL      = 5,
                ACTION_BRANN_SAY_OI                 = 6,
                ACTION_BRANN_SAY_PROTO_DRAKE        = 7,
                ACTION_RHYDIAN_SAY_THE_KIRIN_TOR    = 8,
                ACTION_RHYDIAN_SAY_WE_CAN_SNEAK     = 9,
                ACTION_BRANN_SAY_MARMOTS            = 10,
                ACTION_RHYDIAN_SAY_OLD_GOD          = 11,
                ACTION_BRANN_SAY_FINE               = 12,

                BRANN_SAY_WHAT_A_BATTLE             = 1,
                BRANN_SAY_PERHAPS                   = 2,
                BRANN_SAY_OI                        = 3,
                BRANN_SAY_PROTO_DRAKE               = 4,
                BRANN_SAY_MARMOTS                   = 5,
                BRANN_SAY_FINE                      = 6,
                RHYDIAN_SAY_OUR_FRIENDS             = 2,
                RHYDIAN_SAY_NONE_AT_ALL             = 3,
                RHYDIAN_SAY_THE_KIRIN_TOR           = 4,
                RHYDIAN_SAY_WE_CAN_SNEAK            = 5,
                RHYDIAN_SAY_OLD_GOD                 = 6,
            };

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        me->ExitVehicle(&BrannLandingPos);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_RHYDIAN), me->m_Events.CalculateTime(500));
                        break;
                    case ACTION_MOVE_TO_RHYDIAN:
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_WHAT_A_BATTLE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_BRANN_SAY_WHAT_A_BATTLE:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                rhydian->SetFacingToObject(me);

                            me->SetFacingTo(0.00467f);
                            Talk(BRANN_SAY_WHAT_A_BATTLE);
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RHYDIAN_SAY_OUR_FRIENDS), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_RHYDIAN_SAY_OUR_FRIENDS:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->Talk(RHYDIAN_SAY_OUR_FRIENDS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_PERHAPS), me->m_Events.CalculateTime(9500));
                        }
                        break;
                    case ACTION_BRANN_SAY_PERHAPS:
                        Talk(BRANN_SAY_PERHAPS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RHYDIAN_SAY_NONE_AT_ALL), me->m_Events.CalculateTime(8500));
                        break;
                    case ACTION_RHYDIAN_SAY_NONE_AT_ALL:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->Talk(RHYDIAN_SAY_NONE_AT_ALL);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_OI), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_BRANN_SAY_OI:
                        Talk(BRANN_SAY_OI);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_PROTO_DRAKE), me->m_Events.CalculateTime(8500));
                        break;
                    case ACTION_BRANN_SAY_PROTO_DRAKE:
                        Talk(BRANN_SAY_PROTO_DRAKE);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RHYDIAN_SAY_THE_KIRIN_TOR), me->m_Events.CalculateTime(8500));
                        break;
                    case ACTION_RHYDIAN_SAY_THE_KIRIN_TOR:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->Talk(RHYDIAN_SAY_THE_KIRIN_TOR);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RHYDIAN_SAY_WE_CAN_SNEAK), me->m_Events.CalculateTime(8500));
                        }
                        break;
                    case ACTION_RHYDIAN_SAY_WE_CAN_SNEAK:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->Talk(RHYDIAN_SAY_WE_CAN_SNEAK);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_MARMOTS), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_BRANN_SAY_MARMOTS:
                        Talk(BRANN_SAY_MARMOTS);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RHYDIAN_SAY_OLD_GOD), me->m_Events.CalculateTime(8500));
                        break;
                    case ACTION_RHYDIAN_SAY_OLD_GOD:
                        {
                            if (Creature* rhydian = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RHYDIAN_BASE_CAMP)))
                                if (rhydian->IsAIEnabled())
                                    rhydian->AI()->Talk(RHYDIAN_SAY_OLD_GOD);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BRANN_SAY_FINE), me->m_Events.CalculateTime(8000));
                        }
                        break;
                    case ACTION_BRANN_SAY_FINE:
                        Talk(BRANN_SAY_MARMOTS);
                        break;
                }
            }
        };
};

class npc_ulduar_salvagebot_sawblade : public CreatureScript
{
    public:
        npc_ulduar_salvagebot_sawblade() : CreatureScript("npc_ulduar_salvagebot_sawblade") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_TARGET  = 1,
            };

            EventMap events;
            bool swirl;

            void InitializeAI()
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                swirl = false;
                me->CastSpell(me, 61906, false);
                me->CastSpell(me, 65087, false);
                me->CastSpell(me, 65090, false);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                if (Unit* target = summoner->GetVictim())
                    AttackStart(target);
            }

            void DoAction(int32 action)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 10.f, true))
                {
                    me->getThreatManager().resetAllAggro();
                    me->AddThreat(target, std::numeric_limits<float>::max());
                    AttackStart(target);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CHASE_TARGET, 0);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_CHASE_TARGET)
                {
                    if (Unit* target = me->GetVictim())
                    {
                        float x, y;

                        if (me->GetExactDist2dSq(target) > 9.f)
                        {
                            if (swirl)
                                swirl = false;

                            target->GetNearPoint2D(x, y, 2.0f, target->GetOrientation(), false);
                            me->GetMotionMaster()->MoveSplinePoint(x, y, target->GetPositionZ() + 1.5f, 15.f, false, true);
                        }
                        else if (!swirl && me->GetExactDist2dSq(target) <= 4.f)
                        {
                            swirl = true;
                            float x, y, z = target->GetPositionZ() + 1.5f;
                            float angle = target->GetOrientation();

                            Movement::MoveSplineInit init(me);
                            // First waypoint for spline system, would be overrided for current unit coords
                            G3D::Vector3 path(0.f, 0.f, 0.f);
                            init.Path().push_back(path);

                            for (uint8 i = 0; i < 16; ++i)
                            {
                                target->GetNearPoint2D(x, y, 2.f, angle, false);
                                G3D::Vector3 path(x, y, z);
                                init.Path().push_back(path);
                                angle -= float(M_PI / 8);
                            }

                            init.SetSmooth();
                            init.SetCyclic();
                            init.SetEnterCycle();
                            init.SetFly();
                            init.SetVelocity(15.f);
                            init.Launch();
                        }
                    }

                    events.ScheduleEvent(EVENT_CHASE_TARGET, 250);
                }
            }
        };
};

class spell_ulduar_random_aggro_periodic : public SpellScriptLoader
{
    public:
        spell_ulduar_random_aggro_periodic() : SpellScriptLoader("spell_ulduar_random_aggro_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_ulduar_scrapbot_sawblade_summon : public SpellScriptLoader
{
    public:
        spell_ulduar_scrapbot_sawblade_summon() : SpellScriptLoader("spell_ulduar_scrapbot_sawblade_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = { 0.0f, 0.0f, 1.5f, 0.0f };
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class go_ulduar_tram_controll_button : public GameObjectScript
{
    public:
        go_ulduar_tram_controll_button() : GameObjectScript("go_ulduar_tram_controll_button") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
                instance->DoAction(ACTION_ACTIVATE_TRAM);

            return false;
        }
};

class npc_ulduar_faceless_horror : public CreatureScript
{
    public:
        npc_ulduar_faceless_horror() : CreatureScript("npc_ulduar_faceless_horror") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , pathId(0)
            { }

            enum
            {
                EVENT_SHADOW_CRASH_START    = 1,
                EVENT_SHADOW_CRASH_DONE     = 2,
                EVENT_SUMMON_VOID_BEAST     = 3,
                EVENT_DEATH_GRIP            = 4,
                EVENT_DOMINATE_MIND         = 5,

                SPELL_VOID_WAVE             = 63703,
                SPELL_SUMMON_VOID_BEAST     = 63708,
                SPELL_VOID_BARRIER          = 63710,
                SPELL_SHADOW_CRASH          = 63722,
                SPELL_DEATH_GRIP            = 64429,
                SPELL_DOMINATE_MIND         = 63713,

                NPC_VOID_BEAST              = 33806,
            };

            EventMap events;
            ObjectGuid voidBeastGUID;
            uint8 pathId;

            void Reset()
            {
                events.Reset();
                DespawnCreature(voidBeastGUID);
            }

            void JustReachedHome() override
            {
                if (pathId)
                    me->GetMotionMaster()->MoveSplinePath(pathId, false, true, 0.f, true, false, true);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_FACELESS_PATROL_PATH_ID)
                {
                    pathId = data;
                    me->GetMotionMaster()->MoveSplinePath(pathId, false, true, 0.f, true, false, true);
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_VOID_BEAST)
                {
                    voidBeastGUID = summoned->GetGUID();
                    DoCast(SPELL_VOID_BARRIER);
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
            {
                if (summoned->GetEntry() == NPC_VOID_BEAST)
                {
                    voidBeastGUID.Clear();
                    me->RemoveAura(SPELL_VOID_BARRIER);
                    events.ScheduleEvent(EVENT_SUMMON_VOID_BEAST, urand(15000, 30000));
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                DoCast(SPELL_VOID_WAVE);
                events.ScheduleEvent(EVENT_DEATH_GRIP, 250);
                events.ScheduleEvent(EVENT_SHADOW_CRASH_START, urand(5000, 10000));
                events.ScheduleEvent(EVENT_DOMINATE_MIND, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SUMMON_VOID_BEAST, urand(15000, 30000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_DEATH_GRIP:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (me->IsWithinMeleeRange(victim))
                                        events.ScheduleEvent(EVENT_DEATH_GRIP, 1000);
                                    else
                                    {
                                        DoCast(victim, SPELL_DEATH_GRIP);
                                        events.ScheduleEvent(EVENT_DEATH_GRIP, urand(5000, 10000));
                                    }
                                }
                            }
                            break;
                        case EVENT_SHADOW_CRASH_START:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, NULL, -20.f);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true);

                                if (target)
                                {
                                    me->SetTarget(target->GetGUID());
                                    DoCast(target, SPELL_SHADOW_CRASH);
                                    events.ScheduleEvent(EVENT_SHADOW_CRASH_DONE, 750);
                                }

                                events.ScheduleEvent(EVENT_SHADOW_CRASH_START, urand(8000, 12000));
                            }
                            break;
                        case EVENT_SHADOW_CRASH_DONE:
                            {
                                if (Unit* victim = me->GetVictim())
                                    me->SetTarget(victim->GetGUID());
                            }
                            break;
                        case EVENT_DOMINATE_MIND:
                            DoCastAOE(SPELL_DOMINATE_MIND);
                            events.ScheduleEvent(EVENT_DOMINATE_MIND, urand(20000, 30000));
                            break;
                        case EVENT_SUMMON_VOID_BEAST:
                            DoCast(SPELL_SUMMON_VOID_BEAST);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_ulduar_death_grip : public SpellScriptLoader
{
    public:
        spell_ulduar_death_grip() : SpellScriptLoader("spell_ulduar_death_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitPlayer();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].CalcValue(), true);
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

class npc_ulduar_liquid_pyrite : public CreatureScript
{
    public:
        npc_ulduar_liquid_pyrite() : CreatureScript("npc_ulduar_liquid_pyrite") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            bool CanAIAttack(Unit const* target) const override
            {
                return false;
            }

            void UpdateAI(uint32 diff) override  { }
        };
};

void AddSC_ulduar()
{
    new npc_ulduar_mechanolift();
    new npc_ulduar_colossus();
    new npc_ulduar_colossus_at_leviathan_gates();
    new npc_ulduar_base_camp_high_explorer_dellorah();
    new npc_ulduar_base_camp_archmage_rhydian();
    new npc_ulduar_base_camp_lorekeeper();
    new npc_ulduar_base_camp_brann_bronzebeard();
    new npc_ulduar_base_camp_archmage_pentarus();
    new npc_ulduar_base_camp_siege_engine();
    new npc_ulduar_base_camp_chopper();
    new npc_ulduar_base_camp_demolisher();
    new npc_ulduar_base_camp_demolisher_seat();
    new npc_ulduar_pool_of_tar();
    new npc_ulduar_mechanostriker_54_a();
    new npc_ulduar_gauntlet_generator("npc_ulduar_gauntlet_generator", 100.f);
    new npc_ulduar_gauntlet_generator("npc_ulduar_gauntlet_generator_small_radius", 50.f);
    new npc_ulduar_ironwork_cannon();
    new npc_ulduar_steelforged_defender();
    new npc_ulduar_archivum_system();
    new npc_ulduar_archivum_brann();
    new npc_ulduar_archivum_prospector();
    new npc_ulduar_branns_flying_machine();
    new npc_ulduar_brann_leviathan_outro();
    new npc_ulduar_salvagebot_sawblade();
    new npc_ulduar_faceless_horror();
    new npc_ulduar_liquid_pyrite();

    new condition_ulduar_demolisher_spellclick();
    new condition_ulduar_siege_engine_spellclick();
    new condition_ulduar_flames();

    new go_ulduar_teleporter();
    new go_ulduar_storm_beacon();
    new go_ulduar_tower();
    new go_ulduar_archivum_console();
    new go_ulduar_tram_controll_button();

    new at_ulduar_base_camp();
    new at_ulduar_radio_towers();
    new at_ulduar_radio_tower_of_storm();
    new at_ulduar_radio_tower_of_life();
    new at_ulduar_radio_tower_of_flames();
    new at_ulduar_radio_tower_of_frost();
    new at_ulduar_radio_repair_station();

    new spell_ulduar_auto_repair();
    new spell_ulduar_flames();
    new spell_ulduar_grab_crate();
    new spell_ulduar_grab_crate_chopper();
    new spell_ulduar_vehicle_gear_scaling();
    new spell_ulduar_random_aggro_periodic();
    new spell_ulduar_scrapbot_sawblade_summon();
    new spell_ulduar_death_grip();
}
