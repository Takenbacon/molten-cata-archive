#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"
#include "Vehicle.h"
#include "Transport.h"
#include "halls_of_origination.h"

DoorData const doorData[] =
{
    { 202306,             DATA_ANHUUR,       DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { 202307,             DATA_ANHUUR,       DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { 206506,             DATA_ANHUUR,       DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_LIGHT_MACHINE_1, DATA_FLAME_WARDEN, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_LIGHT_MACHINE_2, DATA_WATER_WARDEN, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_LIGHT_MACHINE_3, DATA_AIR_WARDEN,   DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_LIGHT_MACHINE_4, DATA_EARTH_WARDEN, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { 0, 0, DOOR_TYPE_ROOM, BOUNDARY_NONE },
};

class instance_halls_of_origination : public InstanceMapScript
{
    public:
        instance_halls_of_origination() : InstanceMapScript("instance_halls_of_origination", 644) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instnace_script_impl(map);
        }

        struct instnace_script_impl : public InstanceScript
        {
            instnace_script_impl(InstanceMap* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum
            {
                EVENT_OPEN_ANHUUR_BRIDGE        = 1,
                EVENT_ACTIVATE_LASER_ID         = 2, // 2 - 5
                EVENT_START_ANRAPHET_ENCOUNTER  = 6,
            };

            ObjectGuid anhuurInvisBridgeGUID;
            ObjectGuid anhuurGUID;
            ObjectGuid ptahGUID;
            ObjectGuid brannGUID;
            ObjectGuid anraphetGUID;
            ObjectGuid waterWardenGUID;
            ObjectGuid isisetGUID;
            ObjectGuid anraphetOrbGUID;
            ObjectGuid anraphetDoorGUID[2];
            ObjectGuid flameOrbGUID;
            ObjectGuid lasersGUID[4];
            ObjectGuid elevatorGUID;
            GuidList camelsGUID;
            EventMap events;

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OPEN_ANHUUR_BRIDGE:
                            HandleGameObject(anhuurInvisBridgeGUID, true);
                            break;
                        case EVENT_ACTIVATE_LASER_ID + DATA_FLAME_WARDEN:
                        case EVENT_ACTIVATE_LASER_ID + DATA_WATER_WARDEN:
                        case EVENT_ACTIVATE_LASER_ID + DATA_AIR_WARDEN:
                        case EVENT_ACTIVATE_LASER_ID + DATA_EARTH_WARDEN:
                            HandleGameObject(lasersGUID[eventId - EVENT_ACTIVATE_LASER_ID], true);
                            break;
                        case EVENT_START_ANRAPHET_ENCOUNTER:
                            {
                                if (Creature* anraphet = instance->GetCreature(anraphetGUID))
                                    if (anraphet->IsAIEnabled())
                                        anraphet->AI()->SetData(DATA_START_EVENT, IN_PROGRESS);

                                HandleGameObject(anraphetDoorGUID[1], true);
                                HandleGameObject(flameOrbGUID, true);
                            }
                            break;
                    }
                }
            }

            void OnCreatureCreate(Creature* creature)
            {
                switch (creature->GetEntry())
                {
                    case BOSS_TEMPLE_GUARDIAN_ANHUUR:
                        anhuurGUID = creature->GetGUID();
                        break;
                    case BOSS_EARTHRAGER_PTAH:
                        ptahGUID = creature->GetGUID();
                        break;
                    case NPC_BRANN_BRONZEBEARD:
                        brannGUID = creature->GetGUID();
                        break;
                    case BOSS_ANRAPHET:
                        {
                            anraphetGUID = creature->GetGUID();

                            if (AnraphetWardensDefeated())
                            {
                                creature->SetReactState(REACT_AGGRESSIVE);
                                creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                creature->SetHomePosition(-199.443f, 366.494f, 75.9072f, 3.17f);
                                creature->Relocate(-199.443f, 366.494f, 75.9072f, 3.17f);
                            }
                            else
                            {
                                creature->SetReactState(REACT_PASSIVE);
                                creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }
                        }
                        break;
                    case NPC_WATER_WARDEN:
                        waterWardenGUID = creature->GetGUID();
                        break;
                    case BOSS_ISISET:
                        isisetGUID = creature->GetGUID();
                        break;
                    case 39443:
                        camelsGUID.push_back(creature->GetGUID());
                        break;
                    case 39804:
                    case 40251:
                    case 40252:
                        {
                            if (AnraphetWardensDefeated())
                            {
                                creature->DespawnOrUnsummon();
                                creature->SetRespawnTime(1 * DAY);
                            }
                        }
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 202306:
                    case 202307:
                    case 206506:
                    case GO_LIGHT_MACHINE_1:
                    case GO_LIGHT_MACHINE_2:
                    case GO_LIGHT_MACHINE_3:
                    case GO_LIGHT_MACHINE_4:
                        go->setActive(true);
                        AddDoor(go, true);
                        break;
                    case 207725:
                        {
                            if (GetBossState(DATA_ANHUUR) == DONE)
                                HandleGameObject(go->GetGUID(), true, go);

                            anhuurInvisBridgeGUID = go->GetGUID();
                        }
                        break;
                    case GO_LASER_1:
                        {
                            if (GetBossState(DATA_FLAME_WARDEN) == DONE)
                                HandleGameObject(go->GetGUID(), true, go);

                            go->setActive(true);
                            lasersGUID[DATA_FLAME_WARDEN] = go->GetGUID();
                        }
                        break;
                    case GO_LASER_2:
                        {
                            if (GetBossState(DATA_WATER_WARDEN) == DONE)
                                HandleGameObject(go->GetGUID(), true, go);

                            go->setActive(true);
                            lasersGUID[DATA_WATER_WARDEN] = go->GetGUID();
                        }
                        break;
                    case GO_LASER_3:
                        {
                            if (GetBossState(DATA_AIR_WARDEN) == DONE)
                                HandleGameObject(go->GetGUID(), true, go);

                            go->setActive(true);
                            lasersGUID[DATA_AIR_WARDEN] = go->GetGUID();
                        }
                        break;
                    case GO_LASER_4:
                        {
                            if (GetBossState(DATA_EARTH_WARDEN) == DONE)
                                HandleGameObject(go->GetGUID(), true, go);

                            go->setActive(true);
                            lasersGUID[DATA_EARTH_WARDEN] = go->GetGUID();
                        }
                        break;
                    case GO_ANRAPHET_DOOR_1:
                        {
                            anraphetDoorGUID[0] = go->GetGUID();
                            go->setActive(true);

                            for (int i = DATA_FLAME_WARDEN; i <= DATA_ANRAPHET; ++i)
                            {
                                if (GetBossState(i) == DONE)
                                {
                                    HandleGameObject(anraphetDoorGUID[0], true, go);
                                    break;
                                }
                            }
                        }
                        break;
                    case GO_ANRAPHET_DOOR_2:
                        {
                            anraphetDoorGUID[1] = go->GetGUID();
                            go->setActive(true);

                            if (AnraphetWardensDefeated())
                                HandleGameObject(anraphetDoorGUID[1], true, go);
                        }
                        break;
                    case GO_FLAME_ORB:
                        {
                            flameOrbGUID = go->GetGUID();
                            go->setActive(true);

                            if (AnraphetWardensDefeated())
                                HandleGameObject(flameOrbGUID, true, go);
                        }
                        break;
                    case GO_ELEVATOR:
                        elevatorGUID = go->GetGUID();
                        break;
                }
            }

            bool AnraphetWardensDefeated()
            {
                for (int i = DATA_WATER_WARDEN; i <= DATA_EARTH_WARDEN; ++i)
                    if (GetBossState(i) != DONE)
                        return false;

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CONTROLLER_OPTION)
                    if (GameObject* go = instance->GetGameObject(elevatorGUID))
                        go->ToSimpleTransport()->TransportMoveToStage(data);
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_ANHUUR:
                        {
                            if (state == DONE)
                                events.ScheduleEvent(EVENT_OPEN_ANHUUR_BRIDGE, 9500);
                        }
                        break;
                    case DATA_PTAH:
                        {
                            if (state == NOT_STARTED)
                                for (GuidList::const_iterator itr = camelsGUID.begin(); itr != camelsGUID.end(); ++itr)
                                    if (Creature* camel = instance->GetCreature(*itr))
                                        if (camel->IsAlive() && !camel->HasAuraType(SPELL_AURA_CONTROL_VEHICLE))
                                            camel->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        }
                        break;
                    case DATA_WATER_WARDEN:
                    case DATA_FLAME_WARDEN:
                    case DATA_EARTH_WARDEN:
                    case DATA_AIR_WARDEN:
                        {
                            if (state == DONE)
                            {
                                if (Creature* brann = instance->GetCreature(brannGUID))
                                    if (brann->IsAIEnabled())
                                        brann->AI()->SetData(type, state);

                                if (AnraphetWardensDefeated())
                                    events.ScheduleEvent(EVENT_START_ANRAPHET_ENCOUNTER, 9500);

                                events.ScheduleEvent(EVENT_ACTIVATE_LASER_ID + type, 9000);
                            }
                        }
                        break;
                    case DATA_ANRAPHET:
                        {
                            if (Creature* brann = instance->GetCreature(brannGUID))
                                if (brann->IsAIEnabled())
                                    brann->AI()->SetData(type, state);
                        }
                        break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case DATA_ANHUUR:             return anhuurGUID;
                    case DATA_PTAH:               return ptahGUID;
                    case DATA_WATER_WARDEN:       return waterWardenGUID;
                    case DATA_ISISET:             return isisetGUID;
                    case DATA_GO_ANRAPHET_DOOR_1: return anraphetDoorGUID[0];
                }

                return ObjectGuid::Empty;
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "H O " << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(char const* str) override
            {
                if (!str)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(str);

                char dataHead1, dataHead2;

                std::istringstream loadStream(str);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'H' && dataHead2 == 'O')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };
};

void AddSC_instance_halls_of_origination()
{
    new instance_halls_of_origination();
}
