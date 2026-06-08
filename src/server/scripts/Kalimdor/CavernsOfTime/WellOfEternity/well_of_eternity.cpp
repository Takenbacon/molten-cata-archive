#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "CreatureTextMgr.h"
#include "well_of_eternity.h"

class npc_woe_nozdormu : public CreatureScript
{
    public:
        npc_woe_nozdormu() : CreatureScript("npc_woe_nozdormu") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SAY_YOU_ARRIVED   = 1,
                EVENT_SAY_DRAGON_SOUL   = 2,
                EVENT_SAY_BUT_FIRST     = 3,
                EVENT_SAY_GOOD_LUCK     = 4,

                SAY_I_SEE_YOU_ARRIVED   = 1,
                SAY_DRAGON_SOUL         = 2,
                SAY_BUT_FIRST           = 3,
                SAY_GOOD_LUCK           = 4,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->setActive(true);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 102602, me->GetGUID()), me->m_Events.CalculateTime(250));
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {

                if (type == TYPE_ILLIDAN_HUNTING_EVENT)
                {
                    switch (data)
                    {
                        case ILLIDAN_HUNTING_INIT_NOZDORMU:
                            events.ScheduleEvent(EVENT_SAY_YOU_ARRIVED, 1000);
                            break;
                        case ILLIDAN_HUNTING_INIT_PEROTHARN:
                            events.Reset();
                            break;
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SAY_YOU_ARRIVED:
                            sCreatureTextMgr->SendChat(me, SAY_I_SEE_YOU_ARRIVED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 100.f);
                            events.ScheduleEvent(EVENT_SAY_DRAGON_SOUL, 11000);
                            break;
                        case EVENT_SAY_DRAGON_SOUL:
                            sCreatureTextMgr->SendChat(me, SAY_DRAGON_SOUL, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 100.f);
                            events.ScheduleEvent(EVENT_SAY_BUT_FIRST, 6000);
                            break;
                        case EVENT_SAY_BUT_FIRST:
                            sCreatureTextMgr->SendChat(me, SAY_BUT_FIRST, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 100.f);
                            events.ScheduleEvent(SAY_GOOD_LUCK, 12000);
                            break;
                        case SAY_GOOD_LUCK:
                            sCreatureTextMgr->SendChat(me, SAY_GOOD_LUCK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 100.f);
                            break;
                    }
                }
            }
        };
};

#define TELEPORT_TO_ENTRANCE "Teleport to the garden entrance."
#define TELEPORT_TO_COURTYARD "Teleport to Courtyard of Lights."
#define TELEPORT_TO_OVERLOOK "Teleport to Azshara's Overlook."
#define TELEPORT_TO_PALACE "Teleport to Azshara's Palace."
#define TELEPORT_TO_WELL "Teleport to The Well of Eternity."

enum
{
    TELEPORT_ID_ENTRANCE            = 1,
    TELEPORT_ID_OVERLOOK            = 2,
    TELEPORT_ID_PALACE              = 3,
    TELEPORT_ID_WELL                = 4,

    ACTION_TELEPORT_TO_ENTRANCE     = 1,
    ACTION_TELEPORT_TO_COURTYARD    = 2,
    ACTION_TELEPORT_TO_OVERLOOK     = 3,
    ACTION_TELEPORT_TO_PALACE       = 4,
    ACTION_TELEPORT_TO_WELL         = 5,
};

class go_woe_teleporter : public GameObjectScript
{
    public:
        go_woe_teleporter(const char* scriptName, uint8 teleporterId)
                : GameObjectScript(scriptName)
                , m_teleporterId(teleporterId)
            { }

    private:
        uint8 m_teleporterId;

        bool OnGossipSelect(Player* player, GameObject* /*go*/, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            switch (action)
            {
                case ACTION_TELEPORT_TO_ENTRANCE:
                    player->CastSpell(player, 107934, false);
                    break;
                case ACTION_TELEPORT_TO_COURTYARD:
                    {
                        if (InstanceScript* instance = player->GetInstanceScript())
                        {
                            if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) >= ILLIDAN_HUNTING_DONE)
                                player->CastSpell(player, 107689, false);
                            else if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) >= ILLIDAN_HUNTING_THIRD_PORTAL)
                                player->CastSpell(player, 107688, false);
                            else if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) >= ILLIDAN_HUNTING_SECOND_PORTAL)
                                player->CastSpell(player, 107687, false);
                            else if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) >= ILLIDAN_HUNTING_FIRST_PORTAL)
                                player->CastSpell(player, 107686, false);
                        }
                    }
                    break;
                case ACTION_TELEPORT_TO_OVERLOOK:
                    player->CastSpell(player, 107690, false);
                    break;
                case ACTION_TELEPORT_TO_PALACE:
                    player->CastSpell(player, 107979, false);
                    break;
                case ACTION_TELEPORT_TO_WELL:
                    player->CastSpell(player, 107691, false);
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (player->IsInCombat())
                return true;

            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (m_teleporterId != TELEPORT_ID_ENTRANCE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, TELEPORT_TO_ENTRANCE, GOSSIP_SENDER_MAIN, ACTION_TELEPORT_TO_ENTRANCE);

                if (instance->GetData(TYPE_ILLIDAN_HUNTING_EVENT) > ILLIDAN_HUNTING_IN_PROGRESS)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, TELEPORT_TO_COURTYARD, GOSSIP_SENDER_MAIN, ACTION_TELEPORT_TO_COURTYARD);

                if (m_teleporterId != TELEPORT_ID_PALACE && instance->GetBossState(TYPE_PEROTHARN) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, TELEPORT_TO_PALACE, GOSSIP_SENDER_MAIN, ACTION_TELEPORT_TO_PALACE);

                if (m_teleporterId != TELEPORT_ID_OVERLOOK && instance->GetBossState(TYPE_QUEEN_AZSHARA) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, TELEPORT_TO_OVERLOOK, GOSSIP_SENDER_MAIN, ACTION_TELEPORT_TO_OVERLOOK);

                if (m_teleporterId != TELEPORT_ID_WELL && instance->GetBossState(TYPE_QUEEN_AZSHARA) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, TELEPORT_TO_WELL, GOSSIP_SENDER_MAIN, ACTION_TELEPORT_TO_WELL);
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(go), go->GetGUID());
            return true;
        }
};

class npc_woe_chromie : public CreatureScript
{
    public:
        npc_woe_chromie() : CreatureScript("npc_woe_chromie") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetWellOfEternityAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->setActive(true);
                me->CastSpell(me, 107493, false);
            }
        };
};

void AddSC_well_of_eternity()
{
    new npc_woe_nozdormu();
    new npc_woe_chromie();

    new go_woe_teleporter("go_woe_teleporter_entrance", TELEPORT_ID_ENTRANCE);
    new go_woe_teleporter("go_woe_teleporter_overlook", TELEPORT_ID_OVERLOOK);
    new go_woe_teleporter("go_woe_teleporter_palace", TELEPORT_ID_PALACE);
    new go_woe_teleporter("go_woe_teleporter_well", TELEPORT_ID_WELL);
}
