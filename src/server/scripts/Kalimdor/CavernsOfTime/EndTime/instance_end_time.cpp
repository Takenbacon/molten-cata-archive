#include "InstanceScript.h"
#include "end_time.h"

DoorData const doorData[] =
{
    { 209990, TYPE_ECHO_OF_BAINE, DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { 0,   0,                     DOOR_TYPE_ROOM, BOUNDARY_NONE },
};

struct EndTimeTrashEntry
{
    uint32 entry;
    uint8 trashId;
    Position pos;
};

struct CreatureObjectEntrySpawn
{
    uint32 entry;
    Position pos;
};

const CreatureObjectEntrySpawn NozdormuSP[6] =
{
    { 54751, { 4346.98f, 1311.14f, 149.112f, 4.53786f } },
    { 54867, { 3039.39f, 515.378f, 22.5478f, 3.15905f } },
    { 54476, { 3825.17f, 1085.72f, 81.1206f, 1.32645f } },
    { 54867, { 2941.34f, 79.1042f, 8.18431f, 5.77704f } },
    { 54751, { 4031.43f, -362.52f, 122.965f, 5.81195f } },
    { 54476, { 3709.55f, -362.12f, 115.035f, 4.71239f } },
};

struct GameObjectEntrySpawn
{
    uint32 entry;
    GOPosition pos;
};

const GameObjectEntrySpawn TransitDeviceSP[7] =
{
    { 209441, { 3697.04f, -367.90f, 113.782f, 5.70723f, 0.f, 0.f, 0.f, 0.f } },
    { 209439, { 4346.83f, 1285.94f, 147.450f, 1.04720f, 0.f, 0.f, 0.f, 0.f } },
    { 209442, { 2991.21f, 558.904f, 24.7963f, 5.88176f, 0.f, 0.f, 0.f, 0.f } },
    { 209443, { 3829.04f, 1110.17f, 84.1467f, 4.52040f, 0.f, 0.f, 0.f, 0.f } },
    { 209438, { 2936.02f, 85.2691f, 5.70511f, 5.71595f, 0.f, 0.f, 0.f, 0.f } },
    { 209440, { 4032.28f, -352.38f, 122.221f, 5.48906f, 0.f, 0.f, 0.f, 0.f } },
    { 209437, { 3821.42f, 936.215f, 55.8115f, 5.53269f, 0.f, 0.f, 0.f, 0.f } },
};

const GOPosition FragmentOfJainasStaffSP[16] =
{
    { 3147.800f, 506.083f, 21.015f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3052.484f, 527.105f, 20.563f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3060.627f, 611.767f, 25.350f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 2987.580f, 524.903f, 27.525f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3170.800f, 487.295f, 27.643f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3065.830f, 481.436f, 21.460f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3139.270f, 456.038f, 25.211f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3035.120f, 457.460f, 27.942f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3107.010f, 475.552f, 21.398f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3103.980f, 429.269f, 26.591f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3066.620f, 583.221f, 23.049f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3024.880f, 562.262f, 28.170f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3118.650f, 618.646f, 26.359f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3166.660f, 583.168f, 27.125f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3110.360f, 589.464f, 24.480f, 0.f, 0.f, 0.f, 0.f, 0.f },
    { 3189.560f, 536.498f, 27.463f, 0.f, 0.f, 0.f, 0.f, 0.f },
};

enum
{
    BOSS_LOCK_ID_NONE       = 0x0,
    BOSS_LOCK_ID_BAINE      = 0x1,
    BOSS_LOCK_ID_JAINA      = 0x2,
    BOSS_LOCK_ID_SYLVANAS   = 0x4,
    BOSS_LOCK_ID_TYRANDE    = 0x8,
    BOSS_LOCK_ID_MUROZOND   = 0x10,
};

static const uint8 BossLockId[5] =
{
    BOSS_LOCK_ID_BAINE,
    BOSS_LOCK_ID_JAINA,
    BOSS_LOCK_ID_SYLVANAS,
    BOSS_LOCK_ID_TYRANDE,
    BOSS_LOCK_ID_MUROZOND,
};

const Position AlurmiSP[2] =
{
    { 3702.58f, -349.257f, 106.328f, 1.16f },
    { 3705.82f, -364.463f, 113.941f, 4.71f },
};

class instance_end_time : public InstanceMapScript
{
    public:
        instance_end_time() : InstanceMapScript(ETScriptName, 938) { }

        void OnPlayerEnterArea(InstanceMap* /*map*/, Player* player, uint32 oldArea, uint32 newArea)
        {
            if (oldArea == newArea)
                return;

            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (instance->GetData(TYPE_ECHO_OF_JAINA_INTRO) == IN_PROGRESS)
                {
                    if (oldArea == 5793)
                    {
                        instance->DoUpdateWorldState(6046, 0);
                        instance->DoUpdateWorldState(6025, 0);
                    }
                    else if (newArea == 5793)
                    {
                        instance->DoUpdateWorldState(6046, 1);
                        instance->DoUpdateWorldState(6025, instance->GetData(TYPE_STAFF_USED));
                    }
                }
            }
        }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum
            {
                ID_BOSS_UNLOCK_STATUS       = 0,
                ID_TYRANDE_INTRO_EVENT      = 1,
                ID_TYRANDE_INTRO_PROGRESS   = 2,
                ID_JAINA_INTRO_EVENT        = 3,
                ID_USED_FRAGMENTS_MASK      = 4,
                ID_MAX                      = 5,
            };

            typedef std::map<ObjectGuid, uint32> StaffFragmentData;

            StaffFragmentData fragments;

            ObjectGuid bossGUID[5];
            ObjectGuid nozdormuGUID[6];
            ObjectGuid hourglassGUID;
            ObjectGuid temporalCacheGUID;
            ObjectGuid alurmiGUID;
            uint8 fragmentsCount;
            uint32 storableData[ID_MAX];

            bool alurmiEvent;

            void Initialize()
            {
                storableData[ID_TYRANDE_INTRO_EVENT] = NOT_STARTED;
                storableData[ID_JAINA_INTRO_EVENT] = NOT_STARTED;
                storableData[ID_BOSS_UNLOCK_STATUS] = BOSS_LOCK_ID_NONE;
                storableData[ID_USED_FRAGMENTS_MASK] = 0;
                storableData[ID_TYRANDE_INTRO_PROGRESS] = 0;
                fragmentsCount = 0;
                alurmiEvent = false;

                for (int i = 0; i < 6; ++i)
                {
                    if (Creature* nozdormu = instance->SummonCreature(NozdormuSP[i].entry, NozdormuSP[i].pos))
                    {
                        nozdormu->setActive(true);
                        nozdormuGUID[i] = nozdormu->GetGUID();
                        nozdormu->SummonGameObject(TransitDeviceSP[i].entry, TransitDeviceSP[i].pos, 0);

                        if (nozdormu->IsAIEnabled())
                            nozdormu->AI()->SetData(TYPE_END_TIME_NOZDORMU_ID, i);
                    }
                }
            }

            void InitializeAfterLoad()
            {
                if (storableData[ID_BOSS_UNLOCK_STATUS] == BOSS_LOCK_ID_NONE)
                {
                    UnLockNewBoss();

                    if (Creature* alurmi = instance->SummonCreature(57864, AlurmiSP[0]))
                        alurmiGUID = alurmi->GetGUID();
                }
                else
                {
                    alurmiEvent = true;

                    if (Creature* alurmi = instance->SummonCreature(57864, AlurmiSP[1]))
                    {
                        alurmiGUID = alurmi->GetGUID();

                        if (alurmi->IsAIEnabled())
                            alurmi->AI()->DoAction(ACTION_TRIGGER_ALURMI_EXTRA);
                    }
                }

                if (storableData[ID_JAINA_INTRO_EVENT] == DONE)
                    if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_JAINA]))
                        if (nozdormu->IsAIEnabled())
                            nozdormu->AI()->DoAction(ACTION_JAINA_DONE_INTRO_EVENT);

                for (uint8 i = 0; i < 16; ++i)
                {
                    uint32 goSummonId = 1 << i;

                    if (!(storableData[ID_USED_FRAGMENTS_MASK] & goSummonId))
                    {
                        if (GameObject* go = instance->SummonGameObject(209318, FragmentOfJainasStaffSP[i], 86400))
                        {
                            fragments.insert(std::make_pair(go->GetGUID(), goSummonId));

                            if (storableData[ID_JAINA_INTRO_EVENT] == NOT_STARTED)
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                    }
                    else
                        ++fragmentsCount;
                }
            }

            void OnCreatureCreate(Creature* creature)
            {
                switch (creature->GetEntry())
                {
                    case 55091:
                        creature->setActive(true);
                        break;
                    case 54544:
                        bossGUID[TYPE_ECHO_OF_TYRANDE] = creature->GetGUID();
                        break;
                    case 54867:
                        creature->SetDisableGravity(true);
                        creature->SetHover(true);
                        break;
                    case 54123:
                        bossGUID[TYPE_ECHO_OF_SYLVANAS] = creature->GetGUID();
                        break;
                    case 54432:
                        bossGUID[TYPE_MUROZOND] = creature->GetGUID();
                        break;
                    case 54474:
                    case 54550:
                    case 54517:
                        creature->SetReactState(REACT_PASSIVE);
                        break;
                    case 54445:
                        bossGUID[TYPE_ECHO_OF_JAINA] = creature->GetGUID();
                        break;
                    case 54431:
                        bossGUID[TYPE_ECHO_OF_BAINE] = creature->GetGUID();
                        break;
                }
            }

            void ProcessEvent(WorldObject* object, uint32 eventId, WorldObject* /*invoker*/)
            {
                switch (eventId)
                {
                    case 29405:
                        {
                            if (GetBossState(TYPE_ECHO_OF_BAINE) == DONE)
                                return;

                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_BAINE]))
                                if (nozdormu->IsAIEnabled())
                                    nozdormu->AI()->SetGUID(object->GetGUID(), TYPE_END_TIME_PLAYER_GUID);
                        }
                        break;
                    case 29225:
                        {
                            if (GetData(TYPE_ECHO_OF_JAINA_LOCK) == DATA_LOCKED)
                                return;

                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_JAINA]))
                                if (nozdormu->IsAIEnabled())
                                    nozdormu->AI()->SetGUID(object->GetGUID(), TYPE_END_TIME_PLAYER_GUID);

                            if (GetData(TYPE_ECHO_OF_JAINA_INTRO) == NOT_STARTED)
                            {
                                SetData(TYPE_ECHO_OF_JAINA_INTRO, IN_PROGRESS);

                                if (Creature* jaina = instance->GetCreature(bossGUID[TYPE_ECHO_OF_JAINA]))
                                    if (jaina->IsAIEnabled())
                                        jaina->AI()->DoAction(ACTION_JAINA_START_INTRO_EVENT);
                            }
                        }
                        break;
                    case 29244:
                        {
                            if (GetBossState(TYPE_ECHO_OF_SYLVANAS) == DONE)
                                return;

                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_SYLVANAS]))
                                if (nozdormu->IsAIEnabled())
                                    nozdormu->AI()->SetGUID(object->GetGUID(), TYPE_END_TIME_PLAYER_GUID);
                        }
                        break;
                    case 29508:
                        {
                            if (GetBossState(TYPE_ECHO_OF_TYRANDE) == DONE)
                                return;

                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_TYRANDE]))
                                if (nozdormu->IsAIEnabled())
                                    nozdormu->AI()->SetGUID(object->GetGUID(), TYPE_END_TIME_PLAYER_GUID);
                        }
                        break;
                    case 29510:
                        {
                            if (GetBossState(TYPE_MUROZOND) == DONE)
                                return;

                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_MUROZOND]))
                                if (nozdormu->IsAIEnabled())
                                    nozdormu->AI()->SetGUID(object->GetGUID(), TYPE_END_TIME_PLAYER_GUID);
                        }
                        break;
                    case 29235:
                        {
                            if (Creature* tyrande = instance->GetCreature(bossGUID[TYPE_ECHO_OF_TYRANDE]))
                                if (tyrande->IsAIEnabled())
                                    tyrande->AI()->DoAction(ACTION_TYRANDE_ACHIEVEMENT_FAIL);
                        }
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 209990:
                        AddDoor(go, true);
                        break;
                    case 209249:
                        hourglassGUID = go->GetGUID();
                        break;
                    case 209547:
                        temporalCacheGUID = go->GetGUID();
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                if (go->GetEntry() == 209990)
                    AddDoor(go, false);
            }

            void UnLockNewBoss()
            {
                std::vector<uint8> indexes;
                uint8 unlockedBossCount = 0;
                uint8 nextBossId = 0;

                for (uint8 i = TYPE_ECHO_OF_BAINE; i < TYPE_MUROZOND; ++i)
                {
                    if (GetBossState(i) == DONE)
                        ++unlockedBossCount;
                    else
                        indexes.push_back(i);
                }

                if (!indexes.empty())
                {
                    if (unlockedBossCount == 2)
                        nextBossId = TYPE_MUROZOND;
                    else
                    {
                        std::random_shuffle(indexes.begin(), indexes.end());
                        nextBossId = Trinity::Containers::SelectRandomContainerElement(indexes);
                    }

                    if (Creature* boss = instance->GetCreature(bossGUID[nextBossId]))
                        if (boss->IsAIEnabled())
                            boss->AI()->DoAction(ACTION_BOSS_UNLOCKED);

                    storableData[ID_BOSS_UNLOCK_STATUS] |= BossLockId[nextBossId];
                    SaveToDB();
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case TYPE_ECHO_OF_SYLVANAS:
                        {
                            if (state == DONE)
                            {
                                if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_SYLVANAS]))
                                    nozdormu->SummonGameObject(TransitDeviceSP[6].entry, TransitDeviceSP[6].pos, 0);

                                UnLockNewBoss();
                            }
                        }
                        break;
                    case TYPE_MUROZOND:
                        {
                            switch (state)
                            {
                                case DONE:
                                    {
                                        UnLockNewBoss();

                                        if (GameObject* go = instance->GetGameObject(temporalCacheGUID))
                                        {
                                            if (!go->isSpawned())
                                            {
                                                go->SetRespawnTime(7 * DAY);
                                                go->SetLootRecipient(GetValidLootRecipient());
                                            }
                                        }

                                        if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_MUROZOND]))
                                            if (nozdormu->IsAIEnabled())
                                                nozdormu->AI()->DoAction(ACTION_MUROZOND_ENCOUNTER_DONE);
                                    }
                                    break;
                                case IN_PROGRESS:
                                    {
                                        if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_MUROZOND]))
                                            if (nozdormu->IsAIEnabled())
                                                nozdormu->AI()->DoAction(ACTION_MUROZOND_ENCOUNTER_IN_PROGRESS);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case TYPE_ECHO_OF_BAINE:
                    case TYPE_ECHO_OF_JAINA:
                    case TYPE_ECHO_OF_TYRANDE:
                        {
                            if (state == DONE)
                                UnLockNewBoss();
                        }
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_ECHO_OF_TYRANDE_INTRO:
                        {
                            storableData[ID_TYRANDE_INTRO_EVENT] = data;

                            if (data == IN_PROGRESS)
                                if (Creature* tyrande = instance->GetCreature(bossGUID[TYPE_ECHO_OF_TYRANDE]))
                                    if (tyrande->IsAIEnabled())
                                        tyrande->AI()->DoAction(ACTION_TYRANDE_START_INTRO_EVENT);

                            SaveToDB();
                        }
                        break;
                    case TYPE_ECHO_OF_TYRANDE_INTRO_PROGRESS:
                        storableData[ID_TYRANDE_INTRO_PROGRESS] = data;
                        SaveToDB();
                        break;
                    case TYPE_ECHO_OF_JAINA_INTRO:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    {
                                        for (StaffFragmentData::const_iterator itr = fragments.begin(); itr != fragments.end(); ++itr)
                                            if (GameObject* go = instance->GetGameObject(itr->first))
                                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                        DoUpdateWorldState(6046, 1);
                                        DoUpdateWorldState(6025, fragmentsCount);
                                    }
                                    break;
                                case DONE:
                                    DoUpdateWorldState(6046, 0);
                                    DoUpdateWorldState(6025, 0);
                                    break;
                            }

                            storableData[ID_JAINA_INTRO_EVENT] = data;
                            SaveToDB();
                        }
                        break;
                    case TYPE_END_TIME_TRIGGER:
                        {
                            if (!alurmiEvent)
                            {
                                alurmiEvent = true;

                                if (Creature* alurmi = instance->GetCreature(alurmiGUID))
                                    if (alurmi->IsAIEnabled())
                                        alurmi->AI()->DoAction(ACTION_TRIGGER_ALURMI);
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ECHO_OF_TYRANDE_INTRO: return storableData[ID_TYRANDE_INTRO_EVENT];
                    case TYPE_STAFF_USED: return fragmentsCount;
                    case TYPE_ECHO_OF_BAINE_LOCK: return (storableData[ID_BOSS_UNLOCK_STATUS] & BossLockId[TYPE_ECHO_OF_BAINE]) ? DATA_UNLOCKED : DATA_LOCKED;
                    case TYPE_ECHO_OF_JAINA_LOCK: return (storableData[ID_BOSS_UNLOCK_STATUS] & BossLockId[TYPE_ECHO_OF_JAINA]) ? DATA_UNLOCKED : DATA_LOCKED;
                    case TYPE_ECHO_OF_SYLVANAS_LOCK: return (storableData[ID_BOSS_UNLOCK_STATUS] & BossLockId[TYPE_ECHO_OF_SYLVANAS]) ? DATA_UNLOCKED : DATA_LOCKED;
                    case TYPE_ECHO_OF_TYRANDE_LOCK: return (storableData[ID_BOSS_UNLOCK_STATUS] & BossLockId[TYPE_ECHO_OF_TYRANDE]) ? DATA_UNLOCKED : DATA_LOCKED;
                    case TYPE_MUROZOND_LOCK: return (storableData[ID_BOSS_UNLOCK_STATUS] & BossLockId[TYPE_MUROZOND]) ? DATA_UNLOCKED : DATA_LOCKED;
                    case TYPE_ECHO_OF_JAINA_INTRO: return storableData[ID_JAINA_INTRO_EVENT];
                    case TYPE_ECHO_OF_TYRANDE_INTRO_PROGRESS: return storableData[ID_TYRANDE_INTRO_PROGRESS];
                }

                return 0;
            }

            void SetGuidData(uint32 type, ObjectGuid data)
            {
                if (type == TYPE_STAFF_USED)
                {
                    ++fragmentsCount;
                    StaffFragmentData::const_iterator itr = fragments.find(data);

                    if (itr != fragments.end())
                        storableData[ID_USED_FRAGMENTS_MASK] |= itr->second;

                    SaveToDB();
                    DoUpdateWorldState(6046, 1);
                    DoUpdateWorldState(6025, fragmentsCount);

                    if (fragmentsCount == 16)
                    {
                        if (Creature* jaina = instance->GetCreature(bossGUID[TYPE_ECHO_OF_JAINA]))
                            if (jaina->IsAIEnabled())
                                jaina->AI()->DoAction(ACTION_JAINA_DONE_INTRO_EVENT);

                        if (Creature* nozdormu = instance->GetCreature(nozdormuGUID[NOZDORMU_AT_JAINA]))
                            if (nozdormu->IsAIEnabled())
                                nozdormu->AI()->DoAction(ACTION_JAINA_DONE_INTRO_EVENT);

                        SetBossState(TYPE_ECHO_OF_JAINA, NOT_STARTED);
                    }
                }
            }

            ObjectGuid GetGuidData(uint32 data) const
            {
                switch (data)
                {
                    case TYPE_ECHO_OF_TYRANDE: return bossGUID[TYPE_ECHO_OF_TYRANDE];
                    case TYPE_ECHO_OF_SYLVANAS: return bossGUID[TYPE_ECHO_OF_SYLVANAS];
                    case TYPE_MUROZOND: return bossGUID[TYPE_MUROZOND];
                    case TYPE_HOURGLASS_OF_TIME: return hourglassGUID;
                    case TYPE_ECHO_OF_BAINE: return bossGUID[TYPE_ECHO_OF_BAINE];
                }

                return ObjectGuid::Empty;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "E T " << GetBossSaveData();

                for (uint8 i = 0; i < ID_MAX; ++i)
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

                if (dataHead1 == 'E' && dataHead2 == 'T')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState != DONE)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < ID_MAX; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;
                        storableData[i] = tmpState;
                    }

                    if (storableData[ID_TYRANDE_INTRO_EVENT] != DONE)
                        storableData[ID_TYRANDE_INTRO_EVENT] = NOT_STARTED;
                }
                else
                    OUT_LOAD_INST_DATA_FAIL;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };
};

void AddSC_instance_end_time()
{
    new instance_end_time();
}
