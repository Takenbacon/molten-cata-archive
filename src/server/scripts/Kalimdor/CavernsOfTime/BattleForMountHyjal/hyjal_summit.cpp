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

#include "ScriptedSmoothEscortAI.h"
#include "ScriptMgr.h"
#include "hyjal_summit.h"
#include "CellVisitors.hpp"

enum
{
    ACTION_PREPARE_TO_RETREAT_SPECIAL   = -1,
    ACTION_PREPARE_TO_RETREAT           = -2,
    ACTION_RETREAT                      = -3,
    ACTION_CALL_SOLDIERS                = -4,
    ACTION_MASS_TELEPORT                = -5,
    ACTION_MASS_TELEPORT_DONE           = -6,
    ACTION_START_EVENT                  = -7,
};

const Position JainaHordeCampSP = { 5497.01f, -2719.03f, 1483.08f, 2.90426f };

#define GOSSIP_ITEM_BEGIN_ALLY      "My companions and I are with you, Lady Proudmoore."
#define GOSSIP_ITEM_ANETHERON       "We are ready for whatever Archimonde might send our way, Lady Proudmoore."

#define GOSSIP_ITEM_BEGIN_HORDE     "I am with you, Thrall."
#define GOSSIP_ITEM_AZGALOR         "We have nothing to fear."

#define GOSSIP_ITEM_RETREAT         "We can't keep this up. Let's retreat!"

#define GOSSIP_ITEM_TYRANDE         "Aid us in defending Nordrassil"
#define ITEM_TEAR_OF_GODDESS        24494

struct DefendersLeaderAI : public ScriptedAI
{
    DefendersLeaderAI(Creature* creature) : ScriptedAI(creature)
    {
        instance = creature->GetInstanceScript();
    }

    enum
    {
        ATTACKED            = 1, // Used when attacked and set in combat
        INCOMING            = 2, // Used to warn the raid that another wave phase is coming
        RALLY               = 3, // Used to rally the raid and warn that the next wave has been summoned
        FAILURE             = 4, // Used when raid has failed (unsure where to place)
        SUCCESS             = 5, // Used when the raid has sucessfully defeated a wave phase
        DEATH               = 6, // Used on death
        RETREAT             = 7,

        ACTION_RANDOM_YELL  = 1,
    };

    EventMap events;
    InstanceScript* instance;

    void InitializeAI()
    {
        ASSERT(instance);
        Reset();
        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN_DEFENDERS), me->m_Events.CalculateTime(1000));
    }

    void Reset()
    {
        events.Reset();
    }

    void JustDied(Unit* /*killer*/)
    {
        Talk(DEATH);
        events.Reset();
        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
        instance->DoAction(ACTION_DEFENDERS_LEADER_DIED);
        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESPAWN_DEFENDERS), me->m_Events.CalculateTime(5000));
    }

    void GetAllFriendlyCreaturesInGrid(std::list<Creature*> & creatures, bool alive = true)
    {
        CellCoord pair(Trinity::ComputeCellCoord(me->GetPositionX(), me->GetPositionY()));
        Cell cell(pair);
        cell.SetNoCreate();

        Trinity::AllFriendlyCreaturesInGrid creature_check(me, alive);
        Trinity::CreatureListSearcher<Trinity::AllFriendlyCreaturesInGrid> creature_searcher(me, creatures, creature_check);

        Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(creature_searcher), *(me->GetMap()), *me, 250.f);
    }

    void RespawnAllDefenders()
    {
        std::list<Creature*> creatures;
        GetAllFriendlyCreaturesInGrid(creatures, false);

        for (auto creature : creatures)
        {
            creature->Respawn();
            creature->NearTeleportTo(creature->GetHomePosition());
        }
    }
};

class npc_hyjal_summit_jaina_proudmoore : public CreatureScript
{
    public:
        npc_hyjal_summit_jaina_proudmoore() : CreatureScript("npc_hyjal_summit_jaina_proudmoore") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (creature->IsAIEnabled())
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    switch (action)
                    {
                        case GOSSIP_ACTION_INFO_DEF + 1:
                            {
                                if (instance->GetData(TYPE_RAGE_WINTERCHILL_EVENT) == NOT_STARTED)
                                {
                                    instance->SetData(TYPE_RAGE_WINTERCHILL_EVENT, IN_PROGRESS);
                                    creature->GetAI()->DoAction(ACTION_START_EVENT);
                                }
                            }
                            break;
                        case GOSSIP_ACTION_INFO_DEF + 2:
                            {
                                if (instance->GetData(TYPE_ANETHERON_EVENT) == NOT_STARTED)
                                {
                                    instance->SetData(TYPE_ANETHERON_EVENT, IN_PROGRESS);
                                    creature->GetAI()->DoAction(ACTION_START_EVENT);
                                }
                            }
                            break;
                        case GOSSIP_ACTION_INFO_DEF + 3:
                            creature->GetAI()->DoAction(ACTION_PREPARE_TO_RETREAT);
                            creature->GetAI()->DoAction(ACTION_RETREAT);
                            break;
                    }
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetData(TYPE_RAGE_WINTERCHILL_EVENT) == NOT_STARTED)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_BEGIN_ALLY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                else if (instance->GetData(TYPE_RAGE_WINTERCHILL_EVENT) == DONE  && instance->GetData(TYPE_ANETHERON_EVENT) == NOT_STARTED)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_ANETHERON, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                else if (instance->GetData(TYPE_ANETHERON_EVENT) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_RETREAT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
            }

            player->SEND_GOSSIP_MENU(907, creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public DefendersLeaderAI
        {
            creature_script_impl(Creature* creature)
                : DefendersLeaderAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_BLIZZARD          = 1,
                EVENT_PYROBLAST         = 2,
                EVENT_SUMMON_ELEMENTALS = 3,

                SPELL_BLIZZARD          = 31266,
                SPELL_PYROBLAST         = 31263,
                SPELL_SUMMON_ELEMENTALS = 31264,
                SPELL_MASS_TELEPORT     = 16807,
                SPELL_TELEPORT_VISUAL   = 41232,
            };

            SummonList summons;

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_EVENT:
                        RespawnAllDefenders();
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_RANDOM_YELL:
                        {
                            auto const &players = me->GetMap()->GetPlayers();

                            for (auto itr = players.begin(); itr != players.end(); ++itr)
                            {
                                if (Player* player = itr->GetSource())
                                {
                                    if (player->IsInCombat())
                                    {
                                        Talk(RALLY);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(urand(15000, 30000)), true, DEFAULT_BASIC_EVENT_ID);
                                        return;
                                    }
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_PREPARE_TO_RETREAT_SPECIAL:
                        me->CastSpell(me, SPELL_TELEPORT_VISUAL, false);
                    case ACTION_PREPARE_TO_RETREAT:
                        me->SetReactState(REACT_PASSIVE);
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                    case ACTION_RETREAT:
                        instance->SetData(TYPE_ALLIANCE_RETREAT, DONE);
                        me->GetMotionMaster()->MoveSplinePath(1, false, true, 0.f, false, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CALL_SOLDIERS), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MASS_TELEPORT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                        break;
                    case ACTION_MASS_TELEPORT:
                        DoCast(me, SPELL_MASS_TELEPORT, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MASS_TELEPORT_DONE), me->m_Events.CalculateTime(21000));
                        break;
                    case ACTION_CALL_SOLDIERS:
                        {
                            Talk(RETREAT);

                            std::list<Creature*> creatures;
                            GetAllFriendlyCreaturesInGrid(creatures);

                            static const float GO_SEG_ANGLE_MIN = 0.4f;
                            static const float GO_SEG_ANGLE_MAX = 0.8f;

                            struct SpotCoord
                            {
                                float x;
                                float y;
                                float z;

                                SpotCoord(float x_, float y_, float z_)
                                    : x(x_)
                                    , y(y_)
                                    , z(z_)
                                { }
                            };

                            typedef std::vector<SpotCoord> SpotList;

                            SpotList spots;

                            float angle = 0.f;
                            float dist = 8.f;
                            uint8 spotFound = 0;

                            while (spotFound < creatures.size())
                            {
                                ++spotFound;

                                float distOffset = frand(-1.f, 1.f);
                                float x, y, z;

                                me->GetNearPoint2D(x, y, dist + distOffset, angle, false);
                                z = me->GetMap()->GetHeight(x, y, MAX_HEIGHT);

                                SpotCoord fragment(x, y, z);
                                spots.push_back(fragment);

                                angle += frand(GO_SEG_ANGLE_MIN, GO_SEG_ANGLE_MAX);

                                if (angle > M_PI * 2)
                                {
                                    angle -= float(M_PI * 2);
                                    dist += 3.f;
                                }
                            }

                            creatures.sort(Trinity::ObjectDistanceOrderPred(me));

                            for (auto creature : creatures)
                            {
                                if (creature->IsAlive() && (creature != me))
                                {
                                    SpotList::iterator spot = spots.end();
                                    float dist = std::numeric_limits<float>::max();

                                    for (auto itr = spots.begin(); itr != spots.end(); ++itr)
                                    {
                                        float currDist = creature->GetExactDist2dSq(itr->x, itr->y);

                                        if (currDist < dist)
                                        {
                                            dist = currDist;
                                            spot = itr;
                                        }
                                    }

                                    if (spot != spots.end())
                                    {
                                        dist = creature->GetExactDist(spot->x, spot->y, spot->z);
                                        float time = dist / 7.5f;

                                        bool walk = time < 5;
                                        float steed = 0.f;

                                        if (time > 20.f)
                                            steed = dist / 20.f;

                                        creature->StopMoving();
                                        creature->GetMotionMaster()->MoveIdle();
                                        creature->GetMotionMaster()->Clear();
                                        creature->GetMotionMaster()->MoveSplinePoint(spot->x, spot->y, spot->z, steed, walk, false, me, 0.f, false, true);
                                        spots.erase(spot);
                                    }
                                }
                            }
                        }
                        break;
                    case ACTION_MASS_TELEPORT_DONE:
                        {
                            std::list<Creature*> creatures;
                            GetAllFriendlyCreaturesInGrid(creatures);

                            for (auto creature : creatures)
                                creature->DespawnOrUnsummon();
                        }
                        break;
                    case ACTION_INFORM_INVADERS_INCOME:
                        {
                            if (rand32() % 4 == 0)
                                Talk(INCOMING);
                        }
                        break;
                    case ACTION_RESPAWN_DEFENDERS:
                        summons.DespawnAll();
                        RespawnAllDefenders();
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        events.Reset();
                        break;
                    case ACTION_INFORM_EVENT_DONE:
                        Talk(SUCCESS);
                        break;
                }
            }

            void JustSummoned(Creature* summon) override
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true))
                    summon->Attack(target, false);

                summons.Summon(summon);
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(ATTACKED);
                events.ScheduleEvent(EVENT_PYROBLAST, urand(5500, 9500));
                events.ScheduleEvent(EVENT_BLIZZARD, urand(15000, 35000));
                events.ScheduleEvent(EVENT_SUMMON_ELEMENTALS, urand(15000, 45000));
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
                        case EVENT_PYROBLAST:
                            me->CastSpell(me->GetVictim(), SPELL_PYROBLAST, false);
                            events.ScheduleEvent(EVENT_PYROBLAST, urand(5500, 9500));
                            break;
                        case EVENT_BLIZZARD:
                            me->CastSpell(me->GetVictim(), SPELL_BLIZZARD, false);
                            events.ScheduleEvent(EVENT_BLIZZARD, urand(15000, 35000));
                            break;
                        case EVENT_SUMMON_ELEMENTALS:
                            summons.DespawnAll();
                            me->CastSpell((Unit*)NULL, SPELL_SUMMON_ELEMENTALS, false);
                            events.ScheduleEvent(EVENT_SUMMON_ELEMENTALS, urand(15000, 45000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_thrall : public CreatureScript
{
    public:
        npc_hyjal_summit_thrall() : CreatureScript("npc_hyjal_summit_thrall") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            if (creature->IsAIEnabled())
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    switch (action)
                    {
                        case GOSSIP_ACTION_INFO_DEF + 1:
                            {
                                if (instance->GetData(TYPE_KAZROGAL_EVENT) == NOT_STARTED)
                                {
                                    instance->SetData(TYPE_KAZROGAL_EVENT, IN_PROGRESS);
                                    creature->GetAI()->DoAction(ACTION_START_EVENT);
                                }
                            }
                            break;
                        case GOSSIP_ACTION_INFO_DEF + 2:
                            {
                                if (instance->GetData(TYPE_AZGALOR_EVENT) == NOT_STARTED)
                                {
                                    instance->SetData(TYPE_AZGALOR_EVENT, IN_PROGRESS);
                                    creature->GetAI()->DoAction(ACTION_START_EVENT);
                                }
                            }
                            break;
                        case GOSSIP_ACTION_INFO_DEF + 3:
                            creature->GetAI()->DoAction(ACTION_RETREAT);
                            break;
                    }
                }
            }

            player->CLOSE_GOSSIP_MENU();
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
            {
                if (instance->GetData(TYPE_ALLIANCE_RETREAT) == DONE)
                {
                    if (instance->GetData(TYPE_KAZROGAL_EVENT) == NOT_STARTED)
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_BEGIN_HORDE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                    else if (instance->GetData(TYPE_KAZROGAL_EVENT) == DONE  && instance->GetData(TYPE_AZGALOR_EVENT) == NOT_STARTED)
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_AZGALOR, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                    else if (instance->GetData(TYPE_AZGALOR_EVENT) == DONE)
                        player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_RETREAT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 3);
                }
            }

            player->SEND_GOSSIP_MENU(907, creature->GetGUID());
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public DefendersLeaderAI
        {
            creature_script_impl(Creature* creature) : DefendersLeaderAI(creature) { }

            enum
            {
                EVENT_CHAIN_LIGHTNING   = 1,
                EVENT_SUMMON_DIRE_WOLF  = 2,

                SPELL_CHAIN_LIGHTNING   = 31330,
                SPELL_SUMMON_DIRE_WOLF  = 31331
            };

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_EVENT:
                        me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_RANDOM_YELL:
                        {
                            auto const &players = me->GetMap()->GetPlayers();

                            for (auto itr = players.begin(); itr != players.end(); ++itr)
                            {
                                if (Player* player = itr->GetSource())
                                {
                                    if (player->IsInCombat())
                                    {
                                        Talk(RALLY);
                                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(urand(15000, 30000)), true, DEFAULT_BASIC_EVENT_ID);
                                        return;
                                    }
                                }
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_YELL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_RETREAT:
                        {
                            instance->SetData(TYPE_HORDE_RETREAT, DONE);
                            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                            if (Creature* jaina = me->SummonCreature(JAINA, JainaHordeCampSP, TEMPSUMMON_TIMED_DESPAWN, 60000))
                            {
                                if (jaina->IsAIEnabled())
                                {
                                    jaina->AI()->DoAction(ACTION_PREPARE_TO_RETREAT);
                                    jaina->AI()->DoAction(ACTION_PREPARE_TO_RETREAT_SPECIAL);
                                }

                                jaina->m_Events.AddEvent(new DelayEventDoAction(jaina, ACTION_CALL_SOLDIERS), jaina->m_Events.CalculateTime(500));
                                jaina->m_Events.AddEvent(new DelayEventDoAction(jaina, ACTION_MASS_TELEPORT), jaina->m_Events.CalculateTime(1500));
                            }
                        }
                        break;
                    case ACTION_RESPAWN_DEFENDERS:
                        RespawnAllDefenders();
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        events.Reset();
                        break;
                    case ACTION_INFORM_INVADERS_INCOME:
                        {
                            if (rand32() % 4 == 0)
                                Talk(INCOMING);
                        }
                        break;
                    case ACTION_INFORM_EVENT_DONE:
                        Talk(SUCCESS);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                Talk(ATTACKED);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(3000, 8000));
                events.ScheduleEvent(EVENT_SUMMON_DIRE_WOLF, urand(6000, 41000));
            }

            void AttackStart(Unit* target) override
            {
                if (!target->CanFly())
                    ScriptedAI::AttackStart(target);
            }

            Unit* SelectVictim()
            {
                bool targetFound = false;

                auto const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                {
                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    {
                        if (target->getFaction() != me->getFaction() && target->GetTypeId() == TYPEID_UNIT &&
                            !target->IsPet() && me->IsHostileTo(target) && me->IsValidAttackTarget(target))
                        {
                            if (!targetFound)
                                targetFound = true;

                            if (!target->CanFly())
                            {
                                ScriptedAI::AttackStart(target);
                                return target;
                            }
                        }
                    }
                }

                if (!targetFound)
                    EnterEvadeMode();

                return NULL;
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                return SelectVictim();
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
                        case EVENT_CHAIN_LIGHTNING:
                            me->CastSpell(me->GetVictim(), SPELL_CHAIN_LIGHTNING, false);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(15000, 35000));
                            break;
                        case EVENT_SUMMON_DIRE_WOLF:
                            me->CastSpell((Unit*)NULL, SPELL_SUMMON_DIRE_WOLF, false);
                            events.ScheduleEvent(EVENT_SUMMON_DIRE_WOLF, urand(15000, 45000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_tyrande_whisperwind : public CreatureScript
{
    public:
        npc_hyjal_summit_tyrande_whisperwind() : CreatureScript("npc_hyjal_summit_tyrande_whisperwind") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            if (action == GOSSIP_ACTION_INFO_DEF)
            {
                ItemPosCountVec dest;
                uint8 msg = player->CanStoreNewItem(NULL_BAG, NULL_SLOT, dest, ITEM_TEAR_OF_GODDESS, 1);

                if (msg == EQUIP_ERR_OK)
                    if (Item* item = player->StoreNewItem(dest, ITEM_TEAR_OF_GODDESS, true))
                        player->SendNewItem(item, 1, true, false, true);

                player->SEND_GOSSIP_MENU(907, creature->GetGUID());
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = creature->GetInstanceScript())
                if (instance->GetData(TYPE_HORDE_RETREAT) == DONE)
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, GOSSIP_ITEM_TYRANDE, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF);

            player->SEND_GOSSIP_MENU(907, creature->GetGUID());
            return true;
        }
};

float HordeCampAttackWP[8][3] =//basic waypoints from spawn to leader
{
    { 5492.91f, -2404.61f, 1462.63f },
    { 5531.76f, -2460.87f, 1469.55f },
    { 5554.58f, -2514.66f, 1476.12f },
    { 5554.16f, -2567.23f, 1479.90f },
    { 5540.67f, -2625.99f, 1480.89f },
    { 5508.16f, -2659.20f, 1480.15f }, //random rush starts from here
    { 5489.62f, -2704.05f, 1482.18f },
    { 5457.04f, -2726.26f, 1485.10f },
};

float AllianceCampAttackWP[8][3] =//basic waypoints from spawn to leader
{
    { 4896.08f, -1576.35f, 1333.65f },
    { 4898.68f, -1615.02f, 1329.48f },
    { 4907.12f, -1667.08f, 1321.00f },
    { 4963.18f, -1699.35f, 1340.51f },
    { 4989.16f, -1716.67f, 1335.74f }, //first WP in the base, after the gate
    { 5026.27f, -1736.89f, 1323.02f },
    { 5037.77f, -1770.56f, 1324.36f },
    { 5067.23f, -1789.95f, 1321.17f },
};

float FlightPathOneWP[15][3] =
{
    { 5670.74f, -3031.81f, 1595.03f },
    { 5645.31f, -3014.73f, 1585.86f },
    { 5631.68f, -2994.80f, 1580.19f },
    { 5624.21f, -2967.33f, 1570.24f },
    { 5621.45f, -2936.94f, 1555.11f },
    { 5618.29f, -2902.01f, 1540.25f },
    { 5614.81f, -2881.68f, 1530.78f },
    { 5605.59f, -2857.69f, 1525.98f },
    { 5593.62f, -2831.85f, 1520.88f },
    { 5577.93f, -2803.28f, 1515.82f },
    { 5546.38f, -2779.50f, 1510.57f },
    { 5525.81f, -2764.62f, 1508.30f },
    { 5495.22f, -2746.45f, 1505.43f },
    { 5471.06f, -2732.94f, 1503.39f },
    { 5458.01f, -2726.86f, 1502.11f },
};

float FlightPathTwoWP[15][3] =
{
    { 5394.90f, -2473.25f, 1530.17f },
    { 5422.26f, -2472.21f, 1525.02f },
    { 5446.26f, -2468.32f, 1520.77f },
    { 5477.12f, -2462.16f, 1510.10f },
    { 5507.23f, -2463.24f, 1495.13f },
    { 5528.30f, -2474.23f, 1490.07f },
    { 5540.94f, -2499.56f, 1490.89f },
    { 5545.92f, -2526.71f, 1490.47f },
    { 5547.64f, -2561.03f, 1490.41f },
    { 5547.60f, -2583.76f, 1490.37f },
    { 5544.97f, -2607.47f, 1490.59f },
    { 5535.71f, -2628.12f, 1490.10f },
    { 5519.61f, -2653.87f, 1490.74f },
    { 5495.94f, -2683.29f, 1490.09f },
    { 5462.66f, -2724.38f, 1490.32f },
};

const Position DefendersBaseAttackPos[70]=
{
    // Alliance
    { 4989.28f, -1782.19f, 1329.84f, 1.67481f },
    { 4988.05f, -1790.02f, 1329.51f, 2.84505f },
    { 4997.56f, -1764.84f, 1329.73f, 3.38698f },
    { 5076.44f, -1727.18f, 1327.72f, 1.16211f },
    { 5118.58f, -1739.15f, 1334.61f, 0.82831f },
    { 5123.56f, -1741.65f, 1334.91f, 1.07572f },
    { 5194.05f, -1754.00f, 1343.48f, 5.30902f },
    { 5192.88f, -1762.79f, 1342.74f, 0.37671f },
    { 5204.05f, -1781.45f, 1343.12f, 1.74645f },
    { 5101.49f, -1853.29f, 1331.85f, 5.38652f },
    { 5007.50f, -1845.83f, 1321.88f, 5.31583f },
    { 4944.97f, -1898.74f, 1326.59f, 2.83547f },
    { 4939.39f, -1907.30f, 1326.53f, 2.23699f },
    { 4930.29f, -1910.89f, 1326.59f, 1.73077f },
    { 4920.71f, -1910.18f, 1326.53f, 1.29336f },
    { 4911.76f, -1902.97f, 1326.55f, 0.43570f },
    { 4909.31f, -1893.83f, 1326.53f, 0.02808f },
    { 4912.55f, -1883.25f, 1326.54f, 5.61305f },
    { 4923.21f, -1875.88f, 1326.58f, 5.00830f },
    { 4934.72f, -1876.84f, 1326.53f, 4.34735f },
    { 4941.38f, -1882.13f, 1326.59f, 3.86121f },
    { 5083.49f, -1787.70f, 1322.56f, 0.03553f },
    { 5098.86f, -1804.06f, 1322.03f, 1.04163f },
    { 5104.35f, -1808.71f, 1323.40f, 1.25840f },
    { 5067.42f, -1816.85f, 1328.47f, 4.25312f },
    { 5077.19f, -1843.52f, 1328.58f, 1.96134f },
    { 5082.98f, -1831.76f, 1327.58f, 3.35856f },
    { 5034.20f, -1848.16f, 1322.99f, 4.68485f },
    { 5036.40f, -1828.70f, 1322.89f, 0.14838f },
    { 4977.12f, -1752.36f, 1330.76f, 4.86821f },
    // Horde
    { 5383.10f, -2744.92f, 1485.69f, 1.08512f },
    { 5392.17f, -2749.34f, 1485.74f, 0.95159f },
    { 5402.31f, -2754.81f, 1486.04f, 1.56028f },
    { 5413.29f, -2751.72f, 1485.95f, 2.43993f },
    { 5424.67f, -2746.74f, 1486.28f, 2.36924f },
    { 5435.88f, -2739.93f, 1485.84f, 1.91214f },
    { 5430.40f, -2719.27f, 1493.18f, 2.99363f },
    { 5432.56f, -2713.51f, 1493.09f, 2.07079f },
    { 5442.69f, -2696.82f, 1486.01f, 3.40597f },
    { 5444.32f, -2682.27f, 1485.44f, 2.39123f },
    { 5438.29f, -2691.43f, 1485.42f, 3.26617f },
    { 5444.35f, -2665.47f, 1485.83f, 3.67693f },
    { 5450.75f, -2656.64f, 1483.84f, 2.53810f },
    { 5455.11f, -2648.21f, 1483.97f, 2.78552f },
    { 5423.49f, -2656.65f, 1485.77f, 4.09321f },
    { 5412.27f, -2650.11f, 1485.78f, 4.12494f },
    { 5389.78f, -2640.32f, 1486.21f, 3.90895f },
    { 5400.26f, -2645.55f, 1485.82f, 4.54102f },
    { 5497.76f, -2614.43f, 1484.69f, 1.27787f },
    { 5509.25f, -2604.45f, 1484.60f, 1.37055f },
    { 5573.60f, -2626.55f, 1488.64f, 1.43136f },
    { 5585.60f, -2622.98f, 1488.43f, 0.64988f },
    { 5601.37f, -2690.35f, 1494.04f, 5.10702f },
    { 5594.46f, -2708.42f, 1495.68f, 5.42667f },
    { 5573.93f, -2743.05f, 1492.54f, 4.36718f },
    { 5588.02f, -2751.17f, 1494.90f, 5.72513f },
    { 5587.06f, -2767.82f, 1496.55f, 5.85079f },
    { 5588.35f, -2758.66f, 1495.48f, 0.48259f },
    { 5590.73f, -2763.69f, 1496.05f, 5.50600f },
    { 5601.68f, -2739.53f, 1496.81f, 4.52034f },
    { 5576.89f, -2763.42f, 1496.22f, 4.81879f },
    { 5565.44f, -2768.16f, 1496.22f, 5.06982f },
    { 5570.81f, -2782.65f, 1496.59f, 0.97785f },
    { 5580.61f, -2781.00f, 1496.97f, 2.81726f },
    { 5601.29f, -2872.66f, 1510.82f, 4.33151f },
    { 5580.58f, -2870.81f, 1509.12f, 5.34288f },
    { 5615.11f, -2870.49f, 1511.54f, 5.70573f },
    { 5622.97f, -2854.83f, 1510.89f, 0.77696f },
    { 5622.20f, -2864.04f, 1511.23f, 4.74875f },
    { 5529.18f, -2804.46f, 1499.30f, 3.84555f },
};

struct hyjal_trashAI : public SmoothEscortAI
{
    hyjal_trashAI(Creature* creature) : SmoothEscortAI(creature)
    {
        instance = creature->GetInstanceScript();
        outro = false;
        attackPoint = 0;
    }

    InstanceScript* instance;
    EventMap events;
    uint8 attackPoint;
    bool alliance;
    bool outro;

    void InitializeAI()
    {
        ASSERT(instance);
        Reset();
    }

    void Reset()
    {
        events.Reset();
    }

    void JustDied(Unit* /*killer*/)
    {
        events.Reset();
        instance->DoAction(ACTION_INVADER_DIED);
    }

    void GenerateGroundPath(const float path[][3], uint8 wpCount)
    {
        float offsetX = irand(-5, 5);
        float offsetY = irand(-5, 5);

        for (uint8 i = 0; i < wpCount; ++i)
        {
            float x = path[i][0] + offsetX;
            float y = path[i][1] + offsetY;
            float z = path[i][2] + 5.f;

            float groundZ = me->GetMap()->GetHeight(x, y, z);
            AddWaypoint(i, x, y, groundZ);
        }
    }

    void SetData(uint32 type, uint32 data)
    {
        switch (type)
        {
            case TYPE_IVADERS_PATH_ID:
                {
                    switch (data)
                    {
                        case DATA_IVADERS_PATH_ALLIANCE_DEFAULT:
                            GenerateGroundPath(AllianceCampAttackWP, 8);
                            Start(true);
                            break;
                        case DATA_IVADERS_PATH_ALLIANCE_REATREAT:
                            GenerateGroundPath(AllianceCampAttackWP, 6);
                            Start(true);
                            break;
                        case DATA_IVADERS_PATH_HORDE_DEFAULT:
                            GenerateGroundPath(HordeCampAttackWP, 8);
                            Start(true);
                            break;
                        case DATA_IVADERS_PATH_HORDE_REATREAT:
                            GenerateGroundPath(HordeCampAttackWP, 6);
                            Start(true);
                            break;
                        case DATA_IVADERS_PATH_HORDE_GARGOYLE:
                            {
                                float offsetX = irand(-10, 10);
                                float offsetY = irand(-10, 10);
                                float offsetZ = irand(-3, 3);

                                for (uint8 i = 0; i < 15; ++i)
                                    AddWaypoint(i, FlightPathOneWP[i][0] + offsetX, FlightPathOneWP[i][1] + offsetY, FlightPathOneWP[i][2] + offsetZ);

                                Start(true);
                            }
                            break;
                        case DATA_IVADERS_PATH_TWO_HORDE_GARGOYLE:
                            {
                                float offsetX = irand(-10, 10);
                                float offsetY = irand(-10, 10);
                                float offsetZ = irand(-3, 3);

                                for (uint8 i = 0; i < 15; ++i)
                                    AddWaypoint(i, FlightPathTwoWP[i][0] + offsetX, FlightPathTwoWP[i][1] + offsetY, FlightPathTwoWP[i][2] + offsetZ);

                                Start(true);
                            }
                            break;
                        case DATA_IVADERS_PATH_HORDE_FROST_WYRM:
                            {
                                for (uint8 i = 0; i < 15; ++i)
                                    AddWaypoint(i, FlightPathOneWP[i][0], FlightPathOneWP[i][1], FlightPathOneWP[i][2]);

                                Start(true);
                            }
                            break;
                    }
                    break;
                case TYPE_IVADERS_ATTACK_POINT:
                    outro = true;
                    attackPoint = data;
                    break;
            }
        }
    }

    void FinishEscort()
    {
        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_ATTACK_UNARMED);
        EnterEvadeMode();
    }

    void EnterEvadeMode()
    {
        if (outro)
        {
            me->SetHomePosition(DefendersBaseAttackPos[attackPoint]);
            me->GetMotionMaster()->MoveTargetedHome();
        }

        SmoothEscortAI::EnterEvadeMode();
    }

    bool ShouldResetEmoteStateOnCombat() const { return false; }
};

class npc_hyjal_summit_ghoul : public CreatureScript
{
    public:
        npc_hyjal_summit_ghoul() : CreatureScript("npc_hyjal_summit_ghoul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_ENRAGE        = 1,
                EVENT_CANNIBALIZE   = 2,

                SPELL_ENRAGE        = 31540,
                SPELL_CANNIBALIZE   = 31537,
            };

            uint32 FrenzyTimer;

            void Reset() override
            {
                FrenzyTimer = 5000 + rand32() % 5000;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_ENRAGE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CANNIBALIZE, 1000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_UNIT)
                    events.ScheduleEvent(EVENT_CANNIBALIZE, 1000);
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_STUNNED))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ENRAGE:
                            me->CastSpell(me, SPELL_ENRAGE, false);
                            events.ScheduleEvent(EVENT_ENRAGE, urand(15000, 25000));
                            break;
                        case EVENT_CANNIBALIZE:
                            me->CastSpell((Unit*)NULL, SPELL_CANNIBALIZE, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_hyjal_summit_cannibalize : public SpellScriptLoader
{
    public:
        spell_hyjal_summit_cannibalize() : SpellScriptLoader("spell_hyjal_summit_cannibalize") { }

    private:
        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : corpseFound(false)
            { }

        private:
            bool corpseFound;

            void FilterTargetsInitial(WorldObject*& target)
            {
                if (Unit* caster = GetCaster())
                {
                    if (target)
                    {
                        caster->SetFacingTo(caster->GetAngle(target));
                        corpseFound = true;
                    }
                }
            }

            void FilterTargets(WorldObject*& target)
            {
                if (!corpseFound)
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_NEARBY_ENTRY);
                OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_CASTER);
            }
        };
};

class spell_hyjal_summit_cannibalize_heal : public SpellScriptLoader
{
    public:
        spell_hyjal_summit_cannibalize_heal() : SpellScriptLoader("spell_hyjal_summit_cannibalize_heal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleHeal(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                    SetHitHeal(caster->GetHealth() / 100);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleHeal, EFFECT_0, SPELL_EFFECT_HEAL);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_hyjal_summit_abomination : public CreatureScript
{
    public:
        npc_hyjal_summit_abomination() : CreatureScript("npc_hyjal_summit_abomination") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_KNOCKDOWN = 1,

                SPELL_KNOCKDOWN = 31610,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_KNOCKDOWN, urand(5000, 10000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_KNOCKDOWN)
                {
                    me->CastSpell(me->GetVictim(), SPELL_KNOCKDOWN, false);
                    events.ScheduleEvent(EVENT_KNOCKDOWN, urand(10000, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_necromancer : public CreatureScript
{
    public:
        npc_hyjal_summit_necromancer() : CreatureScript("npc_hyjal_summit_necromancer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature)
                : hyjal_trashAI(creature)
                , summons(me)
            { }

            enum
            {
                EVENT_SHADOW_BOLT   = 1,
                EVENT_RAISE_DEAD    = 2,

                SPELL_RAISE_DEAD_1  = 31617,
                SPELL_RAISE_DEAD_2  = 31624,
                SPELL_RAISE_DEAD_3  = 31625,
                SPELL_SHADOW_BOLT   = 31627,
            };

            SummonList summons;

            void Reset() override
            {
                hyjal_trashAI::Reset();
                summons.DespawnAll();
            }

            void JustSummoned(Creature* summon) override
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true))
                    summon->Attack(target, false);

                summons.Summon(summon);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 500);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_UNIT)
                    events.ScheduleEvent(EVENT_RAISE_DEAD, urand(1500, 3000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_SHADOW_BOLT, false);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(15000, 25000));
                            break;
                        case EVENT_RAISE_DEAD:
                            {
                                static const uint32 RaiseSpell[3] =
                                {
                                    SPELL_RAISE_DEAD_1,
                                    SPELL_RAISE_DEAD_2,
                                    SPELL_RAISE_DEAD_3,
                                };

                                me->CastSpell((Unit*)NULL, RaiseSpell[urand(0, 2)], false);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_crypt_fiend : public CreatureScript
{
    public:
        npc_hyjal_summit_crypt_fiend() : CreatureScript("npc_hyjal_summit_crypt_fiend") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_WEB           = 1,
                EVENT_CRYPT_SCARABS = 2,
                EVENT_SHADOW_BOLT   = 3,

                SPELL_WEB           = 28991,
                SPELL_CRYPT_SCARABS = 31591,
                SPELL_SHADOW_BOLT   = 31618,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CRYPT_SCARABS, urand(2500, 5000));
                events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(5000, 10000));
                events.ScheduleEvent(EVENT_WEB, urand(15000, 25000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CRYPT_SCARABS:
                            me->CastSpell(me->GetVictim(), SPELL_CRYPT_SCARABS, false);
                            events.ScheduleEvent(EVENT_CRYPT_SCARABS, urand(2500, 5000));
                            break;
                        case EVENT_WEB:
                            me->CastSpell(me->GetVictim(), SPELL_WEB, false);
                            events.ScheduleEvent(EVENT_WEB, urand(15000, 25000));
                            break;
                        case EVENT_SHADOW_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_SHADOW_BOLT, false);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_banshee : public CreatureScript
{
    public:
        npc_hyjal_summit_banshee() : CreatureScript("npc_hyjal_summit_banshee") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_BANSHEE_CURSE     = 1,
                EVENT_BANSHEE_WAIL      = 2,
                EVENT_ANTI_MAGIC_SHELL  = 3,

                SPELL_BANSHEE_CURSE     = 31651,
                SPELL_BANSHEE_WAIL      = 38183,
                SPELL_ANTI_MAGIC_SHELL  = 31662,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BANSHEE_WAIL, 500);
                events.ScheduleEvent(EVENT_ANTI_MAGIC_SHELL, urand(4000, 8000));
                events.ScheduleEvent(EVENT_BANSHEE_CURSE, urand(5000, 10000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BANSHEE_WAIL:
                            DoCastVictim(SPELL_BANSHEE_WAIL);
                            events.ScheduleEvent(EVENT_BANSHEE_WAIL, 2000);
                            break;
                        case EVENT_ANTI_MAGIC_SHELL:
                            {
                                std::list<Creature*> friends = DoFindFriendlyMissingBuff(30.0f, SPELL_ANTI_MAGIC_SHELL);

                                if (!friends.empty())
                                    me->CastSpell(friends.front(), SPELL_ANTI_MAGIC_SHELL, false);

                                events.ScheduleEvent(EVENT_ANTI_MAGIC_SHELL, urand(4000, 8000));
                            }
                            break;
                        case EVENT_BANSHEE_CURSE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20, true, -SPELL_BANSHEE_CURSE);

                                if (!target)
                                    Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20, false, -SPELL_BANSHEE_CURSE);

                                if (target)
                                    me->CastSpell(target, SPELL_BANSHEE_CURSE, false);

                                events.ScheduleEvent(EVENT_BANSHEE_CURSE, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_fel_stalker : public CreatureScript
{
    public:
        npc_hyjal_summit_fel_stalker() : CreatureScript("npc_hyjal_summit_fel_stalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_MANA_BURN = 1,

                SPELL_MANA_BURN = 31729,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MANA_BURN, urand(3500, 7000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MANA_BURN)
                {
                    DoublePredicateSelector<PowersSelector, DefaultTargetSelector> checker(PowersSelector(POWER_MANA), DefaultTargetSelector(me, 30.f));

                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                        me->CastSpell(target, SPELL_MANA_BURN, false);

                    events.ScheduleEvent(EVENT_MANA_BURN, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_hyjal_summit_mana_burn : public SpellScriptLoader
{
    public:
        spell_hyjal_summit_mana_burn() : SpellScriptLoader("spell_hyjal_summit_mana_burn") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ExtraEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    GetCaster()->DealDamage(target, GetHitDamage() / 2, 0, DIRECT_DAMAGE, SPELL_SCHOOL_MASK_NATURE);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_POWER_BURN);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class npc_hyjal_summit_giant_infernal : public CreatureScript
{
    public:
        npc_hyjal_summit_giant_infernal() : CreatureScript("npc_hyjal_summit_giant_infernal") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                JustReachedHome();
            }

            void JustReachedHome() override
            {
                me->GetMotionMaster()->MoveSplinePoint(5456.37f, -2727.13f, 1485.31f, 0.f, false, false, NULL, 0.f, false, true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                me->SetHomePosition(*me);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->DoAction(ACTION_INVADER_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_frost_wyrm : public CreatureScript
{
    public:
        npc_hyjal_summit_frost_wyrm() : CreatureScript("npc_hyjal_summit_frost_wyrm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_FROST_BREATH = 1,
                EVENT_CHASE_VICTIM = 2,

                SPELL_FROST_BREATH = 31688,
            };

            void InitializeAI()
            {
                hyjal_trashAI::InitializeAI();
                SetCombatMovement(false);
            }

            void Reset() override
            {
                hyjal_trashAI::Reset();
                me->SetSpeed(MOVE_RUN, 2.5f);
                me->SetDisableGravity(true);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (me->GetExactDistSq(who) < 1000.f && me->IsValidAttackTarget(who))
                {
                    if (HasEscortState(ESCORT_STATE_COMBAT))
                    {
                        if (!me->IsInCombatWith(who))
                        {
                            me->CombatStart(who);
                            me->AddThreat(who, 0.f);
                            who->AddThreat(me, 0.f);
                        }
                    }
                    else
                        AttackStart(who);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                events.ScheduleEvent(EVENT_FROST_BREATH, 500);
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FROST_BREATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 50.f))
                                    DoCast(target, SPELL_FROST_BREATH);

                                events.ScheduleEvent(EVENT_FROST_BREATH, 500);
                            }
                            break;
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 30.f))
                                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);

                                if (Unit* victim = me->GetVictim())
                                {
                                    if (me->GetExactDistSq(victim) > 1000.f)
                                    {
                                        float x, y, z;
                                        me->GetPosition(x, y, z);

                                        float dist2D = 20.f;
                                        float groundZ = me->GetMap()->GetHeight(x, y, z);
                                        float height = z - groundZ;

                                        if (height < 30.f && height > -30.f)
                                        {
                                            dist2D = sqrt(900.f - height * height);

                                            if (dist2D > 10.f)
                                                dist2D -= 5.f;

                                            victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);

                                        }
                                        else
                                        {
                                            victim->GetNearPoint2D(x, y, 5.f, victim->GetAngle(me), false);
                                            z = victim->GetPositionZ() + 15.f;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_hyjal_summit_gargoyle : public CreatureScript
{
    public:
        npc_hyjal_summit_gargoyle() : CreatureScript("npc_hyjal_summit_gargoyle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public hyjal_trashAI
        {
            creature_script_impl(Creature* creature) : hyjal_trashAI(creature) { }

            enum
            {
                EVENT_GARGOYLE_STRIKE   = 1,
                EVENT_CHASE_VICTIM      = 2,

                SPELL_GARGOYLE_STRIKE   = 31664,
            };

            void InitializeAI()
            {
                hyjal_trashAI::InitializeAI();
                SetCombatMovement(false);
            }

            void Reset() override
            {
                hyjal_trashAI::Reset();
                me->SetSpeed(MOVE_RUN, 2.5f);
                me->SetDisableGravity(true);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (me->GetExactDistSq(who) < 1000.f && me->IsValidAttackTarget(who))
                {
                    if (HasEscortState(ESCORT_STATE_COMBAT))
                    {
                        if (!me->IsInCombatWith(who))
                        {
                            me->CombatStart(who);
                            me->AddThreat(who, 0.f);
                            who->AddThreat(me, 0.f);
                        }
                    }
                    else
                        AttackStart(who);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);
                events.ScheduleEvent(EVENT_GARGOYLE_STRIKE, urand(0, 2000));
            }

            void UpdateAI(uint32 diff) override
            {
                SmoothEscortAI::UpdateAI(diff);

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_GARGOYLE_STRIKE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 50.f))
                                    DoCast(target, SPELL_GARGOYLE_STRIKE);

                                events.ScheduleEvent(EVENT_GARGOYLE_STRIKE, 2500);
                            }
                            break;
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 30.f))
                                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);

                                if (Unit* victim = me->GetVictim())
                                {
                                    if (me->GetExactDistSq(victim) > 1000.f)
                                    {
                                        float x, y, z;
                                        me->GetPosition(x, y, z);

                                        float dist2D = 20.f;
                                        float groundZ = me->GetMap()->GetHeight(x, y, z);
                                        float height = z - groundZ;

                                        if (height < 30.f && height > -30.f)
                                        {
                                            dist2D = sqrt(900.f - height * height);

                                            if (dist2D > 10.f)
                                                dist2D -= 5.f;

                                            victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);

                                        }
                                        else
                                        {
                                            victim->GetNearPoint2D(x, y, 5.f, victim->GetAngle(me), false);
                                            z = victim->GetPositionZ() + 15.f;
                                        }

                                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 500);
                            }
                            break;
                    }
                }
            }
        };
};

struct HyhalDefenderMeleeAI : public ScriptedAI
{
    HyhalDefenderMeleeAI(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit* target) override
    {
        if (!target->CanFly())
            ScriptedAI::AttackStart(target);
    }

    Unit* SelectVictim()
    {
        bool targetFound = false;

        auto const& threatlist = me->getThreatManager().getThreatList();

        for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
        {
            if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
            {
                if (target->getFaction() != me->getFaction() && target->GetTypeId() == TYPEID_UNIT &&
                    !target->IsPet() && me->IsHostileTo(target) && me->IsValidAttackTarget(target))
                {
                    if (!targetFound)
                        targetFound = true;

                    if (!target->CanFly())
                    {
                        ScriptedAI::AttackStart(target);
                        return target;
                    }
                }
            }
        }

        if (!targetFound)
            EnterEvadeMode();

        return NULL;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        return SelectVictim();
    }
};

struct HyhalDefenderRangeAI : public ScriptedAI
{
    HyhalDefenderRangeAI(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    uint32 chaseTimer;

    void InitializeAI()
    {
        SetCombatMovement(false);
        Reset();
    }

    void Reset()
    {
        chaseTimer = 250;
        events.Reset();
    }

    void AttackStart(Unit* who)
    {
        bool melee = me->IsWithinMeleeRange(who);
        me->Attack(who, melee);
    }

    void JustDied(Unit* /*killer*/)
    {
        events.Reset();
    }

    Unit* SelectVictim()
    {
        bool targetFound = false;

        auto const& threatlist = me->getThreatManager().getThreatList();

        for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
            if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                if (target->getFaction() != me->getFaction() && target->GetTypeId() == TYPEID_UNIT &&
                    !target->IsPet() && me->IsHostileTo(target) && me->IsValidAttackTarget(target))
                        return target;

        EnterEvadeMode();
        return NULL;
    }

    bool UpdateVictim()
    {
        if (!me->IsInCombat())
            return false;

        return SelectVictim();
    }

    bool UpdateRangeAI(uint32 diff)
    {
        if (!UpdateVictim())
            return false;

        if (chaseTimer >= diff)
            chaseTimer -= diff;
        else
        {
            chaseTimer = 500;

            if (Unit* victim = me->GetVictim())
            {
                if (!me->IsWithinMeleeRange(victim))
                {
                    if (me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                    {
                        me->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                        me->SendMeleeAttackStart(victim->GetGUID());
                    }
                }
                else
                {
                    if (!me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                    {
                        me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
                        me->SendMeleeAttackStart(victim->GetGUID());
                    }

                    // Do not update movement if already in melee range from victim
                    return true;
                }

                bool needUpdatePosition = false;
                float x, y, z;
                victim->GetPosition(x, y, z);

                if (victim->CanFly())
                {
                    bool inLos = me->IsWithinLOSInMap(victim);

                    if (me->GetExactDistSq(victim) > 900.f || !inLos)
                    {
                        needUpdatePosition = true;

                        if (inLos)
                        {
                            float dist2D = 20.f;
                            float victimGroundZ = victim->GetMap()->GetHeight(x, y, z);
                            float victimHeight = z - victimGroundZ;

                            if (victimHeight < 30.f && victimHeight > -30.f)
                            {
                                dist2D = sqrt(900.f - victimHeight * victimHeight);

                                if (dist2D > 10.f)
                                    dist2D -= 5.f;

                                victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);
                            }
                        }

                        z = victim->GetMap()->GetHeight(x, y, z);
                    }
                }
                else if (me->GetExactDistSq(victim) > 900.f)
                {
                    needUpdatePosition = false;
                    float dist2D = 20.f;
                    victim->GetNearPoint2D(x, y, dist2D, victim->GetAngle(me), false);
                    z = victim->GetMap()->GetHeight(x, y, z);
                }

                if (needUpdatePosition)
                    me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, victim, 0.f, false, true);
                else if (me->isMoving())
                    me->StopMoving();
            }
        }

        return true;
    }
};

class npc_hyjal_summit_horde_peon : public CreatureScript
{
    public:
        npc_hyjal_summit_horde_peon() : CreatureScript("npc_hyjal_summit_horde_peon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderMeleeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderMeleeAI(creature) { }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_horde_grunt : public CreatureScript
{
    public:
        npc_hyjal_summit_horde_grunt() : CreatureScript("npc_hyjal_summit_horde_grunt") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderMeleeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderMeleeAI(creature) { }

            enum
            {
                EVENT_STRIKE    = 1,

                SPELL_STRIKE    = 31754,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_STRIKE, urand(1500, 3000));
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

                if (events.ExecuteEvent() == EVENT_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), SPELL_STRIKE, false);
                    events.ScheduleEvent(EVENT_STRIKE, urand(2500, 5000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_tauren_warrior : public CreatureScript
{
    public:
        npc_hyjal_summit_tauren_warrior() : CreatureScript("npc_hyjal_summit_tauren_warrior") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderMeleeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderMeleeAI(creature) { }

            enum
            {
                EVENT_WAR_STOMP = 1,

                SPELL_WAR_STOMP = 31755,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_WAR_STOMP, urand(1500, 3000));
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

                if (events.ExecuteEvent() == EVENT_WAR_STOMP)
                {
                    me->CastSpell((Unit*)NULL, SPELL_WAR_STOMP, false);
                    events.ScheduleEvent(EVENT_WAR_STOMP, urand(7500, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_horde_headhunter : public CreatureScript
{
    public:
        npc_hyjal_summit_horde_headhunter() : CreatureScript("npc_hyjal_summit_horde_headhunter") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_SPEAR_THROW   = 1,

                SPELL_SPEAR_THROW   = 31758,
            };

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(30.f);
                events.ScheduleEvent(EVENT_SPEAR_THROW, urand(0, 1000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_SPEAR_THROW)
                {
                    me->CastSpell(me->GetVictim(), SPELL_SPEAR_THROW, false);
                    events.ScheduleEvent(EVENT_SPEAR_THROW, 1500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_horde_witch_doctor : public CreatureScript
{
    public:
        npc_hyjal_summit_horde_witch_doctor() : CreatureScript("npc_hyjal_summit_horde_witch_doctor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_HOLY_BOLT     = 1,
                EVENT_HEALING_WARD  = 2,

                SPELL_HOLY_BOLT     = 31759,
                SPELL_HEALING_WARD  = 31760,
            };

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(30.f);
                events.ScheduleEvent(EVENT_HEALING_WARD, 0);
                events.ScheduleEvent(EVENT_HOLY_BOLT, urand(500, 1000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HOLY_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_HOLY_BOLT, false);
                            events.ScheduleEvent(EVENT_HOLY_BOLT, 2500);
                            break;
                        case EVENT_HEALING_WARD:
                            me->CastSpell((Unit*)NULL, SPELL_HEALING_WARD, false);
                            events.ScheduleEvent(EVENT_HEALING_WARD, urand(60000, 80000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_horde_shaman : public CreatureScript
{
    public:
        npc_hyjal_summit_horde_shaman() : CreatureScript("npc_hyjal_summit_horde_shaman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_LIGHTNING_SHIELD  = 1,
                EVENT_LIGHTNING_BOLT    = 2,
                EVENT_BLOODLUST         = 3,

                SPELL_LIGHTNING_SHIELD  = 31765,
                SPELL_LIGHTNING_BOLT    = 31764,
                SPELL_BLOODLUST         = 6742,
            };

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(30.f);
                events.ScheduleEvent(EVENT_LIGHTNING_SHIELD, 0);
                events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(1500, 2000));
                events.ScheduleEvent(EVENT_BLOODLUST, urand(3500, 7000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LIGHTNING_SHIELD:
                            {
                                if (me->HasAura(SPELL_LIGHTNING_SHIELD))
                                    events.ScheduleEvent(EVENT_LIGHTNING_SHIELD, 1000);
                                else
                                {
                                    me->CastSpell(me, SPELL_LIGHTNING_SHIELD, false);
                                    events.ScheduleEvent(EVENT_LIGHTNING_SHIELD, urand(10000, 20000));
                                }
                            }
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), SPELL_LIGHTNING_BOLT, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, 2500);
                            break;
                        case EVENT_BLOODLUST:
                            {
                                std::list<Creature*> friends = DoFindFriendlyMissingBuff(40.0f, SPELL_BLOODLUST);

                                if (!friends.empty())
                                    me->CastSpell(friends.front(), SPELL_BLOODLUST, false);

                                events.ScheduleEvent(EVENT_BLOODLUST, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_alliance_rifleman : public CreatureScript
{
    public:
        npc_hyjal_summit_alliance_rifleman() : CreatureScript("npc_hyjal_summit_alliance_rifleman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_SHOOT             = 1,
                EVENT_EXPLODING_SHOT    = 2,

                SPELL_SHOOT				= 32103,
                SPELL_EXPLODING_SHOT	= 7896,
            };

            void EnterCombat(Unit* /*who*/) override
            {
                me->CallForHelp(10.f);
                events.ScheduleEvent(EVENT_SHOOT, urand(1500, 2000));
                events.ScheduleEvent(EVENT_EXPLODING_SHOT, urand(3500, 7000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHOOT:
                            me->CastSpell(me->GetVictim(), SPELL_SHOOT, false);
                            events.ScheduleEvent(EVENT_SHOOT, urand(1500, 2000));
                            break;
                        case EVENT_EXPLODING_SHOT:
                            me->CastSpell(me->GetVictim(), SPELL_EXPLODING_SHOT, false);
                            events.ScheduleEvent(EVENT_EXPLODING_SHOT, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_alliance_sorceress : public CreatureScript
{
    public:
        npc_hyjal_summit_alliance_sorceress() : CreatureScript("npc_hyjal_summit_alliance_sorceress") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_ARCANE_MISSILES   = 1,
                EVENT_SLOW              = 2,

                SPELL_ARCANE_MISSILES   = 31742,
                SPELL_SLOW              = 31741,
            };

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(10.f);
                events.ScheduleEvent(EVENT_ARCANE_MISSILES, urand(500, 1500));
                events.ScheduleEvent(EVENT_SLOW, urand(3500, 7000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ARCANE_MISSILES:
                            me->CastSpell(me->GetVictim(), SPELL_ARCANE_MISSILES, false);
                            events.ScheduleEvent(EVENT_ARCANE_MISSILES, 5000);
                            break;
                        case EVENT_SLOW:
                            me->CastSpell(me->GetVictim(), SPELL_SLOW, false);
                            events.ScheduleEvent(EVENT_SLOW, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_hyjal_summit_arcane_missiles : public SpellScriptLoader
{
    public:
        spell_hyjal_summit_arcane_missiles() : SpellScriptLoader("spell_hyjal_summit_arcane_missiles") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

        public:
            aura_script_impl()
                : target(NULL)
            { }

        private:
            Unit* target;

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                target = GetTarget();
            }

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetCaster()->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class npc_hyjal_summit_alliance_priest : public CreatureScript
{
    public:
        npc_hyjal_summit_alliance_priest() : CreatureScript("npc_hyjal_summit_alliance_priest") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderRangeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderRangeAI(creature) { }

            enum
            {
                EVENT_HOLY_SMITE    = 1,
                EVENT_HEAL          = 2,

                SPELL_HOLY_SMITE    = 31740,
                SPELL_HEAL          = 31739,
            };

            void EnterCombat(Unit* /*who*/)
            {
                me->CallForHelp(10.f);
                events.ScheduleEvent(EVENT_HOLY_SMITE, urand(500, 1500));
                events.ScheduleEvent(EVENT_HEAL, urand(3500, 7000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateRangeAI(diff))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HOLY_SMITE:
                            me->CastSpell(me->GetVictim(), SPELL_HOLY_SMITE, false);
                            events.ScheduleEvent(EVENT_HOLY_SMITE, 3000);
                            break;
                        case EVENT_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40))
                                {
                                    if (target->GetHealthPct() < 70.f)
                                    {
                                        me->CastSpell(target, SPELL_HEAL, false);
                                        events.ScheduleEvent(EVENT_HEAL, 3000);
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_HEAL, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_alliance_knight : public CreatureScript
{
    public:
        npc_hyjal_summit_alliance_knight() : CreatureScript("npc_hyjal_summit_alliance_knight") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderMeleeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderMeleeAI(creature) { }

            enum
            {
                EVENT_RALLYING_CRY = 1,

                SPELL_RALLYING_CRY = 31732,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RALLYING_CRY, urand(1500, 3000));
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

                if (events.ExecuteEvent() == EVENT_RALLYING_CRY)
                {
                    me->CastSpell((Unit*)NULL, SPELL_RALLYING_CRY, false);
                    events.ScheduleEvent(EVENT_RALLYING_CRY, urand(25000, 50000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_hyjal_summit_alliance_footman : public CreatureScript
{
    public:
        npc_hyjal_summit_alliance_footman() : CreatureScript("npc_hyjal_summit_alliance_footman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public HyhalDefenderMeleeAI
        {
            creature_script_impl(Creature* creature) : HyhalDefenderMeleeAI(creature) { }

            enum
            {
                EVENT_SHIELD_WALL = 1,

                SPELL_SHIELD_WALL = 31731,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(SPELL_SHIELD_WALL, urand(1500, 3000));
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

                if (events.ExecuteEvent() == SPELL_SHIELD_WALL)
                {
                    me->CastSpell(me, SPELL_SHIELD_WALL, false);
                    events.ScheduleEvent(SPELL_SHIELD_WALL, urand(15000, 30000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_hyjal_summit()
{
    new npc_hyjal_summit_jaina_proudmoore();
    new npc_hyjal_summit_thrall();
    new npc_hyjal_summit_tyrande_whisperwind();

    new npc_hyjal_summit_ghoul();
    new npc_hyjal_summit_abomination();
    new npc_hyjal_summit_necromancer();
    new npc_hyjal_summit_crypt_fiend();
    new npc_hyjal_summit_giant_infernal();
    new npc_hyjal_summit_banshee();
    new npc_hyjal_summit_fel_stalker();
    new npc_hyjal_summit_frost_wyrm();
    new npc_hyjal_summit_gargoyle();

    new npc_hyjal_summit_horde_peon();
    new npc_hyjal_summit_horde_grunt();
    new npc_hyjal_summit_tauren_warrior();
    new npc_hyjal_summit_horde_headhunter();
    new npc_hyjal_summit_horde_witch_doctor();
    new npc_hyjal_summit_horde_shaman();
    new npc_hyjal_summit_alliance_rifleman();
    new npc_hyjal_summit_alliance_sorceress();
    new npc_hyjal_summit_alliance_priest();
    new npc_hyjal_summit_alliance_knight();
    new npc_hyjal_summit_alliance_footman();

    new spell_hyjal_summit_cannibalize();
    new spell_hyjal_summit_cannibalize_heal();
    new spell_hyjal_summit_arcane_missiles();
    new spell_hyjal_summit_mana_burn();
}
