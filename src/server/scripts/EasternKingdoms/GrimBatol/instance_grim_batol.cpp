#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "grim_batol.h"

#define ENCOUNTERS 5
#define DRAKES 5

const Position SkardynSumPos[4]=
{
    {-705.678f, -479.388f, 281.091f, 0.0f},
    {-733.031f, -458.600f, 287.028f, 0.0f},
    {-716.851f, -471.471f, 287.431f, 0.0f},
    {-696.582f, -479.176f, 275.320f, 0.0f},
};

const float SkardynJumpPos[4][3]=
{
    {-695.528f, -457.762f, 268.768f},
    {-728.667f, -446.403f, 268.767f},
    {-710.991f, -455.831f, 268.769f},
    {-688.265f, -462.821f, 268.768f},
};

const Position DrakeSP[5]=
{
    {-440.726f, -335.562f, 268.816f, 3.12414f},
    {-436.038f, -371.021f, 269.048f, 2.60054f},
    {-450.401f, -387.391f, 268.959f, 1.15192f},
    {-435.717f, -387.115f, 267.796f, 1.93731f},
    {-443.129f, -350.766f, 267.607f, 2.58309f},
};

class instance_grim_batol : public InstanceMapScript
{
public:
    instance_grim_batol() : InstanceMapScript("instance_grim_batol", 670) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const
    {
        return new instance_grim_batol_InstanceMapScript(map);
    }

    struct instance_grim_batol_InstanceMapScript: public InstanceScript
    {
        instance_grim_batol_InstanceMapScript(InstanceMap* map) : InstanceScript(map) { }

        uint32 Encounter[ENCOUNTERS];
        ObjectGuid uiDrakeGUID[5];
        ObjectGuid uiGeneralUmbrissGUID;
        ObjectGuid uiForgemasterThrongusGUID;
        ObjectGuid uiDrahgaShadowburnerGUID;
        ObjectGuid uiErudaxGUID;
        uint8 uiDrakeCount;
        uint8 uiMalignantTrogg;
        bool Omelet;

        void Initialize()
        {
            uiDrakeCount = 0;
            memset(&Encounter, 0, sizeof(Encounter));
            memset(&uiDrakeGUID, 0, sizeof(uiDrakeGUID));
            Omelet = true;
            uiMalignantTrogg = 0;

            for (int i = 0; i < DRAKES; ++i)
                if (Creature* drake = instance->SummonCreature(39294, DrakeSP[i]))
                    uiDrakeGUID[i] = drake->GetGUID();
        }

        bool CheckAchievementCriteriaMeet(uint32 criteria_id, Player const* /*source*/, Unit const* /*target = NULL*/, uint32 /*miscvalue1 = 0*/)
        {
            if (criteria_id == 16001)
                return Omelet;

            return false;
        }

        void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/)
        {
            Unit* unit = object->ToUnit();

            if (eventId == 24203)
            {
                if (unit->GetExactDist(&SkardynSumPos[0]) > 100.0f)
                    if (Creature* umriss = unit->ToCreature())
                    {
                        if (umriss->IsAIEnabled())
                            umriss->AI()->EnterEvadeMode();

                        return;
                    }

                for (int i = 0; i < 3; ++i)
                    if (Creature* skardyn = unit->SummonCreature(45467, SkardynSumPos[i]))
                    {
                        skardyn->SetInCombatWithZone();
                        skardyn->GetMotionMaster()->MoveJump(SkardynJumpPos[i][0], SkardynJumpPos[i][1], SkardynJumpPos[i][2], 10.0f, 15.0f);
                    }

                if (!uiMalignantTrogg)
                    if (Creature* skardyn = unit->SummonCreature(39984, SkardynSumPos[3]))
                    {
                        ++uiMalignantTrogg;
                        skardyn->SetInCombatWithZone();
                        skardyn->GetMotionMaster()->MoveJump(SkardynJumpPos[3][0], SkardynJumpPos[3][1], SkardynJumpPos[3][2], 10.0f, 15.0f);
                    }
            }
        }

        bool IsEncounterInProgress() const
        {
            for (uint8 i=0; i < ENCOUNTERS - 1; ++i)
                if (Encounter[i] == IN_PROGRESS)
                    return true;

            return false;
        }

        void OnCreatureCreate(Creature* creature)
        {
            switch (creature->GetEntry())
            {
                 case BOSS_GENERAL_UMBRISS:
                     uiGeneralUmbrissGUID = creature->GetGUID();
                     break;
                 case BOSS_FORGEMASTER_THRONGUS:
                     uiForgemasterThrongusGUID = creature->GetGUID();
                     break;
                 case BOSS_DRAHGA_SHADOWBURNER:
                     uiDrahgaShadowburnerGUID = creature->GetGUID();
                     break;
                 case BOSS_ERUDAX:
                     uiErudaxGUID = creature->GetGUID();
                     break;
            }
        }

        ObjectGuid GetGuidData(uint32 identifier) const
        {
            switch (identifier)
            {
                case DATA_GENERAL_UMBRISS:      return uiGeneralUmbrissGUID;
                case DATA_FORGEMASTER_THRONGUS: return uiForgemasterThrongusGUID;
                case DATA_DRAHGA_SHADOWBURNER:  return uiDrahgaShadowburnerGUID;
                case DATA_ERUDAX:               return uiErudaxGUID;
            }

            return ObjectGuid::Empty;
        }

        void SetData(uint32 type, uint32 data)
        {
            switch (type)
            {
                case DATA_OMELET:
                    {
                        switch (data)
                        {
                            case IN_PROGRESS:
                                Omelet = true;
                                break;
                            case FAIL:
                                Omelet = false;
                                break;
                        }
                    }
                    break;
                case DATA_DRAKE_FREE:
                    {
                        ++uiDrakeCount;

                        if (uiDrakeCount == 5)
                            for (int i = 0; i < 5; ++i)
                                if (Creature* drake = instance->GetCreature(uiDrakeGUID[i]))
                                    drake->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    }
                    break;
                case DATA_DRAKE_EVENT:
                    {
                        if (Encounter[type] == DONE)
                            return;

                        if (Encounter[type] != data)
                        {
                            switch (data)
                            {
                                case FRONT:
                                    {
                                        if (Creature* umbriss = instance->GetCreature(uiGeneralUmbrissGUID))
                                            if (umbriss->IsAIEnabled())
                                                umbriss->AI()->Talk(4);
                                    }
                                    break;
                                case REAR:
                                    {
                                        if (Creature* umbriss = instance->GetCreature(uiGeneralUmbrissGUID))
                                            if (umbriss->IsAIEnabled())
                                                umbriss->AI()->Talk(5);
                                    }
                                    break;
                                case DONE:
                                    {
                                        for (int i = 0; i < 5; ++i)
                                            if (Creature* drake = instance->GetCreature(uiDrakeGUID[i]))
                                                if (drake->IsAIEnabled())
                                                    drake->AI()->DoAction(1);
                                    }
                                    break;
                            }
                        }
                    }
                    break;
                case DATA_GENERAL_UMBRISS_EVENT:
                    {
                        uiMalignantTrogg = 0;

                        if (data == DONE)
                        {
                            for (int i = 0; i < 5; ++i)
                            {
                                if (Creature* drake = instance->GetCreature(uiDrakeGUID[i]))
                                    if (drake->IsAIEnabled())
                                        drake->AI()->DoAction(2);

                                if (Creature* drake = instance->SummonCreature(42571, DrakeSP[i]))
                                    uiDrakeGUID[i] = drake->GetGUID();
                            }
                        }
                    }
                    break;
                case DATA_MALIGNANT_TROGG:
                    {
                        switch (data)
                        {
                            case IN_PROGRESS:
                                ++uiMalignantTrogg;
                                break;
                            case DONE:
                                --uiMalignantTrogg;
                                break;
                        }
                    }
                    break;
            }

            if (type < ENCOUNTERS)
                Encounter[type] = data;

            if (data == DONE)
                SaveToDB();
        }

        void SetGuidData(uint32 type, ObjectGuid data)
        {
            if (type == DATA_DRAKE_EVENT)
            {
                for (int i = 0; i < 5; ++i)
                {
                    if (uiDrakeGUID[i] == data)
                        if (Creature* drake = instance->SummonCreature(42571, DrakeSP[i]))
                            uiDrakeGUID[i] = drake->GetGUID();
                }
            }
        }

        uint32 GetData(uint32 type) const
        {
            if (type < ENCOUNTERS)
                return Encounter[type];

            return 0;
        }

        std::string GetSaveData()
        {
            OUT_SAVE_INST_DATA;
            std::string str_data;
            std::ostringstream saveStream;
            saveStream << "G B" << Encounter[0] << " " << Encounter[1] << " " << Encounter[2]  << " " << Encounter[3]  << " " << Encounter[4];
            str_data = saveStream.str();
            OUT_SAVE_INST_DATA_COMPLETE;
            return str_data;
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
            uint16 data0, data1, data2, data3, data4;
            std::istringstream loadStream(in);
            loadStream >> dataHead1 >> dataHead2 >> data0 >> data1 >> data2 >> data3 >> data4;

            if (dataHead1 == 'G' && dataHead2 == 'B')
            {
                Encounter[0] = data0;
                Encounter[1] = data1;
                Encounter[2] = data2;
                Encounter[3] = data3;
                Encounter[4] = data4;

                if (Encounter[4] != NOT_STARTED)
                {
                    Encounter[4] = DONE;

                    for (int i = 0; i < 5; ++i)
                        if (Creature* drake = instance->GetCreature(uiDrakeGUID[i]))
                            if (drake->IsAIEnabled())
                                drake->AI()->DoAction(2);
                }

                for (uint8 i=0; i < ENCOUNTERS - 1; ++i)
                {
                    if (Encounter[i] == IN_PROGRESS)
                        Encounter[i] = NOT_STARTED;

                    if (Encounter[i] == DONE)
                        SetData(i, Encounter[i]);
                }
            }
            else
                OUT_LOAD_INST_DATA_FAIL;

            OUT_LOAD_INST_DATA_COMPLETE;
        }
    };
};

void AddSC_instance_grim_batol()
{
    new instance_grim_batol();
}
