#include "bastion_of_twilight.h"
#include "Object.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"
#include "CreatureAI.h"

static const DoorData doorData[] =
{
    {GO_HALFUS_ENTRANCE,    DATA_HALFUS,            DOOR_TYPE_ROOM,     BOUNDARY_W},
    {GO_HALFUS_EXIT,        DATA_HALFUS,            DOOR_TYPE_PASSAGE,  BOUNDARY_S},
    {GO_VALIONA_ENTRANCE,   DATA_VALIONA,           DOOR_TYPE_ROOM,     BOUNDARY_N},
    {GO_VALIONA_EXIT,       DATA_VALIONA,           DOOR_TYPE_PASSAGE,  BOUNDARY_S},
    {GO_COUNCIL_ENTRANCE,   DATA_ASCENDANT_COUNCIL, DOOR_TYPE_ROOM,     BOUNDARY_N},
    {GO_COUNCIL_EXIT,       DATA_ASCENDANT_COUNCIL, DOOR_TYPE_PASSAGE,  BOUNDARY_S},
    {GO_CHOGALL_ENTRANCE,   DATA_CHOGALL,           DOOR_TYPE_ROOM,     BOUNDARY_W},
    {GO_CHOGALL_TRAPDOOR,   DATA_CHOGALL,           DOOR_TYPE_PASSAGE,  BOUNDARY_W},
    {GO_SINESTRA_FIREWALL,  DATA_SINESTRA,          DOOR_TYPE_ROOM,     BOUNDARY_W},
    {0,                     0,                      DOOR_TYPE_ROOM,     BOUNDARY_NONE} // END
};

static const Position sinestraPos = {-946.5f, -730.995f, 437.0903f, 4.13643f};

class instance_bastion_of_twilight : public InstanceMapScript
{
    public:
        instance_bastion_of_twilight() : InstanceMapScript("instance_bastion_of_twilight", 671) { }

        struct instance_bastion_of_twilight_InstanceMapScript : public InstanceScript
        {
            instance_bastion_of_twilight_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
            {
                SetBossNumber(TOTAL_ENCOUNTERS);
                LoadDoorData(doorData);
                elementaryEligible = false;
                twilightFiendsSlain = 0;
                sinestraSpawned = false;
            }

            void OnGameObjectCreate(GameObject * go)
            {
                switch(go->GetEntry())
                {
                case GO_HALFUS_ENTRANCE:
                case GO_HALFUS_EXIT:
                case GO_VALIONA_ENTRANCE:
                case GO_VALIONA_EXIT:
                case GO_COUNCIL_ENTRANCE:
                case GO_COUNCIL_EXIT:
                case GO_CHOGALL_ENTRANCE:
                case GO_SINESTRA_FIREWALL:
                    AddDoor(go, true);
                    go->setActive(true);
                    break;
                case GO_CHOGALL_TRAPDOOR:
                    if (instance->IsHeroic())
                        AddDoor(go, true);
                    go->setActive(true);
                    break;
                }
            }


            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                case GO_HALFUS_ENTRANCE:
                case GO_HALFUS_EXIT:
                case GO_VALIONA_ENTRANCE:
                case GO_VALIONA_EXIT:
                case GO_COUNCIL_ENTRANCE:
                case GO_COUNCIL_EXIT:
                case GO_CHOGALL_ENTRANCE:
                case GO_SINESTRA_FIREWALL:
                case GO_CHOGALL_TRAPDOOR:
                    AddDoor(go, false);
                    break;
                default:
                    break;
                }
            }

            void OnCreatureCreate(Creature* creature)
            {
                switch(creature->GetEntry())
                {
                case NPC_VALIONA:
                    valionaGUID = creature->GetGUID();
                    break;
                case NPC_THERALION:
                    theralionGUID = creature->GetGUID();
                    break;
                case NPC_FELUDIUS:
                    councilGUIDs[DATA_FELUDIUS] = creature->GetGUID();
                    break;
                case NPC_IGNACIOUS:
                    councilGUIDs[DATA_IGNACIOUS] = creature->GetGUID();
                    break;
                case NPC_ARION:
                    councilGUIDs[DATA_ARION] = creature->GetGUID();
                    break;
                case NPC_TERRASTRA:
                    councilGUIDs[DATA_TERRASTRA] = creature->GetGUID();
                    break;
                case NPC_AC_CONTROLLER:
                    acControllerGUID = creature->GetGUID();
                    break;
                case NPC_CHOGALL:
                    chogallGUID = creature->GetGUID();
                    break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch(type)
                {
                case NPC_VALIONA:
                    return valionaGUID;
                case NPC_THERALION:
                    return theralionGUID;
                case DATA_AC_CONTROLLER:
                    return acControllerGUID;
                case DATA_CHOGALL:
                    return chogallGUID;
                }

                return ObjectGuid::Empty;
            }

            void OnCreatureDeath(Creature* /*creature*/)
            {
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == DATA_DOUBLE_DRAGON)
                {
                    if (data == DATA_RESET)
                        twilightFiendsSlain = 0;
                    else if (data == DATA_ACCUMULATE)
                        ++twilightFiendsSlain;
                }
                else if (type == DATA_AC_CONTROLLER)
                {
                    if(Creature* creature = instance->GetCreature(acControllerGUID))
                        for(int i=DATA_FELUDIUS; i<MAX_ASCENDANTS; ++i)
                            creature->AI()->SetGUID(councilGUIDs[i], i);
                }
                else if (type == DATA_ELEMENTARY)
                {
                    if(data == DATA_RESET)
                        elementaryEligible = true;
                    else if (data == DATA_ACCUMULATE)
                        elementaryEligible = false;
                }
                else if (type == DATA_SUMMON_SINESTRA)
                {
                    if (!sinestraSpawned && GetBossState(DATA_SINESTRA) != DONE)
                    {
                        this->instance->SummonCreature(NPC_SINESTRA, sinestraPos);
                        sinestraSpawned = true;
                    }
                }
            }

            bool CheckAchievementCriteriaMeet(uint32 criteria_id, Player const* /*source*/, Unit const* /*target*/, uint32 /*miscvalue1*/)
            {
                switch(criteria_id)
                {
                case ACH_DOUBLE_DRAGON:
                case ACH_DOUBLE_DRAGON_2:
                    return twilightFiendsSlain >= 6;
                case ACH_ELEMENTARY:
                    return elementaryEligible;
                }

                return false;
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                 return true;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "B O T " << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(char const* str)
            {
                if (!str)
                {
                    OUT_LOAD_INST_DATA_FAIL;
                    return;
                }

                OUT_LOAD_INST_DATA(str);

                char dataHead1, dataHead2, dataHead3;

                std::istringstream loadStream(str);
                loadStream >> dataHead1 >> dataHead2 >> dataHead3;

                if (dataHead1 == 'B' && dataHead2 == 'O' && dataHead3 == 'T')
                {
                    for (uint8 i = 0; i < TOTAL_ENCOUNTERS; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;
                        SetBossState(i, EncounterState(tmpState));
                    }
                } else OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        private:
            bool elementaryEligible;
            bool sinestraSpawned;
            ObjectGuid valionaGUID;
            ObjectGuid theralionGUID;
            uint32 twilightFiendsSlain;
            ObjectGuid councilGUIDs[4];
            ObjectGuid acControllerGUID;
            ObjectGuid chogallGUID;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_bastion_of_twilight_InstanceMapScript(map);
        }
};

void AddSC_instance_bastion_of_twilight()
{
    new instance_bastion_of_twilight();
}
