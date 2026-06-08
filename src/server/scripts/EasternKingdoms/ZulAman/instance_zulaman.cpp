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

#include "ScriptMgr.h"
#include "CreatureTextMgr.h"
#include "zulaman.h"

const Position SavageSP[8] =
{
    { 91.6879f, 1522.05f, 21.234f, 0.00f },
    { 84.8089f, 1522.22f, 21.234f, 0.00f },
    { 78.0488f, 1522.38f, 21.234f, 0.00f },
    { 98.7369f, 1522.29f, 21.234f, 0.00f },
    { 151.236f, 1521.01f, 21.234f, 3.14f },
    { 158.189f, 1520.70f, 21.234f, 3.14f },
    { 165.384f, 1520.32f, 21.234f, 3.14f },
    { 144.329f, 1521.44f, 21.234f, 3.14f },
};

const Position SavageHP[8] =
{
    { 113.242f, 1582.96f, 43.4523f, 1.53f },
    { 117.941f, 1582.89f, 43.4400f, 1.53f },
    { 113.266f, 1578.62f, 43.4756f, 1.53f },
    { 117.994f, 1578.63f, 43.4633f, 1.53f },
    { 122.853f, 1583.05f, 43.4388f, 1.53f },
    { 127.664f, 1583.10f, 43.4515f, 1.53f },
    { 127.692f, 1578.53f, 43.4754f, 1.53f },
    { 122.990f, 1578.67f, 43.4621f, 1.53f },
};

const Position GuardianSP[3] =
{
    { 138.816f, 1587.09f, 43.6489f, 4.749f },
    { 101.333f, 1589.19f, 43.7305f, 5.131f },
};

const Position ScoutSP[4] =
{
    { -219.375f, 1380.72f, 0.035324f, 1.04720f },
    { -196.558f, 1275.10f, 1.290280f, 1.25096f },
    { -198.805f, 1227.37f, 1.090970f, 1.32645f },
    { -139.333f, 1165.00f, 3.266370f, 1.88496f },
};

const Position SummonerSP[5] =
{
    { -179.969f, 1350.31f, -0.023f, 5.46288f },
    { -177.929f, 1274.98f, 1.5615f, 0.43633f },
    { -166.024f, 1191.63f, 0.9256f, 2.80998f },
    { -114.454f, 1125.79f, 0.0833f, 3.33358f },
    { -112.116f, 1159.57f, 0.0833f, 3.56047f },
};

DoorData const doorData[] =
{
    { 186858,   DATA_AKILZON_EVENT,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 186303,   DATA_HALAZZI_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186304,   DATA_HALAZZI_EVENT,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 186305,   DATA_NALORAKK_EVENT,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186305,   DATA_AKILZON_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186305,   DATA_JANALAI_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186305,   DATA_HALAZZI_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 187035,   DATA_NALORAKK_EVENT,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 187035,   DATA_AKILZON_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 187036,   DATA_JANALAI_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 187037,   DATA_HALAZZI_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186305,   DATA_HEXLORD_EVENT,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 186306,   DATA_HEXLORD_EVENT,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 186859,   DATA_DAAKARA_EVENT,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 0,        0,                      DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

class instance_zulaman : public InstanceMapScript
{
    public:
        instance_zulaman() : InstanceMapScript("instance_zulaman", 568) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum 
            {
                WORLDSTATE_SHOW_TIMER           = 3104,
                WORLDSTATE_TIME_TO_SACRIFICE    = 3106,

                MAX_ENCOUNTER                   = 6,

                EVENT_GATE_DEFENDERS_GUARDIANS  = 1,
                EVENT_GATE_DEFENDERS_SAVAGERS   = 2,
                EVENT_LEFT_MINUTES              = 3,
            };

            ObjectGuid AkilZonGUID;
            ObjectGuid NalorakkGUID;
            ObjectGuid JanalaiGUID;
            ObjectGuid HalazziGUID;
            ObjectGuid HexlordGUID;
            ObjectGuid DaakaraGUID;
            ObjectGuid GongGUID;
            ObjectGuid VoljinGUID;
            ObjectGuid MassiveGateGUID;
            ObjectGuid guardianGUID[2];
            ObjectGuid SummonerGUID[5];
            ObjectGuid HexlordInvisGUID;
            ObjectGuid TempestGUID;
            ObjectGuid hostageGUID[4];
            uint32 GateEvent;
            uint32 LeftMinutes;
            uint8 canSummonAkilzonTrash;
            uint32 killedTrashCount;
            uint8 giftCount;
            bool sacrifice;
            EventMap events;
            GuidList savages;

            void Initialize()
            {
                GateEvent = NOT_STARTED;
                LeftMinutes = 0;
                canSummonAkilzonTrash = 0;
                sacrifice = false;
                giftCount = 0;
                killedTrashCount = 0;
            }

            void InitializeAfterLoad()
            {
                if (GateEvent != DONE)
                {
                    for (uint8 i = 0; i < 8; ++i)
                    {
                        if (TempSummon* savage = instance->SummonCreature(23889, SavageSP[i], NULL, 30000))
                        {
                            savage->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                            savages.push_back(savage->GetGUID());
                        }
                    }

                    for (uint8 i = 0; i < 4; ++i)
                    {
                        if (TempSummon* scout = instance->SummonCreature(23586, ScoutSP[i], NULL, 30000))
                        {
                            scout->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                            if (scout->IsAIEnabled())
                                scout->AI()->SetData(TYPE_LOOKOUT_ID, i);
                        }
                    }
                }

                for (uint8 i = 0; i < 5; ++i)
                    if (Creature* summoner = instance->SummonCreature(22515, SummonerSP[i]))
                        SummonerGUID[i] = summoner->GetGUID();

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* guardian = instance->SummonCreature(23597, GuardianSP[i]))
                        guardianGUID[i] = guardian->GetGUID();
            }

            void OnPlayerEnter(Player* /*player*/)
            {
                if (sacrifice)
                {
                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 1);
                    DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);
                }
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LEFT_MINUTES:
                            {
                                --LeftMinutes;
                                SaveToDB();

                                switch (LeftMinutes)
                                {
                                    case 2:
                                        break;
                                    case 1:
                                        break;
                                    case 0:
                                        {
                                            sacrifice = false;
                                            DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 0);

                                            for (uint8 i = 0; i < 4; ++i)
                                                if (Creature* hostage = instance->GetCreature(hostageGUID[i]))
                                                    if (hostage->IsAIEnabled())
                                                        hostage->AI()->DoAction(2);
                                        }
                                        return;
                                }

                                DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);
                                events.ScheduleEvent(EVENT_LEFT_MINUTES, 60000);
                            }
                            break;
                        case EVENT_GATE_DEFENDERS_GUARDIANS:
                            {
                                if (Creature* guardian = instance->GetCreature(guardianGUID[0]))
                                {
                                    guardian->GetMotionMaster()->MoveSplinePath(0);

                                    if (guardian->IsAIEnabled())
                                    {
                                        guardian->AI()->DoAction(ACTION_START_ENCOUNTER);
                                        guardian->AI()->DoAction(ACTION_START_ENCOUNTER_EXTRA);
                                    }
                                }

                                if (Creature* guardian = instance->GetCreature(guardianGUID[1]))
                                {
                                    guardian->GetMotionMaster()->MoveSplinePath(1);

                                    if (guardian->IsAIEnabled())
                                        guardian->AI()->DoAction(ACTION_START_ENCOUNTER);
                                }
                            }
                            break;
                        case EVENT_GATE_DEFENDERS_SAVAGERS:
                            {
                                if (Creature* hexlord = instance->GetCreature(HexlordInvisGUID))
                                    sCreatureTextMgr->SendChat(hexlord, 0, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                sacrifice = true;
                                LeftMinutes = 15;
                                DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 1);
                                DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);
                                events.ScheduleEvent(EVENT_LEFT_MINUTES, 60000);

                                int8 i = 0;

                                for (auto guid : savages)
                                {
                                    if (Creature* savage = instance->GetCreature(guid))
                                    {
                                        savage->SetHomePosition(SavageHP[i]);
                                        savage->GetMotionMaster()->MoveTargetedHome();
                                        savage->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                                    }

                                    ++i;
                                }

                                savages.clear();
                                SaveToDB();
                            }
                            break;
                    }
                }
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/)
            {
                if (GateEvent == NOT_STARTED && eventId == 15897)
                    if (Creature* voljin = instance->GetCreature(VoljinGUID))
                        if (voljin->IsAIEnabled())
                            voljin->AI()->DoAction(eventId);
            }

            void OnCreatureCreate(Creature* creature)
            {
                switch (creature->GetEntry())
                {
                    case 23574:
                        creature->SetReactState(REACT_PASSIVE);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        AkilZonGUID = creature->GetGUID();
                        break;
                    case 23576:
                        NalorakkGUID = creature->GetGUID();
                        break;
                    case 23578:
                        creature->SetReactState(REACT_PASSIVE);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        JanalaiGUID = creature->GetGUID();
                        break;
                    case 23577:
                        creature->SetReactState(REACT_PASSIVE);
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        HalazziGUID = creature->GetGUID();
                        break;
                    case 24239:
                        HexlordGUID = creature->GetGUID();
                        break;
                    case 23863:
                        DaakaraGUID = creature->GetGUID();
                        break;
                    case 52924:
                        {
                            VoljinGUID = creature->GetGUID();

                            if (GateEvent == DONE)
                                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        }
                        break;
                    case 24363:
                        HexlordInvisGUID = creature->GetGUID();
                        break;
                    case 24549:
                        TempestGUID = creature->GetGUID();
                        break;
                    case 52939:
                        creature->setActive(true);
                        hostageGUID[0] = creature->GetGUID();
                        break;
                    case 52941:
                        creature->setActive(true);
                        hostageGUID[1] = creature->GetGUID();
                        break;
                    case 52943:
                        creature->setActive(true);
                        hostageGUID[2] = creature->GetGUID();
                        break;
                    case 52945:
                        creature->setActive(true);
                        hostageGUID[3] = creature->GetGUID();
                        break;
                }
            }

            void BossKilled()
            {
                killedTrashCount = 0;

                if (Creature* akilzon = instance->GetCreature(AkilZonGUID))
                {
                    akilzon->SetReactState(REACT_PASSIVE);
                    akilzon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                if (Creature* janalai = instance->GetCreature(JanalaiGUID))
                {
                    janalai->SetReactState(REACT_PASSIVE);
                    janalai->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }

                if (Creature* halazzi = instance->GetCreature(HalazziGUID))
                {
                    halazzi->SetReactState(REACT_PASSIVE);
                    halazzi->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state == DONE)
                {
                    switch (type)
                    {
                        case DATA_NALORAKK_EVENT:
                            {
                                if (sacrifice)
                                {
                                    LeftMinutes += 5;
                                    SaveToDB();
                                    BossKilled();
                                    DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);

                                    if (Creature* hostage = instance->GetCreature(hostageGUID[0]))
                                        hostage->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                }
                            }
                            break;
                        case DATA_AKILZON_EVENT:
                            {
                                if (sacrifice)
                                {
                                    LeftMinutes += 5;
                                    SaveToDB();
                                    BossKilled();
                                    DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);

                                    if (Creature* hostage = instance->GetCreature(hostageGUID[1]))
                                        hostage->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                }
                            }
                            break;
                        case DATA_JANALAI_EVENT:
                            {
                                BossKilled();

                                if (sacrifice)
                                    if (Creature* hostage = instance->GetCreature(hostageGUID[2]))
                                        hostage->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            }
                            break;
                        case DATA_HALAZZI_EVENT:
                            {
                                BossKilled();

                                if (sacrifice)
                                    if (Creature* hostage = instance->GetCreature(hostageGUID[3]))
                                        hostage->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            }
                            break;
                    }

                    for (int type = DATA_NALORAKK_EVENT; type <= DATA_HALAZZI_EVENT; ++type)
                        if (GetBossState(type) != DONE)
                            return true;

                    sacrifice = false;
                    events.CancelEvent(EVENT_LEFT_MINUTES);
                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 0);
                    DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, 0);
                }

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case DATE_GATE_EVENT:
                        {
                            GateEvent = data;

                            if (data == DONE)
                            {
                                HandleGameObject(MassiveGateGUID, true);
                                events.ScheduleEvent(EVENT_GATE_DEFENDERS_GUARDIANS, 5000);
                                events.ScheduleEvent(EVENT_GATE_DEFENDERS_SAVAGERS, 10000);
                                SaveToDB();
                            }
                        }
                        break;
                    case DATA_LOOKOUT_EVENT:
                        {
                            if (data == IN_PROGRESS)
                                if (Creature* tempest = instance->GetCreature(TempestGUID))
                                    if (tempest->IsAIEnabled())
                                        tempest->AI()->DoAction(ACTION_START_ENCOUNTER);
                        }
                        break;
                    case DATA_SCOUT_EVENT:
                        {
                            if (Creature* summoner = instance->GetCreature(SummonerGUID[data]))
                                summoner->CastSpell(summoner, 42179, true);

                            if (data == 3)
                                if (Creature* summoner = instance->GetCreature(SummonerGUID[4]))
                                    summoner->CastSpell(summoner, 42179, true);
                        }
                        break;
                    case DATA_SCOUT_EVENT_CAN_SUMMON:
                        canSummonAkilzonTrash = data;
                        break;
                    case DATA_RELEASED_GIFT_COUNT:
                        giftCount = data;
                        SaveToDB();
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() == TYPEID_UNIT && !unit->IsPet())
                {
                    ++killedTrashCount;

                    if (killedTrashCount == 10)
                    {
                        if (Creature* akilzon = instance->GetCreature(AkilZonGUID))
                        {
                            akilzon->SetReactState(REACT_AGGRESSIVE);
                            akilzon->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        }

                        if (Creature* janalai = instance->GetCreature(JanalaiGUID))
                        {
                            janalai->SetReactState(REACT_AGGRESSIVE);
                            janalai->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        }

                        if (Creature* halazzi = instance->GetCreature(HalazziGUID))
                        {
                            halazzi->SetReactState(REACT_AGGRESSIVE);
                            halazzi->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        }
                    }
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case DATE_GATE_EVENT:
                        return GateEvent;
                    case DATA_SCOUT_EVENT_CAN_SUMMON:
                        return canSummonAkilzonTrash;
                    case DATA_RELEASED_GIFT_COUNT:
                        return giftCount;
                    case DATA_CAN_FIGHT:
                        return killedTrashCount > 10 ? DONE : IN_PROGRESS;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case DATA_AKILZON:
                        return AkilZonGUID;
                    case DATA_NALORAKK:
                        return NalorakkGUID;
                    case DATA_JANALAI:
                        return JanalaiGUID;
                    case DATA_HEXLORD:
                        return HexlordGUID;
                    case DATA_DAAKARA:
                        return DaakaraGUID;
                    case DATA_GONG:
                        return GongGUID;
                }

                return ObjectGuid::Empty;
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 187359:
                        GongGUID = go->GetGUID();
                        break;
                    case 186728:
                        {
                            MassiveGateGUID = go->GetGUID();

                            if (GateEvent == DONE)
                                go->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case 186303:
                    case 186304:
                    case 186305:
                    case 186306:
                    case 186858:
                    case 186859:
                    case 186860:
                    case 187035:
                    case 187036:
                    case 187037:
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 186303:
                    case 186304:
                    case 186305:
                    case 186306:
                    case 186858:
                    case 186859:
                    case 186860:
                    case 187035:
                    case 187036:
                    case 187037:
                        AddDoor(go, false);
                        break;
                }
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << LeftMinutes << " " << GateEvent << " " << giftCount;
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> LeftMinutes >> GateEvent >> giftCount;

                if (LeftMinutes)
                {
                    sacrifice = true;
                    DoUpdateWorldState(WORLDSTATE_SHOW_TIMER, 1);
                    DoUpdateWorldState(WORLDSTATE_TIME_TO_SACRIFICE, LeftMinutes);
                    events.ScheduleEvent(EVENT_LEFT_MINUTES, 60000);
                }
            }
        };
};

void AddSC_instance_zulaman()
{
    new instance_zulaman();
}
