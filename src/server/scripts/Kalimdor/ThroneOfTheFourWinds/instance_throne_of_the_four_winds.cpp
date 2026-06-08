#include "throne_of_the_four_winds.h"
#include "ScriptedCreature.h"
#include "InstanceScript.h"


class instance_throne_of_the_four_winds : public InstanceMapScript
{
    public:
        instance_throne_of_the_four_winds() : InstanceMapScript("instance_throne_of_the_four_winds", 754) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                map->SetVisibilityRange(SIZE_OF_GRIDS);
                SetBossNumber(TOTAL_ENCOUNTERS);
            }

            void Initialize() override
            {
                instance->LoadGrid(-50.4909f, 815.868f);
                instance->LoadGrid(-272.076f, 816.277f);
            }

            void OnGameObjectCreate(GameObject * go) override
            {
                go->setActive(true);

                switch (go->GetEntry())
                {
                    case GO_ALAKIR_PLATFORM:
                        alakirPlatformGUID = go->GetGUID();
                        break;
                    case GO_ALAKIR_CHEST_10N:
                    case GO_ALAKIR_CHEST_25N:
                    case GO_ALAKIR_CHEST_10H:
                    case GO_ALAKIR_CHEST_25H:
                        alakirChestGUID = go->GetGUID();
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                    case NPC_ALAKIR:
                        return alakirGUID;
                    case GO_ALAKIR_PLATFORM:
                        return alakirPlatformGUID;
                    case DATA_ALAKIR_CHEST:
                        return alakirChestGUID;
                    default:
                        return ObjectGuid::Empty;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                creature->setActive(true);
                switch (creature->GetEntry())
                {
                    case NPC_SLIPSTREAM:
                        if (GetBossState(DATA_CONCLAVE_OF_WIND) == DONE)
                            creature->SetPhaseMask(1, true);
                        slipStreamGUIDs.push_back(creature->GetGUID());
                        break;
                    case NPC_ALAKIR:
                        alakirGUID = creature->GetGUID();

                        if (GetBossState(DATA_CONCLAVE_OF_WIND) != DONE)
                            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (state != DONE)
                    return true;

                switch (type)
                {
                    case DATA_CONCLAVE_OF_WIND:
                        for (auto itr : slipStreamGUIDs)
                        {
                            if (Creature* slipStream = instance->GetCreature(itr))
                                slipStream->SetPhaseMask(1, true);
                        }
                        if (Creature* creature = instance->GetCreature(alakirGUID))
                        {
                            creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            creature->AI()->Talk(0);
                        }
                        break;
                }

                return true;
            }

            std::string GetSaveData() override
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "T W " << GetBossSaveData();

                OUT_SAVE_INST_DATA_COMPLETE;
                return saveStream.str();
            }

            void Load(const char* in) override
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

                if (dataHead1 == 'T' && dataHead2 == 'W')
                {
                    for (uint8 i = 0; i < TOTAL_ENCOUNTERS; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                } else OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        private:
            ObjectGuid alakirPlatformGUID;
            ObjectGuid alakirChestGUID;
            ObjectGuid alakirGUID;
            GuidVector slipStreamGUIDs;
        };
};

void AddSC_instance_throne_of_the_four_winds()
{
    new instance_throne_of_the_four_winds();
}