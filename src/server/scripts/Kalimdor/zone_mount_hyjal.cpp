/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#include "Vehicle.h"
#include "WorldZoneScript.h"
#include "CellVisitors.hpp"
#include "CreatureTextMgr.h"

const Position TwilightProveditorSPs[6] =
{
    { 5278.689f, -2344.469f, 1432.829f, 0.957f },
    { 5274.329f, -2344.966f, 1432.709f, 0.833f },
    { 5279.530f, -2349.075f, 1432.805f, 0.896f },
    { 5274.930f, -2347.335f, 1432.574f, 0.841f },
    { 5276.176f, -2348.563f, 1432.613f, 0.877f },
    { 5274.302f, -2349.562f, 1432.552f, 0.877f }
};

const float SlaveDriverFollowData[2][2] =
{
    { 0.5f, 1.570f },
    { 0.5f, 4.361f }
};

const float SlaveFollowData[3][2] =
{
    { 1.0f, 2.800f },
    { 1.0f, 3.480f },
    { 2.0f, 3.140f }
};

enum
{
    DATA_PROVEDITOR_IN_COMBAT       = 0,
    DATA_PROVEDITOR_RESET,
    DATA_PROVEDITOR_DEAD,
    DATA_PROVEDITOR_REACHED,
    DATA_SLAVEDRIVER_RESET,
    DATA_SLAVEDRIVER_DEAD
};

struct ProveditorSquad
{
    ProveditorSquad()
    {
        SlaveDriverGUIDs.resize(2);
        SlaveGUIDs.resize(3);
        ToDespawn = 0;
    }

    GuidVector SlaveDriverGUIDs;
    GuidVector SlaveGUIDs;
    time_t ToDespawn;
};

const Position TheFirelordCenariusSP = { 3954.5f, -2825.82f, 618.8303f, 5.026548f };

enum
{
    ACTION_THE_FIRELORD_CENARIUS_DIED           = 1,
    ACTION_THE_FIRELORD_RAGNAROS_DEFEATED,
    ACTION_THE_FIRELORD_START,

    NPC_CENARIUS                                = 40803,
    NPC_RAGNAROS                                = 40793
};

class zone_mount_hyjal : public WorldMapZoneScript
{
public:
    zone_mount_hyjal() : WorldMapZoneScript("zone_mount_hyjal") { }

private:
    struct worldzone_script_impl : public WorldZoneScript
    {
        worldzone_script_impl() : WorldZoneScript(), theFirelordTimer(0), theFirelordInProgress(false) { }

        enum
        {
            NPC_TWILIGHT_PROVEDITOR                 = 39436,
            NPC_TWILIGHT_SLAVEDRIVER                = 39438,
            NPC_TWILIGHT_SLAVE                      = 39431,

            SPELL_SUMMON_TWILIGHT_SUPPLIES          = 73959,
            SPELL_TWILIGHT_BURDEN                   = 73918,

            EVENT_SPAWN_PROVEDITOR_SQUAD            = 1,
            EVENT_THE_FIRELORD_SPAWN_CENARIUS,
            EVENT_THE_FIRELORD_UPDATE_TIMER,

            AREA_THE_HATCHERY                       = 5050,

            NPC_BOUND_TORTOLLA                      = 40341,

            WORLD_STATE_THE_FIRELORD_BEGUN          = 5140,
            WORLD_STATE_THE_FIRELORD_TIMER_ENABLE   = 5144,
            WORLD_STATE_THE_FIRELORD_TIMER          = 5146
        };

        void Initialize() override
        {
            if (Creature* cenarius = GetMap()->SummonCreature(NPC_CENARIUS, TheFirelordCenariusSP))
                cenarius->setActive(true);
        }

        void OnPlayerEnterZone(Player* player) override
        {
            if (events.GetTimeUntilEvent(EVENT_SPAWN_PROVEDITOR_SQUAD) > 40000)
                events.RescheduleEvent(EVENT_SPAWN_PROVEDITOR_SQUAD, 1000);
        }

        void OnPlayerLeaveZone(Player* player) override
        {
            if (m_players.empty())
                events.CancelEvent(EVENT_SPAWN_PROVEDITOR_SQUAD);
        }

        void OnPlayerEnterArea(Player* player, uint32 areaId) override
        {
            if (areaId == 5067)
            {
                if (theFirelordTimer)
                    player->SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER_ENABLE, 1);
                else if (theFirelordInProgress)
                    player->SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_BEGUN, 1);
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (creature->GetAreaId() == AREA_THE_HATCHERY && creature->GetSightDistance() < 330.0f)
                creature->SetSightDistance(330.0f);

            switch (creature->GetEntry())
            {
                case NPC_BOUND_TORTOLLA:
                    creature->SetObjectScale(1.0f);
                    break;
            }
        }
        
        void SetGuidData(uint32 data, ObjectGuid guid) override
        {
            switch (data)
            {
                case DATA_PROVEDITOR_IN_COMBAT:
                    if (Creature* proveditor = GetCreature(guid))
                    {
                        auto squad = squads.find(guid);
                        if (proveditor->GetVictim() && squad != squads.end())
                        {
                            for (auto& g : squad->second.SlaveDriverGUIDs)
                            {
                                if (Creature* driver = GetCreature(g))
                                {
                                    if (!driver->IsInCombat() && driver->IsAIEnabled())
                                    {
                                        driver->StopMovingAndDisableMovementGenerators();
                                        driver->AI()->AttackStart(proveditor->GetVictim());
                                    }
                                }
                            }

                            for (auto& g : squad->second.SlaveGUIDs)
                            {
                                if (Creature* slave = GetCreature(g))
                                    slave->StopMovingAndDisableMovementGenerators();
                            }
                        }
                    }
                    break;
                case DATA_PROVEDITOR_RESET:
                    if (Creature* proveditor = GetCreature(guid))
                    {
                        auto squad = squads.find(guid);
                        if (squad != squads.end())
                        {
                            for (auto& g : squad->second.SlaveDriverGUIDs)
                            {
                                if (Creature* driver = GetCreature(g))
                                {
                                    if (driver->IsInCombat() && proveditor->IsAIEnabled())
                                        proveditor->AI()->AttackStart(driver->GetVictim());
                                }
                            }

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* slave = GetCreature(squad->second.SlaveGUIDs[i]))
                                {
                                    slave->StopMovingAndDisableMovementGenerators();
                                    slave->GetMotionMaster()->MoveFollow(proveditor, SlaveFollowData[i][0], SlaveFollowData[i][1]);
                                }
                            }
                        }
                    }
                    break;
                case DATA_SLAVEDRIVER_RESET:
                    for (auto& squad : squads)
                    {
                        for (auto& g : squad.second.SlaveDriverGUIDs)
                        {
                            if (g == guid)
                            {
                                Creature* proveditor = GetCreature(squad.first);
                                if (!proveditor || proveditor->isDead())
                                    return;

                                for (uint8 i = 0; i < 2; i++)
                                {
                                    Creature* slaveDriver = GetCreature(squad.second.SlaveDriverGUIDs[i]);
                                    if (!slaveDriver || slaveDriver->isDead())
                                        continue;

                                    if (proveditor->IsInCombat() && slaveDriver->IsAIEnabled())
                                        slaveDriver->AI()->AttackStart(proveditor->GetVictim());
                                    else
                                        slaveDriver->GetMotionMaster()->MoveFollow(proveditor, SlaveDriverFollowData[i][0], SlaveDriverFollowData[i][1]);
                                }

                                return;
                            }
                        }
                    }
                    break;
                case DATA_PROVEDITOR_DEAD:
                    if (Creature* proveditor = GetCreature(guid))
                    {
                        auto squad = squads.find(guid);
                        if (squad != squads.end())
                        {
                            bool slavesRun = true;

                            squad->second.ToDespawn = time(0) + 30000;
                            for (auto& g : squad->second.SlaveDriverGUIDs)
                            {
                                if (Creature* slaveDriver = GetCreature(g))
                                    if (slaveDriver->IsAlive())
                                        slavesRun = false;
                            }

                            if (slavesRun)
                            {
                                for (auto& g : squad->second.SlaveGUIDs)
                                {
                                    if (Creature* slave = GetCreature(g))
                                        DespawnTwilightSlave(slave);
                                }
                            }
                        }
                    }
                    break;
                case DATA_SLAVEDRIVER_DEAD:
                    for (auto& squad : squads)
                    {
                        for (auto& g : squad.second.SlaveDriverGUIDs)
                        {
                            if (g == guid)
                            {
                                squad.second.ToDespawn = time(0) + 30000;

                                bool slavesRun = true;

                                if (Creature* proveditor = GetCreature(squad.first))
                                    if (proveditor->IsAlive())
                                        slavesRun = false;

                                for (uint8 i = 0; i < 2; i++)
                                {
                                    if (Creature* slaveDriver = GetCreature(squad.second.SlaveDriverGUIDs[i]))
                                        if (slaveDriver->IsAlive())
                                            slavesRun = false;
                                }

                                if (slavesRun)
                                {
                                    for (auto& g : squad.second.SlaveGUIDs)
                                    {
                                        if (Creature* slave = GetCreature(g))
                                            DespawnTwilightSlave(slave);
                                    }
                                }
                                return;
                            }
                        }
                    }
                    break;
                case DATA_PROVEDITOR_REACHED:
                    if (Creature* proveditor = GetCreature(guid))
                    {
                        auto squad = squads.find(guid);
                        if (squad != squads.end())
                        {
                            DespawnCreatureContainer(squad->second.SlaveDriverGUIDs);
                            DespawnCreatureContainer(squad->second.SlaveGUIDs);
                            proveditor->DespawnOrUnsummon();
                            squads.erase(squad);
                        }
                    }
                    break;
            }
        }

        void DespawnTwilightSlave(Creature* slave)
        {
            slave->CastSpell(slave, SPELL_SUMMON_TWILIGHT_SUPPLIES, true);
            slave->RemoveAurasDueToSpell(SPELL_TWILIGHT_BURDEN);
            Position pos = slave->GetNearPosition(10.0f, float(-M_PI));
            slave->GetMotionMaster()->MoveSplinePoint(pos, 6.0f, false);
            slave->DespawnOrUnsummon(slave->GetSplineDuration());
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_THE_FIRELORD_START:
                    theFirelordInProgress = true;
                    SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_BEGUN, 1, 5067);
                    break;
                case ACTION_THE_FIRELORD_CENARIUS_DIED:
                    theFirelordInProgress = false;
                    theFirelordTimer = 30000;
                    SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER, 30, 5067);
                    SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER_ENABLE, 1, 5067);
                    events.ScheduleEvent(EVENT_THE_FIRELORD_UPDATE_TIMER, 1000);
                    events.ScheduleEvent(EVENT_THE_FIRELORD_SPAWN_CENARIUS, 30000);
                    break;
                case ACTION_THE_FIRELORD_RAGNAROS_DEFEATED:
                    for (GuidSet::iterator itr = m_players.begin(); itr != m_players.end(); ++itr)
                    {
                        if (Player* player = ObjectAccessor::FindPlayer(*itr))
                            if (player->GetAreaId() == 5067)
                                player->KilledMonsterCredit(NPC_RAGNAROS);
                    }

                    theFirelordInProgress = false;
                    theFirelordTimer = 120000;
                    SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER, 120, 5067);
                    SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER_ENABLE, 1, 5067);
                    events.ScheduleEvent(EVENT_THE_FIRELORD_UPDATE_TIMER, 1000);
                    events.ScheduleEvent(EVENT_THE_FIRELORD_SPAWN_CENARIUS, 120000);
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            if (events.Empty())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SPAWN_PROVEDITOR_SQUAD:
                    {
                        if (Creature* proveditor = GetMap()->SummonCreature(NPC_TWILIGHT_PROVEDITOR, TwilightProveditorSPs[0]))
                        {
                            proveditor->SetPhaseMask(8388609, true);
                            proveditor->setActive(true);

                            ProveditorSquad squad;

                            for (uint8 i = 0; i < 2; i++)
                            {
                                if (Creature* driver = GetMap()->SummonCreature(NPC_TWILIGHT_SLAVEDRIVER, TwilightProveditorSPs[i + 1]))
                                {
                                    driver->GetMotionMaster()->MoveFollow(proveditor, SlaveDriverFollowData[i][0], SlaveDriverFollowData[i][1]);
                                    squad.SlaveDriverGUIDs[i] = driver->GetGUID();
                                }
                            }

                            for (uint8 i = 0; i < 3; i++)
                            {
                                if (Creature* slave = GetMap()->SummonCreature(NPC_TWILIGHT_SLAVE, TwilightProveditorSPs[i + 3]))
                                {
                                    slave->GetMotionMaster()->MoveFollow(proveditor, SlaveFollowData[i][0], SlaveFollowData[i][1]);
                                    squad.SlaveGUIDs[i] = slave->GetGUID();
                                }
                            }

                            squads.insert(std::make_pair(proveditor->GetGUID(), squad));
                        }

                        events.ScheduleEvent(EVENT_SPAWN_PROVEDITOR_SQUAD, 40000);
                        break;
                    case EVENT_THE_FIRELORD_UPDATE_TIMER:
                        if (theFirelordTimer <= 1000)
                            theFirelordTimer -= 1000;
                        else
                            theFirelordTimer = 0;

                        SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER, theFirelordTimer / 1000, 5067);
                        events.ScheduleEvent(EVENT_THE_FIRELORD_UPDATE_TIMER, 1000);
                        break;
                    case EVENT_THE_FIRELORD_SPAWN_CENARIUS:
                        theFirelordTimer = 0;
                        events.CancelEvent(EVENT_THE_FIRELORD_UPDATE_TIMER);

                        if (Creature* cenarius = GetMap()->SummonCreature(NPC_CENARIUS, TheFirelordCenariusSP))
                            cenarius->setActive(true);
                        
                        SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER, theFirelordTimer, 5067);
                        SendUpdateWorldState(WORLD_STATE_THE_FIRELORD_TIMER_ENABLE, 0, 5067);
                        break;
                    }
                }
            }
        }

    private:
        EventMap events;
        std::map<ObjectGuid, ProveditorSquad> squads;
        uint32 theFirelordTimer;
        bool theFirelordInProgress;
    };

    WorldZoneScript* GetWorldZoneScript() const
    {
        return new worldzone_script_impl();
    }
};

class npc_twilight_proveditor : public CreatureScript
{
public:
    npc_twilight_proveditor() : CreatureScript("npc_twilight_proveditor") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_UPPERCUT          = 80182,
            EVENT_UPPERCUT          = 1
        };

        void EnterCombat(Unit* /*who*/) override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->SetGuidData(DATA_PROVEDITOR_IN_COMBAT, me->GetGUID());

            events.ScheduleEvent(EVENT_UPPERCUT, 5000);
        }

        void JustReachedHome() override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->SetGuidData(DATA_PROVEDITOR_RESET, me->GetGUID());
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
                    case EVENT_UPPERCUT:
                        DoCastVictim(SPELL_UPPERCUT);
                        events.ScheduleEvent(EVENT_UPPERCUT, 12000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type = WAYPOINT_MOTION_TYPE && id == 19)
            {
                if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                    wzs->SetGuidData(DATA_PROVEDITOR_REACHED, me->GetGUID());
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->SetGuidData(DATA_PROVEDITOR_DEAD, me->GetGUID());
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_twilight_slavedriver : public CreatureScript
{
public:
    npc_twilight_slavedriver() : CreatureScript("npc_twilight_slavedriver") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        
        void EnterCombat(Unit* /*who*/) override
        {
            me->SetHomePosition(me->GetPosition());
            me->CallForHelp(20.0f);
        }

        void JustReachedHome() override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->SetGuidData(DATA_SLAVEDRIVER_RESET, me->GetGUID());
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->SetGuidData(DATA_SLAVEDRIVER_DEAD, me->GetGUID());
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

/*######
# npc_marion_wormwing
######*/

class go_harpy_signal_fire : public GameObjectScript
{
public:
    go_harpy_signal_fire() : GameObjectScript("go_harpy_signal_fire") { }

private:

    enum
    {
        SPELL_SMOKED_OUT                     = 79203,
        SPELL_SUMMON_MARION_WORMWING         = 77041
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (player->HasAura(SPELL_SMOKED_OUT))
            return true;

        player->CastSpell(player, SPELL_SUMMON_MARION_WORMWING, true);
        return false;
    }
};

class ThisaleeFlyAwayEvent : public BasicEvent
{
public:
    ThisaleeFlyAwayEvent(Creature* owner) : thisalee(owner) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        thisalee->RemoveAurasDueToSpell(76863);
        thisalee->GetMotionMaster()->MoveSplinePoint(4948.995f, -2584.807f, 1438.386f, 4.0f, false, true);
        thisalee->DespawnOrUnsummon(thisalee->GetSplineDuration());
        return true;
    }

private:
    Creature* thisalee;
};

class npc_marion_wormwing : public CreatureScript
{
public:
    npc_marion_wormwing() : CreatureScript("npc_marion_wormwing") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_marion_wormwingAI (creature);
    }

    enum
    {
        SPELL_SMOKED_OUT                    = 79203,
        SPELL_AMBUSHED_BY_THISALEE          = 76835,
        SPELL_THISALEE_TRANSFORM_AURA       = 76863,
        SPELL_HOLDING_HOSTAGE               = 76868,
        SPELL_RIDE_VEHICLE                  = 57346,
        SPELL_BACKHAND                      = 76893,

        MENU_ID_1                           = 11461, // First Menu (2)
        MENU_ID_2                           = 11462, // Response to "Why are you stealing eggs?" (1)
        MENU_ID_3                           = 11463, // Response to "Who? Who are you giving the eggs to?" (1)
        MENU_ID_4                           = 11464, // Response to "Brood of the Earth-Warder... you answer to a black dragon? Give me a name!" (2)

        GOSSIP_TEXT_1                       = 15982,
        GOSSIP_TEXT_2                       = 15987,
        GOSSIP_TEXT_3                       = 15988,
        GOSSIP_TEXT_4                       = 15989,

        GOSSIP_ACTION_HIT                   = GOSSIP_ACTION_INFO_DEF + 1,
        GOSSIP_ACTION_ASK_1,
        GOSSIP_ACTION_ASK_2,
        GOSSIP_ACTION_ASK_3,
        GOSSIP_ACTION_KILL,
        GOSSIP_ACTION_FREE,

        ACTION_ENABLE_GOSSIP                = 100,
        ACTION_KILL,
        ACTION_FREE,

        NPC_KILL_CREDIT_CAPTURED            = 41169,
        NPC_KILL_CREDIT_INTERROGATED        = 41170
    };

    bool OnGossipHello(Player* player, Creature* creature)
    {
        player->ADD_GOSSIP_ITEM_DB(MENU_ID_1, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_HIT);
        player->ADD_GOSSIP_ITEM_DB(MENU_ID_1, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_ASK_1);
        player->SEND_GOSSIP_MENU(GOSSIP_TEXT_1, creature->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();

        switch (action)
        {
            case GOSSIP_ACTION_HIT:
                if (Creature* thisalee = creature->GetVehicleCreatureBase())
                    thisalee->AI()->Talk(1, player->GetGUID());

                player->CastSpell(creature, SPELL_BACKHAND, true);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_1, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_HIT);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_1, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_ASK_1);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_1, creature->GetGUID());
                break;
            case GOSSIP_ACTION_ASK_1:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_2, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_ASK_2);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_2, creature->GetGUID());
                break;
            case GOSSIP_ACTION_ASK_2:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_3, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_ASK_3);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_3, creature->GetGUID());
                break;
            case GOSSIP_ACTION_ASK_3:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_4, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_KILL);
                player->ADD_GOSSIP_ITEM_DB(MENU_ID_4, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_FREE);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_4, creature->GetGUID());
                break;
            case GOSSIP_ACTION_KILL:
                creature->AI()->DoAction(ACTION_KILL);
                break;
            case GOSSIP_ACTION_FREE:
                creature->AI()->DoAction(ACTION_FREE);
                break;
        }

        return true;
    }

    struct npc_marion_wormwingAI : public ScriptedAI
    {
        npc_marion_wormwingAI(Creature * creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            me->CastSpell(summoner, SPELL_SMOKED_OUT);
            Talk(0, summoner->GetGUID());
            AttackStart(summoner);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if(me->HealthBelowPctDamaged(10, damage) && me->GetReactState() == REACT_AGGRESSIVE)
            {
                damage = me->GetHealth() - (me->GetMaxHealth() / 10);
                me->CombatStop(true);
                me->DeleteThreatList();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                me->SetReactState(REACT_PASSIVE);
                me->setFaction(35);
                DoCast(SPELL_AMBUSHED_BY_THISALEE);

                if (me->IsSummon())
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        if (Player* player = summoner->ToPlayer())
                            player->RewardPlayerAndGroupAtEvent(NPC_KILL_CREDIT_CAPTURED, player);
                    }
                }
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            Position pos;
            me->GetNearPosition(pos, 0.5f, me->GetRelativeAngle(summoned));
            summoned->GetMotionMaster()->MoveSplinePoint(pos, 4.0f, false, true);
            summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_THISALEE_TRANSFORM_AURA, summoned->GetGUID()), summoned->m_Events.CalculateTime(summoned->GetSplineDuration() + 200));
            summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_HOLDING_HOSTAGE, summoned->GetGUID()), summoned->m_Events.CalculateTime(summoned->GetSplineDuration() + 400));
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_RIDE_VEHICLE, summoned->GetGUID()), me->m_Events.CalculateTime(summoned->GetSplineDuration() + 400));
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENABLE_GOSSIP), me->m_Events.CalculateTime(summoned->GetSplineDuration() + 400));
            summoned->m_Events.AddEvent(new DelayEventTalkTo(summoned, 0, me->GetGUID(), false), summoned->m_Events.CalculateTime(summoned->GetSplineDuration() + 800));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_ENABLE_GOSSIP:
                    me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    break;
                case ACTION_KILL:
                    if (Creature* thisalee = me->GetVehicleCreatureBase())
                    {
                        if (me->IsSummon())
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                if (Player* player = summoner->ToPlayer())
                                {
                                    thisalee->RemoveAurasDueToSpell(SPELL_HOLDING_HOSTAGE);
                                    player->RewardPlayerAndGroupAtEvent(NPC_KILL_CREDIT_INTERROGATED, player);
                                    thisalee->m_Events.AddEvent(new DelayEventTalkTo(thisalee, 2, player->GetGUID(), false), thisalee->m_Events.CalculateTime(1000));
                                    thisalee->m_Events.AddEvent(new DelayEventTalkTo(thisalee, 4, player->GetGUID(), false), thisalee->m_Events.CalculateTime(6000));
                                    thisalee->m_Events.AddEvent(new ThisaleeFlyAwayEvent(thisalee), thisalee->m_Events.CalculateTime(5000));
                                    me->ExitVehicle();
                                    thisalee->DealDamage(me, me->GetHealth());
                                    me->DespawnOrUnsummon(10000);
                                }
                            }
                        }
                    }
                    break;
                case ACTION_FREE:
                    if (Creature* thisalee = me->GetVehicleCreatureBase())
                    {
                        if (me->IsSummon())
                        {
                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            {
                                if (Player* player = summoner->ToPlayer())
                                {
                                    thisalee->RemoveAurasDueToSpell(SPELL_HOLDING_HOSTAGE);
                                    player->RewardPlayerAndGroupAtEvent(NPC_KILL_CREDIT_INTERROGATED, player);
                                    thisalee->m_Events.AddEvent(new DelayEventTalkTo(thisalee, 3, player->GetGUID(), false), thisalee->m_Events.CalculateTime(1000));
                                    thisalee->m_Events.AddEvent(new DelayEventTalkTo(thisalee, 4, player->GetGUID(), false), thisalee->m_Events.CalculateTime(6000));
                                    thisalee->m_Events.AddEvent(new ThisaleeFlyAwayEvent(thisalee), thisalee->m_Events.CalculateTime(5000));
                                    me->ExitVehicle();
                                    Position pos;
                                    me->GetNearPosition(pos, 10.0f, 0.0f);
                                    pos.m_positionZ += 10.0f;
                                    me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false, true);
                                    me->DespawnOrUnsummon(me->GetSplineDuration());
                                }
                            }
                        }
                    }
                    break;
            }
        }
    };
};

class at_nemesis_crystal : public AreaTriggerScript
{
public:
    at_nemesis_crystal() : AreaTriggerScript("at_nemesis_crystal") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
    {
        if (player->GetQuestStatus(25915) != QUEST_STATUS_INCOMPLETE)
            return true;

        std::list<Creature*> turtles;
        player->GetCreatureListWithEntryInGrid(turtles, 41581, 30.0f);
        if (turtles.empty())
            return true;

        for (Creature* turtle : turtles)
        {
            if (turtle->IsSummon() && turtle->ToTempSummon()->GetSummonerGUID() == player->GetGUID())
            {
                if (Creature* crystal = GetClosestCreatureWithEntry(player, 38821, 15.0f))
                {
                    turtle->StopMovingAndDisableMovementGenerators();
                    float fX, fY, fZ;
                    crystal->GetContactPoint(turtle, fX, fY, fZ, 3.0f);
                    turtle->GetMotionMaster()->MoveSplinePoint(fX, fY, fZ, 0.0f, false);
                    turtle->m_Events.AddEvent(new DelayEventCastSpell(turtle, 77753, crystal->GetGUID()), turtle->m_Events.CalculateTime(turtle->GetSplineDuration() + 100));
                    turtle->AI()->SetData(2, turtle->GetSplineDuration() + 6000);
                }
                break;
            }
        }

        return true;
    }
};

class npc_child_of_tortolla : public CreatureScript
{
public:
    npc_child_of_tortolla() : CreatureScript("npc_child_of_tortolla") { }

    enum
    {
        DATA_NEMESIS                = 1,
        DATA_PAUSE,

        EVENT_FOLLOW_PLAYER         = 1
    };

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }
        
        void IsSummonedBy(Unit* who)
        {
            playerGUID = who->GetGUID();
            events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 0);
        }

        void SetData(uint32 type, uint32 data)
        {
            if (type == DATA_PAUSE)
                events.RescheduleEvent(EVENT_FOLLOW_PLAYER, data);
        }

        void OnDespawn() override
        {
            if (Player* owner = ObjectAccessor::GetPlayer(*me, playerGUID))
                owner->RemoveAurasDueToSpell(77736);
        }

        void JustDied(Unit* /*who*/) override
        {
            if (Player* owner = ObjectAccessor::GetPlayer(*me, playerGUID))
                owner->RemoveAurasDueToSpell(77736);

            me->DespawnOrUnsummon(10000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_FOLLOW_PLAYER)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGUID);
                if (!player || player->GetQuestStatus(25923) == QUEST_STATUS_REWARDED)
                {
                    me->DespawnOrUnsummon();
                    return;
                }

                if (!me->isMoving() || !me->IsWithinDist(player, 10.0f))
                {
                    me->SetSpeed(MOVE_RUN, player->GetSpeed(player->IsFlying() ? MOVE_FLIGHT : MOVE_RUN) / 6.5f);
                    me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
                }

                events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 1000);
            }
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl (creature);
    }
};

class npc_hyjal_baron_geddon : public CreatureScript
{
public:
    npc_hyjal_baron_geddon() : CreatureScript("npc_hyjal_baron_geddon") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_GALROND                 = 40148,

            SPELL_INFERNO               = 74813,
            SPELL_INFERNO_PING          = 75072,

            EVENT_INFERNO_PING          = 1,
            EVENT_INFERNO
        };

        void Reset() override
        {        
            SetCombatMovement(false);
            me->GetMotionMaster()->MoveRandom(1.0f);
        }

        void AttackStart(Unit* who) override
        {
            AttackStartNoMove(who);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->StopMovingAndDisableMovementGenerators();
            events.ScheduleEvent(EVENT_INFERNO_PING, 10000);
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
                    case EVENT_INFERNO_PING:
                        DoCast(SPELL_INFERNO_PING);
                        events.ScheduleEvent(EVENT_INFERNO, 1000);
                        break;
                    case EVENT_INFERNO:
                        DoCast(SPELL_INFERNO);
                        events.ScheduleEvent(EVENT_INFERNO_PING, 37000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
                damage = me->GetHealth() - 1;
        }

        bool CanAIAttack (const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_GALROND;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position GalrondMP = { 5430.816f, -2818.488f, 1516.576f, 1.583926f };

class npc_galrond_of_the_claw : public CreatureScript
{
public:
    npc_galrond_of_the_claw() : CreatureScript("npc_galrond_of_the_claw") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), running(false) { }

        enum
        {
            NPC_BARON_GEDDON            = 40147,

            SPELL_SWIPE                 = 74811,
            SPELL_INFERNO_PING          = 75072,

            EVENT_SWIPE                 = 1,

            EVENT_RUN_BACK
        };

        void Reset() override
        {
            running = false;
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            running = false;
            events.ScheduleEvent(EVENT_SWIPE, 10000);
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
                    case EVENT_SWIPE:
                        DoCastVictim(SPELL_SWIPE);
                        events.ScheduleEvent(EVENT_SWIPE, 12000);
                        break;
                    case EVENT_RUN_BACK:
                        running = false;
                        SetCombatMovement(true);
                        if (Creature* baron = me->FindNearestCreature(NPC_BARON_GEDDON, 100.0f))
                            me->GetMotionMaster()->MoveChase(baron);
                        else
                            me->GetMotionMaster()->MoveTargetedHome();
                        break;
                }
            }

            if (!running)
                DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth())
                damage = me->GetHealth() - 1;
        }

        bool CanAIAttack (const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_BARON_GEDDON;
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_INFERNO_PING)
            {
                Talk(urand(0, 5));
                SetCombatMovement(false);
                me->StopMovingAndDisableMovementGenerators();
                running = true;
                me->GetMotionMaster()->MoveSplinePoint(GalrondMP, 0.0f, false, false, who);
                events.DelayEvents(9000);
                events.ScheduleEvent(EVENT_RUN_BACK, 9000);
            }
        }

    private:
        EventMap events;
        bool running;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_weakening_baron_geddon : public SpellScriptLoader
{
public:
    spell_weakening_baron_geddon() : SpellScriptLoader("spell_weakening_baron_geddon") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnPeriodic(AuraEffect const* aurEff)
        {
            PreventDefaultAction();

            if (Unit* const caster = GetCaster())
            {
                caster->CastSpell(caster, 75193, true);
                if (caster->ToPlayer() && caster->ToPlayer()->GetQuestStatus(25464) == QUEST_STATUS_COMPLETE)
                    caster->CastSpell(caster, 82924, false);
            }
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

// Spell Feed Spawn Of Smolderos for Quest: Walking The Dog (25294)

enum eWalkingTheDogEntries
{
    SPELL_FEED_SPAWN_OF_SMOLDEROS   =   74142,
    NPC_SMOLDEROS                   =   39659,
    QUEST_WALKING_THE_DOG           =   25294,
    ZONE_DARKWHISPER_GORGE          =   4991,
    QUEST_CREDIT                    =   39673

};

class spell_feed_spawn_of_smolderos : public SpellScriptLoader
{
public:
    spell_feed_spawn_of_smolderos() : SpellScriptLoader("spell_feed_spawn_of_smolderos") { }

    class spell_feed_spawn_of_smolderos_SpellScript : public SpellScript
    {
        PrepareSpellScript(spell_feed_spawn_of_smolderos_SpellScript)

        bool Validate(SpellInfo const * /*spellInfo*/)
        {
            if (!sSpellMgr->GetSpellInfo(SPELL_FEED_SPAWN_OF_SMOLDEROS))
                return false;
            return true;
        }

        SpellCastResult CheckIfInZone()
        {
            Unit* caster = GetCaster();

            if(caster && caster->GetAreaId()==ZONE_DARKWHISPER_GORGE && SearchForSmolderos(caster))
                return SPELL_CAST_OK;
            else
                return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }

        void HandleDummy(SpellEffIndex /*effIndex*/)
        {
            if (Unit* caster = GetCaster())
                if (Player* player = caster->ToPlayer())
                {
                    player->KilledMonsterCredit(QUEST_CREDIT);
                }
        }

        bool SearchForSmolderos(Unit* caster)
        {
            std::list<Creature*> lSmolderos;
            caster->GetCreatureListWithEntryInGrid(lSmolderos,NPC_SMOLDEROS,10.0f);

            if(lSmolderos.size()>0)
                return true;
            else
                return false;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_feed_spawn_of_smolderos_SpellScript::CheckIfInZone);
            OnEffectHit += SpellEffectFn(spell_feed_spawn_of_smolderos_SpellScript::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_feed_spawn_of_smolderos_SpellScript();
    }
};

enum ElementaryQuest
{
    SPELL_AURA_OF_FIRE          = 74287,
    SPELL_AURA_OF_EARTH         = 74288,
    SPELL_AURA_OF_AIR           = 74290,
    SPELL_TWILIGHT_EMPOWERMENT  = 74292,
    SPELL_ELEMENTAL_BLAST       = 74294,
    SPELL_RESET_AURAS           = 74303,

    NPC_CRUCIBLE_OF_FIRE        = 39730,
    NPC_CRUCIBLE_OF_EARTH       = 39737,
    NPC_CRUCIBLE_OF_AIR         = 39736,
    NPC_CRUCIBLE_OF_WATER       = 39738,
    NPC_THE_MANIPULATOR         = 39756,
    GO_PORTAL_VISUAL            = 202724,

    QUEST_ELEMENTARY            = 25303,

    CRUCIBLES_CNT               = 4
};

struct CrucibleData
{
    uint32 npc_entry;
    uint32 aura_id;
};

static const CrucibleData crucibleData[CRUCIBLES_CNT] =
{
    {NPC_CRUCIBLE_OF_FIRE, SPELL_AURA_OF_FIRE},
    {NPC_CRUCIBLE_OF_EARTH, SPELL_AURA_OF_EARTH},
    {NPC_CRUCIBLE_OF_AIR, SPELL_AURA_OF_AIR},
    {NPC_CRUCIBLE_OF_WATER, SPELL_TWILIGHT_EMPOWERMENT}
};

static const Position summonPos = {5002.502441f, -2033.615845f, 1273.269653f, 0.517997f};

class npc_elementary_crucible : public CreatureScript
{
public:
    npc_elementary_crucible() : CreatureScript("npc_elementary_crucible") { }

private:
    class DespawnPortalEvent : public BasicEvent
    {
    public:
        DespawnPortalEvent(Unit &owner, ObjectGuid guid) : _owner(owner), _guid(guid) { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            if (GameObject * go = ObjectAccessor::GetGameObject(_owner, _guid))
                go->Delete();
            return true;
        }

    private:
        Unit &_owner;
        ObjectGuid _guid;
    };

    void FailQuest(Player * player)
    {
        player->CastSpell(player, SPELL_ELEMENTAL_BLAST, true);
        player->FailQuest(QUEST_ELEMENTARY);
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_ELEMENTARY) != QUEST_STATUS_INCOMPLETE)
            return true;

        int8 idx = -1;
        uint32 entry = creature->GetEntry();

        for (uint8 i = 0; i < CRUCIBLES_CNT; ++i)
        {
            if  (crucibleData[i].npc_entry == entry)
            {
                idx = i;
                break;
            }
        }

        if (idx < 0)
            return true;

        for (uint8 i = 0; i < idx; ++i)
        {
            if (!player->HasAura(crucibleData[i].aura_id))
            {
                FailQuest(player);
                return true;
            }
        }

        if (player->HasAura(crucibleData[idx].aura_id))
        {
            FailQuest(player);
            return true;
        }
        else
            player->CastSpell(player, crucibleData[idx].aura_id, true);

        if (idx == 2) // Air
        {
            if (GameObject * go = creature->SummonGameObject(GO_PORTAL_VISUAL, summonPos.GetPositionX(), summonPos.GetPositionY(), summonPos.GetPositionZ(), summonPos.GetOrientation(), 0.0f, 0.0f, 0.0f, 0.0f, 10000))
                creature->m_Events.AddEvent(new DespawnPortalEvent(*creature, go->GetGUID()), creature->m_Events.CalculateTime(10000));

            if (Creature* creature = player->SummonCreature(NPC_THE_MANIPULATOR, summonPos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000))
            {
                creature->AddThreat(player, 1.0f);
                creature->SetInCombatWith(player);
                player->SetInCombatWith(creature);
                creature->GetMotionMaster()->MoveChase(player, 10.0f);
            }
        }
        else if (idx == 3)
            player->CastSpell(player, SPELL_RESET_AURAS, true);

        return true;
    }
};

class spell_elementary_remove_auras : public SpellScriptLoader
{
    class spell_impl : public SpellScript
    {
        PrepareSpellScript(spell_impl)

        void HandleScript(SpellEffIndex /*effIndex*/)
        {
            if (Unit* victim  = GetHitUnit())
                if (uint32 spellId = (uint32) GetEffectValue())
                    victim->RemoveAurasDueToSpell(spellId);
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_1, SPELL_EFFECT_DUMMY);
            OnEffectHitTarget += SpellEffectFn(spell_impl::HandleScript, EFFECT_2, SPELL_EFFECT_DUMMY);
        }
    };

public:
    spell_elementary_remove_auras() : SpellScriptLoader("spell_elementary_remove_auras") { }

    SpellScript* GetSpellScript() const
    {
        return new spell_impl();
    }
};

class npc_the_manipulator : public CreatureScript
{
    enum
    {
        SAY_AGGRO,
        SAY_DEATH,

        SPELL_FIREBALL          = 9053,
        SPELL_IMMOLATE          = 11962
    };

    struct npc_the_manipulatorAI : public CasterAI
    {
        npc_the_manipulatorAI(Creature* creature) : CasterAI(creature) { }

        void Reset()
        {
            fireballTimer = urand(5000, 6000);
            immolateTimer = urand(2000, 3000);
        }

        void EnterCombat(Unit* victim)
        {
            Talk(SAY_AGGRO, victim->GetGUID());
        }

        void JustDied(Unit *)
        {
            Talk(SAY_DEATH);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            if (!me->HasUnitState(UNIT_STATE_CASTING))
            {
                if (immolateTimer <= diff)
                {
                    DoCastVictim(SPELL_IMMOLATE);
                    immolateTimer = urand(10000, 15000);
                    return;
                }

                if (fireballTimer <= diff)
                {
                    DoCastVictim(SPELL_FIREBALL);
                    fireballTimer = 3000;
                    return;
                }
            }

            if (fireballTimer > diff)
                fireballTimer -= diff;

            if (immolateTimer > diff)
                immolateTimer -= diff;
        }
    private:
        uint32 fireballTimer;
        uint32 immolateTimer;
    };
public:
    npc_the_manipulator() : CreatureScript("npc_the_manipulator") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_the_manipulatorAI(creature);
    }
};

enum HyjalBearCub
{
    SPELL_CLIMB_UP = 74922,
    SPELL_CLIMB_DOWN = 74974,
    SPELL_CLIMB_DOWN_2 = 75070,

    SPELL_VISUAL_SEATS = 75092,
    SPELL_CLIMD_AURA = 74920,

    LAST_SEAT = 3,

    BEAR_ITEM = 54439
};

class spell_climb_up_down : public SpellScriptLoader
{
    public:
        spell_climb_up_down() : SpellScriptLoader("spell_climb_up_down") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();
                uint32 spellId = GetSpellInfo()->Id;

                if (!target || !caster)
                    return;

                uint32 currentSeat = 0;
                Unit* passenger = NULL;
                Vehicle* veh = caster->GetVehicleKit();

                for (int i = 0; i < 4; ++i)
                {
                    passenger = veh->GetPassenger(i);

                    if (passenger)
                    {
                        currentSeat = i;
                        break;
                    }
                }

                if (!passenger)
                    return;

                switch (spellId)
                {
                    case SPELL_CLIMB_UP:
                        {
                            if (currentSeat + 1 > LAST_SEAT)
                            {
                                Unit* nextVehicle = caster->GetVehicleKit()->GetPassenger(LAST_SEAT + 1);
                                passenger->ExitVehicle();
                                passenger->EnterVehicle(nextVehicle, 0);
                                passenger->RemoveAurasDueToSpell(SPELL_CLIMD_AURA);
                            }
                            else
                            {
                                caster->CastSpell(passenger, SPELL_VISUAL_SEATS);
                                passenger->ChangeSeat(currentSeat + 1);
                            }
                        }
                        break;
                    case SPELL_CLIMB_DOWN:
                        {
                             if (currentSeat == 0)
                             {
                                 passenger->ExitVehicle();
                                 passenger->RemoveAurasDueToSpell(SPELL_CLIMD_AURA);
                                 Player* player = passenger->ToPlayer();

                                 if (player->HasItemCount(BEAR_ITEM, 1))
                                     player->DestroyItemCount(BEAR_ITEM, 1, true);
                             }
                             else
                             {
                                 caster->CastSpell(passenger, SPELL_VISUAL_SEATS);
                                 passenger->ChangeSeat(currentSeat - 1);
                             }
                        }
                        break;
                    case SPELL_CLIMB_DOWN_2:
                        passenger->ExitVehicle();
                        passenger->EnterVehicle(caster->GetVehicleCreatureBase(), LAST_SEAT);
                        caster->GetVehicleCreatureBase()->AddAura(SPELL_CLIMD_AURA, passenger);
                        break;
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_climbing_tree : public CreatureScript
{
    public:
       npc_climbing_tree() : CreatureScript("npc_climbing_tree") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        enum
        {
            ACTION_SUMMON_VEHICLE = 1
        };

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void InitializeAI()
            {
                me->SetControlled(true, UNIT_STATE_ROOT);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_VEHICLE), me->m_Events.CalculateTime(1000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SUMMON_VEHICLE)
                {
                    TempSummon* accessory = me->SummonCreature(40250, *me, TempSummonType(TEMPSUMMON_DEAD_DESPAWN), 0);
                    if (!accessory)
                        return;

                    accessory->EnterVehicle(me, LAST_SEAT + 1);
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seat)
            {
                float x, y, z;
                enterPos.GetPosition(x, y, z);
                x *= 5;
                y *= 5;
                z *= 5;
                passenger->m_movementInfo.transport.pos.Relocate(x, y, z);
                enterPos.Relocate(x, y, z);
            }
        };
};

class npc_treetop : public CreatureScript
{
    public:
       npc_treetop() : CreatureScript("npc_treetop") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            void InitializeAI()
            {
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_FULL_SPEED_PITCHING);
                me->AddExtraUnitMovementFlag(MOVEMENTFLAG2_ALWAYS_ALLOW_PITCHING);
                //me->SetControlled(true, UNIT_STATE_ROOT);
            }

            void PassengerBoarded(Unit* passenger, int8 seatId, bool apply)
            {
                if (passenger->GetTypeId() == TYPEID_PLAYER)
                {
                    passenger->SetTarget(ObjectGuid::Empty);
                    passenger->ToPlayer()->SetSelection(ObjectGuid::Empty);
                    me->SendClearTarget();
                }
            }
        };
};

class npc_soft_bunny : public CreatureScript
{
    public:
       npc_soft_bunny() : CreatureScript("npc_soft_bunny") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void SpellHit(Unit* who, SpellInfo const* spell)
            {
                // Unsure if this can return NULL or not, better safe than sorry
                if (!who)
                    return;

                // Store GetCharmer result, as it's an objectaccessor call
                Unit* charmer = who->GetCharmer();
                if (!charmer)
                    return;

                if (!charmer->ToPlayer())
                    return;

                if (spell->Id == 75139)
                {
                    DoCastAOE(75119);
                    charmer->ToPlayer()->KilledMonsterCredit(40284);
                }
            }
        };
};

class npc_rescued_bear_cub : public CreatureScript
{
    public:
        npc_rescued_bear_cub() : CreatureScript("npc_rescued_bear_cub") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->GetMotionMaster()->MoveRandom(10.f);
            }
        };
};

class spell_get_rid_of_bear : public SpellScriptLoader
{
    public:
        spell_get_rid_of_bear() : SpellScriptLoader("spell_get_rid_of_bear") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void EffectDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    Player* player = target->ToPlayer();

                    if (!player)
                        return;

                    player->DestroyItemCount(BEAR_ITEM, 1, true);
                    player->VehicleSpellInitialize();
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::EffectDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_hyjal_bear_cub : public CreatureScript
{
    public:
        npc_hyjal_bear_cub() : CreatureScript("npc_hyjal_bear_cub") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void OnSpellClick(Unit* /*who*/, bool& /**/)
            {
                me->DespawnOrUnsummon(0);
            }
        };
};

GOPosition const FlamePositions[11] =
{
    { 5762.307f, -3285.710f, 1607.487f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5767.491f, -3286.856f, 1604.598f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5763.712f, -3281.502f, 1605.107f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5781.790f, -3303.740f, 1607.733f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5772.796f, -3307.984f, 1604.598f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5772.169f, -3288.177f, 1610.019f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5779.661f, -3303.783f, 1604.636f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5772.150f, -3282.380f, 1604.770f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5751.010f, -3293.180f, 1604.630f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5785.219f, -3292.889f, 1605.573f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 5759.410f, -3285.170f, 1604.830f, 0.f, 0.f, 0.f, 0.f, 0.f }
};

class npc_emerald_flameweaver : public CreatureScript
{
public:
    npc_emerald_flameweaver() : CreatureScript("npc_emerald_flameweaver") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FIRE                  = 76205,
            GO_FLAME                    = 203065,
            ACTION_SPAWN_FLAMES         = 1
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPAWN_FLAMES), me->m_Events.CalculateTime(4000));
            me->GetMotionMaster()->MoveSplinePath(1, true, false, 12.0f);
            me->DespawnOrUnsummon(me->GetSplineDuration());
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_SPAWN_FLAMES)
            {
                DoCast(me, SPELL_FIRE, true);

                if (Unit* owner = me->GetCharmerOrOwner())
                {
                    if (Player* player = owner->ToPlayer())
                    {
                        for (int i = 0; i < 11; ++i)
                        {
                            if (GameObject* flame = me->SummonGameObject(GO_FLAME, FlamePositions[i]))
                            {
                                flame->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());
                                flames.push_back(flame->GetGUID());
                            }
                        }

                        player->KilledMonsterCredit(me->GetEntry());
                    }
                }
            }
        }

        void OnDespawn()
        {
            DespawnGOContainer(flames);
        }

        void UpdateAI(uint32 diff) override { }

    private:
        GuidVector flames;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_captain_saynna_stormrunner : public CreatureScript
{
public:
    npc_captain_saynna_stormrunner() : CreatureScript("npc_captain_saynna_stormrunner") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_THROUGH_THE_DREAM         = 25325,
            SPELL_SUMMON_FANDRAL            = 74894
        };

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_THROUGH_THE_DREAM)
                player->CastSpell(player, SPELL_SUMMON_FANDRAL, true);
        }
    };
};

class npc_barrow_dens_fandral : public CreatureScript
{
public:
    npc_barrow_dens_fandral() : CreatureScript("npc_barrow_dens_fandral") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_THROUGH_THE_DREAM     = 25325,
            NPC_ALYSRA                  = 40178
        };

        void InitializeAI() override
        {
            if (me->IsSummon())
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->GetMotionMaster()->MoveFollow(me->ToTempSummon()->GetSummoner(), PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
            }
        }
        
        void MoveInLineOfSight(Unit* who) override
        {
            if (me->IsSummon() && who->GetEntry() == NPC_ALYSRA && who->IsWithinDist(me, 15.0f))
            {
                if (Unit* owner = me->ToTempSummon()->GetSummoner())
                {
                    if (Player* player = owner->ToPlayer())
                        player->GroupEventHappens(QUEST_THROUGH_THE_DREAM, player);

                    me->DespawnOrUnsummon();
                }
            }
        }
    };
};

const Position YseraDruidsPositions[3] =
{ 
    { 5496.153f, -3570.453f, 1569.338f, 2.234021f },
    { 5498.893f, -3566.465f, 1569.337f, 2.617994f },
    { 5492.718f, -3572.681f, 1569.338f, 1.518436f }
};

class DelayEventSummonImage : public BasicEvent
{
public:
    DelayEventSummonImage(Creature* creature, uint32 id, ObjectGuid playerGUID, Position p) : ysera(creature), imageId(id), m_playerGUID(playerGUID), pos(p) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        if (Creature* image = ysera->SummonCreature(imageId, pos, TEMPSUMMON_TIMED_DESPAWN, 8000))
        {
            image->SetDisableGravity(true);
            image->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            image->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            image->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, m_playerGUID);
        }
        return true;
    }

private:
    Creature* ysera;
    ObjectGuid m_playerGUID;
    uint32 imageId;
    Position pos;
};

const Position ImagePositions[3] =
{
    { 5487.877f, -3559.656f, 1571.508f, 5.218534f },
    { 5485.074f, -3559.045f, 1571.109f, 5.393067f },
    { 5488.152f, -3556.582f, 1571.464f, 5.148721f }
};

class npc_nordrassil_ysera : public CreatureScript
{
public:
    npc_nordrassil_ysera() : CreatureScript("npc_nordrassil_ysera") { }

private:

    enum
    {
        QUEST_RETURN_TO_NORDRASSIL      = 25578,

        NPC_NORDRASSIL_DRUID            = 38952,
        SPELL_GREEN_BRAID_CHANNEL       = 74492,

        NPC_IMAGE_OF_CENARIUS           = 40865,
        NPC_IMAGE_OF_AVIANA             = 40864,
        NPC_IMAGE_OF_GOLDRINN           = 40863
    };

    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
    {
        if (quest->GetQuestId() == QUEST_RETURN_TO_NORDRASSIL)
        {
            creature->m_Events.AddEvent(new DelayEventTalkTo(creature, 0, player->GetGUID(), true), creature->m_Events.CalculateTime(2000));
            creature->m_Events.AddEvent(new DelayEventTalkTo(creature, 1, player->GetGUID(), true), creature->m_Events.CalculateTime(13000));
            creature->m_Events.AddEvent(new DelayEventTalkTo(creature, 2, player->GetGUID(), true), creature->m_Events.CalculateTime(24000));
            creature->m_Events.AddEvent(new DelayEventSummonImage(creature, NPC_IMAGE_OF_CENARIUS, player->GetGUID(), ImagePositions[0]), creature->m_Events.CalculateTime(24500));
            creature->m_Events.AddEvent(new DelayEventSummonImage(creature, NPC_IMAGE_OF_AVIANA, player->GetGUID(), ImagePositions[1]), creature->m_Events.CalculateTime(25000));
            creature->m_Events.AddEvent(new DelayEventSummonImage(creature, NPC_IMAGE_OF_GOLDRINN, player->GetGUID(), ImagePositions[2]), creature->m_Events.CalculateTime(25500));
        }

        return false;
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            for (uint8 i = 0; i < 3; i++)
            {
                if (Creature* druid = me->SummonCreature(NPC_NORDRASSIL_DRUID, YseraDruidsPositions[i]))
                    druid->CastSpell(me, SPELL_GREEN_BRAID_CHANNEL, true);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_lycanthoth : public CreatureScript
{
public:
    npc_lycanthoth() : CreatureScript("npc_lycanthoth") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_MIASMA_OF_TERROR              = 74061,
            SPELL_BLOOD_HOWL                    = 37776,
            SPELL_SUMMON_SPIRIT_OF_GOLDRINN     = 74078,
            SPELL_SUMMON_SPIRIT_OF_LO_GOSH      = 74077,

            EVENT_BLOOD_HOWL                    = 1,
            EVENT_TALK,
            EVENT_CHECK_EVADE,

            SAY_AGGRO                           = 0,
            SAY_COMBAT
        };

        void InitializeAI() override
        {
            if (me->IsSummon())
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    AttackStart(summoner);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);
            DoCast(SPELL_MIASMA_OF_TERROR);
            events.ScheduleEvent(EVENT_BLOOD_HOWL, 8000);
            events.ScheduleEvent(EVENT_TALK, 8000);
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
                    case EVENT_BLOOD_HOWL:
                        DoCastVictim(SPELL_BLOOD_HOWL);
                        events.ScheduleEvent(EVENT_BLOOD_HOWL, urand(18000, 21000));
                        break;
                    case EVENT_TALK:
                        Talk(SAY_COMBAT);
                        events.ScheduleEvent(EVENT_TALK, urand(60000, 80000));
                        break;
                    case EVENT_CHECK_EVADE:
                        if (me->GetDistance(me->GetHomePosition()) > 40.0f)
                            EnterEvadeMode();
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*who*/) override
        {
            me->RemoveAllAuras();

            if (Player* player = me->GetLootRecipient())
            {
                switch (player->GetTeamId())
                {
                    case TEAM_ALLIANCE:
                        player->CastSpell((Unit*)0, SPELL_SUMMON_SPIRIT_OF_GOLDRINN, true);
                        break;
                    case TEAM_HORDE:
                        player->CastSpell((Unit*)0, SPELL_SUMMON_SPIRIT_OF_LO_GOSH, true);
                        break;
                }
            }
        }

    private:
        EventMap events;
    };
};

class spell_burning_incense : public SpellScriptLoader
{
public:
    spell_burning_incense() : SpellScriptLoader("spell_burning_incense") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleSendEvent(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Unit* caster = GetCaster())
            {
                if (!caster->FindNearestCreature(39446, 40.0f))
                    if (Creature* lycan = caster->SummonCreature(39446, 5141.061f, -2304.800f, 1278.444f, 0.748f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 20000))
                        lycan->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, caster->GetGUID());
            }
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

enum NPCEntries
{
    NPC_CAMERA                  = 46912,
    NPC_MIRALA_FAWNSINGER       = 43547,
    NPC_TAKRIK_RAGEHOWL         = 39432,
    NPC_IAN_DURAN               = 39433,
    NPC_RIO_DURAN               = 39434,
    NPC_ROYCE_DUSKWHISPER       = 39435,
    NPC_CAGE_SMALL              = 46924,
    NPC_CAGE_LARGE              = 46933,
    NPC_LYCANTHOTH_VANDAL       = 46937
};

struct GoldrinnEventData
{
    uint32 Entry;
    Position SP;
};

GoldrinnEventData CagedNPCs[5] =
{
    { NPC_MIRALA_FAWNSINGER,    Position(5302.530f, -2215.020f, 1263.593f, 6.126106f) },
    { NPC_TAKRIK_RAGEHOWL,      Position(5297.529f, -2209.842f, 1263.784f, 1.326450f) },
    { NPC_IAN_DURAN,            Position(5309.591f, -2207.872f, 1263.784f, 2.286381f) },
    { NPC_RIO_DURAN,            Position(5302.760f, -2213.680f, 1263.703f, 1.361357f) },
    { NPC_ROYCE_DUSKWHISPER,    Position(5301.190f, -2215.240f, 1263.793f, 3.420845f) }
};

GoldrinnEventData Cages[3] =
{
    { NPC_CAGE_SMALL,           Position(5309.460f, -2207.220f, 1263.743f, 2.653472f) },
    { NPC_CAGE_SMALL,           Position(5297.640f, -2209.440f, 1263.748f, 1.538776f) },
    { NPC_CAGE_LARGE,           Position(5302.040f, -2214.310f, 1263.772f, 1.738931f) }
};

const Position JumpPositions[3] =
{
    { 5221.15f, -2245.49f, 1266.88f, 0.0f },
    { 5299.77f, -2203.82f, 1263.68f, 0.0f },
    { 5344.86f, -2129.95f, 1280.52f, 0.0f }
};

const Position VandalPositions[6] =
{
    { 5336.05f, -2116.12f, 1280.403f, 5.549487f },
    { 5355.34f, -2127.21f, 1280.603f, 2.956663f },
    { 5334.77f, -2132.11f, 1280.603f, 5.927458f },
    { 5350.78f, -2135.06f, 1280.603f, 3.440722f },
    { 5342.42f, -2149.31f, 1280.433f, 1.273432f },
    { 5348.16f, -2114.26f, 1280.520f, 3.423718f }
};

class DelayEventRemoveCage : public BasicEvent
{
public:
    DelayEventRemoveCage(Creature* creature) : me(creature) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        me->RemoveAurasDueToSpell(87380);
        me->DespawnOrUnsummon(5000);
        return true;
    }

private:
    Creature* me;
};

class npc_spirit_of_goldrinn : public CreatureScript
{
public:
    npc_spirit_of_goldrinn() : CreatureScript("npc_spirit_of_goldrinn") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_LYCANTHOTH_THE_CORRUPTOR_H      = 25272,
            QUEST_LYCANTHOTH_THE_CORRUPTOR_A      = 25273,

            SPELL_RIDE                            = 87338,
            SPELL_RIDE_2                          = 82316,
            SPELL_CAMERA_CHANNEL                  = 84530,
            SPELL_QUEST_PHASE                     = 74095,
            SPELL_DASH_N_KILL                     = 87421,

            ACTION_START_PATH_1                   = 0,
            ACTION_CHANGE_CAMERA,
            ACTION_START_PATH_2,
            ACTION_JUMP_1,
            ACTION_START_PATH_3,
            ACTION_JUMP_2,
            ACTION_FREE_NPCS,
            ACTION_CHEER,
            ACTION_SUMMON_VANDALS,
            ACTION_START_PATH_4,
            ACTION_JUMP_3,
            ACTION_VANDALS_ROAR,
            ACTION_KILL_VANDAL_1,
            ACTION_KILL_VANDAL_2,
            ACTION_KILL_VANDAL_3,
            ACTION_KILL_VANDAL_4,
            ACTION_KILL_VANDAL_5,
            ACTION_KILL_VANDAL_6,
            ACTION_START_PATH_5,
            ACTION_DROP_PLAYER
        };

        void InitializeAI() override
        {
            if (me->IsSummon())
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    me->SetFacingToObject(summoner);
                    playerGUID = summoner->GetGUID();
                    me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, summoner->GetGUID());
                }
            }
        }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
        {
            if (quest->GetQuestId() == QUEST_LYCANTHOTH_THE_CORRUPTOR_A ||
                quest->GetQuestId() == QUEST_LYCANTHOTH_THE_CORRUPTOR_H)
            {
                playerGUID = player->GetGUID();
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
                player->RemoveAurasDueToSpell(74096);
                player->RemoveAurasDueToSpell(74097);
                player->RemoveAurasDueToSpell(74094);
                DoCast(SPELL_QUEST_PHASE);
                player->CastSpell(player, SPELL_QUEST_PHASE, true);
                player->CastSpell(me, SPELL_RIDE, true);
                SummonCagedNPCs();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PATH_1), me->m_Events.CalculateTime(2000));
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_PATH_1:
                    me->GetMotionMaster()->MoveSplinePath(1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHANGE_CAMERA), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_CHANGE_CAMERA:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        player->CastSpell(me, SPELL_RIDE_2, true);
                        if (Creature* camera = me->SummonCreature(NPC_CAMERA, 5176.32f, -2254.52f, 1291.113f, 4.43663f))
                        {
                            cameraGUID = camera->GetGUID();
                            me->CastSpell(camera, SPELL_CAMERA_CHANNEL, true);
                            camera->GetMotionMaster()->MoveSplinePath(1, true);
                        }
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PATH_2), me->m_Events.CalculateTime(1000));
                    break;
                case ACTION_START_PATH_2:
                    me->GetMotionMaster()->MoveSplinePath(2);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP_1), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_JUMP_1:
                    me->GetMotionMaster()->MoveJump(JumpPositions[0], 12.0f, 11.04628f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PATH_3), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_START_PATH_3:
                    me->GetMotionMaster()->MoveSplinePath(3);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP_2), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_JUMP_2:
                    me->GetMotionMaster()->MoveJump(JumpPositions[1], 12.0f, 8.794094f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREE_NPCS), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                    break;
                case ACTION_FREE_NPCS:
                    for (auto guid : CageGUIDs)
                        if (Creature* cage = ObjectAccessor::GetCreature(*me, guid))
                            cage->m_Events.AddEvent(new DelayEventRemoveCage(cage), cage->m_Events.CalculateTime(urand(0, 3000)));

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_CHEER), me->m_Events.CalculateTime(3500));
                    break;
                case ACTION_CHEER:
                    for (auto guid : CagedNPCGUIDs)
                    {
                        if (Creature* npc = ObjectAccessor::GetCreature(*me, guid))
                        {
                            switch (npc->GetEntry())
                            {
                                case NPC_MIRALA_FAWNSINGER:
                                case NPC_IAN_DURAN:
                                case NPC_RIO_DURAN:
                                    npc->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_CHEER);
                                    break;
                                case NPC_TAKRIK_RAGEHOWL:
                                    npc->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_ROAR);
                                    break;
                                case NPC_ROYCE_DUSKWHISPER:
                                    npc->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_BEG);
                                    break;
                            }
                        }
                    }

                    SummonVandals();
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PATH_4), me->m_Events.CalculateTime(3000));
                    break;
                case ACTION_START_PATH_4:
                    if (Creature* camera = ObjectAccessor::GetCreature(*me, cameraGUID))
                        camera->GetMotionMaster()->MoveSplinePath(2);

                    me->GetMotionMaster()->MoveSplinePath(4);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_JUMP_3), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_JUMP_3:
                    me->GetMotionMaster()->MoveJump(JumpPositions[2], 14.0f, 5.235738f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VANDALS_ROAR), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                    break;
                case ACTION_VANDALS_ROAR:
                    for (auto guid : VandalGUIDs)
                        if (Creature* vamdal = ObjectAccessor::GetCreature(*me, guid))
                            vamdal->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                    
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_KILL_VANDAL_1), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_KILL_VANDAL_1:
                case ACTION_KILL_VANDAL_2:
                case ACTION_KILL_VANDAL_3:
                case ACTION_KILL_VANDAL_4:
                case ACTION_KILL_VANDAL_5:
                case ACTION_KILL_VANDAL_6:
                    if (action == ACTION_KILL_VANDAL_6)
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_PATH_5), me->m_Events.CalculateTime(3000));
                    else
                        me->m_Events.AddEvent(new DelayEventDoAction(me, action + 1), me->m_Events.CalculateTime(1300));

                    DoCast(SPELL_DASH_N_KILL);
                    break;
                case ACTION_START_PATH_5:
                    if (Creature* camera = ObjectAccessor::GetCreature(*me, cameraGUID))
                        camera->GetMotionMaster()->MoveSplinePath(3);

                    me->GetMotionMaster()->MoveSplinePath(5, false, false, 0.0f, false, true, true, false, 2.713860f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DROP_PLAYER), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_DROP_PLAYER:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                    {
                        Position pos;
                        me->GetNearPosition(pos, 5.0f, 0.0f);
                        pos.SetOrientation(5.9f);
                        player->ExitVehicle(&pos);

                        player->RemoveAurasDueToSpell(SPELL_QUEST_PHASE);
                        player->CastSpell(player, 74094, true);
                        switch (player->GetTeamId())
                        {
                            case TEAM_HORDE:
                                player->CastSpell(player, 74096, true);
                            case TEAM_ALLIANCE:
                                player->CastSpell(player, 74097, true);
                        }
                    }

                    me->DespawnOrUnsummon(1000);
                    break;
            }
        }

        void SummonCagedNPCs()
        {
            for (uint8 i = 0; i < 5; i++)
                if (Creature* npc = me->SummonCreature(CagedNPCs[i].Entry, CagedNPCs[i].SP, TEMPSUMMON_TIMED_DESPAWN, 60000))
                    CagedNPCGUIDs.push_back(npc->GetGUID());

            for (uint8 i = 0; i < 3; i++)
                if (Creature* cage = me->SummonCreature(Cages[i].Entry, Cages[i].SP, TEMPSUMMON_TIMED_DESPAWN, 60000))
                    CageGUIDs.push_back(cage->GetGUID());
        }

        void SummonVandals()
        {
            for (auto i = 0; i < 6; i++)
                if (Creature* vandal = me->SummonCreature(NPC_LYCANTHOTH_VANDAL, VandalPositions[i], TEMPSUMMON_TIMED_DESPAWN, 60000))
                    VandalGUIDs.push_back(vandal->GetGUID());
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
            summoned->CastSpell(summoned, SPELL_QUEST_PHASE, true);
            if (summoned->GetEntry() != NPC_CAMERA)
                summoned->SetCustomVisibility(summoned->GetEntry() == NPC_LYCANTHOTH_VANDAL ? CUSTOM_VISIBILITY_SCRIPT : CUSTOM_VISIBILITY_SEER, playerGUID);
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DASH_N_KILL)
                me->Kill(target);
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == playerGUID)
                return true;

            if (obj->GetTypeId() == TYPEID_UNIT && obj->ToCreature()->IsSummon())
                if (Unit* summoner = obj->ToCreature()->ToTempSummon()->GetSummoner())
                    return summoner->GetGUID() == me->GetGUID();

            return false;
        }

    private:
        ObjectGuid playerGUID;
        ObjectGuid cameraGUID;
        std::vector<ObjectGuid> CagedNPCGUIDs;
        std::vector<ObjectGuid> CageGUIDs;
        std::vector<ObjectGuid> VandalGUIDs;
    };
};

class npc_lycanthoth_vandal_special : public CreatureScript
{
public:
    npc_lycanthoth_vandal_special() : CreatureScript("npc_lycanthoth_vandal_special") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetGUID() == me->GetSeerGUID())
                return true;

            if (obj->GetTypeId() == TYPEID_UNIT && obj->ToCreature()->IsSummon())
                if (Unit* summoner = obj->ToCreature()->ToTempSummon()->GetSummoner())
                    return summoner->GetGUID() == me->GetSeerGUID();

            return false;
        }
    };
};

class go_pyrendius_portal_rune : public GameObjectScript
{
public:
    go_pyrendius_portal_rune() : GameObjectScript("go_pyrendius_portal_rune") { }

private:

    enum
    {
        NPC_VISUAL_BUNNY                = 34346,
        SPELL_I_AM_A_WHITE_PORTAL       = 76349,
        SPELL_PORTAL_TO_ABYSSAL_MAW     = 76353
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (Creature* bunny = player->SummonCreature(NPC_VISUAL_BUNNY, go->GetPosition(), TEMPSUMMON_TIMED_DESPAWN, 8000))
        {
            bunny->RemoveAllAuras();
            bunny->CastSpell(bunny, SPELL_I_AM_A_WHITE_PORTAL, true);
            bunny->GetMotionMaster()->MoveSplinePoint(go->GetPositionX(), go->GetPositionY(), 1132.603f, 4.5f, false, true);
            bunny->m_Events.AddEvent(new DelayEventCastSpell(bunny, SPELL_PORTAL_TO_ABYSSAL_MAW, ObjectGuid::Empty, player->GetGUID()), bunny->m_Events.CalculateTime(bunny->GetSplineDuration() + 300));
        }
        return false;
    }
};

const Position GoldrinnYseraSPA = { 5353.79f, -2129.67f, 1280.52f, 0.0f };
const Position GoldrinnYseraSPH = { 5347.36f, -2138.20f, 1280.52f, 0.0f };

class npc_ian_duran_takrik_ragehowl : public CreatureScript
{
public:
    npc_ian_duran_takrik_ragehowl() : CreatureScript("npc_ian_duran_takrik_ragehowl") { }

private:

    enum
    {
        QUEST_RETURN_FROM_THE_FIRELANDS_A       = 25611,
        QUEST_RETURN_FROM_THE_FIRELANDS_H       = 25612,

        NPC_VISION_OF_YSERA                     = 46987,

        SPELL_LIGHT_OF_AVIANA                   = 76743
    };

    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
    {
        if (quest->GetQuestId() == QUEST_RETURN_FROM_THE_FIRELANDS_A ||
            quest->GetQuestId() == QUEST_RETURN_FROM_THE_FIRELANDS_H)
        {
            if (Creature* ysera = player->SummonCreature(NPC_VISION_OF_YSERA, quest->GetQuestId() == QUEST_RETURN_FROM_THE_FIRELANDS_A ? GoldrinnYseraSPA : GoldrinnYseraSPH, TEMPSUMMON_TIMED_DESPAWN, 1200000))
            {
                ysera->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());
                ysera->CastSpell(ysera, SPELL_LIGHT_OF_AVIANA, true);
                ysera->SetFacingToObject(player);
                ysera->AI()->Talk(0, player->GetGUID(), true);
                ysera->m_Events.AddEvent(new DelayEventTalkTo(ysera, 1, player->GetGUID(), true), ysera->m_Events.CalculateTime(2000));
            }
        }

        return false;
    }
};

class npc_mysterious_winged_spirit : public CreatureScript
{
public:
    npc_mysterious_winged_spirit() : CreatureScript("npc_mysterious_winged_spirit") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_WINGED_FEET           = 76748,
            SPELL_LIGHT_OF_AVIANA       = 76743
        };

        void IsSummonedBy(Unit* summoner) override
        {
            DoCast(me, SPELL_LIGHT_OF_AVIANA);
            me->SetFacingToObject(summoner);
            Talk(0, summoner->GetGUID(), true);
            me->m_Events.AddEvent(new DelayEventTalkTo(me, 1, summoner->GetGUID(), true), me->m_Events.CalculateTime(2000));
        }

        void sQuestAccept(Player* player, Quest const* /*quest*/) override
        {
            player->CastSpell(player, SPELL_WINGED_FEET, true);
        }
    };
};

const Position SethriaMP = { 4884.127f, -2809.813f, 1437.673f, 0.0f };

class npc_vision_of_sethria : public CreatureScript
{
public:
    npc_vision_of_sethria() : CreatureScript("npc_vision_of_sethria") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_NATURE_CAST           = 60957,
            SPELL_SHADOW_CHANNELING     = 43897,

            NPC_CHOLUNA                 = 41005,
            NPC_VISION_OF_AVIANAS_EGG   = 41092,

            EVENT_TALK_0                = 1,
            EVENT_CAHNNEL,
            EVENT_CANCEL_CHANNEL,
            EVENT_TALK_1,
            EVENT_EMOTE
        };

        void IsSummonedBy(Unit* summoner) override
        {
            if (Creature* choluna = me->FindNearestCreature(NPC_CHOLUNA, 30.0f))
            {
                choluna->CastSpell(choluna, SPELL_NATURE_CAST);
                choluna->AI()->Talk(0, summoner->GetGUID());
            }

            me->GetMotionMaster()->MoveSplinePoint(SethriaMP);
            events.ScheduleEvent(EVENT_TALK_0, me->GetSplineDuration() + 2000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_TALK_0:
                        Talk(0);
                        events.ScheduleEvent(EVENT_CAHNNEL, 3000);
                        break;
                    case EVENT_CAHNNEL:
                        if (Creature* egg = me->FindNearestCreature(NPC_VISION_OF_AVIANAS_EGG, 10.0f))
                            DoCast(egg, SPELL_SHADOW_CHANNELING);

                        events.ScheduleEvent(EVENT_CANCEL_CHANNEL, 8000);
                        break;
                    case EVENT_CANCEL_CHANNEL:
                        me->RemoveAurasDueToSpell(SPELL_SHADOW_CHANNELING);
                        events.ScheduleEvent(EVENT_TALK_1, 2000);
                        break;
                    case EVENT_TALK_1:
                        Talk(1);
                        events.ScheduleEvent(EVENT_EMOTE, 3000);
                        break;
                    case EVENT_EMOTE:
                        me->HandleEmoteCommand(EMOTE_ONESHOT_EXCLAMATION);

                        if (Creature* egg = me->FindNearestCreature(NPC_VISION_OF_AVIANAS_EGG, 10.0f))
                            egg->DespawnOrUnsummon(6000);

                        me->DespawnOrUnsummon(6000);
                        break;
                }
            }
        }

    private:
        EventMap events;
    };
};

const Position VehicleSP = { 5041.004f, -2085.649f, 1274.534f, 6.056293f };

enum KristoffSpells
{
    SPELL_KRISTOFF_ESCAPES      = 74376,

    QUEST_GARGOLS_GOTTA_GO      = 25328,

    GOSSIP_TEXT_BEFORE_GARGOL   = 15725,
    GOSSIP_TEXT_DURING_GARGOL   = 15741,
    GOSSIP_TEXT_AFTER_GARGOL    = 15738,

    GOSSIP_TEXT_RESEARCH        = 15740,
    GOSSIP_TEXT_HANG_LONGER     = 15726,

    MENU_ID                     = 11289
};

class npc_kristoff_manheim_main : public CreatureScript
{
public:
    npc_kristoff_manheim_main() : CreatureScript("npc_kristoff_manheim_main") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_RESEARCH, creature->GetGUID());
                break;
            case GOSSIP_ACTION_INFO_DEF + 2:
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_HANG_LONGER, creature->GetGUID());
                break;
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (creature->IsQuestGiver())
            player->PrepareQuestMenu(creature->GetGUID());

        switch (player->GetQuestStatus(QUEST_GARGOLS_GOTTA_GO))
        {
            case QUEST_STATUS_NONE:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_BEFORE_GARGOL, creature->GetGUID());
                break;
            case QUEST_STATUS_INCOMPLETE:
            case QUEST_STATUS_COMPLETE:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID, 0, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_DURING_GARGOL, creature->GetGUID());
                break;
            case QUEST_STATUS_REWARDED:
                player->ADD_GOSSIP_ITEM_DB(MENU_ID, 1, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);
                player->SEND_GOSSIP_MENU(GOSSIP_TEXT_AFTER_GARGOL, creature->GetGUID());
                break;
        }
        return true;
    }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_KRISTOFF_VEHICLE        = 39789,
            NPC_BUNNY                   = 34527,

            QUEST_GET_ME_OUTTA_HERE     = 25332,

            SPELL_I_AM_A_HOOK           = 74344,
            SPELL_VISUAL_CHANNEL        = 74345,
            SPELL_SHADOWED_BY_KRISTOFF  = 74351,
        };

        void InitializeAI() override
        {
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SCRIPT, ObjectGuid::Empty);

            if (Creature* vehicle = me->SummonCreature(NPC_KRISTOFF_VEHICLE, VehicleSP))
            {
                vehicle->CastSpell(vehicle, SPELL_I_AM_A_HOOK, true);
                me->EnterVehicle(vehicle);

                if (Creature* bunny = me->SummonCreature(NPC_BUNNY, VehicleSP))
                {
                    bunny->SetSpeed(MOVE_WALK, 0.4f, true);
                    bunny->GetMotionMaster()->MoveRandom(5.0f);
                    vehicle->CastSpell(bunny, SPELL_VISUAL_CHANNEL);
                }
            }
        }

        void sQuestAccept(Player* player, Quest const* quest) override
        {
            if (quest->GetQuestId() == QUEST_GET_ME_OUTTA_HERE)
            {
                player->CastSpell(player, SPELL_SHADOWED_BY_KRISTOFF, true);
                me->UpdateObjectVisibility();
            }
        }

        bool IsCustomVisibleFor(WorldObject const* obj) override
        {
            if (obj->GetTypeId() == TYPEID_PLAYER && obj->ToPlayer()->HasAura(SPELL_SHADOWED_BY_KRISTOFF))
                return false;

            return true;
        }
    };
};

class npc_kristoff_manheim_quest : public CreatureScript
{
public:
    npc_kristoff_manheim_quest() : CreatureScript("npc_kristoff_manheim_quest") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), aggroUpdateTimer(0) { }

        enum
        {
            SPELL_SHADOWED_BY_KRISTOFF      = 74351,
            SPELL_STEALTH                   = 58506,

            NPC_CRUCIBLE_OF_WATER           = 39738,
            NPC_KILL_CREDIT                 = 39808
        };

        void IsSummonedBy(Unit* summoner) override
        {
            aggroUpdateTimer = 1000;
            Talk(0, summoner->GetGUID());
            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_STEALTH, me->GetGUID()), me->m_Events.CalculateTime(2000));
            me->GetMotionMaster()->MoveFollow(summoner, PET_FOLLOW_DIST, PET_FOLLOW_ANGLE);
        }

        void OnDespawn() override
        {
            if (me->IsSummon())
            {
                if (Unit* owner = me->ToTempSummon()->GetSummoner())
                    owner->RemoveAurasDueToSpell(SPELL_SHADOWED_BY_KRISTOFF);
            }
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_KRISTOFF_ESCAPES && who->GetTypeId() == TYPEID_PLAYER && me->IsSummon() && me->ToTempSummon()->GetSummonerGUID() == who->GetGUID())
            {
                who->ToPlayer()->RewardPlayerAndGroupAtEvent(NPC_KILL_CREDIT, who);
                who->RemoveAurasDueToSpell(SPELL_SHADOWED_BY_KRISTOFF);
                me->StopMoving();
                Talk(3);
                me->DespawnOrUnsummon(3000);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (aggroUpdateTimer <= diff && me->IsSummon())
            {
                if (Unit* owner = me->ToTempSummon()->GetSummoner())
                {
                    if (owner->IsInCombat())
                    {
                        Talk(1);
                        aggroUpdateTimer = 15000;
                    }
                    else
                        aggroUpdateTimer = 1000;
                }
            }
            else
                aggroUpdateTimer -= diff;
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetEntry() == NPC_CRUCIBLE_OF_WATER && me->IsWithinDist2d(who, 25.0f))
                Talk(2);
        }

    private:
        uint32 aggroUpdateTimer;
    };
};

class at_gargols_cave_entrance : public AreaTriggerScript
{
public:
    at_gargols_cave_entrance() : AreaTriggerScript("at_gargols_cave_entrance") { }

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
    {
        player->CastSpell(player, SPELL_KRISTOFF_ESCAPES, true);
        return true;
    }
};

class npc_twilight_juggernaut : public CreatureScript
{
public:
    npc_twilight_juggernaut() : CreatureScript("npc_twilight_juggernaut") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_PAINFUL_STASIS        = 77085,
            SPELL_ARMOR_PLATING         = 77224
        };

        void InitializeAI() override
        {
            if (me->IsAlive())
                JustReachedHome();
        }

        void JustRespawned() override
        {
            JustReachedHome();
        }

        void JustReachedHome() override
        {
            me->CastSpell(me, SPELL_PAINFUL_STASIS, true);
            if (Aura* aura = me->AddAura(SPELL_ARMOR_PLATING, me))
                aura->SetStackAmount(5);
        }

        void UpdateAI(uint32 diff) override
        {
            if (me->HasAura(SPELL_PAINFUL_STASIS) && me->IsInCombat())
                me->CombatStop();

            ScriptedAI::UpdateAI(diff);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_pry_armor : public SpellScriptLoader
{
public:
    spell_pry_armor() : SpellScriptLoader("spell_pry_armor") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        SpellCastResult CheckCast()
        {
            if (GetExplTargetUnit() && GetExplTargetUnit()->GetEntry() == 41031)
                return SPELL_CAST_OK;

            return SPELL_FAILED_NO_VALID_TARGETS;
        }

        void HandleScriptEffect(SpellEffIndex effIndex)
        {
            if (Creature* creature = GetHitCreature())
            {
                if (creature->HasAura(77085))
                    creature->RemoveAurasDueToSpell(77085);

                creature->RemoveAurasDueToSpell(GetSpellInfo()->Effects[effIndex].BasePoints);
            }
        };

        void Register() override
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class go_shadow_cloak_generator : public GameObjectScript
{
public:
    go_shadow_cloak_generator() : GameObjectScript("go_shadow_cloak_generator") { }

private:

    enum
    {
        SPELL_SHADOW_CLOAK_DEACTIVATED          = 77288,
        QUEST_EGG_HUNT                          = 25764
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (player->GetQuestStatus(QUEST_EGG_HUNT) == QUEST_STATUS_INCOMPLETE)
        {
            player->CastSpell((Unit*)NULL, SPELL_SHADOW_CLOAK_DEACTIVATED, true);
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
        }
        return true;
    }
};

class npc_shadow_cloak_generator_controller : public CreatureScript
{
public:
    npc_shadow_cloak_generator_controller() : CreatureScript("npc_shadow_cloak_generator_controller") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_EGG_HUNT                          = 25764,

            GO_SHADOW_CLOAK_GENERATOR               = 203208,

            NPC_AVIANAS_EGG                         = 41224,
            NPC_THISALEE                            = 41234,
            NPC_TWILIGHT_DRAGONKIN                  = 41029,
            NPC_DRUID_OF_THE_TALON                  = 41243,
            NPC_QUEST_TRACKER                       = 41218,
            NPC_SETHRIAS_HATCHLING                  = 41226,

            SPELL_SHADOW_CLOAK_FIELD_AURA           = 77286,
            SPELL_SHADOW_CLOAK_DEACTIVATED          = 77288,

            EVENT_SUMMON_EGG                        = 1,
            EVENT_SUMMON_THISALEE,
            EVENT_THISALEE_TALK,
            EVENT_THISALEE_FLY_AWAY,
            EVENT_SUMMON_ADD_1,
            EVENT_SUMMON_ADD_2,
            EVENT_DRUIDS_ARRIVE_1,
            EVENT_DRUIDS_ARRIVE_2,
            EVENT_DRUIDS_ARRIVE_3,
            EVENT_RIDE_EGG,
            EVENT_TAKE_EGG,
            EVENT_REWARD,
            EVENT_DESPAWN_EGG,

            EVENT_SPAWN_HATCHLING,

            EVENT_RESET
        };

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_SHADOW_CLOAK_DEACTIVATED && who->GetTypeId() == TYPEID_PLAYER && who->ToPlayer()->GetQuestStatus(QUEST_EGG_HUNT) == QUEST_STATUS_INCOMPLETE)
            {
                playerGUID = who->GetGUID();
                me->RemoveAurasDueToSpell(SPELL_SHADOW_CLOAK_FIELD_AURA);
                events.ScheduleEvent(RAND(EVENT_SUMMON_EGG, EVENT_SPAWN_HATCHLING), 2000);
            }
        }

        Position GetEggPosition()
        {
            if (GameObject* gen = me->FindNearestGameObject(GO_SHADOW_CLOAK_GENERATOR, 10.0f))
            {
                Position pos = gen->GetPosition();
                pos.m_positionZ += 3.5f;
                return pos;
            }

            return me->GetPosition();
        }

        void ThisaleeFlyAway()
        {
            if (Creature* thisalee = ObjectAccessor::GetCreature(*me, thisaleeGUID))
            {
                Movement::MoveSplineInit init(thisalee);

                Position pos1 = thisalee->GetPosition();
                pos1.m_positionX += 5.0f * cos((0.50f * float(M_PI)) + thisalee->GetOrientation());
                pos1.m_positionY += 5.0f * sin((0.50f * float(M_PI)) + thisalee->GetOrientation());
                G3D::Vector3 p1(pos1.m_positionX, pos1.m_positionY, thisalee->GetPositionZ() + 8.0f);
                Position pos2 = thisalee->GetPosition();
                pos2.m_positionX += 5.0f * cos((float(M_PI)) + thisalee->GetOrientation());
                pos2.m_positionY += 5.0f * sin((float(M_PI)) + thisalee->GetOrientation());
                G3D::Vector3 p2(pos2.m_positionX, pos2.m_positionY, thisalee->GetPositionZ() + 18.0f);


                init.Path().push_back(p1);
                init.Path().push_back(p2);

                init.SetSmooth();
                init.SetFly();
                init.SetVelocity(9.0f);
                
                uint32 duration = init.Launch();
                thisalee->DespawnOrUnsummon(duration);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_EGG:
                        if (Creature* egg = me->SummonCreature(NPC_AVIANAS_EGG, GetEggPosition(), TEMPSUMMON_TIMED_DESPAWN, 60000))
                            eggGUID = egg->GetGUID();

                        Talk(0, playerGUID, true);
                        events.ScheduleEvent(EVENT_SUMMON_THISALEE, 1000);
                        break;
                    case EVENT_SUMMON_THISALEE:
                    {
                        Position pos = me->GetPosition();
                        pos.m_positionZ += 2.0f;
                        if (Creature* thisalee = me->SummonCreature(NPC_THISALEE, pos, TEMPSUMMON_TIMED_DESPAWN, 60000))
                        {
                            thisaleeGUID = thisalee->GetGUID();
                            pos = GetEggPosition();
                            pos.m_positionZ += 2.5f;
                            thisalee->GetMotionMaster()->MoveSplinePoint(pos, 3.0f, false, true);
                            events.ScheduleEvent(EVENT_THISALEE_TALK, thisalee->GetSplineDuration() + 600);
                        }
                        break;
                    }
                    case EVENT_THISALEE_TALK:
                        if (Creature* thisalee = ObjectAccessor::GetCreature(*me, thisaleeGUID))
                            thisalee->AI()->Talk(0, playerGUID);

                        events.ScheduleEvent(EVENT_THISALEE_FLY_AWAY, 1000);
                        break;
                    case EVENT_THISALEE_FLY_AWAY:
                        Talk(2, playerGUID, true);
                        ThisaleeFlyAway();
                        events.ScheduleEvent(EVENT_SUMMON_ADD_1, 4000);
                        events.ScheduleEvent(EVENT_SUMMON_ADD_2, 14000);
                        events.ScheduleEvent(EVENT_DRUIDS_ARRIVE_1, 22000);
                        events.ScheduleEvent(EVENT_DRUIDS_ARRIVE_2, 22500);
                        events.ScheduleEvent(EVENT_DRUIDS_ARRIVE_3, 23000);
                        events.ScheduleEvent(EVENT_RIDE_EGG, 26000);
                        break;
                    case EVENT_SUMMON_ADD_1:
                    case EVENT_SUMMON_ADD_2:
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
                        {
                            if (egg->isDead())
                            {
                                events.ScheduleEvent(EVENT_DESPAWN_EGG, 1000);
                                events.ScheduleEvent(EVENT_RESET, 1000);
                                return;
                            }

                            Position pos = me->GetPosition();
                            pos.m_positionX += 12.0f * cos(me->GetOrientation());
                            pos.m_positionY += 12.0f * sin(me->GetOrientation());
                            me->UpdateGroundPositionZ(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
                            if (Creature* dragonkin = me->SummonCreature(NPC_TWILIGHT_DRAGONKIN, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000))
                                dragonkin->AI()->AttackStart(egg);
                        }
                        break;
                    case EVENT_DRUIDS_ARRIVE_1:
                    case EVENT_DRUIDS_ARRIVE_2:
                    case EVENT_DRUIDS_ARRIVE_3:
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
                        {
                            if (egg->isDead())
                            {
                                events.ScheduleEvent(EVENT_DESPAWN_EGG, 1000);
                                events.ScheduleEvent(EVENT_RESET, 1000);
                                return;
                            }

                            float angle = (eventId - EVENT_DRUIDS_ARRIVE_1) * 0.6667f * float(M_PI);
                            Position SP = me->GetPosition();
                            SP.m_positionX += 3.0f * cos(angle + me->GetOrientation());
                            SP.m_positionY += 3.0f * sin(angle + me->GetOrientation());
                            SP.m_positionZ = me->GetPositionZ() + 4.0f;

                            if (Creature* druid = me->SummonCreature(NPC_DRUID_OF_THE_TALON, SP, TEMPSUMMON_TIMED_DESPAWN, 20000))
                            {
                                druidGUIDs.push_back(druid->GetGUID());
                                SP.m_positionZ = egg->GetPositionZ() + 2.0f;
                                druid->GetMotionMaster()->MoveSplinePoint(SP, 4.0f, false, true);
                            }
                        }
                        break;
                    case EVENT_RIDE_EGG:
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
                        {
                            if (egg->isDead())
                            {
                                events.ScheduleEvent(EVENT_DESPAWN_EGG, 1000);
                                events.ScheduleEvent(EVENT_RESET, 1000);
                                return;
                            }

                            for (auto guid : druidGUIDs)
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, guid))
                                    druid->EnterVehicle(egg);
                        }
                        
                        events.ScheduleEvent(EVENT_TAKE_EGG, 1000);
                        break;
                    case EVENT_TAKE_EGG:
                        if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
                        {
                            if (egg->isDead())
                            {
                                events.ScheduleEvent(EVENT_DESPAWN_EGG, 1000);
                                events.ScheduleEvent(EVENT_RESET, 1000);
                                return;
                            }

                            Position pos = egg->GetPosition();
                            pos.m_positionZ += 18.0f;
                            egg->GetMotionMaster()->MoveSplinePoint(pos, 5.0f, false, true);
                            events.ScheduleEvent(EVENT_DESPAWN_EGG, egg->GetSplineDuration());
                        }

                        events.ScheduleEvent(EVENT_REWARD, 1000);
                        break;
                    case EVENT_REWARD:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            if (player->IsWithinDist2d(me, 20.0f))
                                player->RewardPlayerAndGroupAtEvent(NPC_QUEST_TRACKER, player);
                        }

                        playerGUID.Clear();
                        events.ScheduleEvent(EVENT_RESET, 15000);
                        break;
                    case EVENT_DESPAWN_EGG:
                        DespawnCreatureContainer(druidGUIDs);
                        DespawnCreature(eggGUID);
                        thisaleeGUID.Clear();
                        break;
                    case EVENT_SPAWN_HATCHLING:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            if (Creature* hatchling = me->SummonCreature(NPC_SETHRIAS_HATCHLING, GetEggPosition(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000))
                                hatchling->AI()->AttackStart(player);
                        }

                        Talk(1, playerGUID, true);
                        events.ScheduleEvent(EVENT_RESET, 58000);
                        break;
                    case EVENT_RESET:
                        if (GameObject* gen = me->FindNearestGameObject(GO_SHADOW_CLOAK_GENERATOR, 10.0f))
                            gen->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        
                        DoCast(SPELL_SHADOW_CLOAK_FIELD_AURA);
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        ObjectGuid eggGUID;
        ObjectGuid thisaleeGUID;
        GuidVector druidGUIDs;
    };
};

class npc_sethria : public CreatureScript
{
public:
    npc_sethria() : CreatureScript("npc_sethria") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), transformed(false) { }

        enum
        {
            SPELL_TWILIGHT_FISSURE              = 78160,
            SPELL_TWILIGHT_BOLT                 = 78129,
            SPELL_TWILIGHT_BREATH               = 78143,

            SPELL_VOID_BLAST                    = 78162,
            SPELL_DRAGON_TRANSFORMATION         = 77355,

            SPELL_SIGNAL_ROCKET                 = 77346,

            EVENT_TWILIGHT_FISSURE              = 1,
            EVENT_TWILIGHT_BOLT,
            EVENT_TWILIGHT_BREATH,
            EVENT_TRANSFORM,

            EVENT_SUMMON_DRUIDS,

            ENTRY_DRAGON                        = 41261,
            ENTRY_TWILIGHT_FISSURE              = 41942,
            ENTRY_DRUID_OF_THE_TALON            = 41287,

        };

        void Reset() override
        {
            SetCombatMovement(false);
            events.Reset();
            transformed = false;
            me->UpdateEntry(me->GetOriginalEntry());
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 0);
            events.ScheduleEvent(EVENT_TWILIGHT_FISSURE, 15000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(66, damage) && !transformed)
            {
                transformed = true;
                Talk(0);
                me->CastStop();
                DoCast(SPELL_DRAGON_TRANSFORMATION);
                events.Reset();
                events.ScheduleEvent(EVENT_TRANSFORM, 1000);
                events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(8000, 12000));
            }
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_TWILIGHT_BOLT:
                        if (Unit* victim = me->GetVictim())
                        {
                            if (victim->IsWithinDist(me, 40.0f) && me->IsWithinLOSInMap(victim) && me->GetPower(POWER_MANA) > 100)
                            {
                                SetCombatMovement(false);
                                DoCastVictim(SPELL_TWILIGHT_BOLT);
                                events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 4000);
                            }
                            else
                            {
                                SetCombatMovement(true);
                                events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 1000);
                            }
                        }
                        break;
                    case EVENT_TWILIGHT_FISSURE:
                        DoCast(SELECT_TARGET_RANDOM, SPELL_TWILIGHT_FISSURE, false, 0, 45.0f, true);
                        events.ScheduleEvent(EVENT_TWILIGHT_FISSURE, urand(15000, 22000));
                        break;
                    case EVENT_TWILIGHT_BREATH:
                        DoCastVictim(SPELL_TWILIGHT_BREATH);
                        events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(10000, 18000));
                        break;
                    case EVENT_TRANSFORM:
                    {
                        uint32 maxHealth = me->GetMaxHealth();
                        uint32 health = me->GetHealth();
                        me->UpdateEntry(ENTRY_DRAGON, 469, nullptr, true);
                        me->SetMaxHealth(maxHealth);
                        me->SetHealth(health);
                        SetCombatMovement(true);
                        if (Unit* target = me->GetVictim())
                            me->GetMotionMaster()->MoveChase(target);
                        break;
                    }
                    case EVENT_SUMMON_DRUIDS:
                        for (uint8 i = 0; i < 5; i++)
                        {
                            float angle = float(i) * 0.4f * float(M_PI);
                            Position pos = me->GetNearPosition(50.0f, angle);
                            pos.m_positionZ = 992.5f;

                            if (Creature* druid = me->SummonCreature(ENTRY_DRUID_OF_THE_TALON, pos, TEMPSUMMON_TIMED_DESPAWN, 28000))
                            {
                                if (i == 0 && druid->IsAIEnabled())
                                    druid->AI()->Talk(0, me->GetVictim());

                                druid->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                                druidGUIDs.push_back(druid->GetGUID());
                                pos = me->GetNearPosition(20.0f, angle);
                                pos.m_positionZ = 975.0f;
                                druid->GetMotionMaster()->MoveSplinePoint(pos, 8.0f, false, true);
                                druid->m_Events.AddEvent(new DelayEventDoAction(druid, -1), druid->m_Events.CalculateTime(druid->GetSplineDuration() + 1000));
                            }
                        }
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_SIGNAL_ROCKET)
            {
                druidGUIDs.clear();
                events.ScheduleEvent(EVENT_SUMMON_DRUIDS, 2000);
            }
        }

        void JustDied(Unit* /*who*/) override
        {
            Talk(1);
        }

        void JustSummoned(Creature* summoned) override
        {
            if (summoned->GetEntry() == ENTRY_TWILIGHT_FISSURE)
                summoned->m_Events.AddEvent(new DelayEventCastSpell(summoned, SPELL_VOID_BLAST), summoned->m_Events.CalculateTime(5000));
        }

    private:
        EventMap events;
        GuidVector druidGUIDs;
        bool transformed;
    };
};

class spell_thisalee_signal_rocket : public SpellScriptLoader
{
public:
    spell_thisalee_signal_rocket() : SpellScriptLoader("spell_thisalee_signal_rocket") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (Unit* caster = GetCaster())
            {
                if (Creature* sethria = caster->FindNearestCreature(41261, 30.0f))
                    return SPELL_CAST_OK;
            }

            return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class npc_sethria_druid_of_the_talon : public CreatureScript
{
public:
    npc_sethria_druid_of_the_talon() : CreatureScript("npc_sethria_druid_of_the_talon") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), wrathTimer(0) { }

        enum
        {
            SPELL_WRATH         = 9739,
        };

        void InitializeAI() override
        {
            SetCombatMovement(false);
        }

        void JustReachedHome() override
        {
            me->DespawnOrUnsummon();
        }

        void DoAction(int32 /*action*/) override
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    AttackStart(summoner);

            wrathTimer = 1;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (wrathTimer)
            {
                if (wrathTimer <= diff)
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (victim->IsWithinDist(me, 40.0f) && me->IsWithinLOSInMap(victim) && me->GetPower(POWER_MANA) > 100)
                        {
                            SetCombatMovement(false);
                            DoCastVictim(SPELL_WRATH);
                            wrathTimer = 4000;
                        }
                        else
                        {
                            SetCombatMovement(true);
                            wrathTimer = 1000;
                        }
                    }
                }
                else
                    wrathTimer -= diff;
            }

            DoMeleeAttackIfReady();
        }

    private:
        uint32 wrathTimer;
    };
};

class DelayEventGiveQuestCredit : public BasicEvent
{
public:
    DelayEventGiveQuestCredit(Creature* creature, ObjectGuid guid, uint32 id) : me(creature), playerGUID(guid), credit(id) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
            player->RewardPlayerAndGroupAtEvent(credit, player);

        return true;
    }

private:
    Creature* me;
    ObjectGuid playerGUID;
    uint32 credit;
};

class npc_avianas_egg : public CreatureScript
{
public:
    npc_avianas_egg() : CreatureScript("npc_avianas_egg") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_A_PRAYER_FOR_AVIANA       = 77394,
            SPELL_FLASH_OF_LIGHT            = 77413,

            NPC_QUEST_TRACKER               = 41310
        };

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_A_PRAYER_FOR_AVIANA)
            {
                DoCast(SPELL_FLASH_OF_LIGHT);
                me->m_Events.AddEvent(new DelayEventGiveQuestCredit(me, who->GetGUID(), NPC_QUEST_TRACKER), me->m_Events.CalculateTime(1500));
            }
        }
    };
};

class spell_calling_blaithe : public SpellScriptLoader
{
public:
    spell_calling_blaithe() : SpellScriptLoader("spell_calling_blaithe") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (Unit* caster = GetCaster())
            {
                if (Creature* blaithe = caster->FindNearestCreature(41084, 30.0f))
                    return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            }

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class npc_blaithe : public CreatureScript
{
public:
    npc_blaithe() : CreatureScript("npc_blaithe") { }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_GUT_RIP           = 32022,
            SPELL_EYE_PECK          = 49865,
            SPELL_THUNDERSTOMP      = 78678,

            EVENT_GUT_RIP           = 1,
            EVENT_EYE_PECK,
            EVENT_THUNDERSTOMP
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_GUT_RIP, 8000);
            events.ScheduleEvent(EVENT_EYE_PECK, 11000);
            events.ScheduleEvent(EVENT_THUNDERSTOMP, 5000);
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_GUT_RIP:
                        DoCastVictim(SPELL_GUT_RIP);
                        events.ScheduleEvent(EVENT_GUT_RIP, 12000);
                        break;
                    case EVENT_EYE_PECK:
                        DoCastVictim(SPELL_EYE_PECK);
                        events.ScheduleEvent(EVENT_EYE_PECK, 18000);
                        break;
                    case EVENT_THUNDERSTOMP:
                        DoCast(SPELL_THUNDERSTOMP);
                        events.ScheduleEvent(EVENT_THUNDERSTOMP, urand(14000, 22000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon();
        }

    private:
        EventMap events;
    };
};

class npc_blazebound_elemental : public CreatureScript
{
public:
    npc_blazebound_elemental() : CreatureScript("npc_blazebound_elemental") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FIRE_NOVA         = 11969,
            SPELL_FLAMING_SLICE     = 80031,

            EVENT_FIRE_NOVA         = 1,
            EVENT_FLAMING_SLICE
        };

        void Reset() override
        {
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FIRE_NOVA, 10000);
            events.ScheduleEvent(EVENT_FLAMING_SLICE, 5000);
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_FIRE_NOVA:
                        DoCast(SPELL_FIRE_NOVA);
                        events.ScheduleEvent(EVENT_FIRE_NOVA, 12000);
                        break;
                    case EVENT_FLAMING_SLICE:
                        DoCastVictim(SPELL_FLAMING_SLICE);
                        events.ScheduleEvent(EVENT_FLAMING_SLICE, urand(5000, 12000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_unbound_flame_spirit : public CreatureScript
{
public:
    npc_unbound_flame_spirit() : CreatureScript("npc_unbound_flame_spirit") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }
        
        void InitializeAI() override
        {
            if (Player* player = me->SelectNearestPlayer(20.0f))
                AttackStart(player);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_flamebreaker : public SpellScriptLoader
{
public:
    spell_flamebreaker() : SpellScriptLoader("spell_flamebreaker") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            GetTarget()->DealDamage(GetTarget(), GetTarget()->GetHealth());
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

class npc_hyjal_faerie_dragon : public CreatureScript
{
public:
    npc_hyjal_faerie_dragon() : CreatureScript("npc_hyjal_faerie_dragon") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), active(false) { }

        enum
        {
            SPELL_FEED_BERRIES              = 74513,
            SPELL_SPOT_INILTRATOR           = 74514,

            NPC_TWILIGHT_INCITER            = 39926,

            EVENT_MOVE_RANDOM               = 1,
            EVENT_CATCH
        };

        void Reset() override
        {
            active = false;
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (!active && spellInfo->Id == SPELL_FEED_BERRIES)
            {
                active = true;
                events.ScheduleEvent(EVENT_MOVE_RANDOM, 1500);
                playerGUID = who->GetGUID();
                me->StopMovingAndDisableMovementGenerators();
                Talk(0, playerGUID);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOVE_RANDOM:
                        me->GetMotionMaster()->MoveRandom(10.0f);
                        events.ScheduleEvent(EVENT_CATCH, urand(4000, 10000));
                        break;
                    case EVENT_CATCH:
                    {
                        me->StopMovingAndDisableMovementGenerators();
                        Position pos = me->GetNearPosition(10.0f, 0.0f);
                        if (Creature* inciter = me->SummonCreature(NPC_TWILIGHT_INCITER, pos, TEMPSUMMON_TIMED_DESPAWN, 300000))
                            inciter->SetFacingToObject(me);
                        Talk(1, playerGUID);
                        me->DespawnOrUnsummon(3000);
                        break;
                    }
                }
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->SetFacingToObject(me);
        }

    private:
        EventMap events;
        bool active;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_twilight_hunter : public CreatureScript
{
public:
    npc_twilight_hunter() : CreatureScript("npc_twilight_hunter") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_HYJAL_STAG              = 39588,

            SPELL_SHOOT_DUMMY           = 42131,

            SPELL_SHOOT                 = 6660,
            SPELL_CHIMERA_SHOT          = 80012,
            SPELL_IMMOLATION_TRAP       = 22910,
            SPELL_SERPENT_STING         = 80009,

            EVENT_SHOOT                 = 1,
            EVENT_CHIMERA_SHOT,
            EVENT_IMMOLATION_TRAP,
            EVENT_SERPENT_STING,

            ACTION_HUNT_STAG            = 1,
            ACTION_SHOOT_STAG,
            ACTION_MOVE_TO_STAG,
            ACTION_SKIN_STAG,
            ACTION_RETURN
        };

        void Reset() override
        {
            stagGUID.Clear();
            SetCombatMovement(false);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HUNT_STAG), me->m_Events.CalculateTime(urand(10000, 30000)), true, DEFAULT_BASIC_EVENT_ID);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_HUNT_STAG:
                    if (!me->IsInCombat())
                    {
                        if (Creature* stag = me->FindNearestCreature(NPC_HYJAL_STAG, 25.0f))
                        {
                            if (!stag->IsInCombat())
                            {
                                stagGUID = stag->GetGUID();
                                me->StopMovingAndDisableMovementGenerators();
                                me->SetFacingToObject(stag);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SHOOT_STAG), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                    }

                    if (stagGUID.IsEmpty())
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HUNT_STAG), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_SHOOT_STAG:
                    if (Creature* stag = ObjectAccessor::GetCreature(*me, stagGUID))
                    {
                        DoCast(stag, SPELL_SHOOT_DUMMY);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HUNT_STAG), me->m_Events.CalculateTime(urand(70000, 100000)), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    else
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HUNT_STAG), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_MOVE_TO_STAG:
                    if (Creature* stag = ObjectAccessor::GetCreature(*me, stagGUID))
                    {
                        Position pos = stag->GetNearPosition(2.0f, stag->GetRelativeAngle(me));
                        me->GetMotionMaster()->MoveSplinePoint(pos, 0.0, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SKIN_STAG), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                    else
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HUNT_STAG), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_SKIN_STAG:
                    me->SetStandState(UNIT_STAND_STATE_KNEEL);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                    break;
                case ACTION_RETURN:
                    me->SetStandState(UNIT_STAND_STATE_STAND);
                    if (Creature* stag = ObjectAccessor::GetCreature(*me, stagGUID))
                        stag->DespawnOrUnsummon(5000);
                    me->GetMotionMaster()->MoveTargetedHome();
                    break;
            }
        }

        void JustReachedHome()
        {
            if (!stagGUID.IsEmpty())
            {
                stagGUID.Clear();
                me->GetMotionMaster()->MoveRandom(5.0f, true);
            }
        }

        void SpellHitTarget(Unit* target, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_SHOOT_DUMMY)
            {
                me->Kill(target);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_STAG), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            switch (me->GetDisplayId())
            {
                case 2898:
                case 2883:
                    Talk(0);
                    break;
                case 2899:
                case 2882:
                case 2891:
                    Talk(1);
                    break;
                case 2890:
                    Talk(2);
                    break;
            }

            me->StopMovingAndDisableMovementGenerators();
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            stagGUID.Clear();
            events.ScheduleEvent(EVENT_SHOOT, 0);
            events.ScheduleEvent(EVENT_IMMOLATION_TRAP, 1000);
            events.ScheduleEvent(EVENT_CHIMERA_SHOT, 10000);
            events.ScheduleEvent(EVENT_SERPENT_STING, 5000);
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
                    case EVENT_SHOOT:
                        if (me->IsWithinLOSInMap(me->GetVictim()) && me->IsWithinDist(me->GetVictim(), 30.0f))
                        {
                            me->StopMovingAndDisableMovementGenerators();
                            SetCombatMovement(false);
                            DoCastVictim(SPELL_SHOOT);
                            events.ScheduleEvent(EVENT_SHOOT, 3000);
                        }
                        else
                        {
                            SetCombatMovement(true);
                            me->GetMotionMaster()->MoveChase(me->GetVictim());
                            events.ScheduleEvent(EVENT_SHOOT, 500);
                        }
                        break;
                    case EVENT_CHIMERA_SHOT:
                        DoCastVictim(SPELL_CHIMERA_SHOT);
                        events.ScheduleEvent(EVENT_CHIMERA_SHOT, urand(10000, 15000));
                        break;
                    case EVENT_IMMOLATION_TRAP:
                        DoCast(SPELL_IMMOLATION_TRAP);
                        events.ScheduleEvent(EVENT_IMMOLATION_TRAP, urand(15000, 25000));
                        break;
                    case EVENT_SERPENT_STING:
                        DoCastVictim(SPELL_SERPENT_STING);
                        events.ScheduleEvent(EVENT_SERPENT_STING, urand(8000, 12000));
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid stagGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_eye_of_twilight_illusion : public CreatureScript
{
public:
    npc_eye_of_twilight_illusion() : CreatureScript("npc_eye_of_twilight_illusion") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_MIRROR_IMAGE      = 74314,

            NPC_HOVEL_SHADOWCASTER  = 39643,

            EVENT_OGRE_TALK         = 1,
            EVENT_TALK_1,
            EVENT_TALK_2,
            EVENT_TALK_3,

            EVENT_CHECK
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetDisableGravity(true);
            me->SetHover(true);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_UNK_15);

            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            summoner->CastSpell(me, SPELL_MIRROR_IMAGE, true);
            
            events.ScheduleEvent(EVENT_CHECK, 5000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_CHECK:
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            if (summoner->IsWithinDist(me, 25.0f))
                                events.ScheduleEvent(EVENT_OGRE_TALK, 500);
                            else
                                events.ScheduleEvent(EVENT_CHECK, 1000);
                        }
                        break;
                    case EVENT_OGRE_TALK:
                        if (Creature* ogre = me->FindNearestCreature(NPC_HOVEL_SHADOWCASTER, 10.0))
                            ogre->AI()->Talk(0, me->ToTempSummon()->GetSummonerGUID(), true);
                        events.ScheduleEvent(EVENT_TALK_1, 5000);
                        break;
                    case EVENT_TALK_1:
                        Talk(0);
                        events.ScheduleEvent(EVENT_TALK_2, 5000);
                        break;
                    case EVENT_TALK_2:
                        Talk(1);
                        events.ScheduleEvent(EVENT_TALK_3, 5000);
                        break;
                    case EVENT_TALK_3:
                        Talk(2);
                        me->DespawnOrUnsummon(5000);
                        break;
                }
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summoned->SetFacingToObject(me);
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

enum
{
    QUEST_FLIGHT_IN_THE_FIRELANDS       = 25523,
    QUEST_WAVE_ONE                      = 25525,
    QUEST_WAVE_TWO                      = 25544,
    QUEST_EGG_WAVE                      = 25560,
    QUEST_VIGILANCE_ON_WINGS            = 29177,

    ITEM_FIRELANCE                      = 52716,

    NPC_HATCHERY_BUNNY                  = 39859,
    NPC_AVIANAS_GUARDIAN                = 39710,
    NPC_BOULDER                         = 40708,

    SPELL_I_AM_A_FLAMING_BOULDER        = 75916,
    SPELL_EXPLOSION                     = 62987,
    SPELL_FIERY_ALESPLOSION             = 86776,

    PHASE_WAVE_2                        = 8388608,
    PHASE_EGG_WAVE                      = 4194304,

    EVENT_SPAWN_BOULDER                 = 1
};

class DelayEventCheckFlightProgress : public BasicEvent
{
public:
    DelayEventCheckFlightProgress(Creature* me, ObjectGuid guid, uint32 quest, uint8 text1) : m_me(me), playerGUID(guid), questId(quest), textId1(text1)
    {
        for (uint8 i = 1; i <= 3; i++)
            saidThis[i] = false;
    }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*m_me, playerGUID))
        {
            switch (player->GetQuestStatus(questId))
            {
                case QUEST_STATUS_INCOMPLETE:
                    if (m_me->IsAIEnabled())
                    {
                        if (player->GetVehicle() && player->GetVehicle()->GetCreatureEntry() == NPC_AVIANAS_GUARDIAN)
                        {
                            if (textId1)
                            {
                                m_me->AI()->Talk(textId1, playerGUID, true);
                                m_me->m_Events.AddEvent(new DelayEventTalkTo(m_me, textId1 + 1, playerGUID, true), m_me->m_Events.CalculateTime(1000));
                                return true;
                            }
                            else if (!saidThis[3])
                            {
                                m_me->AI()->Talk(3, playerGUID, true);
                                saidThis[3] = true;
                            }
                        }
                        else if (player->HasItemOrGemWithIdEquipped(ITEM_FIRELANCE, 1))
                        {
                            if (!saidThis[2])
                            {
                                m_me->AI()->Talk(2, playerGUID, true);
                                saidThis[2] = true;
                            }
                        }
                        else if (player->HasItemCount(ITEM_FIRELANCE))
                        {
                            if (!saidThis[1])
                            {
                                m_me->AI()->Talk(1, playerGUID, true);
                                saidThis[1] = true;
                            }
                        }
                    }
                    m_me->m_Events.AddEvent(this, m_me->m_Events.CalculateTime(300));
                    return false;
                case QUEST_STATE_COMPLETE:
                    if (m_me->IsAIEnabled() && questId == QUEST_FLIGHT_IN_THE_FIRELANDS)
                        m_me->AI()->Talk(4, playerGUID, true);
                    break;
                default:
                    break;
            }
        }
        return true;
    }

private:
    Creature* m_me;
    ObjectGuid playerGUID;
    uint32 questId;
    uint8 textId1;
    std::unordered_map<uint8, bool> saidThis;
};

class DelayEventBoulderExplode : public BasicEvent
{
public:
    DelayEventBoulderExplode(Creature* me) : m_me(me) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->RemoveAllAuras();
        m_me->SetDisplayId(27823);
        m_me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
        m_me->CastSpell(m_me, SPELL_EXPLOSION, true);
        for (uint8 i = 0; i < 3; i++)
            m_me->CastSpell(m_me, SPELL_FIERY_ALESPLOSION, true);
        m_me->DespawnOrUnsummon(500);
        return true;
    }

private:
    Creature* m_me;
};

const Position BoulderPositions[14] =
{
    { 4618.634f, -2380.902f, 879.7186f, 0.0f },
    { 4656.943f, -2395.042f, 881.7643f, 0.0f },
    { 4736.613f, -2502.437f, 872.4366f, 0.0f },
    { 4791.416f, -2549.759f, 855.0757f, 0.0f },
    { 4636.174f, -2498.856f, 871.0527f, 0.0f },
    { 4766.668f, -2546.780f, 776.5389f, 0.0f },
    { 4572.995f, -2424.851f, 766.7573f, 0.0f },
    { 4601.559f, -2449.398f, 766.9257f, 0.0f },
    { 4658.399f, -2459.705f, 821.9286f, 0.0f },
    { 4723.060f, -2416.361f, 796.8840f, 0.0f },
    { 4678.486f, -2426.086f, 824.9615f, 0.0f },
    { 4676.651f, -2517.370f, 799.3242f, 0.0f },
    { 4682.313f, -2383.258f, 711.0885f, 0.0f },
    { 4715.442f, -2392.250f, 821.4156f, 0.0f }
};

class npc_farden_talonstrike : public CreatureScript
{
public:
    npc_farden_talonstrike() : CreatureScript("npc_farden_talonstrike") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            events.ScheduleEvent(EVENT_SPAWN_BOULDER, 6000);
        }

        void sQuestAccept(Player* player, const Quest* quest) override
        {
            uint8 textId = 0;

            switch (quest->GetQuestId())
            {
                case QUEST_WAVE_ONE:
                    textId = 5;
                    break;
                case QUEST_WAVE_TWO:
                    textId = 7;
                    break;
                case QUEST_EGG_WAVE:
                    textId = 9;
                    break;
                case QUEST_VIGILANCE_ON_WINGS:
                    textId = 11;
                    break;
            }

            if (!player->HasItemCount(ITEM_FIRELANCE))
                Talk(0, player->GetGUID(), true);

            me->m_Events.AddEvent(new DelayEventCheckFlightProgress(me, player->GetGUID(), quest->GetQuestId(), textId), me->m_Events.CalculateTime(50));
        }

        void UpdateAI(uint32 diff) override 
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_SPAWN_BOULDER)
            {
                if (Creature* boulder = me->SummonCreature(NPC_BOULDER, BoulderPositions[urand(0, 13)]))
                {
                    boulder->SetPhaseMask(PHASE_WAVE_2 | PHASE_EGG_WAVE, true);
                    boulder->CastSpell(boulder, SPELL_I_AM_A_FLAMING_BOULDER, true);
                    boulder->GetMotionMaster()->MoveFall();
                    boulder->m_Events.AddEvent(new DelayEventBoulderExplode(boulder), boulder->m_Events.CalculateTime(boulder->GetSplineDuration()));
                }
                events.ScheduleEvent(EVENT_SPAWN_BOULDER, 6000);
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class at_guardian_flag : public AreaTriggerScript
{
public:
    at_guardian_flag() : AreaTriggerScript("at_guardian_flag") { }

    enum
    {
        QUEST_FLIGHT_IN_THE_FIRELANDS       = 25523,
        NPC_GUARDIAN_FLAG_TRACKER           = 47459
    };

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
    {
        if (player->GetQuestStatus(QUEST_FLIGHT_IN_THE_FIRELANDS) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(NPC_GUARDIAN_FLAG_TRACKER);
        return true;
    }
};

class spell_flying_a_guardian : public SpellScriptLoader
{
public:
    spell_flying_a_guardian() : SpellScriptLoader("spell_flying_a_guardian") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnPeriodic(AuraEffect const* aurEff)
        {
            if (GetCaster()->GetVehicle() && GetCaster()->GetVehicle()->GetCreatureEntry() == 39710)
                return;

            PreventDefaultAction();
            Remove();
        }

        void Register()
        {
            OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

class spell_mounting_avianas_guardian : public SpellScriptLoader
{
public:
    spell_mounting_avianas_guardian() : SpellScriptLoader("spell_mounting_avianas_guardian") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScriptEffect(SpellEffIndex effIndex)
        {
            GetCaster()->CastSpell(GetCaster(), 75729, true);
        };

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class npc_firelands_egg : public CreatureScript
{
public:
    npc_firelands_egg() : CreatureScript("npc_firelands_egg") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_EGG_KERSPLAT      = 77810
        };

        void JustDied(Unit* /*who*/) override
        {
            me->CastSpell(me, SPELL_EGG_KERSPLAT, true);
            me->DespawnOrUnsummon(5000);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_tholembaar_summon_bunny : public CreatureScript
{
public:
    npc_tholembaar_summon_bunny() : CreatureScript("npc_tholembaar_summon_bunny") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FLAME_CIRCLE                  = 74796,
            SPELL_GROUND_BURST_AND_LAVA         = 74787,

            NPC_THOLEMBAAR                      = 40107
        };

        void IsSummonedBy(Unit* summoner) override
        {
            DoCast(SPELL_FLAME_CIRCLE);

            Position SP = me->GetPosition();
            SP.m_positionZ -= 8.0f;
            if (Creature* tholembaar = summoner->SummonCreature(NPC_THOLEMBAAR, SP, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 10000))
            {
                tholembaar->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                tholembaar->EnterVehicle(me);
            }

            me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_GROUND_BURST_AND_LAVA, me->GetGUID()), me->m_Events.CalculateTime(2300));
            me->DespawnOrUnsummon(2500);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class DelayEventTholembaarAttack : public BasicEvent
{
public:
    DelayEventTholembaarAttack(Creature* me, ObjectGuid guid) : m_me(me), playerGUID(guid) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (m_me->GetVehicle())
            m_me->ExitVehicle();

        m_me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);

        if (m_me->IsAIEnabled())
            if (Player* player = ObjectAccessor::GetPlayer(*m_me, playerGUID))
                m_me->AI()->AttackStart(player);

        m_me->CastSpell(m_me, 74788, true);
        return true;
    }

private:
    Creature* m_me;
    ObjectGuid playerGUID;
};

class npc_tholembaar : public CreatureScript
{
public:
    npc_tholembaar() : CreatureScript("npc_tholembaar") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FLAME_STOMP       = 80600,
            EVENT_FLAME_STOMP       = 1
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->m_Events.AddEvent(new DelayEventTholembaarAttack(me, summoner->GetGUID()), me->m_Events.CalculateTime(2500));
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(0);
            events.ScheduleEvent(EVENT_FLAME_STOMP, 5000);
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_FLAME_STOMP)
            {
                DoCastVictim(SPELL_FLAME_STOMP);
                events.ScheduleEvent(EVENT_FLAME_STOMP, 15000);
            }

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(1);
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_tholembaar_summoning_ritual : public SpellScriptLoader
{
public:
    spell_tholembaar_summoning_ritual() : SpellScriptLoader("spell_tholembaar_summoning_ritual") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (Unit* caster = GetCaster())
            {
                if (Creature* blaithe = caster->FindNearestCreature(40107, 300.0f))
                    return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            }

            return SPELL_CAST_OK;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

const Position TyrusBindingsPositions[2] =
{
    { 4931.040f, -1868.500f, 1334.790f, 3.229f },
    { 4915.540f, -1869.709f, 1334.770f, 0.087f }
};

class npc_tyrus_blackhorn : public CreatureScript
{
public:
    npc_tyrus_blackhorn() : CreatureScript("npc_tyrus_blackhorn") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }
        
        enum
        {
            QUEST_BLACK_HEART_OF_FLAME          = 25428,

            NPC_TYRUS_BLACKHORNS_BINDINGS       = 40169,

            NPC_EVENT_TYRUS                     = 40172,

            SPELL_TYRUS_BINDINGS_RIGHT          = 74677,
            SPELL_TYRUS_BINDINGS_LEFT           = 74678,

            SPELL_BLACKHORN_CONVINCED           = 74722
        };

        void InitializeAI() override
        {
            for (uint8 i = 0; i < 2; i++)
            {
                if (Creature* binding = me->SummonCreature(NPC_TYRUS_BLACKHORNS_BINDINGS, TyrusBindingsPositions[i]))
                {
                    binding->CastSpell(binding, 74676, true);
                    binding->CastSpell(binding, 73426, true);
                    binding->CastSpell(binding, 76633, true);
                    binding->SetPhaseMask(me->GetPhaseMask(), true);
                    binding->CastSpell(me, SPELL_TYRUS_BINDINGS_RIGHT + i);
                }
            }
        }

        void sQuestReward(Player* player, Quest const* quest, uint32 /*opt*/) override
        {
            if (quest->GetQuestId() == QUEST_BLACK_HEART_OF_FLAME)
            {
                if (Creature* tyrus = player->SummonCreature(NPC_EVENT_TYRUS, me->GetPosition()))
                {
                    tyrus->SetPhaseMask(me->GetPhaseMask(), true);
                    tyrus->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());

                    for (uint8 i = 0; i < 2; i++)
                    {
                        if (Creature* binding = me->SummonCreature(NPC_TYRUS_BLACKHORNS_BINDINGS, TyrusBindingsPositions[i]))
                        {
                            binding->CastSpell(binding, 74676, true);
                            tyrus->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());
                            binding->SetPhaseMask(me->GetPhaseMask(), true);
                            binding->DespawnOrUnsummon(40000);
                        }
                    }

                    if (Quest const* newQuest = sObjectMgr->GetQuestTemplate(29066))
                    {
                        player->AddQuestAndCheckCompletion(newQuest, nullptr);
                        player->PlayerTalkClass->SendQuestGiverQuestDetails(newQuest, player->GetGUID(), false, player->GetGUID(), true);
                    }
                }
            }
        }

        void sGossipSelect(Player* player, uint32 sender, uint32 /*action*/) override
        {
            if (sender == 11325)
            {
                Talk(0, player->GetGUID(), true);
                me->CastSpell(player, SPELL_BLACKHORN_CONVINCED);
                player->PlayerTalkClass->SendCloseGossip();
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyjal_wee_animal : public CreatureScript
{
public:
    npc_hyjal_wee_animal() : CreatureScript("npc_hyjal_wee_animal") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_TRANSFORM_VISUAL      = 74620
        };

        void JustRespawned() override
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void OnSpellClick(Unit* /*who*/, bool& /**/)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->StopMovingAndDisableMovementGenerators();
            me->CastSpell(me, SPELL_TRANSFORM_VISUAL);
            me->DespawnOrUnsummon(1500);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyjal_injured_fawn : public CreatureScript
{
public:
    npc_hyjal_injured_fawn() : CreatureScript("npc_hyjal_injured_fawn") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void JustRespawned() override
        {
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
        }

        void OnSpellClick(Unit* /*who*/, bool& /**/)
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            me->DespawnOrUnsummon(2200);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position MylunePos = { 5123.135f, -1745.403f, 1334.41f, 5.5676f };

class npc_hyjal_injured_fawn_follower : public CreatureScript
{
public:
    npc_hyjal_injured_fawn_follower() : CreatureScript("npc_hyjal_injured_fawn_follower") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            EVENT_FOLLOW_PLAYER     = 1,
            NPC_QUEST_CREDIT        = 40031
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->SetTerrainswap(719);
            playerGUID = summoner->GetGUID();
            events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 0);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_FOLLOW_PLAYER)
            {
                Player* player = ObjectAccessor::GetPlayer(*me, playerGUID);
                if (!player)
                {
                    me->DespawnOrUnsummon();
                    return;
                }

                if (me->GetDistance(MylunePos) < 15.0f)
                {
                    player->KilledMonsterCredit(NPC_QUEST_CREDIT);
                    me->DespawnOrUnsummon();
                    return;
                }

                if (!me->isMoving() || !me->IsWithinDist(player, 10.0f))
                {
                    float angle = frand(PET_FOLLOW_ANGLE, PET_FOLLOW_ANGLE * 3.0f);
                    me->SetSpeed(MOVE_RUN, player->GetSpeed(player->IsFlying() ? MOVE_FLIGHT : MOVE_RUN) / 6.5f);
                    me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, angle);
                }

                events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 1000);
            }
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class go_flameward : public GameObjectScript
{
public:
    go_flameward() : GameObjectScript("go_flameward") { }

private:
    enum
    {
        QUEST_PREPPING_THE_SOIL     = 25502,
        NPC_ACTIVATED_FLAMEWARD     = 40460
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (player->GetQuestStatus(QUEST_PREPPING_THE_SOIL) == QUEST_STATUS_INCOMPLETE && !player->FindNearestCreature(NPC_ACTIVATED_FLAMEWARD, 20.0f))
        {
            player->SummonCreature(NPC_ACTIVATED_FLAMEWARD, go->GetPosition());
            return false;
        }
        return true;
    }
};

class npc_activated_flameward : public CreatureScript
{
public:
    npc_activated_flameward() : CreatureScript("npc_activated_flameward") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), summons(me), count(0) { }

        enum
        {
            SPELL_FLAMEWARD_ACTIVATED       = 75470,
            SPELL_FLAMEWARD_DEFENDED        = 75471,
            SPELL_KERSPLASH                 = 75449,

            EVENT_SUMMON_CHARBRINGER        = 1,
            EVENT_END,

            NPC_ASHBEARER                   = 46925
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->setActive(true);
            me->SetReactState(REACT_PASSIVE);
            playerGUID = summoner->GetGUID();
            Talk(0, summoner->GetGUID(), true);
            summoner->CastSpell(summoner, SPELL_FLAMEWARD_ACTIVATED);
            events.ScheduleEvent(EVENT_SUMMON_CHARBRINGER, 5000);
            events.ScheduleEvent(EVENT_END, 60000);
        }

        void AttackStart(Unit* /*who*/) override { }
        void EnterEvadeMode() override { }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_CHARBRINGER:
                    {
                        Player* player = ObjectAccessor::GetPlayer(*me, playerGUID);
                        if (!player || !me->IsWithinDist(player, 50.0f))
                        {
                            events.Reset();
                            summons.DespawnAll();
                            me->DespawnOrUnsummon();
                            return;
                        }

                        Position pos = me->GetNearPosition(20.0f, frand(0.0f, 2.0f * M_PI));
                        me->SummonCreature(NPC_ASHBEARER, pos);
                        break;
                    }
                    case EVENT_END:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            events.Reset();
                            DoCast(SPELL_KERSPLASH);
                            me->RemoveAllAuras();
                            player->CastSpell(player, SPELL_FLAMEWARD_DEFENDED, true);
                            Talk(1, playerGUID, true);
                            me->DespawnOrUnsummon(8000);
                        }
                        break;
                }
            }
        }

        void OnDespawn() override
        {
            summons.DespawnAll();
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            summons.RemoveGUID(summoned->GetGUID());
            summoned->DespawnOrUnsummon(10000);

            switch (count)
            {
                case 1:
                case 2:
                    events.ScheduleEvent(EVENT_SUMMON_CHARBRINGER, 6000);
                    break;
                case 3:
                    events.ScheduleEvent(EVENT_SUMMON_CHARBRINGER, 6000);
                    events.ScheduleEvent(EVENT_SUMMON_CHARBRINGER, 7000);
                    break;
                case 5:
                    events.RescheduleEvent(EVENT_END, 5000);
                    break;
            }
        }

        void JustDied(Unit* /*who*/) override
        {
            events.Reset();
            me->DespawnOrUnsummon(1000);
        }

        void JustSummoned(Creature* summoned) override
        {
            count++;
            summons.Summon(summoned);
            if (summoned->IsAIEnabled())
                summoned->AI()->AttackStart(me);
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        SummonList summons;
        uint8 count;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyjal_ashbearer : public CreatureScript
{
public:
    npc_hyjal_ashbearer() : CreatureScript("npc_hyjal_ashbearer") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_FLAME_EDGE            = 80561,
            SPELL_FLAME_LASH            = 18543,
            SPELL_FLAME_THROWER         = 80594,

            EVENT_FLAME_EDGE            = 1,
            EVENT_FLAME_LASH,
            EVENT_FLAME_THROWER
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FLAME_EDGE, 5000);
            events.ScheduleEvent(EVENT_FLAME_LASH, 8000);
            events.ScheduleEvent(EVENT_FLAME_THROWER, 15000);
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon();
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_FLAME_EDGE:
                        DoCastVictim(SPELL_FLAME_EDGE);
                        events.ScheduleEvent(EVENT_FLAME_EDGE, 8000);
                        break;
                    case EVENT_FLAME_LASH:
                        DoCastVictim(SPELL_FLAME_EDGE);
                        events.ScheduleEvent(EVENT_FLAME_EDGE, 20000);
                        break;
                    case EVENT_FLAME_THROWER:
                        DoCastVictim(SPELL_FLAME_THROWER);
                        events.ScheduleEvent(EVENT_FLAME_THROWER, 25000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(1);
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_heap_of_core_hound_innards : public CreatureScript
{
public:
    npc_heap_of_core_hound_innards() : CreatureScript("npc_heap_of_core_hound_innards") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            EVENT_FIND_NEMESIS          = 1,

            NPC_NEMSIS                  = 40340
        };

        void IsSummonedBy(Unit* summoner) override
        {
            events.ScheduleEvent(EVENT_FIND_NEMESIS, 1000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_FIND_NEMESIS)
            {
                if (Creature* nemesis = me->FindNearestCreature(NPC_NEMSIS, 50.0f))
                {
                    if (nemesis->getFaction() != 2028 && nemesis->IsAIEnabled())
                    {
                        nemesis->AI()->SetGUID(me->GetGUID());
                        return;
                    }
                }

                events.ScheduleEvent(EVENT_FIND_NEMESIS, 1000);
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_nemesis : public CreatureScript
{
public:
    npc_nemesis() : CreatureScript("npc_nemesis") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_RETRIEVING_SHELL      = 75570,
            SPELL_TAUNT_VISUAL          = 75580,
            SPELL_SELF_STUN_15_SECONDS  = 14821,

            EVENT_MOVE_TO_INNARDS       = 1,
            EVENT_RESET
        };

        void InitializeAI() override
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
        }

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            if (Creature* innards = ObjectAccessor::GetCreature(*me, guid))
            {
                innardsGUID = guid;
                Talk(0, guid);
                me->setFaction(2028);
                me->SetHomePosition(me->GetPosition());
                me->StopMoving();
                me->GetMotionMaster()->MoveDistract(60000);
                me->SetFacingToObject(innards);
                DoCast(SPELL_TAUNT_VISUAL);
                events.ScheduleEvent(EVENT_MOVE_TO_INNARDS, 2000);
            }
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_RETRIEVING_SHELL)
            {
                Talk(1, who);
                Talk(2, who);
                DoCast(SPELL_SELF_STUN_15_SECONDS);
                me->RestoreFaction();
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_MOVE_TO_INNARDS:
                        if (Creature* innards = ObjectAccessor::GetCreature(*me, innardsGUID))
                        {
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            Position pos = innards->GetNearPosition(6.0f, innards->GetRelativeAngle(me));
                            me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                            events.ScheduleEvent(EVENT_RESET, 40000);
                        }
                        events.ScheduleEvent(EVENT_RESET, 40000);
                        break;
                    case EVENT_RESET:
                        me->RestoreFaction();
                        EnterEvadeMode();
                        break;
                }
            }

            ScriptedAI::UpdateAI(diff);
        }

    private:
        EventMap events;
        ObjectGuid innardsGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_force_player_to_take_shell_fragment : public SpellScriptLoader
{
public:
    spell_force_player_to_take_shell_fragment() : SpellScriptLoader("spell_force_player_to_take_shell_fragment") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleScriptEffect(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);
            GetHitUnit()->CastSpell(GetHitUnit(), 75570);
        };

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_160);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class DelayEventSummonWeeTurtle : public BasicEvent
{
public:
    DelayEventSummonWeeTurtle(Creature* me) : m_me(me) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->CastSpell(m_me, 75630, true);
        m_me->DealDamage(m_me, m_me->GetHealth());
        return true;
    }

private:
    Creature* m_me;
};

class npc_hyjal_deep_corruptor : public CreatureScript
{
public:
    npc_hyjal_deep_corruptor() : CreatureScript("npc_hyjal_deep_corruptor") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_PURPLE_BEAM           = 75641,
            SPELL_WATER_BUBBLES         = 75632,
            SPELL_SUMMON_A_WEE_TURTLE   = 75630,

            NPC_TORTOLLAS_EGG           = 40555
        };

        void InitializeAI() override
        {
            SpawnEgg();
        }

        void JustRespawned() override
        {
            SpawnEgg();
        }

        void SpawnEgg()
        {
            DespawnCreature(eggGUID);
            Position pos = me->GetNearPosition(5.0f, 0.0f);
            if (Creature* egg = me->SummonCreature(NPC_TORTOLLAS_EGG, pos))
            {
                me->SetFacingToObject(egg);
                me->CastSpell(egg, SPELL_PURPLE_BEAM);
                eggGUID = egg->GetGUID();
            }
        }

        void JustReachedHome() override
        {
            if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
                me->CastSpell(egg, SPELL_PURPLE_BEAM);
            else
                SpawnEgg();
        }

        void JustDied(Unit* who) override
        {
            if (Creature* egg = ObjectAccessor::GetCreature(*me, eggGUID))
            {
                egg->CastSpell(egg, SPELL_WATER_BUBBLES);
                egg->m_Events.AddEvent(new DelayEventSummonWeeTurtle(egg), egg->m_Events.CalculateTime(2000));
                egg->DespawnOrUnsummon(3000);
            }
        }

    private:
        ObjectGuid eggGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class go_hyjal_rod_of_subjugation : public GameObjectScript
{
public:
    go_hyjal_rod_of_subjugation() : GameObjectScript("go_hyjal_rod_of_subjugation") { }

private:
    enum
    {
        QUEST_BREAKING_THE_BONDS        = 25514,
        
        GO_ROD_RIGHT                    = 202954,
        GO_ROD_LEFT                     = 202955,

        SPELL_SEE_CHAIN_RIGHT           = 75605,
        SPELL_SEE_CHAIN_LEFT            = 75606,

        SPELL_SUMMON_TWILIGHT_DOMINATOR = 75625,

        NPC_QUEST_CREDIT_1              = 40544,
        NPC_QUEST_CREDIT_2              = 40545
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (player->GetQuestStatus(QUEST_BREAKING_THE_BONDS) != QUEST_STATUS_INCOMPLETE)
            return true;

        auto itr = player->getQuestStatusMap().find(QUEST_BREAKING_THE_BONDS);
        if (itr == player->getQuestStatusMap().end())
            return true;

        if (go->GetEntry() == GO_ROD_RIGHT && itr->second.CreatureOrGOCount[0] == 0)
        {
            player->KilledMonsterCredit(NPC_QUEST_CREDIT_1);
            player->RemoveAurasDueToSpell(SPELL_SEE_CHAIN_RIGHT);
            player->CastSpell(player, SPELL_SUMMON_TWILIGHT_DOMINATOR, true);
            return true;
        }

        if (go->GetEntry() == GO_ROD_LEFT && itr->second.CreatureOrGOCount[1] == 0)
        {
            player->KilledMonsterCredit(NPC_QUEST_CREDIT_2);
            player->RemoveAurasDueToSpell(SPELL_SEE_CHAIN_LEFT);
            player->CastSpell(player, SPELL_SUMMON_TWILIGHT_DOMINATOR, true);
            return true;
        }

        return true;
    }
};

class npc_hyjal_twilight_dominator : public CreatureScript
{
public:
    npc_hyjal_twilight_dominator() : CreatureScript("npc_hyjal_twilight_dominator") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }
        
        void IsSummonedBy(Unit* summoner) override
        {
            AttackStart(summoner);
            Talk(0);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position SanctuaryOfMalorneYseraSP = { 4422.13f, -2076.76f, 1210.783f, 4.884204f };
const Position AessinaVehicleSP = { 5135.51f, -1756.11f, 1336.44f, 0.147054f };
const Position AessinaSP = { 5144.65f, -1754.79f, 1339.80f, 3.351078f };

class DelayEventRideVehicle : public BasicEvent
{
public:
    DelayEventRideVehicle(Creature* veh, ObjectGuid guid, uint8 seatId) : vehicle(veh), unitGUID(guid), seat(seatId) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (Unit* unit = ObjectAccessor::GetUnit(*vehicle, unitGUID))
            unit->EnterVehicle(vehicle, seat);
        return true;
    }

private:
    Creature* vehicle;
    ObjectGuid unitGUID;
    uint8 seat;
};

class DelayEventSetFacing : public BasicEvent
{
public:
    DelayEventSetFacing(Creature* creature, ObjectGuid guid) : aessina(creature), playerGUID(guid) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (Player* player = ObjectAccessor::GetPlayer(*aessina, playerGUID))
            aessina->SetFacingToObject(player);
        return true;
    }

private:
    Creature* aessina;
    ObjectGuid playerGUID;
};

class npc_hyjal_hamuul_runetotem : public CreatureScript
{
public:
    npc_hyjal_hamuul_runetotem() : CreatureScript("npc_hyjal_hamuul_runetotem") { }

private:

    enum
    {
        QUEST_AN_ANCIENT_AWAKENS                = 25520,
        QUEST_AESSINAS_MIRACLE                  = 25372,

        NPC_VISION_OF_YSERA                     = 46998,

        NPC_AESSINA                             = 41406,
        NPC_FLOATING_VEHICLE                    = 41459,
        NPC_HAMUUL_NEW_PHASE                    = 41480,

        SPELL_LIGHT_OF_AVIANA                   = 76743,
        //SPELL_SUMMON_AESSINA                    = 77577,
        //SPELL_SUMMON_FLOAT_VEHICLE              = 77574,
        //SPELL_PLAYER_INVISIBILITY               = 77980
    };

    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
    {
        switch (quest->GetQuestId())
        {
            case QUEST_AN_ANCIENT_AWAKENS:
                if (Creature* ysera = player->SummonCreature(NPC_VISION_OF_YSERA, SanctuaryOfMalorneYseraSP, TEMPSUMMON_TIMED_DESPAWN, 1200000))
                {
                    ysera->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, player->GetGUID());
                    ysera->CastSpell(ysera, SPELL_LIGHT_OF_AVIANA, true);
                    ysera->SetFacingToObject(player);
                    ysera->AI()->Talk(0, player->GetGUID(), true);
                    ysera->m_Events.AddEvent(new DelayEventTalkTo(ysera, 1, player->GetGUID(), true), ysera->m_Events.CalculateTime(2000));
                }
                break;
            case QUEST_AESSINAS_MIRACLE:
                if (Creature* veh = player->SummonCreature(NPC_FLOATING_VEHICLE, AessinaVehicleSP, TEMPSUMMON_TIMED_DESPAWN, 62000))
                {
                    if (Creature* aessina = player->SummonCreature(NPC_AESSINA, AessinaSP, TEMPSUMMON_TIMED_DESPAWN, 63000))
                    {
                        aessina->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, player->GetGUID());
                        veh->SetCustomVisibility(CUSTOM_VISIBILITY_SEER | CUSTOM_VISIBILITY_CREATURE, player->GetGUID());

                        veh->m_Events.AddEvent(new DelayEventRideVehicle(veh, player->GetGUID(), 0), veh->m_Events.CalculateTime(500));
                        veh->m_Events.AddEvent(new DelayEventRideVehicle(veh, aessina->GetGUID(), 1), veh->m_Events.CalculateTime(400));

                        aessina->m_Events.AddEvent(new DelayEventSetFacing(aessina, player->GetGUID()), aessina->m_Events.CalculateTime(500));

                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 0, player->GetGUID(), true), aessina->m_Events.CalculateTime(3000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 1, player->GetGUID(), true), aessina->m_Events.CalculateTime(11000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 2, player->GetGUID(), true), aessina->m_Events.CalculateTime(19000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 3, player->GetGUID(), true), aessina->m_Events.CalculateTime(27000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 4, player->GetGUID(), true), aessina->m_Events.CalculateTime(37000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 5, player->GetGUID(), true), aessina->m_Events.CalculateTime(47000));
                        aessina->m_Events.AddEvent(new DelayEventTalkTo(aessina, 6, player->GetGUID(), true), aessina->m_Events.CalculateTime(56000));

                        if (Creature* hamuul = player->FindNearestCreature(NPC_HAMUUL_NEW_PHASE, 50.0f))
                            hamuul->m_Events.AddEvent(new DelayEventTalkTo(hamuul, 0, player->GetGUID(), true), hamuul->m_Events.CalculateTime(64000));
                    }
                }
                break;
        }

        return false;
    }
};

class npc_nordu : public CreatureScript
{
public:
    npc_nordu() : CreatureScript("npc_nordu") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_FIERY_TORMENTOR     = 41396,

            SPELL_FIREBALL          = 77508,

            EVENT_MOVE_TORMENTOR    = 1,
            EVENT_FIREBALL
        };

        void InitializeAI() override
        {
            attackerGUIDs.resize(3);
            events.ScheduleEvent(EVENT_MOVE_TORMENTOR, 0);
            events.ScheduleEvent(EVENT_FIREBALL, 1000);
        }

        class ValidFieryTormentorsInRange
        {
        public:
            ValidFieryTormentorsInRange(Position pos, GuidVector guids) : m_pos(pos), currentGUIDs(guids) { }
            bool operator() (Unit* unit)
            {
                if (unit->GetEntry() != NPC_FIERY_TORMENTOR || unit->isDead() || unit->IsInCombat() || unit->GetDistance(m_pos) > 100.0f)
                    return false;

                for (auto& guid : currentGUIDs)
                    if (guid == unit->GetGUID())
                        return false;

                return true;
            }

        private:
            Position m_pos;
            GuidVector currentGUIDs;
        };

        Creature* GetFieryTormentor()
        {
            std::list<Creature*> tormentors;

            CellCoord pair(Trinity::ComputeCellCoord(me->GetPositionX(), me->GetPositionY()));
            Cell cell(pair);
            cell.SetNoCreate();

            ValidFieryTormentorsInRange check(me->GetPosition(), attackerGUIDs);
            Trinity::CreatureListSearcher<ValidFieryTormentorsInRange> searcher(me, tormentors, check);

            Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(searcher), *(me->GetMap()), *me, 150.0f);

            if (tormentors.empty())
                return nullptr;

            return Trinity::Containers::SelectRandomContainerElement(tormentors);
        }

        void SelectTormentor(uint8 index)
        {
            if (Creature* tormentor = GetFieryTormentor())
            {
                attackerGUIDs[index] = tormentor->GetGUID();
                tormentor->StopMoving();
                tormentor->GetMotionMaster()->MoveChase(me, frand(15.0f, 25.0f), me->GetRelativeAngle(tormentor));
            }
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_MOVE_TORMENTOR:
                    for (uint8 i = 0; i < 3; i++)
                    {
                        if (attackerGUIDs[i].IsEmpty())
                            SelectTormentor(i);
                        else
                        {
                            Creature* tormentor = ObjectAccessor::GetCreature(*me, attackerGUIDs[i]);
                            if (!tormentor || tormentor->IsInCombat() || tormentor->isDead())
                                SelectTormentor(i);
                        }
                    }

                    events.ScheduleEvent(EVENT_MOVE_TORMENTOR, 10000);
                    break;
                case EVENT_FIREBALL:
                {
                    uint8 index = urand(0, 2);
                    if (Creature* tormentor = ObjectAccessor::GetCreature(*me, attackerGUIDs[index]))
                    {
                        if (tormentor->IsInCombat() || tormentor->isDead())
                        {
                            attackerGUIDs[index] = ObjectGuid::Empty;
                            events.ScheduleEvent(EVENT_FIREBALL, 1500);
                            break;
                        }

                        if (!tormentor->isMoving())
                            tormentor->CastSpell(me, SPELL_FIREBALL);
                    }

                    events.ScheduleEvent(EVENT_FIREBALL, 2000);
                    break;
                }
                }
            }
        }

    private:
        EventMap events;
        GuidVector attackerGUIDs;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position ShrineOfAvianaYseraVisionSP = { 4894.944f, -2788.924f, 1437.748f, 3.747997f };

class DelayEventSummonVisionOfYsera : public BasicEvent
{
public:
    DelayEventSummonVisionOfYsera(Creature* me, ObjectGuid guid) : m_me(me), playerGUID(guid), trials(0) { }

    enum
    {
        NPC_VISION_OF_YSERA     = 47002,

        SPELL_LIGHT_OF_AVIANA   = 76743
    };

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        if (trials == 50)
            return true;

        if (Player* player = ObjectAccessor::GetPlayer(*m_me, playerGUID))
        {
            if (player->GetAreaId() == 4990 && player->GetDistance(ShrineOfAvianaYseraVisionSP) < 15.0f)
            {
                if (Creature* ysera = player->SummonCreature(NPC_VISION_OF_YSERA, ShrineOfAvianaYseraVisionSP, TEMPSUMMON_TIMED_DESPAWN, 1200000))
                {
                    ysera->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, playerGUID);
                    ysera->CastSpell(ysera, SPELL_LIGHT_OF_AVIANA, true);
                    ysera->SetFacingToObject(player);
                    ysera->AI()->Talk(0, playerGUID, true);
                    ysera->m_Events.AddEvent(new DelayEventTalkTo(ysera, 1, playerGUID, true), ysera->m_Events.CalculateTime(2000));
                }
            }
            else
            {
                trials++;
                m_me->m_Events.AddEvent(this, m_me->m_Events.CalculateTime(1000));
                return false;
            }
        }
        return true;
    }

private:
    Creature* m_me;
    ObjectGuid playerGUID;
    uint8 trials;
};

class npc_aviana_shrine : public CreatureScript
{
public:
    npc_aviana_shrine() : CreatureScript("npc_aviana_shrine") { }

private:
    enum
    {
        QUEST_AN_ANCIENT_REBORN         = 25807
    };

    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 /*opt*/)
    {
        if (quest->GetQuestId() == QUEST_AN_ANCIENT_REBORN)
            creature->m_Events.AddEvent(new DelayEventSummonVisionOfYsera(creature, player->GetGUID()), creature->m_Events.CalculateTime(1000));
        return false;
    }
};

class npc_lost_warden : public CreatureScript
{
public:
    npc_lost_warden() : CreatureScript("npc_lost_warden") { }

    enum
    {
        QUEST_LOST_WARDENS          = 25881,
        NPC_LOST_WARDEN_RESCUED     = 41510,
        NPC_TEXT_ID                 = 16078
    };

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->ClearMenus();
        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->KilledMonsterCredit(NPC_LOST_WARDEN_RESCUED);
            creature->SetStandState(UNIT_STAND_STATE_STAND);
            creature->AI()->Talk(0, player);
            creature->DespawnOrUnsummon(10000);
        }

        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_LOST_WARDENS) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "On your feet, soldier. The ancients are with us, and the mountain is healed!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(NPC_TEXT_ID, creature->GetGUID());
        return true;
    }
};

class spell_turtle_power : public SpellScriptLoader
{
public:
    spell_turtle_power() : SpellScriptLoader("spell_turtle_power") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
            if (!player)
                return;

            std::list<Creature*> turtles;
            player->GetCreatureListWithEntryInGrid(turtles, 41581, 30.0f);
            if (turtles.empty())
                return;

            for (Creature* turtle : turtles)
            {
                if (turtle->IsSummon() && turtle->ToTempSummon()->GetSummonerGUID() == player->GetGUID())
                    turtle->DespawnOrUnsummon();
            }
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

class npc_hyjal_twilight_recruit : public CreatureScript
{
public:
    npc_hyjal_twilight_recruit() : CreatureScript("npc_hyjal_twilight_recruit") { }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        return true;
    }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), isFollowingPlayer(false) { }

        enum
        {
            QUEST_SIGNED_IN_BLOOD       = 25274,
            EVENT_FOLLOW_PLAYER         = 1,
            EVENT_RETURN
        };

        void sGossipHello(Player* player) override
        {
            if (player->GetQuestStatus(QUEST_SIGNED_IN_BLOOD) == QUEST_STATUS_INCOMPLETE)
            {
                std::list<Creature*> recruits;
                player->GetCreatureListWithEntryInGrid(recruits, me->GetEntry(), 50.0f);
                for (Creature* recruit : recruits)
                {
                    if (recruit->IsAIEnabled())
                    {
                        recruit->AI()->SetGUID(player->GetGUID());
                        if (recruit->AI()->GetData(0) != 0)
                            return;
                    }
                }

                Talk(0, player->GetGUID(), true);
                Talk(1, player->GetGUID(), true);
                playerGUID = player->GetGUID();
                me->SetFacingToObject(player);
                events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 500);
                events.ScheduleEvent(EVENT_RETURN, 40000);
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            }
        }

        void Reset()
        {
            isFollowingPlayer = false;
            playerGUID.Clear();
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        void JustReachedHome() override
        {
            Reset();
        }

        void JustRespawned() override
        {
            Reset();
        }

        void SetGUID(ObjectGuid guid, int32 /*id*/) override
        {
            if (guid == playerGUID)
                isFollowingPlayer = true;
        }

        uint32 GetData(uint32 /*type*/) const override
        {
            return isFollowingPlayer;
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_FOLLOW_PLAYER:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            if (!me->IsWithinDist(player, 6.0f))
                            {
                                Position pos = player->GetPosition();
                                pos.m_positionX += 5.0f * cos(player->GetOrientation());
                                pos.m_positionY += 5.0f * sin(player->GetOrientation());
                                me->UpdateGroundPositionZ(pos.m_positionX, pos.m_positionY, pos.m_positionZ);
                                me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false, false, player, 0.0f, false, true);
                            }
                            events.ScheduleEvent(EVENT_FOLLOW_PLAYER, 250);
                        }
                        break;
                    case EVENT_RETURN:
                        events.Reset();
                        me->StopMoving();
                        EnterEvadeMode();
                        playerGUID.Clear();
                        break;
                }
            }
        }

    private:
        EventMap events;
        ObjectGuid playerGUID;
        bool isFollowingPlayer;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_immolated_supplicant : public CreatureScript
{
public:
    npc_immolated_supplicant() : CreatureScript("npc_immolated_supplicant") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_EXTINGUISH_FLAMES     = 74359
        };

        void InitializeAI() override
        {
            me->GetMotionMaster()->MoveRandom(15.0f, false);
        }

        void JustRespawned() override
        {
            me->GetMotionMaster()->MoveRandom(15.0f, false);
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_EXTINGUISH_FLAMES)
            {
                me->m_Events.AddEvent(new DelayEventTalkTo(me, 0, who->GetGUID(), true), me->m_Events.CalculateTime(2000));
                me->StopMovingAndDisableMovementGenerators();
                me->DespawnOrUnsummon(10000);
            }
        }

        void UpdateAI(uint32 /*diff*/) override { }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_blazing_trainer : public CreatureScript
{
public:
    npc_blazing_trainer() : CreatureScript("npc_blazing_trainer") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_AGILITY_TRAINING          = 25499,
            SPELL_AGILITY_TRAINING          = 75397
        };

        void IsSummonedBy(Unit* summoner) override
        {
            Talk(0, summoner->GetGUID(), true);
            playerGUID = summoner->GetGUID();
            me->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            AttackStart(summoner);
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto*/, uint32* /*logDamage*/) override
        {
            if (victim->GetGUID() == playerGUID)
                FailQuest();
        }

        void EnterEvadeMode() override
        {
            FailQuest();
        }

        void FailQuest()
        {
            if (Player* summoner = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                if (summoner->GetQuestStatus(QUEST_AGILITY_TRAINING) == QUEST_STATUS_INCOMPLETE)
                {
                    summoner->FailQuest(QUEST_AGILITY_TRAINING);
                    summoner->RemoveAurasDueToSpell(SPELL_AGILITY_TRAINING);
                }

                me->DespawnOrUnsummon();
            }
        }

    private:
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

enum
{
    QUEST_MENTAL_TRAINING               = 25299,

    SPELL_ANSWER_THE_QUESTION_YES       = 74008,
    SPELL_ANSWER_THE_QUESTION_NO        = 74009
};

uint32 ExpectedAnswers[16] =
{
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_YES,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO,
    SPELL_ANSWER_THE_QUESTION_NO
};

class npc_orb_of_ascension : public CreatureScript
{
public:
    npc_orb_of_ascension() : CreatureScript("npc_orb_of_ascension") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            playerGUID = summoner->GetGUID();
            DoAction(0);
        }

        void DoAction(int32 /*action*/) override
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
            {
                if (player->GetQuestStatus(QUEST_MENTAL_TRAINING) != QUEST_STATUS_INCOMPLETE || player->isDead())
                {
                    me->DespawnOrUnsummon(100);
                    player->RemoveAurasDueToSpell(73984);
                    return;
                }

                uint8 index = urand(0, 15);
                Talk(index, playerGUID, true);
                me->CastSpell(player, ExpectedAnswers[index]);
            }
            else
                me->DespawnOrUnsummon(100);
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == 76643 && who->GetGUID() == playerGUID)
            {
                me->DespawnOrUnsummon(100);
                who->RemoveAurasDueToSpell(73984);
            }
        }

    private:
        ObjectGuid playerGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_answer_the_question : public SpellScriptLoader
{
public:
    spell_answer_the_question() : SpellScriptLoader("spell_answer_the_question") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Creature* caster = GetCaster() ? GetCaster()->ToCreature() : nullptr)
                caster->m_Events.AddEvent(new DelayEventDoAction(caster, 0), caster->m_Events.CalculateTime(100));
        }

        void Register()
        {
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE_PERCENT, AURA_EFFECT_HANDLE_REAL);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }
};

class spell_answer_yes_no : public SpellScriptLoader
{
public:
    spell_answer_yes_no() : SpellScriptLoader("spell_answer_yes_no") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (Unit* caster = GetCaster())
            {
                if (caster->HasAura(GetSpellInfo()->CasterAuraSpell))
                    return SPELL_CAST_OK;
            }

            return SPELL_FAILED_DONT_REPORT;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

enum
{
    QUEST_GRUDGE_MATCH          = 25496,

    NPC_BUTCHER                 = 40412,
    NPC_SPAWN_OF_SMOLDEROS      = 40427,

    GUID_START_MATCH            = 0,
    ACTION_RESET                = 0
};

const Position ButcherSP = { 4742.790f, -4227.709f, 894.437f, 5.431f };

class npc_grommko : public CreatureScript
{
public:
    npc_grommko() : CreatureScript("npc_grommko") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        if (action == GOSSIP_ACTION_INFO_DEF + 1 && creature->IsAIEnabled())
            creature->AI()->SetGUID(player->GetGUID(), GUID_START_MATCH);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_GRUDGE_MATCH) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Instructor Devoran sends a contender against your raptor.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

private:
    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->RestoreFaction();
            DespawnCreature(butcherGUID);
            if (Creature* butcher = me->SummonCreature(NPC_BUTCHER, ButcherSP))
                butcherGUID = butcher->GetGUID();
        }

        void SetGUID(ObjectGuid guid, int32 id) override
        {
            if (id == GUID_START_MATCH)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, guid))
                {
                    Position pos = player->GetNearPosition(5.0f, 4.71f);
                    if (Creature* butcher = ObjectAccessor::GetCreature(*me, butcherGUID))
                    {
                        if (Creature* spawn = player->SummonCreature(NPC_SPAWN_OF_SMOLDEROS, pos, TEMPSUMMON_TIMED_DESPAWN, 25000))
                            spawn->AI()->AttackStart(butcher);
                    }
                }
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* killer) override
        {
            if (Creature* spawn = killer->ToCreature())
            {
                if (spawn->IsSummon() && spawn->GetEntry() == NPC_SPAWN_OF_SMOLDEROS)
                {
                    spawn->DespawnOrUnsummon(1000);
                    if (Unit* summoner = spawn->ToTempSummon()->GetSummoner())
                    {
                        if (Player* player = summoner->ToPlayer())
                        {
                            if (player->IsWithinDist(me, 20.0f) && player->IsAlive())
                            {
                                me->setFaction(14);
                                Talk(0, player);
                                AttackStart(player);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET), me->m_Events.CalculateTime(60000));
                                return;
                            }
                        }
                    }
                }
            }

            Reset();
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_RESET)
                EnterEvadeMode();
        }

    private:
        ObjectGuid butcherGUID;
    };
};

class npc_spawn_of_smolderos_duel : public CreatureScript
{
public:
    npc_spawn_of_smolderos_duel() : CreatureScript("npc_spawn_of_smolderos_duel") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_LITTLE_BIG_FLAME_BREATH       = 74143,
            EVENT_LITTLE_BIG_FLAME_BREATH       = 1
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_LITTLE_BIG_FLAME_BREATH, 5000);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_LITTLE_BIG_FLAME_BREATH)
            {
                DoCastVictim(SPELL_LITTLE_BIG_FLAME_BREATH);
                events.ScheduleEvent(EVENT_LITTLE_BIG_FLAME_BREATH, 10000);
            }

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            damage = 0;
        }

        bool CanAIAttack (const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_BUTCHER;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_failed_supplicant : public CreatureScript
{
public:
    npc_failed_supplicant() : CreatureScript("npc_failed_supplicant") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void EnterCombat(Unit* who) override
        {
            Talk(0, who);
        }

        void JustDied(Unit* /*killer*/) override
        {
            me->DespawnOrUnsummon(5000);
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class go_outhouse_hideout : public GameObjectScript
{
public:
    go_outhouse_hideout() : GameObjectScript("go_outhouse_hideout") { }

private:
    enum
    {
        QUEST_GATHER_THE_INTELLIGENCE       = 25296,
        NPC_BUNNY                           = 36198
    };

    bool OnQuestAccept(Player* player, GameObject* go, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_GATHER_THE_INTELLIGENCE)
        {
            if (Creature* bunny = player->FindNearestCreature(NPC_BUNNY, 30.0f))
                if (bunny->IsAIEnabled())
                    bunny->AI()->Talk(0, player->GetGUID(), true);
        }
        return true;
    }
};

class go_gather_the_intelligence_docs : public GameObjectScript
{
public:
    go_gather_the_intelligence_docs() : GameObjectScript("go_gather_the_intelligence_docs") { }

private:
    enum
    {
        NPC_TWILIGHT_GUARD      = 39828
    };

    bool OnGossipHello(Player* player, GameObject* go)
    {
        if (Creature* guard = player->FindNearestCreature(NPC_TWILIGHT_GUARD, 30.0f))
        {
            if (!guard->IsInCombat() && guard->IsAIEnabled())
            {
                guard->setFaction(14);
                guard->AI()->Talk(0, player);
                guard->AI()->AttackStart(player);
            }
        }
        return false;
    }
};

class npc_twilight_guard : public CreatureScript
{
public:
    npc_twilight_guard() : CreatureScript("npc_twilight_guard") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->RestoreFaction();
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

enum
{
    QUEST_SEEDS_OF_DISCORD          = 25308,

    SPELL_SEEDS_OF_DISCORD          = 75724,
    
    NPC_HIGH_CULTIST_AZZENIOS       = 40491,
    NPC_KARRGONN                    = 40489,

    ACTION_START_AZZENIOS           = 0,
    ACTION_RESET_AZZENIOS,
    ACTION_START_KARRGONN,
    ACTION_RESET_KARRGONN,
};

class npc_karrgonn : public CreatureScript
{
public:
    npc_karrgonn() : CreatureScript("npc_karrgonn") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        if (action == GOSSIP_ACTION_INFO_DEF + 1 && creature->IsAIEnabled())
        {
            if (Creature* cultist = creature->FindNearestCreature(NPC_HIGH_CULTIST_AZZENIOS, 30.0f))
            {
                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                creature->AI()->Talk(0);
                creature->m_Events.AddEvent(new DelayEventDoAction(creature, ACTION_START_KARRGONN), creature->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                creature->m_Events.AddEvent(new DelayEventDoAction(creature, ACTION_RESET_KARRGONN), creature->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                cultist->m_Events.AddEvent(new DelayEventDoAction(cultist, ACTION_START_AZZENIOS), cultist->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                cultist->m_Events.AddEvent(new DelayEventDoAction(cultist, ACTION_RESET_AZZENIOS), cultist->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
            }
        }
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_SEEDS_OF_DISCORD) == QUEST_STATUS_INCOMPLETE && player->HasAura(SPELL_SEEDS_OF_DISCORD))
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "Boss, one of the boys is causing some trouble outside.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void JustReachedHome() override
        {
            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_KARRGONN:
                    me->GetMotionMaster()->MoveSplinePath(1);
                    break;
                case ACTION_RESET_KARRGONN:
                    me->GetMotionMaster()->MoveTargetedHome();
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_high_cultist_azennios : public CreatureScript
{
public:
    npc_high_cultist_azennios() : CreatureScript("npc_high_cultist_azennios") { }
    
private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_CORRUPTION            = 32063,
            SPELL_SHADOW_BOLT           = 9613,

            EVENT_CORRUPTION            = 1,
            EVENT_SHADOW_BOLT
        };

        void Reset() override
        {
            SetCombatMovement(false);
            me->RestoreFaction();
            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
        }

        void EnterEvadeMode() override
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            if (Creature* karrgonn = me->FindNearestCreature(NPC_KARRGONN, 100.0f))
            {
                karrgonn->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                karrgonn->GetMotionMaster()->MoveTargetedHome();
            }
            ScriptedAI::EnterEvadeMode();
        }

        void JustDied(Unit* /*who*/) override
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            if (Creature* karrgonn = me->FindNearestCreature(NPC_KARRGONN, 100.0f))
            {
                karrgonn->m_Events.AddEvent(new DelayEventTalkTo(karrgonn, 1, me->GetGUID(), false), karrgonn->m_Events.CalculateTime(4000));
                karrgonn->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                karrgonn->GetMotionMaster()->MoveTargetedHome();
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            events.ScheduleEvent(EVENT_CORRUPTION, 8000);
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 0);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_AZZENIOS:
                    Talk(0);
                    me->setFaction(7);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                    break;
                case ACTION_RESET_AZZENIOS:
                    Reset();
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_CORRUPTION:
                        DoCastVictim(SPELL_CORRUPTION);
                        events.ScheduleEvent(EVENT_CORRUPTION, 15000);
                        break;
                    case EVENT_SHADOW_BOLT:
                        if (me->GetPower(POWER_MANA) > 637)
                        {
                            me->StopMovingAndDisableMovementGenerators();
                            DoCastVictim(SPELL_SHADOW_BOLT);
                        }
                        else
                        {
                            SetCombatMovement(true);
                            AttackStart(me->GetVictim());
                        }

                        events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3100, 4000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

enum
{
    QUEST_GRADUATION_SPEECH             = 25315,

    NPC_COMMANDER_JAROD_SHADOWSONG      = 40619,
    NPC_TWILIGHT_INITIATE               = 40185,
    NPC_GRADUATION_SPEECH               = 40618,

    SPELL_INSPIRATION                   = 74961,
    SPELL_DIVISIVENESS                  = 74963,
    SPELL_CRAZY                         = 74962,

    GUID_NONE                           = 0,
    GUID_INSPIRE,
    GUID_INCITE,
    GUID_PANDER,
    GUID_REMOVE
};

class spell_graduation_speech : public SpellScriptLoader
{
public:
    spell_graduation_speech() : SpellScriptLoader("spell_graduation_speech") { }

private:
    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void ScriptEffect(SpellEffIndex effIndex)
        {
            if (Player* player = GetHitPlayer())
            {
                if (Creature* jarod = player->FindNearestCreature(NPC_COMMANDER_JAROD_SHADOWSONG, 10.0f))
                {
                    if (jarod->IsAIEnabled())
                    {
                        switch (GetSpellInfo()->Id)
                        {
                            case SPELL_INSPIRATION:
                                jarod->AI()->SetGUID(player->GetGUID(), GUID_INSPIRE);
                                break;
                            case SPELL_DIVISIVENESS:
                                jarod->AI()->SetGUID(player->GetGUID(), GUID_INCITE);
                                break;
                            case SPELL_CRAZY:
                                jarod->AI()->SetGUID(player->GetGUID(), GUID_PANDER);
                                break;
                        }
                    }
                }
            }
        }

        void Register()
        {
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
        }
    };

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class npc_captive_jarod_shadowsong : public CreatureScript
{
public:
    npc_captive_jarod_shadowsong() : CreatureScript("npc_captive_jarod_shadowsong") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void SetGUID(ObjectGuid guid, int32 id) override
        {
            if (id == GUID_REMOVE) // Player stepped of the podium
            {
                speakersMap.erase(guid);
                speakerEventsMap.erase(guid);

                if (speakersMap.empty())
                {
                    std::list<Creature*> initiates;
                    me->GetCreatureListWithEntryInGrid(initiates, NPC_TWILIGHT_INITIATE, 100.0f);
                    if (initiates.empty())
                        return;

                    for (Creature* initiate : initiates)
                        initiate->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                }
                return;
            }
            else if (id == GUID_NONE) // Player stepped on the podium
            {
                speakersMap[guid] = 0;
                speakerEventsMap[guid] = 3000;
                return;
            }

            uint8 index = speakersMap[guid];

            if (index < GUID_INSPIRE || index > GUID_PANDER)
                return;

            Player* player = ObjectAccessor::GetPlayer(*me, guid);
            if (!player)
            {
                speakersMap.erase(guid);
                speakerEventsMap.erase(guid);
                return;
            }

            sCreatureTextMgr->SendChat(me, index - 1, guid, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE, 0, TEAM_OTHER, false, player, true);

            std::list<Creature*> initiates;
            me->GetCreatureListWithEntryInGrid(initiates, NPC_TWILIGHT_INITIATE, 100.0f);
            if (initiates.empty())
                return;

            if (id == index) // Right Answer
            {
                if (Creature* initiate = Trinity::Containers::SelectRandomContainerElement(initiates))
                    initiate->AI()->Talk(3, guid, true);

                player->KilledMonsterCredit(NPC_GRADUATION_SPEECH);
            }
            else // Wrong Answer
            {
                if (Creature* initiate = Trinity::Containers::SelectRandomContainerElement(initiates))
                    initiate->AI()->Talk(4, guid, true);

                for (Creature* initiate : initiates)
                    initiate->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            }

            speakersMap[guid] = 0;
            speakerEventsMap[guid] = 4000;
        }

        void UpdateAI(uint32 diff) override
        {
            for (std::map<ObjectGuid, uint32>::iterator i = speakerEventsMap.begin(); i != speakerEventsMap.end();)
            {
                if (i->second)
                {
                    if (i->second <= diff)
                    {
                        i->second = 0;

                        Player* player = ObjectAccessor::GetPlayer(*me, i->first);
                        if (!player)
                        {
                            speakersMap.erase(i->first);
                            speakerEventsMap.erase(i++);
                            continue;
                        }

                        std::list<Creature*> initiates;
                        me->GetCreatureListWithEntryInGrid(initiates, NPC_TWILIGHT_INITIATE, 100.0f);
                        if (initiates.empty())
                            return;

                        uint8 index = urand(GUID_INSPIRE, GUID_PANDER);
                        speakersMap[i->first] = index;

                        if (Creature* initiate = Trinity::Containers::SelectRandomContainerElement(initiates))
                            initiate->AI()->Talk(index - 1, i->first, true);

                        uint32 emote = 0;
                        switch (index)
                        {
                            case GUID_INSPIRE:
                                emote = EMOTE_STATE_SIT;
                                break;
                            case GUID_INCITE:
                                emote = EMOTE_ONESHOT_CHEER;
                                break;
                            case GUID_PANDER:
                                emote = EMOTE_STATE_DANCE;
                                break;
                        }

                        for (Creature* initiate : initiates)
                        {
                            if (urand(0, 3) == 0)
                                initiate->SetUInt32Value(UNIT_NPC_EMOTESTATE, emote);
                            else
                                initiate->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
                        }
                    }
                    else
                        i->second -= diff;
                }

                ++i;
            }
        }

    private:
        std::map<ObjectGuid, uint8> speakersMap;
        std::map<ObjectGuid, uint32> speakerEventsMap;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_twilight_speech : public SpellScriptLoader
{
public:
    spell_twilight_speech() : SpellScriptLoader("spell_twilight_speech") { }

private:
    class aura_script_impl : public AuraScript
    {
        PrepareAuraScript(aura_script_impl);

        void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr)
            {
                if (Creature* jarod = player->FindNearestCreature(NPC_COMMANDER_JAROD_SHADOWSONG, 20.0f))
                    jarod->AI()->SetGUID(player->GetGUID(), GUID_NONE);
            }
        }

        void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
        {
            if (Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr)
            {
                if (Creature* jarod = player->FindNearestCreature(NPC_COMMANDER_JAROD_SHADOWSONG, 20.0f))
                    jarod->AI()->SetGUID(player->GetGUID(), GUID_REMOVE);
            }
        }

        void Register()
        {
            OnEffectApply += AuraEffectRemoveFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_OVERRIDE_SPELLS, AURA_EFFECT_HANDLE_REAL);
            OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_OVERRIDE_SPELLS, AURA_EFFECT_HANDLE_REAL);
        }
    };

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl)

        SpellCastResult CheckCast()
        {
            if (Player* caster = GetPlayerCaster())
            {
                if (caster->GetQuestStatus(QUEST_GRADUATION_SPEECH) == QUEST_STATUS_INCOMPLETE)
                    return SPELL_CAST_OK;
            }

            return SPELL_FAILED_DONT_REPORT;
        }

        void Register()
        {
            OnCheckCast += SpellCheckCastFn(spell_script_impl::CheckCast);
        }
    };

    AuraScript* GetAuraScript() const
    {
        return new aura_script_impl();
    }

    SpellScript* GetSpellScript() const
    {
        return new spell_script_impl();
    }
};

class npc_hyjal_twilight_enforcer : public CreatureScript
{
public:
    npc_hyjal_twilight_enforcer() : CreatureScript("npc_hyjal_twilight_enforcer") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_DEBILITATING_STRIKE           = 37577,
            SPELL_SUNDER_ARMOR                  = 11971,

            EVENT_DEBILITATING_STRIKE           = 1,
            EVENT_SUDNER_ARMOR,
            EVENT_TALK
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_DEBILITATING_STRIKE, 10000);
            events.ScheduleEvent(EVENT_SUDNER_ARMOR, 5000);
            events.ScheduleEvent(EVENT_TALK, urand(5000, 20000));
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
                    case EVENT_DEBILITATING_STRIKE:
                        DoCastVictim(SPELL_DEBILITATING_STRIKE);
                        events.ScheduleEvent(EVENT_DEBILITATING_STRIKE, 10000);
                        break;
                    case EVENT_SUDNER_ARMOR:
                        DoCastVictim(SPELL_SUNDER_ARMOR);
                        events.ScheduleEvent(EVENT_SUDNER_ARMOR, 5000);
                        break;
                    case EVENT_TALK:
                        Talk(0);
                        events.ScheduleEvent(EVENT_TALK, 10000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            damage /= 100;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyjal_twilight_initiate : public CreatureScript
{
public:
    npc_hyjal_twilight_initiate() : CreatureScript("npc_hyjal_twilight_initiate") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_CORRUPTION            = 32063,
            SPELL_SHADOW_BOLT           = 9613,

            EVENT_CORRUPTION            = 1,
            EVENT_SHADOW_BOLT
        };

        void Reset() override
        {
            me->m_SightDistance = 80.0f;
            me->m_CombatDistance = 80.0f;
            SetCombatMovement(false);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CORRUPTION, 8000);
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 0);
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_CORRUPTION:
                        DoCastVictim(SPELL_CORRUPTION);
                        events.ScheduleEvent(EVENT_CORRUPTION, 15000);
                        break;
                    case EVENT_SHADOW_BOLT:
                        if (me->GetPower(POWER_MANA) > 637)
                        {
                            me->StopMovingAndDisableMovementGenerators();
                            DoCastVictim(SPELL_SHADOW_BOLT);
                        }
                        else
                        {
                            SetCombatMovement(true);
                            AttackStart(me->GetVictim());
                        }

                        events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3100, 4000));
                        break;
                    }
            }

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            damage /= 60;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_twilight_stormwaker : public CreatureScript
{
public:
    npc_twilight_stormwaker() : CreatureScript("npc_twilight_stormwaker") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_TWILIGHT_BOLT         = 65060,
            EVENT_TWILIGHT_BOLT         = 1
        };

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_TWILIGHT_BOLT, 3000);
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_TWILIGHT_BOLT:
                        if (Vehicle* veh = me->GetVehicleKit())
                            if (Unit* passenger = veh->GetPassenger(1))
                                passenger->CastSpell(me->GetVictim(), SPELL_TWILIGHT_BOLT);
                        events.ScheduleEvent(EVENT_TWILIGHT_BOLT, urand(3000, 4000));
                        break;
                    }
            }

            DoMeleeAttackIfReady();
        }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply)
        {
            if (seatId == 0 && apply)
            {
                if (Vehicle* veh = passenger->GetVehicleKit())
                    if (Unit* target = veh->GetPassenger(0))
                        if (Player* player = target->ToPlayer())
                            player->KilledMonsterCredit(me->GetEntry());

                passenger->CastSpell(me, 75669, true);
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 80705, me->GetGUID()), me->m_Events.CalculateTime(1000));
                me->m_Events.AddEvent(new DelayEventCastSpell(me, 7, me->GetGUID()), me->m_Events.CalculateTime(2000));
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position CameraChannelBunnySP1 = { 4072.718f, -3986.964f, 973.8832f, 0.0f };
const Position CameraChannelBunnySP2 = { 4101.548f, -3944.059f, 988.4446f, 0.0f };

enum
{
    NPC_CE_YSERA                        = 49446,
    NPC_CE_PRESENCE_OF_CENARIUS         = 49449,
    NPC_CE_COMMANDER_JAROD_SHADOWSONG   = 49448,
    NPC_CE_GOLDRINN                     = 49450,
    NPC_CE_AVIANA                       = 49452,
    NPC_CE_TORTOLLA                     = 49641,
    NPC_CE_CENARIUS                     = 49563,

    NPC_TWILIGHT_SKY_DEFILER            = 49453
};

struct CenariusEventSummon
{
    uint32 Entry;
    Position SP;
};

const CenariusEventSummon CenariusEventSummons[6] =
{
    { NPC_CE_YSERA,                         { 4079.064f, -3990.705f, 972.0614f, 3.490659f } },
    { NPC_CE_PRESENCE_OF_CENARIUS,          { 4074.770f, -3992.530f, 972.5723f, 0.488692f } },
    { NPC_CE_COMMANDER_JAROD_SHADOWSONG,    { 4081.003f, -3995.620f, 971.8120f, 1.797689f } },
    { NPC_CE_GOLDRINN,                      { 4100.819f, -3971.200f, 970.5934f, 3.909538f } },
    { NPC_CE_AVIANA,                        { 4096.893f, -3967.005f, 971.5988f, 3.717551f } },
    { NPC_CE_TORTOLLA,                      { 4048.035f, -3944.045f, 965.3743f, 3.909538f } }
};

struct DefilerPosition
{
    Position SP;
    Position MP;
};

const DefilerPosition DefilerPositions[8] =
{
    { { 4177.496f, -3937.196f, 984.2213f, 0.0f }, { 4114.587f, -3978.579f, 980.9818f, 0.0f } },
    { { 4171.425f, -3990.575f, 978.6058f, 0.0f }, { 4116.187f, -3985.063f, 980.2551f, 0.0f } },
    { { 4175.765f, -3958.076f, 975.3743f, 0.0f }, { 4115.584f, -3980.577f, 979.8561f, 0.0f } },
    { { 4184.754f, -4001.663f, 994.0306f, 0.0f }, { 4115.864f, -3986.227f, 982.2042f, 0.0f } },
    { { 4162.465f, -3975.123f, 981.4132f, 0.0f }, { 4116.115f, -3982.499f, 980.7032f, 0.0f } },
    { { 4181.353f, -3964.045f, 1001.043f, 0.0f }, { 4115.583f, -3981.579f, 983.1010f, 0.0f } },
    { { 4189.604f, -3986.353f, 1001.530f, 0.0f }, { 4115.935f, -3984.335f, 982.9916f, 0.0f } },
    { { 4179.710f, -3954.207f, 992.5880f, 0.0f }, { 4115.399f, -3980.347f, 982.0525f, 0.0f } }
};

const Position CenariusSP = { 4074.77f, -3992.53f, 972.489f, 0.2094395f };
const Position CenariusMP = { 4089.788f, -3989.229f, 970.9938f, 0.0f };
const Position TornadoMP = { 4208.848f, -3975.205f, 950.0057f, 0.0f };
const Position JarodMP2 = { 4102.288f, -3983.236f, 970.4417f, 0.0f };

class npc_cenarius_event_camera : public CreatureScript
{
public:
    npc_cenarius_event_camera() : CreatureScript("npc_cenarius_event_camera") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_BATTLE_CAMERA_CUSTOM_RIDE         = 89573,
            SPELL_CANCEL_PHASE_AURA                 = 92156,
            SPELL_GENERIC_CAMERA_CHANNEL_LAB        = 88552,
            SPELL_GIGANTIC_SPLASH                   = 92593,
            SPELL_FORCECAST_SUMMON_CYCLONE          = 92354,
            SPELL_YSERA_TRANSFORM                   = 92540,
            SPELL_TAKEOFF_ANIM_KIT                  = 92569,
            SPELL_FORCECAST_FADE_TO_BLACK           = 89405,

            NPC_CAMERA_BUNNY                        = 35374,

            EVENT_JAROD_TALK_1                      = 1,
            EVENT_SUMMON_TORTOLLA,
            EVENT_JAROD_FACE_GOLDRINN,
            EVENT_JAROD_TALK_2,
            EVENT_AVIANA_TALK_1,
            EVENT_TORTOLLA_MOVE,
            EVENT_JAROD_MOVE,
            EVENT_GOLDRINN_MOVE,
            EVENT_CAMERA_MOVE,
            EVENT_SUMMON_CENARIUS,
            EVENT_CENARIUS_TALK_1,
            EVENT_CENARIUS_SUMMON_CYCLONE,
            EVENT_ANCIENTS_MOVE_FACE_CENARIUS,
            EVENT_JAROD_TALK_3,
            EVENT_JAROD_TALK_4,
            EVENT_CENARIUS_TALK_2,
            EVENT_YSERA_TALK,
            EVENT_YSERA_TRANSFORM,
            EVENT_YSERA_TAKEOFF,
            EVENT_YSERA_FLY,
            EVENT_FADE_TO_BLACK,
            EVENT_END
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->m_SightDistance = 200.0f;

            me->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, summoner->GetGUID());
            playerGUID = summoner->GetGUID();
            summoner->CastSpell(me, SPELL_BATTLE_CAMERA_CUSTOM_RIDE, true);
            me->SetPhaseMask(8, true);
            me->CastSpell(summoner, SPELL_CANCEL_PHASE_AURA, true);

            if (Creature* bunny = me->SummonCreature(NPC_CAMERA_BUNNY, CameraChannelBunnySP1))
            {
                bunny->SetPhaseMask(8, true);
                bunny->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                me->CastSpell(bunny, SPELL_GENERIC_CAMERA_CHANNEL_LAB);
                me->SetChannelObjectGuid(bunny->GetGUID());
                cameraGUID = bunny->GetGUID();
            }

            AncientsGUIDs.resize(6);
            DefilerGUIDs.resize(8);

            for (uint8 i = 0; i < 5; i++)
            {
                if (Creature* ancient = me->SummonCreature(CenariusEventSummons[i].Entry, CenariusEventSummons[i].SP))
                {
                    ancient->SetPhaseMask(8, true);
                    ancient->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                    AncientsGUIDs[i] = ancient->GetGUID();
                }
            }

            for (uint8 i = 0; i < 8; i++)
            {
                if (Creature* defiler = me->SummonCreature(NPC_TWILIGHT_SKY_DEFILER, DefilerPositions[i].SP))
                {
                    defiler->SetCanFly(true);
                    defiler->SetDisableGravity(true);
                    defiler->SetPhaseMask(8, true);
                    defiler->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                    DefilerGUIDs[i] = defiler->GetGUID();
                    defiler->SetFacingToObject(me);
                }
            }

            events.ScheduleEvent(EVENT_JAROD_TALK_1, 5000);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_JAROD_TALK_1:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->AI()->Talk(0, playerGUID, true);

                        if (Creature* goldrinn = ObjectAccessor::GetCreature(*me, AncientsGUIDs[3]))
                            goldrinn->GetMotionMaster()->MoveSplinePath(1);

                        if (Creature* aviana = ObjectAccessor::GetCreature(*me, AncientsGUIDs[4]))
                            aviana->GetMotionMaster()->MoveSplinePath(1);

                        events.ScheduleEvent(EVENT_SUMMON_TORTOLLA, 4000);
                        break;
                    case EVENT_SUMMON_TORTOLLA:
                        if (Creature* tortolla = me->SummonCreature(CenariusEventSummons[5].Entry, CenariusEventSummons[5].SP))
                        {
                            tortolla->SetPhaseMask(8, true);
                            tortolla->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                            tortolla->SetSwim(true);
                            AncientsGUIDs[5] = tortolla->GetGUID();
                            tortolla->CastSpell(tortolla, SPELL_GIGANTIC_SPLASH);
                        }

                        if (Creature* goldrinn = ObjectAccessor::GetCreature(*me, AncientsGUIDs[3]))
                            goldrinn->AI()->Talk(0, playerGUID, true);

                        events.ScheduleEvent(EVENT_JAROD_FACE_GOLDRINN, 2000);
                        break;
                    case EVENT_JAROD_FACE_GOLDRINN:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->SetFacingTo(0.8203048f);

                        events.ScheduleEvent(EVENT_JAROD_TALK_2, 6000);
                        break;
                    case EVENT_JAROD_TALK_2:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->AI()->Talk(1, playerGUID, true);

                        events.ScheduleEvent(EVENT_AVIANA_TALK_1, 5000);
                        break;
                    case EVENT_AVIANA_TALK_1:
                        if (Creature* aviana = ObjectAccessor::GetCreature(*me, AncientsGUIDs[4]))
                            aviana->AI()->Talk(0, playerGUID, true);

                        events.ScheduleEvent(EVENT_TORTOLLA_MOVE, 5000);
                        break;
                    case EVENT_TORTOLLA_MOVE:
                        if (Creature* tortolla = ObjectAccessor::GetCreature(*me, AncientsGUIDs[5]))
                            tortolla->GetMotionMaster()->MoveSplinePath(1, true);

                        events.ScheduleEvent(EVENT_JAROD_MOVE, 1000);
                        break;
                    case EVENT_JAROD_MOVE:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                        {
                            jarod->GetMotionMaster()->MoveSplinePath(1);
                            jarod->AI()->Talk(2, playerGUID, true);
                            me->CastSpell(jarod, SPELL_GENERIC_CAMERA_CHANNEL_LAB);
                            me->SetChannelObjectGuid(jarod->GetGUID());
                            DespawnCreature(cameraGUID);
                        }

                        if (Creature* aviana = ObjectAccessor::GetCreature(*me, AncientsGUIDs[4]))
                            aviana->GetMotionMaster()->MoveSplinePath(2);

                        events.ScheduleEvent(EVENT_GOLDRINN_MOVE, 500);
                        break;
                    case EVENT_GOLDRINN_MOVE:
                        if (Creature* goldrinn = ObjectAccessor::GetCreature(*me, AncientsGUIDs[3]))
                            goldrinn->GetMotionMaster()->MoveSplinePath(2);

                        events.ScheduleEvent(EVENT_CAMERA_MOVE, 3000);
                        break;
                    case EVENT_CAMERA_MOVE:
                        me->GetMotionMaster()->MoveSplinePath(1, true, false, 4.0f);
                        
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->AI()->Talk(3, playerGUID, true);

                        for (uint8 i = 0; i < 8; i++)
                        {
                            if (Creature* defiler = ObjectAccessor::GetCreature(*me, DefilerGUIDs[i]))
                                defiler->GetMotionMaster()->MoveSplinePoint(DefilerPositions[i].MP, 2.0f, false, true);
                        }

                        events.ScheduleEvent(EVENT_SUMMON_CENARIUS, 5000);
                        break;
                    case EVENT_SUMMON_CENARIUS:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                        {
                            if (Creature* cenarius = player->SummonCreature(NPC_CE_CENARIUS, CenariusSP))
                            {
                                cenarius->SetPhaseMask(8, true);
                                cenarius->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                                cenarius->GetMotionMaster()->MoveSplinePoint(CenariusMP, 0.0f, true);
                                cenariusGUID = cenarius->GetGUID();
                                events.ScheduleEvent(EVENT_CENARIUS_TALK_1, cenarius->GetSplineDuration());
                            }
                        }
                        break;
                    case EVENT_CENARIUS_TALK_1:
                        if (Creature* cenarius = ObjectAccessor::GetCreature(*me, cenariusGUID))
                            cenarius->AI()->Talk(0, playerGUID, true);

                        events.ScheduleEvent(EVENT_CENARIUS_SUMMON_CYCLONE, 1000);
                        break;
                    case EVENT_CENARIUS_SUMMON_CYCLONE:
                        if (Creature* cenarius = ObjectAccessor::GetCreature(*me, cenariusGUID))
                            cenarius->CastSpell(cenarius, SPELL_FORCECAST_SUMMON_CYCLONE);

                        events.ScheduleEvent(EVENT_ANCIENTS_MOVE_FACE_CENARIUS, 3000);
                        break;
                    case EVENT_ANCIENTS_MOVE_FACE_CENARIUS:
                        if (Creature* aviana = ObjectAccessor::GetCreature(*me, AncientsGUIDs[4]))
                            aviana->SetFacingTo(3.193953f);

                        if (Creature* goldrinn = ObjectAccessor::GetCreature(*me, AncientsGUIDs[3]))
                            goldrinn->SetFacingTo(3.919931f);

                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, AncientsGUIDs[0]))
                        {
                            ysera->RemoveAurasDueToSpell(28892);
                            ysera->GetMotionMaster()->MoveSplinePath(1, false, true);
                        }

                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                        {
                            jarod->GetMotionMaster()->MoveSplinePoint(JarodMP2, 0.0f, false);
                            events.ScheduleEvent(EVENT_JAROD_TALK_3, jarod->GetSplineDuration() + 100);
                        }
                        break;
                    case EVENT_JAROD_TALK_3:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->AI()->Talk(4, playerGUID, true);

                        events.ScheduleEvent(EVENT_JAROD_TALK_4, 6000);
                        break;
                    case EVENT_JAROD_TALK_4:
                        if (Creature* jarod = ObjectAccessor::GetCreature(*me, AncientsGUIDs[2]))
                            jarod->AI()->Talk(5, playerGUID, true);

                        events.ScheduleEvent(EVENT_CENARIUS_TALK_2, 9000);
                        break;
                    case EVENT_CENARIUS_TALK_2:
                        if (Creature* cenarius = ObjectAccessor::GetCreature(*me, cenariusGUID))
                            cenarius->AI()->Talk(1, playerGUID, true);

                        events.ScheduleEvent(EVENT_YSERA_TALK, 7000);
                        break;
                    case EVENT_YSERA_TALK:
                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, AncientsGUIDs[0]))
                            ysera->AI()->Talk(0, playerGUID, true);

                        if (Creature* bunny = me->SummonCreature(NPC_CAMERA_BUNNY, CameraChannelBunnySP2))
                        {
                            bunny->SetPhaseMask(8, true);
                            bunny->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, playerGUID);
                            me->CastSpell(bunny, SPELL_GENERIC_CAMERA_CHANNEL_LAB);
                            me->SetChannelObjectGuid(bunny->GetGUID());
                            cameraGUID = bunny->GetGUID();
                        }

                        events.ScheduleEvent(EVENT_YSERA_TRANSFORM, 1500);
                        break;
                    case EVENT_YSERA_TRANSFORM:
                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, AncientsGUIDs[0]))
                            ysera->CastSpell(ysera, SPELL_YSERA_TRANSFORM);

                        events.ScheduleEvent(EVENT_YSERA_TAKEOFF, 2000);
                        break;
                    case EVENT_YSERA_TAKEOFF:
                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, AncientsGUIDs[0]))
                            ysera->CastSpell(ysera, SPELL_TAKEOFF_ANIM_KIT);

                        events.ScheduleEvent(EVENT_YSERA_FLY, 1000);
                        break;
                    case EVENT_YSERA_FLY:
                        if (Creature* ysera = ObjectAccessor::GetCreature(*me, AncientsGUIDs[0]))
                            ysera->GetMotionMaster()->MoveSplinePath(2, true);

                        events.ScheduleEvent(EVENT_FADE_TO_BLACK, 3000);
                        break;
                    case EVENT_FADE_TO_BLACK:
                        me->CastSpell(me, SPELL_FORCECAST_FADE_TO_BLACK);
                        events.ScheduleEvent(EVENT_END, 500);
                        break;
                    case EVENT_END:
                        if (Player* player = ObjectAccessor::GetPlayer(*me, playerGUID))
                            player->ExitVehicle();
                        break;
                }
            }
        }

        void OnCharmed(bool /*apply*/) { }

        void PassengerBoarded(Unit* passenger, int8 seatId, bool apply)
        {
            if (!apply)
            {
                if (Player* player = passenger->ToPlayer())
                {
                    player->RemoveAurasDueToSpell(SPELL_BATTLE_CAMERA_CUSTOM_RIDE);
                    player->UpdateSpellArea();
                    player->CastSpell(player, 59074, true);
                }

                DespawnCreature(cameraGUID);
                DespawnCreature(cenariusGUID);
                DespawnCreatureContainer(AncientsGUIDs);
                DespawnCreatureContainer(DefilerGUIDs);
                me->DespawnOrUnsummon(1);
            }
        }

    private:
        ObjectGuid playerGUID;
        ObjectGuid cameraGUID;
        ObjectGuid cenariusGUID;
        GuidVector AncientsGUIDs;
        GuidVector DefilerGUIDs;
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_hyjal_ce_cyclone : public CreatureScript
{
public:
    npc_hyjal_ce_cyclone() : CreatureScript("npc_hyjal_ce_cyclone") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        enum
        {
            SPELL_CYCLONE       = 92371
        };

        void IsSummonedBy(Unit* summoner)
        {
            if (summoner->IsSummon())
            {
                me->SetPhaseMask(8, true);
                me->SetCustomVisibility(CUSTOM_VISIBILITY_CREATURE | CUSTOM_VISIBILITY_SEER, summoner->ToTempSummon()->GetSummonerGUID());
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_CYCLONE, me->GetGUID()), me->m_Events.CalculateTime(2000));
                me->GetMotionMaster()->MoveSplinePoint(TornadoMP, 4.0f, false);
            }

            me->DespawnOrUnsummon(me->GetSplineDuration());
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class spell_hyjal_ce_cyclone : public SpellScriptLoader
{
public:
    spell_hyjal_ce_cyclone() : SpellScriptLoader("spell_hyjal_ce_cyclone") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void FilterTargets(std::list<WorldObject*> &targets)
        {
            Creature* caster = GetCreatureCaster();
            if (!caster)
                return;

            std::list<WorldObject*> tempList;
            for (auto& target : targets)
            {
                Creature* creature = target->ToCreature();
                if (creature && creature->GetEntry() == NPC_TWILIGHT_SKY_DEFILER && creature->GetSeerGUID() == caster->GetSeerGUID())
                    tempList.push_back(creature);
            }

            targets = tempList;
        }

        void HandleEffectHit(SpellEffIndex)
        {
            if (Creature* target = GetHitCreature())
            {
                target->CastSpell(target, 92377, true);
                target->m_Events.AddEvent(new DelayEventCastSpell(target, 45254, target->GetGUID()), target->m_Events.CalculateTime(1000));
            }
        }

        void Register() override
        {
            OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

const Position MMTortollaPos = { 3902.702f, -2745.0f, 1000.104f, 3.59427f };

class npc_king_moltron : public CreatureScript
{
public:
    npc_king_moltron() : CreatureScript("npc_king_moltron") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_MAGMA_MONARCH                 = 25550,

            SPELL_DRUMS_OF_THE_TURTLE_GOD       = 76607,

            NPC_MM_TORTOLLA                     = 40999,

            SPELL_FLAME_STOMP                   = 80600,

            EVENT_FLAME_STOMP                   = 1
        };

        void Reset() override
        {
            TortollaGUID.Clear();
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FLAME_STOMP, 8000);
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
                    case EVENT_FLAME_STOMP:
                        DoCastVictim(SPELL_FLAME_STOMP);
                        events.ScheduleEvent(EVENT_FLAME_STOMP, 16000);
                        break;
                    }
            }

            DoMeleeAttackIfReady();
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_DRUMS_OF_THE_TURTLE_GOD && who->GetTypeId() == TYPEID_PLAYER && TortollaGUID.IsEmpty() && me->IsAlive())
            {
                if (who->ToPlayer()->GetQuestStatus(QUEST_MAGMA_MONARCH) == QUEST_STATUS_INCOMPLETE)
                {
                    if (Creature* tortolla = me->SummonCreature(NPC_MM_TORTOLLA, MMTortollaPos, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 120000))
                        TortollaGUID = tortolla->GetGUID();
                }
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            TortollaGUID.Clear();
        }

    private:
        EventMap events;
        ObjectGuid TortollaGUID;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_mm_tortolla : public CreatureScript
{
public:
    npc_mm_tortolla() : CreatureScript("npc_mm_tortolla") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_KING_MOLTRON                = 40998,

            SPELL_CRUSHING_BITE             = 80604,

            EVENT_CRUSHING_BITE             = 1,

            ACTION_ATTACK_MOLTRON           = 1,
            ACTION_REMOVE_FLAG
        };

        void IsSummonedBy(Unit* summoner) override
        {
            me->setActive(true);

            if (summoner->GetEntry() == NPC_KING_MOLTRON)
            {
                float x = 0.0f;
                float y = 0.0f;
                float z = 0.0f;

                summoner->GetContactPoint(me, x, y, z, 4.0f);
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.0f, false, false, (Unit*)0, 0.0f, false, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REMOVE_FLAG), me->m_Events.CalculateTime(me->GetSplineDuration()));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_MOLTRON), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
            }
            else
                me->DespawnOrUnsummon();
        }

        void Reset() override
        {
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_CRUSHING_BITE, 4000);
        }

        void JustReachedHome() override
        {
            me->DespawnOrUnsummon();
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
                    case EVENT_CRUSHING_BITE:
                        DoCastVictim(SPELL_CRUSHING_BITE);
                        events.ScheduleEvent(EVENT_CRUSHING_BITE, 12000);
                        break;
                    }
            }

            DoMeleeAttackIfReady();
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_REMOVE_FLAG:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    break;
                case ACTION_ATTACK_MOLTRON:
                    if (Unit* moltron = me->ToTempSummon()->GetSummoner())
                    {
                        if (moltron->IsAlive())
                            AttackStart(moltron);
                        else
                            me->DespawnOrUnsummon();
                    }
                    else
                        me->DespawnOrUnsummon();
                    break;
            }
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_KING_MOLTRON;
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position TGKDruidPos[8] =
{
    { 4242.161f, -3350.710f, 1019.281f, 5.9341190f },
    { 4223.541f, -3389.320f, 1019.637f, 0.4712389f },
    { 4228.546f, -3350.172f, 1018.788f, 5.9166660f },
    { 4226.926f, -3377.809f, 1019.766f, 6.1086520f },
    { 4226.748f, -3358.611f, 1018.957f, 6.2133720f },
    { 4233.327f, -3376.080f, 1019.582f, 0.2792527f },
    { 4233.098f, -3366.865f, 1019.571f, 0.0872664f },
    { 4233.288f, -3356.738f, 1019.194f, 6.1086520f }
};

const Position TGKGoldrinnPos = { 4244.596f, -3400.729f, 1019.577f, 0.9773844f };

class npc_azralon_the_gatekeeper : public CreatureScript
{
public:
    npc_azralon_the_gatekeeper() : CreatureScript("npc_azralon_the_gatekeeper") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            QUEST_THE_GATEKEEPER        = 25555,

            NPC_TGK_NORDRASSIL_DRUID    = 40956,
            NPC_TGK_GOLDRINN            = 40955,

            SPELL_HORN_OF_CENARIUS      = 76421,
            SPELL_GENERIC_THREAT        = 76422,

            SPELL_EVIL_CLEAVE           = 80606,

            EVENT_EVIL_CLEAVE           = 1,
            EVENT_SUMMON_GOLDRINN
        };

        void Reset() override
        {
            DespawnCreatureContainer(druidGUIDs);
            DespawnCreature(goldrinnGUID);
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_EVIL_CLEAVE, 8000);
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
                    case EVENT_EVIL_CLEAVE:
                        DoCastVictim(SPELL_EVIL_CLEAVE);
                        events.ScheduleEvent(EVENT_EVIL_CLEAVE, 16000);
                        break;
                    case EVENT_SUMMON_GOLDRINN:
                        if (Creature* goldrinn = me->SummonCreature(NPC_TGK_GOLDRINN, TGKGoldrinnPos, TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 120000))
                            goldrinnGUID = goldrinn->GetGUID();
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void SpellHit(Unit* who, SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_HORN_OF_CENARIUS && who->GetTypeId() == TYPEID_PLAYER && druidGUIDs.empty() && me->IsAlive())
            {
                if (who->ToPlayer()->GetQuestStatus(QUEST_THE_GATEKEEPER) == QUEST_STATUS_INCOMPLETE)
                {
                    for (uint8 i = 0; i < 8; i++)
                    {
                        if (Creature* druid = me->SummonCreature(NPC_TGK_NORDRASSIL_DRUID, TGKDruidPos[i], TEMPSUMMON_TIMED_OR_DEAD_DESPAWN, 120000))
                        {
                            druidGUIDs.push_back(druid->GetGUID());
                            druid->AI()->AttackStart(me);
                            druid->CastSpell(me, SPELL_GENERIC_THREAT, true);
                        }
                    }
                }
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!goldrinSummoned && me->HealthBelowPctDamaged(33, damage))
            {
                goldrinSummoned = true;
                Talk(0);
                events.ScheduleEvent(EVENT_SUMMON_GOLDRINN, 3000);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            for (ObjectGuid guid : druidGUIDs)
            {
                if (Creature* druid = ObjectAccessor::GetCreature(*me, guid))
                {
                    druid->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    druid->DespawnOrUnsummon(8000);

                    if (druid->IsAIEnabled())
                        druid->AI()->EnterEvadeMode();
                }
            }

            if (Creature* goldrinn = ObjectAccessor::GetCreature(*me, goldrinnGUID))
            {
                goldrinn->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                if (goldrinn->IsAIEnabled())
                    goldrinn->AI()->EnterEvadeMode();
            }

            druidGUIDs.clear();
            goldrinnGUID.Clear();
        }

    private:
        EventMap events;
        GuidVector druidGUIDs;
        ObjectGuid goldrinnGUID;
        bool goldrinSummoned;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_tgk_goldrinn : public CreatureScript
{
public:
    npc_tgk_goldrinn() : CreatureScript("npc_tgk_goldrinn") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        enum
        {
            NPC_AZRALON_THE_GATEKEEPER      = 40814,

            SPELL_GENERIC_THREAT            = 76422,

            ACTION_ATTACK_AZRALON           = 1,
            ACTION_GOLDRINN_REMOVE_FLAG
        };

        void IsSummonedBy(Unit* summoner) override
        {
            if (summoner->GetEntry() == NPC_AZRALON_THE_GATEKEEPER)
            {
                Talk(0, summoner);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GOLDRINN_REMOVE_FLAG), me->m_Events.CalculateTime(2000));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_AZRALON), me->m_Events.CalculateTime(2500));
            }
            else
                me->DespawnOrUnsummon();
        }

        void JustReachedHome() override
        {
            Talk(1);
            me->DespawnOrUnsummon(8000);
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_GOLDRINN_REMOVE_FLAG:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                    break;
                case ACTION_ATTACK_AZRALON:
                    if (Unit* azralon = me->ToTempSummon()->GetSummoner())
                    {
                        if (azralon->IsAlive())
                        {
                            AttackStart(azralon);
                            DoCast(azralon, 76422, true);
                        }
                        else
                            me->DespawnOrUnsummon();
                    }
                    else
                        me->DespawnOrUnsummon();
                    break;
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const GOPosition SkullPos = { 3771.268f, -3244.793f, 974.087f, 1.326448f, 0.0f, 0.0f, 0.6156607f, 0.7880114f };

const Position AronusSP = { 3742.503f, -3270.788f, 999.1434f, 0.5759587f };
const Position DesperionaSP = { 3834.502f, -3102.745f, 1036.465f, 4.33252f };
const Position AvianaSP = { 3780.493f, -3248.368f, 982.7733f, 2.670354f };

enum
{
    QUEST_DEATH_TO_THE_BROODMOTHER      = 25553,

    GO_TWILIGHT_DRAKE_SKULL             = 203063,

    NPC_DTTBM_ARONUS                    = 40816,
    NPC_DESPERIONA                      = 40974,
    NPC_DTTBM_AVIANA                    = 40982,
    
    SPELL_WINDS_OF_AVIANA               = 76531,

    ACTION_ARONUS_START                 = 1,
    ACTION_SPAWN_DESPERIONA,
    ACTION_SPAWN_AVIANA,
    ACTION_ATTACK_DESPERIONA
};

class spell_place_drake_skull : public SpellScriptLoader
{
public:
    spell_place_drake_skull() : SpellScriptLoader("spell_place_drake_skull") { }

    class spell_script_impl : public SpellScript
    {
        PrepareSpellScript(spell_script_impl);

        void HandleSendEvent(SpellEffIndex effIndex)
        {
            PreventHitDefaultEffect(effIndex);

            if (Player* caster = GetPlayerCaster())
            {
                if ((caster->GetAreaId() != 616) || (caster->GetDistance(3771.268f, -3244.793f, 974.087f) > 50.0f))
                    return;

                if ((caster->GetQuestStatus(QUEST_DEATH_TO_THE_BROODMOTHER) != QUEST_STATUS_INCOMPLETE) || caster->FindNearestGameObject(GO_TWILIGHT_DRAKE_SKULL, 100.0f))
                    return;

                caster->SummonCreature(NPC_DTTBM_ARONUS, AronusSP);
            }
        };

        void Register() override
        {
            OnEffectHit += SpellEffectFn(spell_script_impl::HandleSendEvent, EFFECT_0, SPELL_EFFECT_SEND_EVENT);
        }
    };

    SpellScript* GetSpellScript() const override
    {
        return new spell_script_impl();
    }
};

class npc_dttbm_aronus : public CreatureScript
{
public:
    npc_dttbm_aronus() : CreatureScript("npc_dttbm_aronus") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* summoner) override
        {
            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_QUESTGIVER);
            me->setActive(true);
            me->SummonGameObject(GO_TWILIGHT_DRAKE_SKULL, SkullPos, 80);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ARONUS_START), me->m_Events.CalculateTime(1000));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_ARONUS_START:
                    Talk(0);
                    me->GetMotionMaster()->MoveSplinePath(1, true);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPAWN_DESPERIONA), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_SPAWN_DESPERIONA:
                    if (Creature* desperiona = me->SummonCreature(NPC_DESPERIONA, DesperionaSP, TEMPSUMMON_TIMED_DESPAWN, 80000))
                    {
                        desperiona->setActive(true);
                        desperiona->GetMotionMaster()->MoveSplinePath(1, true, false, 30.0f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPAWN_AVIANA), me->m_Events.CalculateTime(8000));
                    }
                    break;
                case ACTION_SPAWN_AVIANA:
                    me->SetHomePosition(me->GetPosition());
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

                    if (Creature* desperiona = me->FindNearestCreature(NPC_DESPERIONA, 40.0f))
                        desperiona->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);

                    if (Creature* aviana = me->SummonCreature(NPC_DTTBM_AVIANA, AvianaSP))
                        aviana->CastSpell(aviana, SPELL_WINDS_OF_AVIANA);

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ATTACK_DESPERIONA), me->m_Events.CalculateTime(500));
                    break;
                case ACTION_ATTACK_DESPERIONA:
                    Talk(1);
                    if (Creature* desperiona = me->FindNearestCreature(NPC_DESPERIONA, 40.0f))
                        AttackStart(desperiona);
                    break;
            }
        }

        void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/) override
        {
            if (summoned->GetEntry() == NPC_DESPERIONA)
            {
                if (Creature* aviana = me->FindNearestCreature(NPC_DTTBM_AVIANA, 40.0f))
                {
                    aviana->AI()->Talk(0);
                    aviana->DespawnOrUnsummon(8000);
                }

                if (GameObject* skull = me->FindNearestGameObject(GO_TWILIGHT_DRAKE_SKULL, 100.0f))
                    skull->Delete();

                me->DespawnOrUnsummon(20000);
            }
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_DESPERIONA;
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

const Position RagnarosSP = { 4027.45f, -3054.09f, 569.141f, 1.972222f };
const Position HamuulSP = { 3947.11f, -2808.78f, 618.8303f, 5.534926f };
const Position MalfurionSP = { 3943.52f, -2810.33f, 618.8303f, 4.573524f };

const Position HamuulMP = { 3963.97f, -2824.432f, 618.7474f, 0.0f };
const Position MalfurionMP = { 3940.308f, -2833.32f, 618.7474f, 0.0f };

const Position FlameTsunamiSP[2] =
{
    { 4024.44f, -3114.695f, 569.944f, 1.816613f },
    { 4062.54f, -3105.134f, 569.944f, 1.816613f },
};

const Position FlameTsunamiMP[2] =
{
    { 4002.28f, -3013.409f, 575.390f, 0.0f },
    { 4031.74f, -3006.264f, 575.390f, 0.0f },
};

const Position SonsOfFlameSP[2] =
{
    { 4071.99f, -2955.435f, 570.5384f, 4.311647f },
    { 3939.01f, -3002.705f, 571.1505f, 5.824040f }
};

enum
{
    QUEST_THE_FIRELORD                      = 25551,

    NPC_HAMUUL_RUNETOTEM                    = 40805,
    NPC_MALFURION_STORMRAGE                 = 40804,
    NPC_FLAME_TSUNAMI                       = 40938,
    NPC_SON_OF_FLAME                        = 40794,

    SPELL_SUBMERGED_STATE_AURA              = 56512,
    SPELL_ICECROWNS_CHILL                   = 76251,
    SPELL_STORMS_FURY                       = 95723,
    SPELL_EARTHS_RAGE                       = 95724,
    SPELL_PORTAL_HYJAL                      = 76597,
    
    SPELL_WRATH_OF_RAGNAROS                 = 84402,

    ACTION_START_THE_FIRELORD_EVENT         = 1,
    ACTION_DEFEATED_RAGNAROS,
    ACTION_ASSIST_HAMUUL,
    ACTION_ASSIST_MALFURION,

    EVENT_SUMMON_HAMUUL_MALFURION           = 1,
    EVENT_WE_ARE_READY_CENARIUS,
    EVENT_CENARIUS_TALK_1,
    EVENT_CENARIUS_TALK_2,
    EVENT_CENARIUS_TALK_3,
    EVENT_MOVE_PATH_1,
    EVENT_RAGNAROS_EMERGE,
    EVENT_MOVE_PATH_2,
    EVENT_RAGNAROS_TALK,
    EVENT_START_FIRELORD_FIGHT_1,
    EVENT_START_FIRELORD_FIGHT_2,
    EVENT_SUMMON_SONS_OF_FLAME,
    EVENT_MOVE_PATH_3,
    EVENT_CENARIUS_TALK_4,
    EVENT_MALFURION_TALK,
    EVENT_HAMUUL_TALK,
    EVENT_CENARIUS_TALK_5,
    EVENT_SUMMON_PORTAL,
    EVENT_START_WZS_TIMER,
    EVENT_TIMEOUT,
    EVENT_RESET,
    EVENT_RESET_SAY_ASSIST,

    EVENT_FLAME_TSUNAMI                     = 1,
    EVENT_FLAME_TSUNAMI_MOVE,
    EVENT_FLAME_TSUNAMI_EMERGE,
    EVENT_WRATH_OF_RAGNAROS,

    EVENT_THE_FIRELORD_CHECK_TARGET         = 1
};

class npc_the_firelord_cenarius : public CreatureScript
{
public:
    npc_the_firelord_cenarius() : CreatureScript("npc_the_firelord_cenarius") { }

    bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
    {
        player->PlayerTalkClass->SendCloseGossip();
        if (action == GOSSIP_ACTION_INFO_DEF + 1 && creature->IsAIEnabled())
            creature->AI()->DoAction(ACTION_START_THE_FIRELORD_EVENT);
        return true;
    }

    bool OnGossipHello(Player* player, Creature* creature)
    {
        if (player->GetQuestStatus(QUEST_THE_FIRELORD) == QUEST_STATUS_INCOMPLETE)
            player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, "I am ready to begin the battle against Ragnaros.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

        player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
        return true;
    }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), healMe(false), sayAssist(true) { }

        void Reset() override
        {
            healMe = false;

            SetCombatMovement(false);

            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);

            if (Creature* ragnaros = me->SummonCreature(NPC_RAGNAROS, RagnarosSP))
            {
                ragnaros->setActive(true);
                RagnarosGUID = ragnaros->GetGUID();
            }
        }

        void Despawn()
        {
            DespawnCreature(RagnarosGUID);
            DespawnCreature(HamuulGUID);
            DespawnCreature(MalfurionGUID);
            me->DespawnOrUnsummon();
            events.Reset();
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_START_THE_FIRELORD_EVENT:
                    if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                        wzs->DoAction(ACTION_THE_FIRELORD_START);

                    me->PlayMusic(23518);
                    me->setActive(true);
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                    Talk(0);
                    events.ScheduleEvent(EVENT_SUMMON_HAMUUL_MALFURION, 5000);
                    break;
                case ACTION_DEFEATED_RAGNAROS:
                    me->InterruptNonMeleeSpells(true);

                    if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                    {
                        malfurion->AttackStop();
                        malfurion->RemoveAurasDueToSpell(SPELL_STORMS_FURY);
                    }

                    if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                    {
                        hamuul->AttackStop();
                        hamuul->RemoveAurasDueToSpell(SPELL_EARTHS_RAGE);
                    }

                    events.Reset();
                    events.ScheduleEvent(EVENT_MOVE_PATH_3, 8000);
                    break;
                case ACTION_ASSIST_HAMUUL:
                    if (sayAssist)
                    {
                        sayAssist = false;

                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                        {
                            Talk(9, hamuul);
                            hamuul->AI()->Talk(0, ObjectGuid::Empty, false, 300.0f);
                        }

                        events.ScheduleEvent(EVENT_RESET_SAY_ASSIST, 7000);
                    }
                    break;
                case ACTION_ASSIST_MALFURION:
                    if (sayAssist)
                    {
                        sayAssist = false;

                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                        {
                            Talk(9, malfurion);
                            malfurion->AI()->Talk(1, ObjectGuid::Empty, false, 300.0f);
                        }

                        events.ScheduleEvent(EVENT_RESET_SAY_ASSIST, 7000);
                    }
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (events.Empty())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUMMON_HAMUUL_MALFURION:
                        if (Creature* hamuul = me->SummonCreature(NPC_HAMUUL_RUNETOTEM, HamuulSP))
                        {
                            hamuul->m_SightDistance = 100.0f;
                            hamuul->setActive(true);
                            HamuulGUID = hamuul->GetGUID();
                            hamuul->GetMotionMaster()->MoveSplinePoint(HamuulMP);
                        }

                        if (Creature* malfurion = me->SummonCreature(NPC_MALFURION_STORMRAGE, MalfurionSP))
                        {
                            malfurion->m_SightDistance = 100.0f;
                            malfurion->setActive(true);
                            MalfurionGUID = malfurion->GetGUID();
                            malfurion->GetMotionMaster()->MoveSplinePoint(MalfurionMP);
                        }

                        events.ScheduleEvent(EVENT_WE_ARE_READY_CENARIUS, 9000);
                        break;
                    case EVENT_WE_ARE_READY_CENARIUS:
                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            malfurion->AI()->Talk(0);

                        events.ScheduleEvent(EVENT_CENARIUS_TALK_1, 4000);
                        break;
                    case EVENT_CENARIUS_TALK_1:
                        Talk(1);
                        events.ScheduleEvent(EVENT_CENARIUS_TALK_2, 8000);
                        break;
                    case EVENT_CENARIUS_TALK_2:
                        Talk(2);
                        events.ScheduleEvent(EVENT_CENARIUS_TALK_3, 15000);
                        break;
                    case EVENT_CENARIUS_TALK_3:
                        Talk(3);
                        events.ScheduleEvent(EVENT_MOVE_PATH_1, 10000);
                        break;
                    case EVENT_MOVE_PATH_1:
                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            malfurion->GetMotionMaster()->MoveSplinePath(1);

                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            hamuul->GetMotionMaster()->MoveSplinePath(1);

                        me->GetMotionMaster()->MoveSplinePath(1);
                        events.ScheduleEvent(EVENT_RAGNAROS_EMERGE, 20000);
                        break;
                    case EVENT_RAGNAROS_EMERGE:
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, RagnarosGUID))
                        {
                            ragnaros->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            ragnaros->RemoveAurasDueToSpell(SPELL_SUBMERGED_STATE_AURA);
                            ragnaros->AI()->Talk(0);
                        }
                        
                        events.ScheduleEvent(EVENT_MOVE_PATH_2, 10000);
                        break;
                    case EVENT_MOVE_PATH_2:
                        me->PlayMusic(23519);
                        Talk(4);
                        me->GetMotionMaster()->MoveSplinePath(2);

                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            malfurion->GetMotionMaster()->MoveSplinePath(2, false, false, 0.0f, false, true, true, false, 0.5550658f);

                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            hamuul->GetMotionMaster()->MoveSplinePath(2, false, false, 0.0f, false, true, true, false, 3.231847f);

                        events.ScheduleEvent(EVENT_RAGNAROS_TALK, 8000);
                        break;
                    case EVENT_RAGNAROS_TALK:
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, RagnarosGUID))
                            ragnaros->AI()->Talk(1);

                        events.ScheduleEvent(EVENT_START_FIRELORD_FIGHT_1, 2900);
                        break;
                    case EVENT_START_FIRELORD_FIGHT_1:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        me->SetHomePosition(me->GetPosition());

                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                        {
                            malfurion->SetHomePosition(malfurion->GetPosition());
                            malfurion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        }

                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                        {
                            hamuul->SetHomePosition(hamuul->GetPosition());
                            hamuul->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                        }

                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, RagnarosGUID))
                            ragnaros->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);

                        events.ScheduleEvent(EVENT_START_FIRELORD_FIGHT_2, 1000);
                        break;
                    case EVENT_START_FIRELORD_FIGHT_2:
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, RagnarosGUID))
                        {
                            AttackStart(ragnaros);

                            if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            {
                                malfurion->AI()->AttackStart(ragnaros);
                                malfurion->CastSpell(ragnaros, SPELL_STORMS_FURY);
                            }

                            if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            {
                                hamuul->AI()->AttackStart(ragnaros);
                                hamuul->CastSpell(ragnaros, SPELL_EARTHS_RAGE);
                            }

                            DoCast(ragnaros, SPELL_ICECROWNS_CHILL);
                        }

                        events.ScheduleEvent(EVENT_RESET, 300000);
                        break;
                    case EVENT_MOVE_PATH_3:
                        me->SetFacingTo(1.867502f);

                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            malfurion->GetMotionMaster()->MoveSplinePath(3);

                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            hamuul->GetMotionMaster()->MoveSplinePath(3);

                        events.ScheduleEvent(EVENT_CENARIUS_TALK_4, 2000);
                        break;
                    case EVENT_CENARIUS_TALK_4:
                        Talk(7);
                        events.ScheduleEvent(EVENT_MALFURION_TALK, 9000);
                        break;
                    case EVENT_MALFURION_TALK:
                        if (Creature* malfurion = ObjectAccessor::GetCreature(*me, MalfurionGUID))
                            malfurion->AI()->Talk(2);

                        events.ScheduleEvent(EVENT_HAMUUL_TALK, 9000);
                        break;
                    case EVENT_HAMUUL_TALK:
                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            hamuul->AI()->Talk(1);

                        events.ScheduleEvent(EVENT_CENARIUS_TALK_5, 18000);
                        break;
                    case EVENT_CENARIUS_TALK_5:
                        Talk(8);
                        events.ScheduleEvent(EVENT_SUMMON_PORTAL, 1000);
                        break;
                    case EVENT_SUMMON_PORTAL:
                        if (Creature* hamuul = ObjectAccessor::GetCreature(*me, HamuulGUID))
                            hamuul->CastSpell(hamuul, SPELL_PORTAL_HYJAL);

                        events.ScheduleEvent(EVENT_START_WZS_TIMER, 10000);
                        break;
                    case EVENT_START_WZS_TIMER:
                        if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                            wzs->DoAction(ACTION_THE_FIRELORD_RAGNAROS_DEFEATED);

                        events.ScheduleEvent(EVENT_RESET, 120000);
                        break;
                    case EVENT_TIMEOUT:
                        Despawn();
                        if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                            wzs->DoAction(ACTION_THE_FIRELORD_CENARIUS_DIED);
                        break;
                    case EVENT_RESET:
                        Despawn();
                        break;
                    case EVENT_RESET_SAY_ASSIST:
                        sayAssist = true;
                        break;
                }
            }

            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_RAGNAROS;
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!healMe && me->HealthBelowPctDamaged(33, damage))
            {
                healMe = true;
                Talk(6);
            }
        }

        void EnterEvadeMode() override { }

        void JustDied(Unit* /*who*/) override
        {
            if (WorldZoneScript* wzs = me->GetWorldZoneScript())
                wzs->DoAction(ACTION_THE_FIRELORD_CENARIUS_DIED);

            if (Creature* rag = ObjectAccessor::GetCreature(*me, RagnarosGUID))
            {
                rag->AI()->Talk(4);
                DespawnCreature(HamuulGUID);
                DespawnCreature(MalfurionGUID);
                rag->DespawnOrUnsummon(15000);
                me->DespawnOrUnsummon(20000);
            }
        }

    private:
        EventMap events;
        ObjectGuid RagnarosGUID;
        ObjectGuid HamuulGUID;
        ObjectGuid MalfurionGUID;
        bool healMe;
        bool sayAssist;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_the_firelord_ragnaros : public CreatureScript
{
public:
    npc_the_firelord_ragnaros() : CreatureScript("npc_the_firelord_ragnaros") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature), defeated(false), summons(me) { }

        void InitializeAI() override
        {
            SetCombatMovement(false);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_FLAME_TSUNAMI, 25000);
            events.ScheduleEvent(EVENT_WRATH_OF_RAGNAROS, 40000);
        }

        bool CanAIAttack(const Unit* attacker) const override
        {
            return attacker->GetEntry() == NPC_CENARIUS;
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
                    case EVENT_FLAME_TSUNAMI:
                        for (uint8 i = 0; i < 2; i++)
                        {
                            FlameTsunamiGUID[i].Clear();

                            if (Creature* flame = me->SummonCreature(NPC_FLAME_TSUNAMI, FlameTsunamiSP[i]))
                            {
                                flame->SetReactState(REACT_PASSIVE);
                                FlameTsunamiGUID[i] = flame->GetGUID();
                                flame->setActive(true);
                            }
                        }

                        if (Creature* hamuul = me->FindNearestCreature(NPC_HAMUUL_RUNETOTEM, 100.0f))
                            hamuul->RemoveAurasDueToSpell(SPELL_EARTHS_RAGE);

                        if (Creature* malfurion = me->FindNearestCreature(NPC_MALFURION_STORMRAGE, 100.0f))
                            malfurion->RemoveAurasDueToSpell(SPELL_STORMS_FURY);

                        Talk(2);
                        DoCast(SPELL_SUBMERGED_STATE_AURA);
                        me->m_Events.AddEvent(new DelayEventTalkTo(me, 6, me->GetGUID(), false), me->m_Events.CalculateTime(1000));
                        events.ScheduleEvent(EVENT_FLAME_TSUNAMI_MOVE, 3000);
                        break;
                    case EVENT_FLAME_TSUNAMI_MOVE:
                        for (uint8 i = 0; i < 2; i++)
                        {
                            if (Creature* flame = ObjectAccessor::GetCreature(*me, FlameTsunamiGUID[i]))
                            {
                                flame->GetMotionMaster()->MoveSplinePoint(FlameTsunamiMP[i], 0.0f, false);
                                flame->DespawnOrUnsummon(flame->GetSplineDuration());
                            }
                        }

                        events.ScheduleEvent(EVENT_FLAME_TSUNAMI_EMERGE, 7000);
                        break;
                    case EVENT_FLAME_TSUNAMI_EMERGE:
                        me->RemoveAurasDueToSpell(SPELL_SUBMERGED_STATE_AURA);

                        if (Creature* cenarius = me->FindNearestCreature(NPC_CENARIUS, 50.0f))
                            cenarius->CastSpell(me, SPELL_ICECROWNS_CHILL);

                        events.ScheduleEvent(EVENT_FLAME_TSUNAMI, 40000);
                        break;
                    case EVENT_WRATH_OF_RAGNAROS:
                        Talk(3);
                        for (uint8 i = 0; i < 2; i++)
                        {
                            if (Creature* son = me->SummonCreature(NPC_SON_OF_FLAME, SonsOfFlameSP[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
                                son->GetMotionMaster()->MoveSplinePath(i + 1);
                        }
                        DoCast(SPELL_WRATH_OF_RAGNAROS);
                        events.ScheduleEvent(EVENT_WRATH_OF_RAGNAROS, 40000);
                        break;
                }
            }

            if (!me->HasAura(SPELL_SUBMERGED_STATE_AURA))
                DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (!defeated && damage >= me->GetHealth())
            {
                defeated = true;

                if (Creature* cenarius = me->FindNearestCreature(NPC_CENARIUS, 50.0f))
                {
                    cenarius->AttackStop();
                    cenarius->AI()->DoAction(ACTION_DEFEATED_RAGNAROS);
                }

                damage = me->GetHealth() - 1;
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                DoCast(SPELL_SUBMERGED_STATE_AURA);
                Talk(5);
                summons.DespawnAll();
                events.Reset();
            }
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);
        }

        void OnDespawn() override
        {
            summons.DespawnAll();
        }

        void EnterEvadeMode() override { }

    private:
        EventMap events;
        ObjectGuid FlameTsunamiGUID[2];
        bool defeated;
        SummonList summons;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_the_firelord_son_of_flame : public CreatureScript
{
public:
    npc_the_firelord_son_of_flame() : CreatureScript("npc_the_firelord_son_of_flame") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void MoveInLineOfSight(Unit* who) override
        {
            if (!me->GetVictim() && who->IsWithinDist(me, 10.0f) && (who->GetEntry() == NPC_HAMUUL_RUNETOTEM || who->GetEntry() == NPC_MALFURION_STORMRAGE))
            {
                me->SetHomePosition(me->GetPosition());

                if (Creature* cenarius = me->FindNearestCreature(NPC_CENARIUS, 150.0f))
                    cenarius->m_Events.AddEvent(new DelayEventDoAction(cenarius, who->GetEntry() == NPC_HAMUUL_RUNETOTEM ? ACTION_ASSIST_HAMUUL : ACTION_ASSIST_MALFURION), cenarius->m_Events.CalculateTime(urand(1000, 3000)));

                AttackStart(who);
            }
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon();
        }
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

class npc_the_firelord_hamuul_malfurion : public CreatureScript
{
public:
    npc_the_firelord_hamuul_malfurion() : CreatureScript("npc_the_firelord_hamuul_malfurion") { }

private:
    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature * creature) : ScriptedAI(creature) { }

        void InitializeAI() override
        {
            SetCombatMovement(false);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_THE_FIRELORD_CHECK_TARGET, 5000);
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage >= me->GetHealth())
                damage = 0;

            if (attacker->GetEntry() == NPC_SON_OF_FLAME)
                me->RemoveAurasDueToSpell(me->GetEntry() == NPC_HAMUUL_RUNETOTEM ? SPELL_EARTHS_RAGE : SPELL_STORMS_FURY);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_THE_FIRELORD_CHECK_TARGET)
            {
                if ((me->GetVictim()->GetEntry() == NPC_RAGNAROS) && !me->HasAura(me->GetEntry() == NPC_HAMUUL_RUNETOTEM ? SPELL_EARTHS_RAGE : SPELL_STORMS_FURY))
                    DoCastVictim(me->GetEntry() == NPC_HAMUUL_RUNETOTEM ? SPELL_EARTHS_RAGE : SPELL_STORMS_FURY);

                events.ScheduleEvent(EVENT_THE_FIRELORD_CHECK_TARGET, 1000);
            }

            DoMeleeAttackIfReady();
        }

        void EnterEvadeMode() override 
        {
            if (Creature* ragnaros = me->FindNearestCreature(NPC_RAGNAROS, 100.0f))
            {
                if (!ragnaros->HasAura(SPELL_SUBMERGED_STATE_AURA))
                {
                    AttackStart(ragnaros);
                    DoCast(ragnaros, me->GetEntry() == NPC_HAMUUL_RUNETOTEM ? SPELL_EARTHS_RAGE : SPELL_STORMS_FURY);
                }
            }
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_mount_hyjal()
{
    new zone_mount_hyjal();

    new at_nemesis_crystal();
    new at_gargols_cave_entrance();
    new at_guardian_flag();

    new npc_marion_wormwing();
    new npc_child_of_tortolla();
    new npc_elementary_crucible();
    new npc_the_manipulator();
    new npc_soft_bunny();
    new npc_climbing_tree();
    new npc_treetop();
    new npc_rescued_bear_cub();
    new npc_hyjal_bear_cub();
    new npc_emerald_flameweaver();
    new npc_captain_saynna_stormrunner();
    new npc_barrow_dens_fandral();
    new npc_nordrassil_ysera();
    new npc_lycanthoth();
    new npc_spirit_of_goldrinn();
    new npc_lycanthoth_vandal_special();
    new npc_ian_duran_takrik_ragehowl();
    new npc_mysterious_winged_spirit();
    new npc_vision_of_sethria();
    new npc_kristoff_manheim_main();
    new npc_kristoff_manheim_quest();
    new npc_shadow_cloak_generator_controller();
    new npc_sethria();
    new npc_sethria_druid_of_the_talon();
    new npc_avianas_egg();
    new npc_twilight_juggernaut();
    new npc_blaithe();
    new npc_blazebound_elemental();
    new npc_unbound_flame_spirit();
    new npc_hyjal_faerie_dragon();
    new npc_hyjal_baron_geddon();
    new npc_galrond_of_the_claw();
    new npc_twilight_proveditor();
    new npc_twilight_slavedriver();
    new npc_twilight_hunter();
    new npc_eye_of_twilight_illusion();
    new npc_farden_talonstrike();
    new npc_firelands_egg();
    new npc_tholembaar_summon_bunny();
    new npc_tholembaar();
    new npc_tyrus_blackhorn();
    new npc_hyjal_wee_animal();
    new npc_hyjal_injured_fawn();
    new npc_hyjal_injured_fawn_follower();
    new npc_activated_flameward();
    new npc_hyjal_ashbearer();
    new npc_heap_of_core_hound_innards();
    new npc_nemesis();
    new npc_hyjal_deep_corruptor();
    new npc_hyjal_twilight_dominator();
    new npc_hyjal_hamuul_runetotem();
    new npc_nordu();
    new npc_aviana_shrine();
    new npc_lost_warden();
    new npc_hyjal_twilight_recruit();
    new npc_immolated_supplicant();
    new npc_blazing_trainer();
    new npc_orb_of_ascension();
    new npc_grommko();
    new npc_spawn_of_smolderos_duel();
    new npc_failed_supplicant();
    new npc_twilight_guard();
    new npc_karrgonn();
    new npc_high_cultist_azennios();
    new npc_captive_jarod_shadowsong();
    new npc_hyjal_twilight_enforcer();
    new npc_hyjal_twilight_initiate();
    new npc_twilight_stormwaker();
    new npc_cenarius_event_camera();
    new npc_hyjal_ce_cyclone();
    new npc_king_moltron();
    new npc_mm_tortolla();
    new npc_azralon_the_gatekeeper();
    new npc_tgk_goldrinn();
    new npc_dttbm_aronus();
    new npc_the_firelord_cenarius();
    new npc_the_firelord_ragnaros();
    new npc_the_firelord_son_of_flame();
    new npc_the_firelord_hamuul_malfurion();

    new go_harpy_signal_fire();
    new go_pyrendius_portal_rune();
    new go_shadow_cloak_generator();
    new go_flameward();
    new go_hyjal_rod_of_subjugation();
    new go_outhouse_hideout();
    new go_gather_the_intelligence_docs();

    new spell_elementary_remove_auras();
    new spell_climb_up_down();
    new spell_weakening_baron_geddon();
    new spell_feed_spawn_of_smolderos();
    new spell_get_rid_of_bear();
    new spell_burning_incense();
    new spell_pry_armor();
    new spell_thisalee_signal_rocket();
    new spell_calling_blaithe();
    new spell_flamebreaker();
    new spell_flying_a_guardian();
    new spell_mounting_avianas_guardian();
    new spell_tholembaar_summoning_ritual();
    new spell_force_player_to_take_shell_fragment();
    new spell_turtle_power();
    new spell_answer_the_question();
    new spell_answer_yes_no();
    new spell_graduation_speech();
    new spell_twilight_speech();
    new spell_hyjal_ce_cyclone();
    new spell_place_drake_skull();
}
