#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "uldaman.h"

DoorData const doorData[] =
{
    { GO_ARCHAEDAS_TEMPLE_DOOR, TYPE_ARCHAEDAS,         DOOR_TYPE_ROOM, BOUNDARY_NONE       },
    { GO_ANCIENT_VAULT_DOOR,    TYPE_ARCHAEDAS,         DOOR_TYPE_PASSAGE, BOUNDARY_NONE    },
    { GO_ECHOMOK_DOOR,          TYPE_OBSIDIAN_SENTINEL, DOOR_TYPE_PASSAGE, BOUNDARY_NONE    },
    { 0,                        0,                      DOOR_TYPE_ROOM, BOUNDARY_NONE       },
};

const Position StoneKeeperSP[4] =
{
    { 117.805f, 267.876f, -26.449f, 2.758f },
    { 91.4280f, 277.518f, -26.449f, 5.969f },
    { 99.7030f, 259.329f, -26.449f, 1.222f },
    { 109.357f, 286.115f, -26.449f, 4.363f },
};

class instance_uldaman : public InstanceMapScript
{
    public:
        instance_uldaman() : InstanceMapScript("instance_uldaman", 70) { }
        
    private:
        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum
            {
                EVENT_ACTIVATE_STONE_KEEPERS    = 2228,
                EVENT_ACTIVATE_ARCHAEDAS        = 2268,
                EVENT_ACTIVATE_IRONAYA          = 1,

                ID_STONE_KEEPERS                = 0,
                ID_IRONAYA                      = 1,
                ID_MAX_EVENT_ENCOUNTER          = 2,
            };

            EventMap events;
            uint32 storableData[ID_MAX_EVENT_ENCOUNTER];
            GuidList stoneKeepers;
            ObjectGuid altarOfTheKeeperTempleDoorGUID;
            ObjectGuid ironayaSealDoorGUID;
            ObjectGuid altarOfTheKeepersGUID;
            ObjectGuid altarOfArchaedasGUID;
            ObjectGuid archaedasGUID;
            ObjectGuid keystoneGUID;
            ObjectGuid ironayaGUID;

            void Initialize() 
            {
                memset(&storableData, NOT_STARTED, sizeof(storableData));
            }

            void InitializeAfterLoad()
            {
                if (storableData[ID_STONE_KEEPERS] != DONE)
                    for (uint8 i = 0; i < 4; ++i)
                        if (Creature* keeper = instance->SummonCreature(4857, StoneKeeperSP[i]))
                            stoneKeepers.push_back(keeper->GetGUID());
            }

            bool IsEncounterInProgress() const
            {
                if (storableData[ID_STONE_KEEPERS] == IN_PROGRESS)
                    return true;

                return InstanceScript::IsEncounterInProgress();
            }

            void OnGameObjectCreate(GameObject* go) 
            {
                switch (go->GetEntry())
                {
                    case GO_KEYSTONE:
                        {
                            keystoneGUID = go->GetGUID();

                            if (storableData[ID_IRONAYA] == DONE)
                            {
                                HandleGameObject(ObjectGuid::Empty, false, go);
                                go->SetUInt32Value(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                            }
                        }
                        break;
                    case GO_IRONAYA_SEAL_DOOR:
                        {
                            ironayaSealDoorGUID = go->GetGUID();

                            if (storableData[ID_IRONAYA] == DONE)
                                HandleGameObject(ObjectGuid::Empty, true, go);
                        }
                        break;
                    case GO_ALTAR_OF_THE_KEEPER_TEMPLE_DOOR:
                        {
                            altarOfTheKeeperTempleDoorGUID = go->GetGUID();

                            if (storableData[ID_STONE_KEEPERS] == DONE)
                                HandleGameObject(ObjectGuid::Empty, true, go);
                        }
                        break;
                    case GO_ALTAR_OF_THE_KEEPERS:
                        {
                            altarOfTheKeepersGUID = go->GetGUID();

                            if (storableData[ID_STONE_KEEPERS] == DONE)
                                go->SetUInt32Value(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case GO_ALTAR_OF_ARCHAEDAS:
                        {
                            altarOfArchaedasGUID = go->GetGUID();

                            if (GetBossState(TYPE_ARCHAEDAS) == DONE)
                                go->SetUInt32Value(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case GO_ECHOMOK_DOOR:
                    case GO_ARCHAEDAS_TEMPLE_DOOR:
                    case GO_ANCIENT_VAULT_DOOR:
                        AddDoor(go, true);
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) 
            {
                switch (creature->GetEntry())
                {
                    case 7228:
                        ironayaGUID = creature->GetGUID();
                        break;
                    case 2748:
                        archaedasGUID = creature->GetGUID();
                        break;
                }
            }

            uint32 GetCreatureEntry(uint32 /*guidLow*/, CreatureData const* data)
            {
                uint32 entry = data->id;

                switch (data->id)
                {
                    case 46232:
                    case 46233:
                    case 46234:
                    case 46247:
                        {
                            if (GetOwnerTeam() == HORDE)
                                entry = 0;
                        }
                        break;
                    case 46231:
                    case 46235:
                    case 46236:
                    case 46241:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                entry = 0;
                        }
                        break;
                }

                return entry;
            }

            void Update(uint32 diff) 
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ACTIVATE_IRONAYA)
                {
                    SetData(TYPE_IRONAYA_DOOR, DONE);
                    HandleGameObject(ironayaSealDoorGUID, true);

                    if (Creature* ironaya = instance->GetCreature(ironayaGUID))
                        if (ironaya->IsAIEnabled())
                            ironaya->AI()->DoAction(ACTION_ACTIVATE_EVENT);
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == TYPE_ARCHAEDAS && state == DONE)
                    if (GameObject* go = instance->GetGameObject(altarOfArchaedasGUID))
                        go->SetUInt32Value(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                return true;
            }

            void SetData(uint32 type, uint32 data) 
            {
                switch (type)
                {
                    case TYPE_IRONAYA_SEAL:
                        events.ScheduleEvent(EVENT_ACTIVATE_IRONAYA, 27000);
                        break;
                    case TYPE_IRONAYA_DOOR:
                        storableData[ID_IRONAYA] = data;
                        break;
                    case TYPE_STONE_KEEPERS:
                        {
                            storableData[ID_STONE_KEEPERS] = data;

                            switch (data)
                            {
                                case IN_PROGRESS:
                                    {
                                        for (auto itr = stoneKeepers.begin(); itr != stoneKeepers.end(); ++itr)
                                        {
                                            Creature* target = instance->GetCreature(*itr);

                                            if (!target || !target->IsAlive() || !target->IsAIEnabled())
                                                continue;

                                            target->AI()->DoAction(ACTION_ACTIVATE_EVENT);
                                            return;
                                        }

                                        SetData(TYPE_STONE_KEEPERS, DONE);
                                    }
                                    break;
                                case DONE:
                                    {
                                        stoneKeepers.clear();
                                        HandleGameObject(altarOfTheKeeperTempleDoorGUID, true);

                                        if (GameObject* go = instance->GetGameObject(altarOfTheKeepersGUID))
                                            go->SetUInt32Value(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    }
                                    break;
                                case FAIL:
                                    {
                                        for (auto itr = stoneKeepers.begin(); itr != stoneKeepers.end(); ++itr)
                                            if (Creature* keeper = instance->GetCreature(*itr))
                                                keeper->DespawnOrUnsummon();

                                        stoneKeepers.clear();

                                        for (uint8 i = 0; i < 4; ++i)
                                            if (Creature* keeper = instance->SummonCreature(4857, StoneKeeperSP[i]))
                                                stoneKeepers.push_back(keeper->GetGUID());
                                    }
                                    break;
                            }
                        }
                        break;
                }

                if (data == DONE)
                    SaveToDB();
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_IRONAYA_DOOR)
                    return storableData[ID_IRONAYA];

                return 0;
            }

            void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/)
            {
                switch (eventId)
                {
                    case EVENT_ACTIVATE_STONE_KEEPERS:
                        {
                            if (storableData[ID_STONE_KEEPERS] == NOT_STARTED)
                                SetData(TYPE_STONE_KEEPERS, IN_PROGRESS);
                        }
                        break;
                    case EVENT_ACTIVATE_ARCHAEDAS:
                        {
                            if (GetBossState(TYPE_ARCHAEDAS) == NOT_STARTED)
                                if (Creature* archaedas = instance->GetCreature(archaedasGUID))
                                    if (archaedas->IsAIEnabled())
                                        archaedas->AI()->DoAction(ACTION_ACTIVATE_EVENT);
                        }
                        break;
                }
            }

            std::string GetSaveData() 
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "U N " << GetBossSaveData();

                for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    saveStream << storableData[i] << " ";

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* in)
            {
                if (!in)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(in);

                char dataHead1, dataHead2;

                std::istringstream loadStream(in);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'U' && dataHead2 == 'N')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        storableData[i] = tmpState;
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const 
        {
            return new instance_script_impl(map);
        }
};

void AddSC_instance_uldaman()
{
    new instance_uldaman();
}
