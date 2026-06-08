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
#include "culling_of_stratholme.h"

Position const positions[] =
{
    { 1788.2785f, 1269.0826f, 139.9956f, 0.3810f },

    { 1877.4689f, 1304.2530f, 146.1492f, 5.7920f },

    { 1783.7540f, 1262.0490f, 139.2773f, 0.3810f },
    { 1782.1649f, 1265.8442f, 139.5711f, 0.4463f },
    { 1780.3369f, 1269.6644f, 139.5334f, 0.4463f },

    { 1902.4437f, 1291.6300f, 143.3747f, 3.1539f },
    { 1895.4799f, 1292.6600f, 143.7059f, 0.0234f },

    { 1909.5507f, 1312.6204f, 149.9495f, 1.2631f },
    { 1898.8027f, 1298.0382f, 143.8855f, 1.1235f },
    { 1901.3082f, 1297.1341f, 143.5666f, 1.1370f },

    { 1838.5557f, 1276.5241f, 143.8828f, 3.2376f },
    { 1838.1857f, 1280.3634f, 143.8236f, 3.2376f },
    { 1837.8031f, 1284.3349f, 143.8960f, 3.2376f },

    { 1892.6966f, 1292.1872f, 143.7380f, 3.5034f },

    { 2082.6074f, 1287.7962f, 141.2413f, 6.1761f },

    { 2088.6022f, 1279.6101f, 140.6855f, 2.1619f },

    { 2113.5200f, 1288.0100f, 136.3820f, 3.1761f },

    { 2090.1120f, 1294.5993f, 140.0586f, 6.1732f },
    { 2090.1623f, 1283.3088f, 140.1065f, 0.0655f },
    { 2094.9338f, 1297.1662f, 139.3315f, 6.2335f },
    { 2094.9006f, 1279.1191f, 139.6770f, 6.2485f },
    { 2094.6835f, 1292.1324f, 139.1705f, 6.2335f },
    { 2095.1115f, 1285.2125f, 139.1193f, 6.2485f },

    { 2394.7099f, 1202.9555f, 134.1256f, 0.2876f },

    { 2398.1400f, 1207.8100f, 134.0400f, 5.1552f },
    { 2400.8200f, 1201.6900f, 134.0100f, 1.5340f },
    { 2403.2200f, 1205.5400f, 134.0400f, 3.3112f },
    { 2441.4465f, 1190.6844f, 148.0759f, 3.3539f },

    { 2293.5019f, 1506.0314f, 128.7282f, 2.1536f }
};

Position const ArmyAtGateSP[6] =
{
    { 2037.9100f, 1293.0300f, 143.3990f, 4.7298f },
    { 2037.5899f, 1281.8100f, 143.5659f, 1.4835f },
    { 2042.1300f, 1293.1400f, 143.2359f, 4.6425f },
    { 2041.9699f, 1281.6600f, 143.4539f, 1.6231f },
    { 2046.8599f, 1293.3299f, 143.0319f, 4.7822f },
    { 2046.7099f, 1281.9100f, 143.2209f, 1.5184f }
};

Position const GauntletWaypoints[12] =
{
    { 2563.9365f, 1145.4388f, 127.8712f, 1.3334f },
    { 2565.7443f, 1189.9887f, 125.9217f, 1.7047f },
    { 2550.6791f, 1227.2751f, 126.0242f, 1.9506f },
    { 2530.8291f, 1275.9174f, 127.6015f, 1.9355f },
    { 2516.8232f, 1311.9295f, 130.1631f, 1.9405f },
    { 2512.5202f, 1324.6451f, 131.8517f, 1.8736f },

    { 2504.4898f, 1342.8452f, 133.0048f, 1.9506f },
    { 2487.1782f, 1381.4053f, 130.1421f, 2.0660f },
    { 2466.7238f, 1412.1966f, 130.8455f, 1.8753f },
    { 2443.4577f, 1424.1599f, 130.5991f, 2.8387f },
    { 2419.1989f, 1419.6470f, 130.6631f, 3.3255f },
    { 2359.6340f, 1407.3337f, 128.4403f, 3.2177f }
};

class npc_arthas_stratholme : public CreatureScript
{
public:
    npc_arthas_stratholme() : CreatureScript("npc_arthas_stratholme") { }

    enum
    {
        ACTION_INTRO_SUMMON_JAINA_UTHER = 1,
        ACTION_INTRO_ARTHAS_MOVE_0,
        ACTION_INTRO_ARTHAS_TALK_0,
        ACTION_INTRO_UTHER_TALK_0,
        ACTION_INTRO_ARTHAS_TALK_1,
        ACTION_INTRO_ALL_MOVE_1,
        ACTION_INTRO_ARTHAS_TALK_2,
        ACTION_INTRO_UTHER_TALK_1,
        ACTION_INTRO_ARTHAS_TALK_3,
        ACTION_INTRO_UTHER_TALK_2,
        ACTION_INTRO_ARTHAS_TALK_4,
        ACTION_INTRO_UTHER_TALK_3,
        ACTION_INTRO_ARTHAS_TALK_5,
        ACTION_INTRO_UTHER_TALK_4,
        ACTION_INTRO_ARTHAS_TALK_6,
        ACTION_INTRO_JAINA_TALK_0,
        ACTION_INTRO_ARTHAS_TALK_7,
        ACTION_INTRO_UTHER_TALK_5,
        ACTION_INTRO_UTHER_JAINA_MOVE,
        ACTION_INTRO_JAINA_TALK_1,
        ACTION_INTRO_ARTHAS_PATH_1,
        ACTION_INTRO_ARTHAS_TALK_9,
        ACTION_INTRO_ARTHAS_PATH_2,
        ACTION_INTRO_ARTHAS_TALK_10,

        ACTION_PURGE_START,
        ACTION_PURGE_MOVE_0,
        ACTION_PURGE_CITIZEN_MOVE_TO_ARTHAS,
        ACTION_PURGE_ARTHAS_MOVE_TO_CITIZEN,
        ACTION_PURGE_KILL_CITIZEN,
        ACTION_PURGE_ARTHAS_MOVE_TO_RESIDENT,
        ACTION_PURGE_KILL_RESIDENT,
        ACTION_PURGE_ARTHAS_TALK_12,
        ACTION_PURGE_SUMMON_MALGANIS,
        ACTION_PURGE_TURN_ZOMBIES,
        ACTION_PURGE_MALGANIS_TALK_1,
        ACTION_PURGE_MALGANIS_TALK_2,
        ACTION_PURGE_MALGANIS_DISAPPEAR,
        ACTION_PURGE_SOLDIERS_ADVANCE,
        ACTION_PURGE_ARTHAS_TALK_14,

        ACTION_TOWN_HALL_MOVE_INSIDE,
        ACTION_TOWN_HALL_CITIZEN_LOOK_AT_ARTHAS,
        ACTION_TOWN_HALL_CITIZEN_TALK,
        ACTION_TOWN_HALL_ARTHAS_MOVE_TO_CITIZEN,
        ACTION_TOWN_HALL_ARTHAS_HIT_CITIZEN,
        ACTION_TOWN_HALL_CITIZEN_LAUGH,
        ACTION_TOWN_HALL_CITIZEN_TALK_2,
        ACTION_TOWN_HALL_CITIZEN_CAST_DUMMY,
        ACTION_TOWN_HALL_INFINITE_1_TRANSFORM,
        ACTION_TOWN_HALL_INFINITE_2_TRANSFORM,
        ACTION_TOWN_HALL_INFINITE_3_TRANSFORM,
        ACTION_TOWN_HALL_MOVE_UPSTAIRS,
        ACTION_TOWN_HALL_FIRST_RIFT,
        ACTION_TOWN_HALL_MOVE_TO_CORRIDOR,
        ACTION_TOWN_HALL_SECOND_RIFT,
        ACTION_TOWN_HALL_MOVE_TO_ROOM,
        ACTION_TOWN_HALL_THIRD_RIFT,
        ACTION_TOWN_HALL_PAUSE,
        ACTION_TOWN_HALL_EPOCH_RIFT,
        ACTION_TOWN_HALL_PAUSE_2,
        ACTION_TOWN_HALL_TO_SECRET_PASSAGE,
        ACTION_TOWN_HALL_TALK_28,
        ACTION_TOWN_HALL_OPEN_SECRET_DOOR,
        ACTION_TOWN_HALL_PATH_SECRET_PASSAGE,
        ACTION_TOWN_HALL_REACHED_OUTSIDE,

        ACTION_GAUNTLET_START,
        ACTION_GAUNTLET_NEXT_WAYPOINT,
        ACTION_GAUNTLET_RETURNED_TO_LAST_POINT,
        ACTION_GAUNTLET_PAUSE,
        ACTION_GAUNTLET_RESUME,
        ACTION_GAUNTLET_END,

        ACTION_CRUSADERS_SQUARE_START,
        ACTION_CRUSADERS_SQUARE_TALK_36,
        ACTION_CRUSADERS_SQUARE_BEGIN_FIGHT,

        ACTION_OUTRO_START,
        ACTION_OUTRO_SAY_37,
        ACTION_OUTRO_SAY_38,
        ACTION_OUTRO_MOVE_AWAY,

        // INTRO
        // SP
        POINT_UTHER_SPAWN                       = 0,
        POINT_JAINA_SPAWN,
        POINT_KNIGHT_SPAWN_1,
        POINT_KNIGHT_SPAWN_2,
        POINT_KNIGHT_SPAWN_3,
        // Start
        POINT_ARTHAS_MOVE_0,
        POINT_JAINA_MOVE_0,
        // Hill
        POINT_ARTHAS_MOVE_1,
        POINT_JAINA_MOVE_1,
        POINT_UTHER_MOVE_1,
        // Knight leave
        POINT_KNIGHT_MOVE_1,
        POINT_KNIGHT_MOVE_2,
        POINT_KNIGHT_MOVE_3,
        // Jaina Leave
        POINT_JAINA_MOVE_2,
        // END OF INTRO

        // PURGE
        POINT_ARTHAS_MOVE_3,
        POINT_CITIZEN_MOVE_0,
        POINT_MALGANIS_SP,
        POINT_SOLDIER_MOVE_1,
        POINT_SOLDIER_MOVE_2,
        POINT_SOLDIER_MOVE_3,
        POINT_SOLDIER_MOVE_4,
        POINT_SOLDIER_MOVE_5,
        POINT_SOLDIER_MOVE_6,
        // END OF PURGE

        // TOWN HALL
        POINT_TOWN_HALL_INSIDE_0,
        POINT_TOWN_HALL_CITIZEN_1,
        POINT_TOWN_HALL_CITIZEN_2,
        POINT_TOWN_HALL_RESIDENT_1,
        POINT_TOWN_HALL_FIRST_RIFT,

        // OUTRO
        POINT_OUTRO,

        PATH_FIRST_RIFT                         = 3,
        PATH_SECOND_RIFT,
        PATH_THIRD_RIFT,
        PATH_TO_SECRET_PASSAGE,
        PATH_SECRET_PASSAGE,
        PATH_CRUSADER_SQUARE_ENTER,
        PATH_CRUSADER_SQUARE_LEAVE,

        ENTRY_HIGH_ELF_MAGE_PRIEST              = 27747,
        ENTRY_LORDAERON_FOOTMAN                 = 27745,

        ENTRY_INFINITE_HUNTER                   = 27743,
        ENTRY_INFINITE_AGENT                    = 27744,
        ENTRY_INFINITE_ADVERSARY                = 27742,

        SPELL_DUMMY_CRUSADER_STRIKE             = 50773,
        SPELL_COSMETIC_SHADOWSTEP               = 51908,
        SPELL_DUMMY_TRANSFORM                   = 33133,    // Blizz too lazy to make a new spell

        GOSSIP_MENU_PURGE                       = 9653,
        GOSSIP_MENU_TOWN_HALL_1                 = 9680,
        GOSSIP_MENU_TOWN_HALL_2                 = 9681,
        GOSSIP_MENU_GAUNTLET                    = 9696,

        GOSSIP_TEXT_PURGE                       = 13076,
        GOSSIP_TEXT_TOWN_HALL_1                 = 13125,
        GOSSIP_TEXT_TOWN_HALL_2                 = 13126,
        GOSSIP_TEXT_GAUNTLET                    = 13179,
        GOSSIP_TEXT_MALGANIS                    = 13287,

        SAY_50_PCT_HP                           = 39,
        SAY_20_PCT_HP                           = 40,
        SAY_DEATH                               = 41,

        SPELL_DEVOTION_AURA                        = 52442,
        SPELL_EXORCISM_N                           = 52445,
        SPELL_EXORCISM_H                           = 58822,
        SPELL_HOLY_LIGHT                           = 52444,

        EVENT_EXORCISM                          = 1,
        EVENT_HOLY_LIGHT
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                creature->AI()->DoAction(ACTION_PURGE_START);
                player->PlayerTalkClass->SendCloseGossip();
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_TOWN_HALL_2, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_TOWN_HALL_2, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                creature->AI()->DoAction(ACTION_TOWN_HALL_MOVE_INSIDE);
                player->PlayerTalkClass->SendCloseGossip();
                break;
            case GOSSIP_ACTION_INFO_DEF + 4:
                creature->AI()->DoAction(ACTION_GAUNTLET_START);
                player->PlayerTalkClass->SendCloseGossip();
                break;
            case GOSSIP_ACTION_INFO_DEF + 5:
                creature->AI()->DoAction(ACTION_CRUSADERS_SQUARE_START);
                player->PlayerTalkClass->SendCloseGossip();
                break;
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (!instance)
            return false;

        if (instance->GetData(DATA_GAUNTLET) == DONE)
        {
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, std::string("I'm ready to fight the dreadlord, sire."), GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXT_MALGANIS, creature->GetGUID());
            return true;
        }

        if (instance->GetData(DATA_TOWN_HALL) == DONE)
        {
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_GAUNTLET, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXT_GAUNTLET, creature->GetGUID());
            return true;
        }

        if (instance->GetData(DATA_PURGE) == DONE)
        {
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_TOWN_HALL_1, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXT_TOWN_HALL_1, creature->GetGUID());
            return true;
        }

        if (instance->GetData(DATA_INTRO) == DONE || instance->GetData(DATA_INTRO) == SPECIAL)
        {
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_PURGE, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            player->SEND_GOSSIP_MENU(GOSSIP_TEXT_PURGE, creature->GetGUID());
            return true;
        }

        return false;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()), nextAction(0), nextWaypoint(0)
        {
            Initialize();
        }

        void Initialize()
        {
            hpWarned1 = false;
            hpWarned2 = false;
        }

        void DelayAction(int32 action, uint32 delay)
        {
            me->m_Events.AddEvent(new DelayEventDoAction(me, action), me->m_Events.CalculateTime(delay), 0, DEFAULT_BASIC_EVENT_ID);
        }

        void CancelActions()
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                ////////////////////////////////////////////////////////////////////////////////////
                //                                     INTRO                                      //
                ////////////////////////////////////////////////////////////////////////////////////
                case ACTION_START_INTRO:
                case ACTION_INTRO_SUMMON_JAINA_UTHER:
                    for (uint8 i = 0; i < 3; i++)
                        if (Creature* knight = me->SummonCreature(NPC_KNIGHT, positions[POINT_KNIGHT_SPAWN_1 + i]))
                        {
                            knightGuids.push_back(knight->GetGUID());
                            knight->SetWalk(false);
                            knight->GetMotionMaster()->MoveSplinePath(1 + i, false, false, 6.5f);
                        }

                    if (Creature* jaina = me->SummonCreature(NPC_JAINA, positions[POINT_JAINA_SPAWN]))
                        jaina->GetMotionMaster()->MoveSplinePoint(positions[POINT_JAINA_MOVE_0], 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    if (Creature* uther = me->SummonCreature(NPC_UTHER, positions[POINT_UTHER_SPAWN]))
                    {
                        uther->SetWalk(false);
                        uther->GetMotionMaster()->MoveSplinePath(1, false, false, 7.2f);
                        DelayAction(ACTION_INTRO_ARTHAS_MOVE_0, uther->GetSplineDuration() > 5000 ? uther->GetSplineDuration() - 5000 : 8000);
                    }
                    break;
                // "Lord Uther.."
                case ACTION_INTRO_ARTHAS_MOVE_0:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 200.0f))
                        if (Creature* footman = uther->FindNearestCreature(27745, 100.0f))
                            footman->AI()->Talk(0);

                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_ARTHAS_MOVE_0], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                    DelayAction(ACTION_INTRO_ARTHAS_TALK_0, me->GetSplineDuration() + 2000);
                    break;
                // "Glad you could make it.."
                case ACTION_INTRO_ARTHAS_TALK_0:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        me->SetFacingToObject(uther);

                    Talk(0);
                    DelayAction(ACTION_INTRO_UTHER_TALK_0, 4000);
                    break;
                // "Watch your tongue.."
                case ACTION_INTRO_UTHER_TALK_0:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                    {
                        uther->SetFacingToObject(me);
                        uther->AI()->Talk(0);
                    }

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_1, 7000);
                    break;
                // "As if I can forget.."
                case ACTION_INTRO_ARTHAS_TALK_1:
                    Talk(1);
                    DelayAction(ACTION_INTRO_ALL_MOVE_1, 1000);
                    break;
                // To the top of the small hill
                case ACTION_INTRO_ALL_MOVE_1:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->GetMotionMaster()->MoveSplinePoint(positions[POINT_UTHER_MOVE_1], 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    if (Creature* jaina = me->FindNearestCreature(NPC_JAINA, 50.0f))
                        jaina->GetMotionMaster()->MoveSplinePoint(positions[POINT_JAINA_MOVE_1], 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_ARTHAS_MOVE_1], 0.0f, true, false, (Unit*)0, 0.0f, false, true);
                    DelayAction(ACTION_INTRO_ARTHAS_TALK_2, me->GetSplineDuration());
                    break;
                // "We're too late.."
                case ACTION_INTRO_ARTHAS_TALK_2:
                    me->SetFacingTo(0.172f);
                    Talk(2);
                    DelayAction(ACTION_INTRO_UTHER_TALK_1, 11000);
                    break;
                // "What?"
                case ACTION_INTRO_UTHER_TALK_1:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->AI()->Talk(1);

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_3, 4000);
                    break;
                // "The entire city must be purged.."
                case ACTION_INTRO_ARTHAS_TALK_3:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        me->SetFacingToObject(uther);

                    Talk(3);
                    DelayAction(ACTION_INTRO_UTHER_TALK_2, 4500);
                    break;
                // "How can you even consider that?"
                case ACTION_INTRO_UTHER_TALK_2:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->AI()->Talk(2);

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_4, 7000);
                    break;
                // "Damn it, Uther.."
                case ACTION_INTRO_ARTHAS_TALK_4:
                    Talk(4);
                    DelayAction(ACTION_INTRO_UTHER_TALK_3, 6000);
                    break;
                // "You're not my king.."
                case ACTION_INTRO_UTHER_TALK_3:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->AI()->Talk(3);

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_5, 6500);
                    break;
                // "Treason.."
                case ACTION_INTRO_ARTHAS_TALK_5:
                    Talk(5);
                    DelayAction(ACTION_INTRO_UTHER_TALK_4, 5500);
                    break;
                // "Out of your mind.."
                case ACTION_INTRO_UTHER_TALK_4:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->AI()->Talk(4);

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_6, 5000);
                    break;
                // "Suspend your paladins from service."
                case ACTION_INTRO_ARTHAS_TALK_6:
                    Talk(6);
                    DelayAction(ACTION_INTRO_JAINA_TALK_0, 11000);
                    break;
                // "Arthas? you can't just.."
                case ACTION_INTRO_JAINA_TALK_0:
                    if (Creature* jaina = me->FindNearestCreature(NPC_JAINA, 50.0f))
                        jaina->AI()->Talk(0);

                    DelayAction(ACTION_INTRO_ARTHAS_TALK_7, 3000);
                    break;
                // "It's done
                case ACTION_INTRO_ARTHAS_TALK_7:
                    Talk(7);
                    DelayAction(ACTION_INTRO_UTHER_TALK_5, 9000);
                    break;
                // "Terrible threshold.."
                case ACTION_INTRO_UTHER_TALK_5:
                {
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                        uther->AI()->Talk(5);

                    uint8 i = 0;
                    // Knights leave
                    for (auto& guid : knightGuids)
                        if (Creature* knight = ObjectAccessor::GetCreature(*me, guid))
                        {
                            knight->GetMotionMaster()->MoveSplinePoint((positions[POINT_KNIGHT_MOVE_1 + i]), 8.0f, false, false, (Unit*)0, 0.0f, false, true);
                            knight->DespawnOrUnsummon(knight->GetSplineDuration());
                            ++i;
                        }

                    DelayAction(ACTION_INTRO_UTHER_JAINA_MOVE, 5000);
                    break;
                }
                // "Jaina?"
                case ACTION_INTRO_UTHER_JAINA_MOVE:
                    if (Creature* uther = me->FindNearestCreature(NPC_UTHER, 50.0f))
                    {
                        uther->GetMotionMaster()->MoveSplinePath(2, false, true, 3.0f);
                        uther->DespawnOrUnsummon(uther->GetSplineDuration());
                    }

                    if (Creature* jaina = me->FindNearestCreature(NPC_JAINA, 50.0f))
                    {
                        jaina->GetMotionMaster()->MoveSplinePoint(positions[POINT_JAINA_MOVE_2], 3.0f, true, false, (Unit*)0, 0.0f, false, true);
                        DelayAction(ACTION_INTRO_JAINA_TALK_1, jaina->GetSplineDuration() + 1000);
                    }

                    me->m_Events.AddEvent(new DelayEventTalkTo(me, 8, ObjectGuid::Empty, false), me->m_Events.CalculateTime(1500));
                    break;
                // "I'm sorry, Arthas.."
                case ACTION_INTRO_JAINA_TALK_1:
                    if (Creature* jaina = me->FindNearestCreature(NPC_JAINA, 50.0f))
                    {
                        jaina->AI()->Talk(1);
                        jaina->GetMotionMaster()->MoveSplinePath(1, false, true);
                        jaina->DespawnOrUnsummon(jaina->GetSplineDuration());
                    }

                    DelayAction(ACTION_INTRO_ARTHAS_PATH_1, 5000);
                    break;
                case ACTION_INTRO_ARTHAS_PATH_1:
                    me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.0f, false, true, false, false, 3.1129f);
                    DelayAction(ACTION_INTRO_ARTHAS_TALK_9, me->GetSplineDuration() + 500);
                    break;
                // "Take position here.."
                case ACTION_INTRO_ARTHAS_TALK_9:
                    Talk(9);
                    DelayAction(ACTION_INTRO_ARTHAS_PATH_2, 10000);
                    break;
                // To the city gate
                case ACTION_INTRO_ARTHAS_PATH_2:
                    for (uint8 i = 0; i < 6; i++)
                        if (Creature* soldier = me->SummonCreature(i < 2 ? ENTRY_HIGH_ELF_MAGE_PRIEST : ENTRY_LORDAERON_FOOTMAN, ArmyAtGateSP[i]))
                            armyAtGateGuids.push_back(soldier->GetGUID());

                    me->SetWalk(false);
                    me->GetMotionMaster()->MoveSplinePath(2, false, false, 8.0f);
                    DelayAction(ACTION_INTRO_ARTHAS_TALK_10, me->GetSplineDuration());
                    break;
                // "Enter Stratholme.."
                case ACTION_INTRO_ARTHAS_TALK_10:
                    me->SetWalk(true);
                    me->SetFacingTo(3.134f);
                    instance->SetData(DATA_INTRO, DONE);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                case ACTION_SKIP_INTRO:
                    for (uint8 i = 0; i < 6; i++)
                        if (Creature* soldier = me->SummonCreature(i < 2 ? ENTRY_HIGH_ELF_MAGE_PRIEST : ENTRY_LORDAERON_FOOTMAN, ArmyAtGateSP[i]))
                            armyAtGateGuids.push_back(soldier->GetGUID());

                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                //  END OF INTRO
                ////////////////////////////////////////////////////////////////////////////////////
                //                                   THE PURGE                                    //
                ////////////////////////////////////////////////////////////////////////////////////
                case ACTION_PURGE_START:
                    Talk(10);
                    instance->SetData(DATA_PURGE, IN_PROGRESS);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    DelayAction(ACTION_PURGE_MOVE_0, 12000);
                    break;
                case ACTION_PURGE_MOVE_0:
                {
                    uint8 i = 0;
                    for (auto& guid : armyAtGateGuids)
                        if (Creature* soldier = ObjectAccessor::GetCreature(*me, guid))
                        {
                            soldier->SetWalk(true);
                            soldier->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            soldier->GetMotionMaster()->MoveSplinePath(i < 2 ? i + 1 : i - 1, false, true);
                            ++i;
                        }

                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_ARTHAS_MOVE_3], 0.0f, true, false, (Unit*)0, 0.0f, false, true);
                    DelayAction(ACTION_PURGE_CITIZEN_MOVE_TO_ARTHAS, me->GetSplineDuration());
                    break;
                }
                // "Prince Arthas.."
                case ACTION_PURGE_CITIZEN_MOVE_TO_ARTHAS:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 50.0f))
                    {
                        citizen->GetMotionMaster()->MoveSplinePoint(positions[POINT_CITIZEN_MOVE_0], 0.0f, true, false, (Unit*)0, 0.0f, false, true);
                        citizen->AI()->Talk(0);
                        me->SetFacingToObject(citizen);
                    }

                    if (Creature* resident = me->FindNearestCreature(NPC_STRATHOLME_RESIDENT, 50.0f))
                        resident->SetFacingToObject(me);

                    DelayAction(ACTION_PURGE_ARTHAS_MOVE_TO_CITIZEN, 6000);
                    break;
                // "Clean Death.."
                case ACTION_PURGE_ARTHAS_MOVE_TO_CITIZEN:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 50.0f))
                        me->GetMotionMaster()->MoveSplinePoint(citizen->GetNearPosition(2.5f, citizen->GetRelativeAngle(me)), 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    Talk(11);
                    DelayAction(ACTION_PURGE_KILL_CITIZEN, me->GetSplineDuration());
                    break;
                // "What? This can't be!"
                case ACTION_PURGE_KILL_CITIZEN:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 50.0f))
                    {
                        DoCast(citizen, SPELL_DUMMY_CRUSADER_STRIKE);
                        citizen->AI()->Talk(1);
                        me->Kill(citizen);
                    }

                    DelayAction(ACTION_PURGE_ARTHAS_MOVE_TO_RESIDENT, 2000);
                    break;
                case ACTION_PURGE_ARTHAS_MOVE_TO_RESIDENT:
                    if (Creature* resident = me->FindNearestCreature(NPC_STRATHOLME_RESIDENT, 50.0f))
                        me->GetMotionMaster()->MoveSplinePoint(resident->GetNearPosition(2.5f, me->GetRelativeAngle(resident)), 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    DelayAction(ACTION_PURGE_KILL_RESIDENT, me->GetSplineDuration());
                    break;
                // "Oh, no.."
                case ACTION_PURGE_KILL_RESIDENT:
                    if (Creature* resident = me->FindNearestCreature(NPC_STRATHOLME_RESIDENT, 50.0f))
                    {
                        DoCast(resident, SPELL_DUMMY_CRUSADER_STRIKE);
                        resident->AI()->Talk(0);
                        me->Kill(resident);
                    }

                    DelayAction(ACTION_PURGE_ARTHAS_TALK_12, 4000);
                    break;
                // "This was just the beginning."
                case ACTION_PURGE_ARTHAS_TALK_12:
                    me->SetFacingTo(2.432f);
                    Talk(12);
                    DelayAction(ACTION_PURGE_SUMMON_MALGANIS, 4000);
                    break;
                // "Young prince.."
                case ACTION_PURGE_SUMMON_MALGANIS:
                    if (Creature* malganis = me->SummonCreature(NPC_MAL_GANIS, positions[POINT_MALGANIS_SP]))
                    {
                        if (Creature* stalker = me->FindNearestCreature(NPC_INVIS_TARGET, 100.0f))
                            stalker->CastSpell(stalker, SPELL_COSMETIC_SHADOWSTEP, false);

                        malganis->CastSpell(malganis, SPELL_COSMETIC_SHADOWSTEP, false);
                        malganis->AI()->Talk(0);
                        malganis->SetReactState(REACT_PASSIVE);

                        std::list<Creature*> civilians;
                        malganis->GetCreatureListWithEntryInGrid(civilians, NPC_STRATHOLME_CITIZEN, 50.0f);
                        malganis->GetCreatureListWithEntryInGrid(civilians, NPC_STRATHOLME_RESIDENT, 50.0f);

                        if (!civilians.empty())
                            for (auto& civilian : civilians)
                            {
                                if (civilian->isDead())
                                    continue;

                                civilian->GetMotionMaster()->MoveSplinePoint(civilian->GetRandomNearPosition(5.0f), 0.0f, false);
                                civilian->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
                            }

                        me->SetFacingToObject(malganis);
                    }

                    me->SetHomePosition(me->GetPosition());
                    DelayAction(ACTION_PURGE_TURN_ZOMBIES, 12000);
                    break;
                case ACTION_PURGE_TURN_ZOMBIES:
                    if (Creature* malganis = me->FindNearestCreature(NPC_MAL_GANIS, 100.0f))
                    {
                        std::list<Creature*> civilians;
                        malganis->GetCreatureListWithEntryInGrid(civilians, NPC_STRATHOLME_CITIZEN, 50.0f);
                        malganis->GetCreatureListWithEntryInGrid(civilians, NPC_STRATHOLME_RESIDENT, 50.0f);

                        if (!civilians.empty())
                            for (auto& civilian : civilians)
                            {
                                if (civilian->isDead())
                                    continue;

                                civilian->SummonCreature(NPC_ZOMBIE, civilian->GetPosition());
                                civilian->DespawnOrUnsummon();
                            }
                    }

                    instance->DoAction(ACTION_TURN_ZOMBIES);
                    DelayAction(ACTION_PURGE_MALGANIS_TALK_1, 2000);
                    break;
                // "Your people are now mine.."
                case ACTION_PURGE_MALGANIS_TALK_1:
                    if (Creature* malganis = me->FindNearestCreature(NPC_MAL_GANIS, 100.0f))
                        malganis->AI()->Talk(1);

                    DelayAction(ACTION_PURGE_MALGANIS_DISAPPEAR, 17000);
                    break;
                // "I won't allow it.."
                case ACTION_PURGE_MALGANIS_DISAPPEAR:
                    if (Creature* stalker = me->FindNearestCreature(NPC_INVIS_TARGET, 100.0f))
                        stalker->CastSpell(stalker, SPELL_COSMETIC_SHADOWSTEP, false);

                    if (Creature* malganis = me->FindNearestCreature(NPC_MAL_GANIS, 100.0f))
                    {
                        malganis->CastSpell(malganis, SPELL_COSMETIC_SHADOWSTEP, false);
                        malganis->DespawnOrUnsummon(500);
                    }

                    Talk(13);
                    DelayAction(ACTION_PURGE_SOLDIERS_ADVANCE, 5000);
                    break;
                case ACTION_PURGE_SOLDIERS_ADVANCE:
                {
                    uint8 i = 0;
                    for (auto& guid : armyAtGateGuids)
                        if (Creature* soldier = ObjectAccessor::GetCreature(*me, guid))
                        {
                            soldier->SetHomePosition(positions[POINT_SOLDIER_MOVE_1 + i]);
                            soldier->GetMotionMaster()->MoveSplinePoint(positions[POINT_SOLDIER_MOVE_1 + i], 0.0f, true, false, (Unit*)0, 0.0f, false, true);
                            ++i;
                        }

                    DelayAction(ACTION_PURGE_ARTHAS_TALK_14, 5000);
                    break;
                }
                // "Scourge minions.."
                case ACTION_PURGE_ARTHAS_TALK_14:
                    for (auto& guid : armyAtGateGuids)
                        if (Creature* soldier = ObjectAccessor::GetCreature(*me, guid))
                            soldier->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                    me->SetFacingTo(1.164f);
                    Talk(14);
                    instance->DoAction(ACTION_START_WAVES);
                    break;
                //  END OF PURGE
                ////////////////////////////////////////////////////////////////////////////////////
                //                                   TOWN HALL                                    //
                ////////////////////////////////////////////////////////////////////////////////////
                case ACTION_START_TOWN_HALL:
                    for (uint8 i = 0; i < 3; i++)
                        if (Creature* citizen = me->SummonCreature(i == 2 ? NPC_STRATHOLME_RESIDENT : NPC_STRATHOLME_CITIZEN, positions[POINT_TOWN_HALL_CITIZEN_1 + i]))
                        {
                            disguisedCitizens.push_back(citizen->GetGUID());
                            citizen->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
                        }

                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->SetHomePosition(me->GetPosition());
                    break;
                // "Follow me.."
                case ACTION_TOWN_HALL_MOVE_INSIDE:
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Talk(16);
                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_TOWN_HALL_INSIDE_0], 0.0f, false, false, nullptr, 0.0f, false, true);
                    DelayAction(ACTION_TOWN_HALL_CITIZEN_LOOK_AT_ARTHAS, me->GetSplineDuration() + 1000);
                    break;
                case ACTION_TOWN_HALL_CITIZEN_LOOK_AT_ARTHAS:
                    for (auto& guid : disguisedCitizens)
                        if (Creature* citizen = ObjectAccessor::GetCreature(*me, guid))
                            citizen->SetFacingToObject(me);

                    DelayAction(ACTION_TOWN_HALL_CITIZEN_TALK, 2000);
                    break;
                // "Prince Arthas.."
                case ACTION_TOWN_HALL_CITIZEN_TALK:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 20.0f))
                    {
                        me->SetFacingToObject(citizen);
                        citizen->AI()->Talk(2);
                    }

                    DelayAction(ACTION_TOWN_HALL_ARTHAS_MOVE_TO_CITIZEN, 5000);
                    break;
                // "Get to you before the plague.."
                case ACTION_TOWN_HALL_ARTHAS_MOVE_TO_CITIZEN:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 20.0f))
                        me->GetMotionMaster()->MoveSplinePoint(citizen->GetNearPosition(2.5f, citizen->GetRelativeAngle(me)), 0.0f, true, false, (Unit*)0, 0.0f, false, true);

                    Talk(17);
                    DelayAction(ACTION_TOWN_HALL_ARTHAS_HIT_CITIZEN, me->GetSplineDuration());
                    break;
                case ACTION_TOWN_HALL_ARTHAS_HIT_CITIZEN:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 20.0f))
                        DoCast(citizen, SPELL_DUMMY_CRUSADER_STRIKE);

                    DelayAction(ACTION_TOWN_HALL_CITIZEN_LAUGH, 2000);
                    break;
                // "What is this sorcery?"
                case ACTION_TOWN_HALL_CITIZEN_LAUGH:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 20.0f))
                        citizen->HandleEmoteCommand(EMOTE_ONESHOT_LAUGH);

                    Talk(18);
                    DelayAction(ACTION_TOWN_HALL_CITIZEN_TALK_2, 5000);
                    break;
                case ACTION_TOWN_HALL_CITIZEN_TALK_2:
                    if (Creature* citizen = me->FindNearestCreature(NPC_STRATHOLME_CITIZEN, 20.0f))
                        citizen->AI()->Talk(3);

                    DelayAction(ACTION_TOWN_HALL_INFINITE_1_TRANSFORM, 6000);
                    break;
                case ACTION_TOWN_HALL_CITIZEN_CAST_DUMMY:
                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[1]))
                        citizen->CastSpell(citizen, SPELL_DUMMY_TRANSFORM);

                    DelayAction(ACTION_TOWN_HALL_INFINITE_1_TRANSFORM, 1500);
                    break;
                case ACTION_TOWN_HALL_INFINITE_1_TRANSFORM:
                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[1]))
                        citizen->UpdateEntry(ENTRY_INFINITE_HUNTER);

                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[2]))
                        citizen->CastSpell(citizen, SPELL_DUMMY_TRANSFORM);

                    DelayAction(ACTION_TOWN_HALL_INFINITE_2_TRANSFORM, 1500);
                    break;
                case ACTION_TOWN_HALL_INFINITE_2_TRANSFORM:
                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[2]))
                        citizen->UpdateEntry(ENTRY_INFINITE_AGENT);

                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[0]))
                        citizen->CastSpell(citizen, SPELL_DUMMY_TRANSFORM);

                    DelayAction(ACTION_TOWN_HALL_INFINITE_3_TRANSFORM, 2000);
                    break;
                case ACTION_TOWN_HALL_INFINITE_3_TRANSFORM:
                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[0]))
                    {
                        citizen->UpdateEntry(ENTRY_INFINITE_ADVERSARY);
                        citizen->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                        AttackStart(citizen);
                    }

                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[2]))
                        citizen->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);

                    if (Creature* citizen = ObjectAccessor::GetCreature(*me, disguisedCitizens[1]))
                        citizen->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);

                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    DoZoneInCombat();
                    nextAction = ACTION_TOWN_HALL_MOVE_UPSTAIRS;
                    break;
                case ACTION_TOWN_HALL_MOVE_UPSTAIRS:
                    Talk(19);
                    me->GetMotionMaster()->MoveSplinePath(PATH_FIRST_RIFT);
                    DelayAction(ACTION_TOWN_HALL_FIRST_RIFT, me->GetSplineDuration());
                    break;
                case ACTION_TOWN_HALL_FIRST_RIFT:
                    Talk(20);
                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_TOWN_HALL_FIRST_RIFT]);
                    instance->DoAction(ACTION_NEXT_RIFT);
                    nextAction = ACTION_TOWN_HALL_MOVE_TO_CORRIDOR;
                    break;
                // "Let's move on."
                case ACTION_TOWN_HALL_MOVE_TO_CORRIDOR:
                    Talk(21);
                    me->GetMotionMaster()->MoveSplinePath(PATH_SECOND_RIFT);
                    DelayAction(ACTION_TOWN_HALL_SECOND_RIFT, me->GetSplineDuration());
                    break;
                // "Watch your backs.."
                case ACTION_TOWN_HALL_SECOND_RIFT:
                    Talk(22);
                    instance->DoAction(ACTION_NEXT_RIFT);
                    nextAction = ACTION_TOWN_HALL_MOVE_TO_ROOM;
                    break;
                // "One less obstacle to deal with"
                case ACTION_TOWN_HALL_MOVE_TO_ROOM:
                    Talk(23);
                    me->GetMotionMaster()->MoveSplinePath(PATH_THIRD_RIFT);
                    DelayAction(ACTION_TOWN_HALL_THIRD_RIFT, me->GetSplineDuration());
                    break;
                // "Mal'Ganis is not making this easy"
                case ACTION_TOWN_HALL_THIRD_RIFT:
                    Talk(24);
                    instance->DoAction(ACTION_NEXT_RIFT);
                    nextAction = ACTION_TOWN_HALL_PAUSE;
                    break;
                // "They're very persistent."
                case ACTION_TOWN_HALL_PAUSE:
                    Talk(25);
                    DelayAction(ACTION_TOWN_HALL_EPOCH_RIFT, 8000);
                    break;
                // "What else can he put in my way.."
                case ACTION_TOWN_HALL_EPOCH_RIFT:
                    Talk(26);
                    instance->DoAction(ACTION_NEXT_RIFT);
                    nextAction = ACTION_TOWN_HALL_PAUSE_2;
                    break;
                // "I do what I must.."
                case ACTION_TOWN_HALL_PAUSE_2:
                    Talk(27);
                    DelayAction(ACTION_TOWN_HALL_TO_SECRET_PASSAGE, 10000);
                    break;
                // "The quickest path.."
                case ACTION_TOWN_HALL_TO_SECRET_PASSAGE:
                    Talk(28);
                    me->GetMotionMaster()->MoveSplinePath(PATH_TO_SECRET_PASSAGE);
                    DelayAction(ACTION_TOWN_HALL_TALK_28, me->GetSplineDuration());
                    break;
                // "This will only take a moment.."
                case ACTION_TOWN_HALL_TALK_28:
                    Talk(29);
                    me->SetFacingTo(0.207f);
                    DelayAction(ACTION_TOWN_HALL_OPEN_SECRET_DOOR, 2000);
                    break;
                case ACTION_TOWN_HALL_OPEN_SECRET_DOOR:
                    instance->HandleGameObject(instance->GetGuidData(DATA_SHKAF_GATE), true);
                    DelayAction(ACTION_TOWN_HALL_PATH_SECRET_PASSAGE, 2000);
                    break;
                // "I'm relieved the secret passage still works.."
                case ACTION_TOWN_HALL_PATH_SECRET_PASSAGE:
                    Talk(30);
                    me->GetMotionMaster()->MoveSplinePath(PATH_SECRET_PASSAGE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    DelayAction(ACTION_TOWN_HALL_REACHED_OUTSIDE, me->GetSplineDuration());
                    break;
                case ACTION_TOWN_HALL_REACHED_OUTSIDE:
                    me->SetFacingTo(2.672f);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                //  END OF TOWN HALL
                ////////////////////////////////////////////////////////////////////////////////////
                //                                THE GAUNTLET                                    //
                ////////////////////////////////////////////////////////////////////////////////////
                // "Let's move quickly.."
                case ACTION_GAUNTLET_START:
                    nextWaypoint = 0;
                    nextAction = 0;
                    Talk(31);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    me->GetMotionMaster()->MoveSplinePoint(GauntletWaypoints[nextWaypoint], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                    instance->SetData(DATA_GAUNTLET, IN_PROGRESS);
                    DelayAction(ACTION_GAUNTLET_NEXT_WAYPOINT, me->GetSplineDuration());
                    break;
                case ACTION_GAUNTLET_NEXT_WAYPOINT:
                    ++nextWaypoint;
                case ACTION_GAUNTLET_RETURNED_TO_LAST_POINT:
                    me->GetMotionMaster()->MoveSplinePoint(GauntletWaypoints[nextWaypoint], 0.0f, false, false, (Unit*)0, 0.0f, false, true);

                    switch (nextWaypoint)
                    {
                        default:
                            DelayAction(ACTION_GAUNTLET_NEXT_WAYPOINT, me->GetSplineDuration());
                            break;
                        case 5:
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            DelayAction(ACTION_GAUNTLET_PAUSE, me->GetSplineDuration());
                            break;
                        case 11:
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            DelayAction(ACTION_GAUNTLET_END, me->GetSplineDuration());
                            break;
                    }
                    break;
                // "Take a breather.."
                case ACTION_GAUNTLET_PAUSE:
                    Talk(32);
                    DelayAction(ACTION_GAUNTLET_RESUME, 20000);
                    break;
                // "Enough.."
                case ACTION_GAUNTLET_RESUME:
                    Talk(33);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    DoAction(ACTION_GAUNTLET_NEXT_WAYPOINT);
                    break;
                case ACTION_GAUNTLET_END:
                    Talk(34);
                    instance->SetData(DATA_GAUNTLET, DONE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                //  END OF THE GAUNTLET
                ////////////////////////////////////////////////////////////////////////////////////
                //                              CRUSADER'S SQUARE                                 //
                ////////////////////////////////////////////////////////////////////////////////////
                // "Justice will be done.."
                case ACTION_CRUSADERS_SQUARE_START:
                    instance->DoAction(ACTION_SPAWN_MALGANIS);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Talk(35);
                    me->GetMotionMaster()->MoveSplinePath(PATH_CRUSADER_SQUARE_ENTER);
                    DelayAction(ACTION_CRUSADERS_SQUARE_TALK_36, me->GetSplineDuration() + 1000);
                    break;
                // "Just you and me.."
                case ACTION_CRUSADERS_SQUARE_TALK_36:
                    Talk(36);
                    DelayAction(ACTION_CRUSADERS_SQUARE_BEGIN_FIGHT, 5000);
                    break;
                case ACTION_CRUSADERS_SQUARE_BEGIN_FIGHT:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    if (Creature* malganis = me->FindNearestCreature(NPC_MAL_GANIS, 50.0f))
                    {
                        malganis->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
                        malganis->GetMotionMaster()->MoveSplinePoint(me->GetPosition(), 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                    }
                    break;
                //  END OF CRUSADER'S SQUARE
                ////////////////////////////////////////////////////////////////////////////////////
                //                                  THE OUTRO                                     //
                ////////////////////////////////////////////////////////////////////////////////////
                case ACTION_ARTHAS_START_OUTRO:
                case ACTION_OUTRO_START:
                    me->GetMotionMaster()->MoveSplinePoint(positions[POINT_OUTRO], 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                    DelayAction(ACTION_OUTRO_SAY_37, me->GetSplineDuration());
                    break;
                // "Do You hear me.."
                case ACTION_OUTRO_SAY_37:
                    Talk(37);
                    DelayAction(ACTION_OUTRO_SAY_38, 10000);
                    break;
                // "You did well today.."
                case ACTION_OUTRO_SAY_38:
                    if (Creature* malganis = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_MAL_GANIS)))
                        me->Kill(malganis);

                    me->SetFacingTo(5.309f);
                    Talk(38);
                    DelayAction(ACTION_OUTRO_MOVE_AWAY, 10000);
                    break;
                case ACTION_OUTRO_MOVE_AWAY:
                    me->GetMotionMaster()->MoveSplinePath(PATH_CRUSADER_SQUARE_LEAVE, false, true);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                    break;
                //  END OF THE OUTRO
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            if (nextAction)
                DoZoneInCombat();

            CancelActions();
            me->SetHomePosition(me->GetPosition());
            events.ScheduleEvent(EVENT_EXORCISM, 3000);
            events.ScheduleEvent(EVENT_HOLY_LIGHT, 15000);
        }

        void Reset() override
        {
            Initialize();
            events.Reset();
        }

        void JustReachedHome() override
        {
            if (nextAction)
                DelayAction(nextAction, 2000);
            else if (instance->GetData(DATA_GAUNTLET) == IN_PROGRESS)
                DelayAction(ACTION_GAUNTLET_RETURNED_TO_LAST_POINT, 2000);
        }

        void JustDied(Unit* /*who*/) override
        {
            Talk(SAY_DEATH);
            events.Reset();
            CancelActions();
            nextAction = 0;
            me->DespawnOrUnsummon(15000);
            instance->DoAction(ACTION_RESPAWN_ARTHAS);

            if (!disguisedCitizens.empty())
                DespawnCreatureContainer(disguisedCitizens);

            if (!knightGuids.empty())
                DespawnCreatureContainer(knightGuids);

            if (!disguisedCitizens.empty())
                DespawnCreatureContainer(disguisedCitizens);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!hpWarned1 && me->HealthBelowPctDamaged(50, damage))
            {
                Talk(SAY_50_PCT_HP);
                hpWarned1 = true;
            }

            if (!hpWarned2 && me->HealthBelowPctDamaged(20, damage))
            {
                Talk(SAY_20_PCT_HP);
                hpWarned2 = true;
            }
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
                    case EVENT_EXORCISM:
                        DoCast(SelectTarget(SELECT_TARGET_RANDOM), IsHeroic() ? SPELL_EXORCISM_N : SPELL_EXORCISM_H);
                        events.ScheduleEvent(EVENT_EXORCISM, 7000);
                        break;
                    case EVENT_HOLY_LIGHT:
                        DoCast(DoSelectLowestHpFriendly(40.0f), SPELL_HOLY_LIGHT);
                        events.ScheduleEvent(EVENT_HOLY_LIGHT, 15000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        InstanceScript* instance;
        GuidVector knightGuids;
        GuidVector armyAtGateGuids;
        GuidVector disguisedCitizens;
        uint32 nextAction;
        uint8 nextWaypoint;
        EventMap events;
        bool hpWarned1;
        bool hpWarned2;
    };
};

class npc_chromie_stratholme_start : public CreatureScript
{
public:
    npc_chromie_stratholme_start() : CreatureScript("npc_chromie_stratholme_start") { }

    enum
    {
        // If you just entered
        NPC_TEXT_WELCOME                    = 12939,
        NPC_TEXT_INFINITE_DRAGONFLIGHT      = 12949,
        NPC_TEXT_ARTHAS_GAVE_THE_ORDER      = 12950,
        NPC_TEXT_INIFINITES_ATTEMPTING      = 12952,

        GOSSIP_MENU_WELCOME                 = 9586,
        GOSSIP_MENU_DECISION                = 9594,
        GOSSIP_MENU_HOW_INTERFERE           = 9595,

        // If you have finished the quest before
        NPC_TEXT_GO_FIND                    = 13471,
        NPC_TEXT_SEEN_YOU_BEFORE            = 15704,

        GOSSIP_MENU_BOTH_KNOW               = 9586,
        GOSSIP_MENU_YES_PLEASE              = 9586,

        // If the intro is skipped
        NPC_TEXT_TELEPORT_YOU_BACK          = 13470,

        // If you've already cleared the first part of this run
        NPC_TEXT_WHAT_ARE_YOU_DOING_HERE    = 13472,

        ITEM_ARCANE_DISRUPTOR               = 37888,

        SPELL_TELEPORT                      = 53436
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (!instance)
            return true;

        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        // If the intro has been skipped
        if (instance->GetData(DATA_INTRO) == SPECIAL)
        {
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_YES_PLEASE, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 5);
            player->SEND_GOSSIP_MENU(NPC_TEXT_TELEPORT_YOU_BACK, creature->GetGUID());
            return true;
        }

        // If you have finished the crate part
        if (instance->GetData(DATA_CRATE_COUNT) == 5)
        {
            player->SEND_GOSSIP_MENU(NPC_TEXT_WHAT_ARE_YOU_DOING_HERE, creature->GetGUID());
            return true;
        }

        // If you haven't, but have an Arcane Disruptor
        if (player->HasItemCount(ITEM_ARCANE_DISRUPTOR))
        {
            player->SEND_GOSSIP_MENU(NPC_TEXT_GO_FIND, creature->GetGUID());
            return true;
        }

        player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_WELCOME, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

        // Option to skip the intro
        if (player->GetQuestStatus(13149) == QUEST_STATUS_REWARDED)
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_BOTH_KNOW, 2, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);

        player->SEND_GOSSIP_MENU(NPC_TEXT_WELCOME, creature->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_DECISION, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(NPC_TEXT_INFINITE_DRAGONFLIGHT, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_HOW_INTERFERE, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(NPC_TEXT_ARTHAS_GAVE_THE_ORDER, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->SEND_GOSSIP_MENU(NPC_TEXT_INIFINITES_ATTEMPTING, creature->GetGUID());
                player->AddItem(ITEM_ARCANE_DISRUPTOR, 1);
                if (InstanceScript* instance = player->GetInstanceScript())
                    instance->DoUpdateWorldState(WORLDSTATE_SHOW_CRATES, 1);
                break;
            case GOSSIP_ACTION_INFO_DEF + 3:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_YES_PLEASE, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 4);
                player->SEND_GOSSIP_MENU(NPC_TEXT_SEEN_YOU_BEFORE, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 4:
                if (InstanceScript* instance = player->GetInstanceScript())
                    instance->DoAction(ACTION_SKIP_INTRO);

            case GOSSIP_ACTION_INFO_DEF + 5:
                player->CastSpell(player, SPELL_TELEPORT, true);
                break;
        }

        return true;
    }
};

class npc_chromie_stratholme_intro : public CreatureScript
{
public:
    npc_chromie_stratholme_intro() : CreatureScript("npc_chromie_stratholme_intro") { }

    enum
    {
        NPC_TEXT_ARTHAS_NOW_KNOWS       = 12992,
        NPC_TEXT_I_DONT_KNOW            = 12993,
        NPC_TEXT_HELP_ARTHAS            = 12994,
        NPC_TEXT_GOOD_LUCK              = 12995,

        NPC_TEXT_STICKING_CLOSE         = 13353,

        GOSSIP_MENU_WHAT_DO_YOU_THINK   = 9610,
        GOSSIP_MENU_DO_WHAT             = 9611,
        GOSSIP_MENU_VERY_WELL           = 9612
    };

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        InstanceScript* instance = player->GetInstanceScript();

        if (!instance)
            return true;

        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        if (instance->GetData(DATA_INTRO) == NOT_STARTED)
        {
            player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_WHAT_DO_YOU_THINK, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);
            player->SEND_GOSSIP_MENU(NPC_TEXT_ARTHAS_NOW_KNOWS, creature->GetGUID());
            return true;
        }

        player->SEND_GOSSIP_MENU(NPC_TEXT_STICKING_CLOSE, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_DO_WHAT, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(NPC_TEXT_I_DONT_KNOW, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->ADD_GOSSIP_ITEM_DB(GOSSIP_MENU_VERY_WELL, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(NPC_TEXT_HELP_ARTHAS, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                if (InstanceScript* instance = player->GetInstanceScript())
                {
                    if (instance->GetData(DATA_INTRO) < IN_PROGRESS)
                        instance->DoAction(ACTION_START_INTRO);
                    else
                        player->PlayerTalkClass->SendCloseGossip();
                }

                player->SEND_GOSSIP_MENU(NPC_TEXT_GOOD_LUCK, creature->GetGUID());
                break;
        }

        return true;
    }
};

class npc_crate_helper : public CreatureScript
{
public:
    npc_crate_helper() : CreatureScript("npc_create_helper_cot") { }

    struct npc_crate_helperAI : public NullCreatureAI
    {
        npc_crate_helperAI(Creature* creature) : NullCreatureAI(creature), marked(false) { }

        enum
        {
            SPELL_ARCANE_DISRUPTION     = 49590
        };

        void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_ARCANE_DISRUPTION && !marked)
            {
                marked = true;

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->DoAction(ACTION_REVEAL_CRATE);

                if (GameObject* crate = me->FindNearestGameObject(GO_SUSPICIOUS_CRATE, 5.0f))
                {
                    crate->SummonGameObject(GO_PLAGUED_CRATE, crate->GetPositionX(), crate->GetPositionY(), crate->GetPositionZ(), crate->GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, DAY);
                    crate->Delete();
                }
            }
        }

    private:
        bool marked;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_crate_helperAI(creature);
    }
};

void AddSC_culling_of_stratholme()
{
    new npc_arthas_stratholme();
    new npc_chromie_stratholme_start();
    new npc_chromie_stratholme_intro();
    new npc_crate_helper();
}
