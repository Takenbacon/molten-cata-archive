#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "UnitAI.h"
#include "G3D/CollisionDetection.h"
#include "Pet.h"
#include "GroupMgr.h"
#include "hour_of_twilight.h"

DoorData const doorData[] =
{
    { 210049, TYPE_ARCURION, DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { 0, 0, DOOR_TYPE_ROOM, BOUNDARY_NONE },
};

struct CreaturetEntrySpawn
{
    uint32 entry;
    Position pos;
};

const CreaturetEntrySpawn FrozenServitorStalkerSP[5] =
{
    // Frozen Servitor Spawn Stalker Entrance, Wave 1
    { 55389, { 4921.635f, 267.392f, 97.374f, 0.000f } },
    { 55389, { 4937.305f, 267.479f, 97.732f, 0.000f } },
    // Frozen Servitor Spawn Stalker, Wave 2
    { 54560, { 4888.436f, 198.477f, 99.989f, 0.995f } },
    // Frozen Servitor Spawn Stalker 2, Wave 2
    { 55384, { 4911.981f, 226.653f, 99.115f, 0.995f } },
    // Frozen Servitor Spawn Stalker 3, Wave 2
    { 55385, { 4905.549f, 230.938f, 99.126f, 0.995f } },
};

const CreaturetEntrySpawn FrozenElementalSP[12] =
{
    // Wave 1
    { 54555, { 4936.924f, 267.932f, 97.675f, 1.815f } },
    { 54555, { 4921.772f, 267.951f, 97.376f, 1.501f } },
    // Wave 2
    { 54555, { 4905.202f, 230.731f, 99.153f, 4.520f } },
    { 54555, { 4911.641f, 226.035f, 99.139f, 3.578f } },
    { 55559, { 4888.479f, 198.455f, 99.992f, 0.995f } },
    // Wave 3
    { 55559, { 4878.885f, 144.765f, 102.013f, 2.658f } },
    { 55563, { 4878.176f, 146.786f, 101.758f, 3.474f } },
    { 55563, { 4880.253f, 148.688f, 102.663f, 2.945f } },
    { 55563, { 4877.176f, 146.213f, 101.401f, 1.986f } },
    { 55563, { 4880.059f, 140.474f, 102.728f, 2.730f } },
    { 55563, { 4883.409f, 145.019f, 103.493f, 2.532f } },
    { 55563, { 4877.914f, 141.656f, 101.863f, 2.099f } },
};

const Position GlowingEyesStalkerSPIntro = { 4893.167f, 222.267f, 103.665f, 5.899f };

const Position ThrallSP[4]=
{
    { 4864.293f, 159.245f, 97.53100f, 3.910f },
    { 4407.306f, 461.964f, 36.19300f, 5.829f },
    { 3943.188f, 288.462f, 13.49800f, 2.880f },
    { 3563.010f, 274.590f, -115.882f, 3.316f },
};

const Position ThrallIntroSP[9] =
{
    // Arcurion Intro
    { 4926.794f, 308.818f, 98.719f, 1.571f },
    // First wave summoned
    { 4926.794f, 308.818f, 98.719f, 4.712f },
    // First wave done
    { 4926.303f, 273.319f, 97.123f, 4.515f },
    // Second wave done
    { 4899.955f, 219.298f, 99.288f, 4.211f },
    // Third wave done
    { 4884.639f, 190.613f, 99.299f, 4.211f },
    // Before Arcurion
    { 4864.293f, 159.244f, 97.531f, 3.909f },
    // Arcurion died
    { 4786.814f, 77.9160f, 70.864f, 3.685f },
    // Frost bridge destroyed
    { 4755.854f, 56.5989f, 66.641f, 3.625f },
};

const Position ThrallAsiraSP[5] =
{
    // Asira begin
    { 4408.250f, 461.342f, 36.478f, 3.253f },
    // First ambush
    { 4326.622f, 404.305f, -8.083f, 1.283f },
    // Second ambush
    { 4329.117f, 489.691f, -9.057f, 1.978f },
    // Third ambush
    { 4319.076f, 537.778f, -8.623f, 1.743f },
    // Fourth ambush
    { 4308.313f, 560.020f, -8.027f, 2.788f },
};

const CreaturetEntrySpawn AsiraIntroAmbushSP[19] =
{
    // First ambush
    { 55107, { 4297.257f, 382.840f, -8.000f, 0.524f } },
    { 55111, { 4294.055f, 387.486f, -8.000f, 0.419f } },
    { 55112, { 4291.359f, 391.247f, -8.000f, 0.332f } },
    { 55109, { 4289.380f, 395.714f, -8.000f, 0.524f } },
    // Second ambush
    { 55107, { 4287.679f, 460.427f, -6.473f, 0.262f } },
    { 55109, { 4287.393f, 463.434f, -6.484f, 0.175f } },
    { 55111, { 4287.066f, 467.635f, -6.545f, 0.052f } },
    { 55112, { 4285.805f, 471.662f, -6.531f, 6.231f } },
    { 55112, { 4285.378f, 475.589f, -6.572f, 6.126f } },
    // Third ambush
    { 55109, { 4341.681f, 563.701f, -1.692f, 4.171f } },
    { 55109, { 4337.726f, 562.721f, -3.442f, 4.159f } },
    { 55112, { 4339.959f, 565.941f, -1.744f, 4.101f } },
    { 55112, { 4335.521f, 564.185f, -3.607f, 4.238f } },
    { 55111, { 4336.759f, 566.860f, -2.367f, 4.182f } },
    // Fourth ambush
    { 55107, { 4233.720f, 540.837f, 13.332f, 0.401f } },
    { 55107, { 4234.576f, 538.045f, 12.490f, 0.659f } },
    { 55109, { 4235.142f, 536.875f, 12.234f, 0.541f } },
    { 55111, { 4233.826f, 539.615f, 12.953f, 0.471f } },
    { 55112, { 4234.313f, 538.622f, 12.642f, 0.401f } },
};

const Position AsiraDrakeSP = { 4114.684f, 563.273f, 66.267f, 5.707f };

const Position AsiraSP = { 4222.207f, 562.271f, 13.763f, 6.231f };

const Position DrakeSP[5]=
{
    { 4139.312f, 589.813f, 62.383f, 5.345f },
    { 4106.705f, 535.693f, 60.033f, 5.995f },
    { 4132.154f, 582.903f, 62.802f, 5.654f },
    { 4123.522f, 571.962f, 62.196f, 5.862f },
    { 4109.733f, 548.523f, 60.692f, 6.157f },
};

const Position BloodSP[26] =
{
    //  Blood casters
    { 4029.290f, 240.644f, 39.134f, 0.995f },
    { 4013.297f, 227.102f, 28.847f, 0.995f },
    { 4023.371f, 232.424f, 28.906f, 0.995f },
    { 4000.179f, 233.675f, 24.112f, 0.995f },
    { 4042.080f, 253.047f, 47.417f, 0.995f },
    { 4003.345f, 229.859f, 28.813f, 0.995f },
    { 4044.298f, 243.096f, 27.307f, 0.995f },
    { 3989.995f, 272.835f, 19.889f, 0.995f },
    { 4032.229f, 290.075f, 24.056f, 0.995f },
    { 4030.858f, 287.745f, 37.951f, 0.995f },
    { 4014.271f, 291.825f, 29.601f, 0.995f },
    { 3996.252f, 244.578f, 22.878f, 0.995f },
    { 3999.465f, 285.304f, 23.684f, 0.995f },
    { 4044.568f, 271.130f, 47.056f, 0.995f },
    //  Blood targets
    { 3912.801f, 268.007f, 7.94800f, 0.00f },
    { 3915.597f, 278.634f, 7.51400f, 0.00f },
    { 3910.293f, 299.241f, 4.20700f, 0.00f },
    { 3885.166f, 267.241f, 0.05400f, 0.00f },
    { 3889.371f, 298.321f, -3.8670f, 0.00f },
    { 3861.896f, 268.543f, -7.9560f, 0.00f },
    { 3873.692f, 297.865f, -10.339f, 0.00f },
    { 3812.898f, 268.458f, -35.850f, 0.00f },
    { 3831.499f, 298.471f, -26.900f, 0.00f },
    { 3809.897f, 303.245f, -40.419f, 0.00f },
    { 3832.609f, 270.839f, -20.076f, 0.00f },
    { 3849.099f, 296.434f, -19.438f, 0.00f },
};

const Position ThrallArchbishopSP[5] =
{
    { 3943.188f, 288.462f, 13.49800f, 2.880f },
    { 3912.179f, 280.399f, 6.390000f, 2.880f },
    { 3819.253f, 284.401f, -34.9400f, 2.880f },
    { 3753.151f, 291.415f, -72.2360f, 2.880f },
    { 3563.010f, 274.590f, -115.882f, 3.316f },
};

const CreaturetEntrySpawn ArchbishopIntroAmbushSP[9] =
{
    // First ambush
    { 54632, { 3906.705f, 252.469f, 8.29800f, 1.379f } },
    { 54633, { 3901.363f, 251.453f, 6.67600f, 1.379f } },
    { 54686, { 3908.728f, 246.759f, 10.2870f, 1.379f } },
    // Second ambush
    { 54632, { 3813.517f, 324.781f, -32.365f, 5.463f } },
    { 54633, { 3808.175f, 323.766f, -36.163f, 5.550f } },
    { 54686, { 3815.539f, 319.071f, -33.622f, 5.515f } },
    // Third ambush
    { 54632, { 3727.031f, 266.564f, -92.366f, 0.733f } },
    { 54633, { 3721.689f, 265.549f, -97.217f, 0.646f } },
    { 54686, { 3729.054f, 260.854f, -87.179f, 0.471f } },
};

const Position HazeSP[3]=
{
    { 3904.888f, 250.943f, 8.09600f, 1.082f },
    { 3814.132f, 322.767f, -32.833f, 0.000f },
    { 3729.343f, 264.743f, -89.103f, 0.541f },
};

const Position HolyShieldSP = { 3659.220f, 284.922f, -120.084f, 0.000f };

const Position ArcurionSP = { 4764.042f, 61.795f, 66.450f, 0.995f };

class instance_hour_of_twilight : public InstanceMapScript
{
    public:
        instance_hour_of_twilight() : InstanceMapScript(HoTScriptName, 940) { }

    private:
        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
            }

            enum
            {
                EVENT_CHECK_PLAYERS_ARCRION_EVENT       = 1,
                EVENT_SUMMON_ARCURION_MINIONS_WAVE_2    = 2,
                EVENT_SPAWN_THRALL_ARCURION             = 3,
                EVENT_CHECK_PLAYERS_ASIRA_EVENT         = 4,
                EVENT_CHECK_PLAYERS_ARCHBIHSOP_EVENT    = 5,

                ID_ARCURION_EVENT                       = 0,
                ID_ASIRA_EVENT                          = 1,
                ID_ARCHBISHOP_EVENT                     = 2,
                TYPE_MAX_DATA                           = 3,
            };

            EventMap events;
            ObjectGuid thrallGUID;
            ObjectGuid arcurionGUID;
            ObjectGuid frozenServitorStalkerGUID[5];
            ObjectGuid glowingEyesStalkerGUID;
            ObjectGuid arcurionFrostWallGUID;
            ObjectGuid asiraGUID;
            ObjectGuid asiraDrakeGUID;
            ObjectGuid facelessGUID[9];
            ObjectGuid hazeGUID[3];
            ObjectGuid archbishopGUID;
            ObjectGuid holyShieldGUID;
            uint8 activeBossMinionsCount;
            uint8 storableData[TYPE_MAX_DATA];
            uint8 minionState;
            GuidList arcurionTrashGUID;
            GuidList asiraTrashGUID;

            void Initialize()
            {
                activeBossMinionsCount = 0;
                minionState = NOT_STARTED;
                storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_NOT_STARTED;
                storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_NOT_STARTED;
                storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_NOT_STARTED;
            }

            void InitializeAfterLoad()
            {
                if (storableData[ID_ARCURION_EVENT] != ARCURION_EVENT_DONE)
                {
                    ReloadArcurionEvent(true);

                    if (GetBossState(TYPE_ARCURION) != DONE)
                    {
                        for (uint8 i = 0; i < 5; ++i)
                            if (Creature* stalker = instance->SummonCreature(FrozenServitorStalkerSP[i].entry, FrozenServitorStalkerSP[i].pos))
                                frozenServitorStalkerGUID[i] = stalker->GetGUID();

                        if (Creature* arcurion = instance->SummonCreature(54590, ArcurionSP))
                            arcurionGUID = arcurion->GetGUID();
                    }
                }
                else if (storableData[ID_ASIRA_EVENT] != ASIRA_EVENT_DONE)
                    ReloadAsiraEvent();
                else if (storableData[ID_ARCHBISHOP_EVENT] != ARCHBISHOP_EVENT_DONE)
                    InitArchbishopEvent();

                if (Creature* stalker = instance->SummonCreature(54522, GlowingEyesStalkerSPIntro))
                    glowingEyesStalkerGUID = stalker->GetGUID();
            }

            void ReloadArcurionEvent(bool initialize = false)
            {
                if (storableData[ID_ARCURION_EVENT] != ARCURION_EVENT_DONE)
                { 
                    for (auto itr = arcurionTrashGUID.begin(); itr != arcurionTrashGUID.end(); ++itr)
                        if (Creature* creature = instance->GetCreature(*itr))
                            creature->DespawnOrUnsummon();

                    arcurionTrashGUID.clear();
                    activeBossMinionsCount = 0;
                    minionState = NOT_STARTED;
                    events.CancelEvent(EVENT_SUMMON_ARCURION_MINIONS_WAVE_2);

                    switch (storableData[ID_ARCURION_EVENT])
                    {
                        case ARCURION_EVENT_INTRO:
                            storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_NOT_STARTED;
                        case ARCURION_EVENT_NOT_STARTED:
                            {
                                DespawnCreature(thrallGUID);

                                if (Creature* thrall = instance->SummonCreature(54548, ThrallIntroSP[0]))
                                    thrallGUID = thrall->GetGUID();
                            }
                            break;
                        case ARCURION_EVENT_WAVE_1_SUMMONED:
                            ReloadThrall(54548, 1, ThrallIntroSP);
                            SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_1_SUMMONED);
                            break;
                        case ARCURION_EVENT_WAVE_2_SUMMONED:
                            storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_WAVE_1_DONE;
                        case ARCURION_EVENT_WAVE_1_DONE:
                            ReloadThrall(54548, 2, ThrallIntroSP);
                            break;
                        case ARCURION_EVENT_WAVE_3_SUMMONED:
                            storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_WAVE_2_DONE;
                        case ARCURION_EVENT_WAVE_2_DONE:
                            ReloadThrall(54548, 3, ThrallIntroSP);
                            break;
                        case ARCURION_EVENT_WAVE_3_DONE:
                            ReloadThrall(54548, 4, ThrallIntroSP);
                            break;
                        case ARCURION_EVENT_ARCURION:
                            storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_ROAD_TO_ARCURION;
                        case ARCURION_EVENT_ROAD_TO_ARCURION:
                            {
                                DespawnCreatureOnFail(arcurionGUID);

                                if (Creature* arcurion = instance->SummonCreature(54590, ArcurionSP))
                                    arcurionGUID = arcurion->GetGUID();

                                DespawnCreatureOnFail(thrallGUID);
                                events.CancelEvent(EVENT_SPAWN_THRALL_ARCURION);
                                events.ScheduleEvent(EVENT_SPAWN_THRALL_ARCURION, initialize ? 0 : 5000);
                            }
                            break;
                        case ARCURION_EVENT_ARCURION_TO_ASIRA:
                            storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_ARCURION_FALL;
                        case ARCURION_EVENT_ARCURION_FALL:
                            {
                                DespawnCreature(thrallGUID);

                                if (Creature* thrall = instance->SummonCreature(55779, ThrallIntroSP[6]))
                                    thrallGUID = thrall->GetGUID();
                            }
                            break;
                        case ARCURION_EVENT_FROST_WALL_DESTROYED:
                            ReloadThrall(55779, 7, ThrallIntroSP);
                            break;
                    }
                }
            }

            void ReloadAsiraEvent()
            {
                if (storableData[ID_ASIRA_EVENT] != ASIRA_EVENT_DONE)
                { 
                    for (auto itr = asiraTrashGUID.begin(); itr != asiraTrashGUID.end(); ++itr)
                        if (Creature* creature = instance->GetCreature(*itr))
                            creature->DespawnOrUnsummon();

                    asiraTrashGUID.clear();

                    switch (storableData[ID_ASIRA_EVENT])
                    {
                        case ASIRA_EVENT_START:
                        case ASIRA_EVENT_AMBUSH_1_SUMMONED:
                            storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_NOT_STARTED;
                        case ASIRA_EVENT_NOT_STARTED:
                            {
                                DespawnCreature(thrallGUID);

                                if (Creature* thrall = instance->SummonCreature(54972, ThrallAsiraSP[0]))
                                    thrallGUID = thrall->GetGUID();
                            }
                            break;
                        case ASIRA_EVENT_AMBUSH_2_SUMMONED:
                            storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_AMBUSH_1_DONE;
                        case ASIRA_EVENT_AMBUSH_1_DONE:
                            ReloadThrall(54972, 1, ThrallAsiraSP);
                            break;
                        case ASIRA_EVENT_AMBUSH_3_SUMMONED:
                            storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_AMBUSH_2_DONE;
                        case ASIRA_EVENT_AMBUSH_2_DONE:
                            ReloadThrall(54972, 2, ThrallAsiraSP);
                            break;
                        case ASIRA_EVENT_AMBUSH_4_SUMMONED:
                            storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_AMBUSH_3_DONE;
                        case ASIRA_EVENT_AMBUSH_3_DONE:
                            ReloadThrall(54972, 3, ThrallAsiraSP);
                            break;
                        case ASIRA_EVENT_ASIRA:
                            storableData[ID_ASIRA_EVENT] = ASIRA_EVENT_AMBUSH_4_DONE;
                        case ASIRA_EVENT_AMBUSH_4_DONE:
                            DespawnCreatureOnFail(asiraGUID);
                            ReloadThrall(54972, 4, ThrallAsiraSP);
                            DespawnCreature(asiraDrakeGUID);
                            break;
                    }
                }
            }

            void InitArchbishopEvent()
            {
                ReloadArchbishopEvent(true);

                for (uint8 i = 0; i < 14; ++i)
                    if (Creature* blood = instance->SummonCreature(54644, BloodSP[i]))
                        if (blood->IsAIEnabled())
                            blood->AI()->SetData(TYPE_SUMMONED_TRASH_ID, BLOOD_TYPE_SPAWNER);

                for (uint8 i = 14; i < 26; ++i)
                    if (Creature* blood = instance->SummonCreature(54644, BloodSP[i]))
                        if (blood->IsAIEnabled())
                            blood->AI()->SetData(TYPE_SUMMONED_TRASH_ID, BLOOD_TYPE_TARGET);

                if (Creature* shield = instance->SummonCreature(54955, HolyShieldSP))
                    holyShieldGUID = shield->GetGUID();

                if (storableData[ID_ARCHBISHOP_EVENT] < ARCHBISHOP_EVENT_AMBUSH_1_DONE)
                {
                    for (uint8 i = 0; i < 9; ++i)
                        if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                            facelessGUID[i] = faceless->GetGUID();

                    for (uint8 i = 0; i < 3; ++i)
                        if (Creature* haze = instance->SummonCreature(54628, HazeSP[i]))
                            hazeGUID[i] = haze->GetGUID();
                }
                else if (storableData[ID_ARCHBISHOP_EVENT] < ARCHBISHOP_EVENT_AMBUSH_2_DONE)
                {
                    for (uint8 i = 3; i < 9; ++i)
                        if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                            facelessGUID[i] = faceless->GetGUID();

                    for (uint8 i = 1; i < 3; ++i)
                        if (Creature* haze = instance->SummonCreature(54628, HazeSP[i]))
                            hazeGUID[i] = haze->GetGUID();
                }
                else if (storableData[ID_ARCHBISHOP_EVENT] < ARCHBISHOP_EVENT_AMBUSH_3_DONE)
                {
                    for (uint8 i = 6; i < 9; ++i)
                        if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                            facelessGUID[i] = faceless->GetGUID();

                    if (Creature* haze = instance->SummonCreature(54628, HazeSP[2]))
                        hazeGUID[2] = haze->GetGUID();
                }
                else if (storableData[ID_ARCHBISHOP_EVENT] > ARCHBISHOP_EVENT_AMBUSH_3_DONE)
                    if (Creature* shield = instance->GetCreature(holyShieldGUID))
                        shield->AddAura(102629, shield);
            }

            void ReloadArchbishopEvent(bool initialLoad = false)
            {
                if (storableData[ID_ARCHBISHOP_EVENT] != ARCHBISHOP_EVENT_DONE)
                {
                    switch (storableData[ID_ARCHBISHOP_EVENT])
                    {
                        case ARCHBISHOP_EVENT_AMBUSH_1:
                            {
                                if (!initialLoad)
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                    {
                                        DespawnCreature(facelessGUID[i]);

                                        if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                                            facelessGUID[i] = faceless->GetGUID();
                                    }

                                    DespawnCreature(hazeGUID[0]);

                                    if (Creature* haze = instance->SummonCreature(54628, HazeSP[0]))
                                        hazeGUID[0] = haze->GetGUID();
                                }
                            }
                        case ARCHBISHOP_EVENT_START:
                            storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_NOT_STARTED;
                        case ARCHBISHOP_EVENT_NOT_STARTED:
                            {
                                DespawnCreatureOnFail(thrallGUID);

                                if (Creature* thrall = instance->SummonCreature(54634, ThrallArchbishopSP[0]))
                                    thrallGUID = thrall->GetGUID();
                            }
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_2:
                            {
                                storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_AMBUSH_1_DONE;

                                if (!initialLoad)
                                {
                                    for (uint8 i = 3; i < 6; ++i)
                                    {
                                        DespawnCreature(facelessGUID[i]);

                                        if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                                            facelessGUID[i] = faceless->GetGUID();
                                    }

                                    DespawnCreature(hazeGUID[1]);

                                    if (Creature* haze = instance->SummonCreature(54628, HazeSP[1]))
                                        hazeGUID[1] = haze->GetGUID();
                                }
                            }
                        case ARCHBISHOP_EVENT_AMBUSH_1_DONE:
                            DespawnCreatureOnFail(thrallGUID);
                            ReloadThrall(54634, 1, ThrallArchbishopSP);
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_3:
                        {
                            storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_AMBUSH_2_DONE;

                            if (!initialLoad)
                            {
                                for (uint8 i = 6; i < 9; ++i)
                                {
                                    DespawnCreature(facelessGUID[i]);

                                    if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                                        facelessGUID[i] = faceless->GetGUID();
                                }

                                DespawnCreature(hazeGUID[2]);

                                if (Creature* haze = instance->SummonCreature(54628, HazeSP[2]))
                                    hazeGUID[2] = haze->GetGUID();
                            }
                        }
                        case ARCHBISHOP_EVENT_AMBUSH_2_DONE:
                            DespawnCreatureOnFail(thrallGUID);
                            ReloadThrall(54634, 2, ThrallArchbishopSP);
                            break;
                        case ARCHBISHOP_EVENT_AMBUSH_3_DONE:
                            DespawnCreatureOnFail(thrallGUID);
                            ReloadThrall(54634, 3, ThrallArchbishopSP);
                            break;
                        case ARCHBISHOP_EVENT_ARCHBISHOP:
                            storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_INTRO_DONE;
                        case ARCHBISHOP_EVENT_INTRO_DONE:
                            DespawnCreature(thrallGUID);
                            ReloadThrall(54971, 4, ThrallArchbishopSP);
                            break;
                    }
                }
            }

            void DespawnCreatureOnFail(ObjectGuid guid)
            {
                if (Creature* creature = instance->GetCreature(guid))
                {
                    if (creature->IsAIEnabled())
                        creature->AI()->DoAction(ACTION_ENCOUNTER_FAIL);

                    creature->DespawnOrUnsummon();
                }
            }

            void ReloadThrall(uint32 thrallEntry, uint8 spawnPointId, const Position* spawnPos)
            {
                DespawnCreature(thrallGUID);

                if (Creature* thrall = instance->SummonCreature(thrallEntry, spawnPos[spawnPointId]))
                {
                    thrallGUID = thrall->GetGUID();

                    if (thrall->IsAIEnabled())
                        thrall->AI()->DoAction(ACTION_THRALL_RELOAD);
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_ARCURION_EVENT:
                        {
                            switch (data)
                            {
                                case ARCURION_EVENT_INTRO:
                                case ARCURION_EVENT_WAVE_1_DONE:
                                case ARCURION_EVENT_WAVE_2_DONE:
                                case ARCURION_EVENT_WAVE_3_DONE:
                                case ARCURION_EVENT_ARCURION:
                                    {
                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                            if (thrall->IsAIEnabled())
                                                thrall->AI()->SetData(TYPE_ARCURION_EVENT, data);
                                    }
                                    break;
                                case ARCURION_EVENT_WAVE_1_SUMMONED:
                                    {
                                        for (uint8 i = 0; i < 2; ++i)
                                            if (Creature* stalker = instance->GetCreature(frozenServitorStalkerGUID[i]))
                                                stalker->CastSpell(stalker, 103595, false);

                                        for (uint8 i = 0; i < 2; ++i)
                                        {
                                            if (Creature* elemental = instance->SummonCreature(FrozenElementalSP[i].entry, FrozenElementalSP[i].pos))
                                            {
                                                if (elemental->IsAIEnabled())
                                                    elemental->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 1);

                                                arcurionTrashGUID.push_back(elemental->GetGUID());
                                            }
                                        }

                                        minionState = NOT_STARTED;
                                        activeBossMinionsCount = 2;
                                    }
                                    break;
                                case ARCURION_EVENT_WAVE_2_SUMMONED:
                                    {
                                        static const uint32 spellEntry[3] =
                                        {
                                            102059,
                                            103589,
                                            103590,
                                        };

                                        if (Creature* stalker = instance->GetCreature(glowingEyesStalkerGUID))
                                            for (uint8 i = 2; i < 5; ++i)
                                                if (Creature* frozensSalker = instance->GetCreature(frozenServitorStalkerGUID[i]))
                                                    stalker->CastSpell(frozensSalker, spellEntry[i - 2], false);

                                        events.ScheduleEvent(EVENT_SUMMON_ARCURION_MINIONS_WAVE_2, 1000);
                                    }
                                    break;
                                case ARCURION_EVENT_WAVE_3_SUMMONED:
                                    {
                                        if (Creature* elemental = instance->SummonCreature(FrozenElementalSP[5].entry, FrozenElementalSP[5].pos))
                                        {
                                            if (elemental->IsAIEnabled())
                                                elemental->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 3);

                                            arcurionTrashGUID.push_back(elemental->GetGUID());

                                            for (uint8 i = 6; i < 12; ++i)
                                            {
                                                if (Creature* elementalFollower = instance->SummonCreature(FrozenElementalSP[i].entry, FrozenElementalSP[i].pos))
                                                {
                                                    elementalFollower->GetMotionMaster()->MoveFollow(elemental, PET_FOLLOW_DIST, (M_PI / 3) * i);
                                                    arcurionTrashGUID.push_back(elementalFollower->GetGUID());
                                                }
                                            }
                                        }

                                        minionState = NOT_STARTED;
                                        activeBossMinionsCount = 6;
                                    }
                                    break;
                                case ARCURION_EVENT_ROAD_TO_ARCURION:
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_ARCRION_EVENT);
                                    break;
                                case ARCURION_EVENT_ENGAGE_THRALL:
                                    {
                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                        {
                                            for (auto itr = arcurionTrashGUID.begin(); itr != arcurionTrashGUID.end(); ++itr)
                                            {
                                                if (Creature* minion = instance->GetCreature(*itr))
                                                {
                                                    if (minion->IsAlive())
                                                    {
                                                        thrall->CombatStart(minion, true);
                                                        minion->AddThreat(thrall, 0.0f);
                                                        thrall->AddThreat(minion, 0.0f);
                                                        minion->SetInCombatWithZone();
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    return;
                                case ARCURION_EVENT_INITIALIZE:
                                    events.RescheduleEvent(EVENT_CHECK_PLAYERS_ARCRION_EVENT, 1000);
                                    return;
                                case ARCURION_EVENT_FAIL:
                                    storableData[ID_ARCURION_EVENT] = ARCURION_EVENT_ROAD_TO_ARCURION;
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_ARCRION_EVENT);
                                    ReloadArcurionEvent();
                                    return;
                                case ARCURION_EVENT_FROST_WALL_DESTROYED:
                                    events.Reset();
                                    HandleGameObject(arcurionFrostWallGUID, true);
                                    break;
                            }

                            storableData[ID_ARCURION_EVENT] = data;
                            SaveToDB();
                        }
                        break;
                    case TYPE_ARCURION_MINION:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    minionState = data;
                                    break;
                                case DONE:
                                    {
                                        --activeBossMinionsCount;

                                        if (!activeBossMinionsCount)
                                        {
                                            switch (storableData[ID_ARCURION_EVENT])
                                            {
                                                case ARCURION_EVENT_WAVE_1_SUMMONED:
                                                    SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_1_DONE);
                                                    break;
                                                case ARCURION_EVENT_WAVE_2_SUMMONED:
                                                    SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_2_DONE);
                                                    break;
                                                case ARCURION_EVENT_WAVE_3_SUMMONED:
                                                    SetData(TYPE_ARCURION_EVENT, ARCURION_EVENT_WAVE_3_DONE);
                                                    break;
                                            }
                                        }
                                    }
                                    break;
                            }
                        }
                        break;
                    case TYPE_ASIRA_EVENT:
                        {
                            switch (data)
                            {
                                case ASIRA_EVENT_START:
                                case ASIRA_EVENT_AMBUSH_1_DONE:
                                case ASIRA_EVENT_AMBUSH_2_DONE:
                                case ASIRA_EVENT_AMBUSH_3_DONE:
                                case ASIRA_EVENT_AMBUSH_4_DONE:
                                case ASIRA_EVENT_ASIRA:
                                    {
                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                            if (thrall->IsAIEnabled())
                                                thrall->AI()->SetData(TYPE_ASIRA_EVENT, data);
                                    }
                                    break;
                                case ASIRA_EVENT_INITIALIZE:
                                    events.ScheduleEvent(EVENT_CHECK_PLAYERS_ASIRA_EVENT, 1000);
                                    return;
                                case ASIRA_EVENT_AMBUSH_1_SUMMONED:
                                    {
                                        activeBossMinionsCount = 4;

                                        for (uint8 i = 0; i < 4; ++i)
                                        {
                                            if (Creature* minion = instance->SummonCreature(AsiraIntroAmbushSP[i].entry, AsiraIntroAmbushSP[i].pos))
                                            {
                                                if (minion->IsAIEnabled())
                                                    minion->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 1);

                                                asiraTrashGUID.push_back(minion->GetGUID());
                                            }
                                        }
                                    }
                                    break;
                                case ASIRA_EVENT_AMBUSH_2_SUMMONED:
                                    {
                                        activeBossMinionsCount = 5;

                                        for (uint8 i = 4; i < 9; ++i)
                                        {
                                            if (Creature* minion = instance->SummonCreature(AsiraIntroAmbushSP[i].entry, AsiraIntroAmbushSP[i].pos))
                                            {
                                                if (minion->IsAIEnabled())
                                                    minion->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 2);

                                                asiraTrashGUID.push_back(minion->GetGUID());
                                            }
                                        }
                                    }
                                    break;
                                case ASIRA_EVENT_AMBUSH_3_SUMMONED:
                                    {
                                        activeBossMinionsCount = 5;

                                        for (uint8 i = 9; i < 14; ++i)
                                        {
                                            if (Creature* minion = instance->SummonCreature(AsiraIntroAmbushSP[i].entry, AsiraIntroAmbushSP[i].pos))
                                            {
                                                if (minion->IsAIEnabled())
                                                    minion->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 3);

                                                asiraTrashGUID.push_back(minion->GetGUID());
                                            }
                                        }
                                    }
                                    break;
                                case ASIRA_EVENT_AMBUSH_4_SUMMONED:
                                    {
                                        activeBossMinionsCount = 5;

                                        for (uint8 i = 14; i < 19; ++i)
                                        {
                                            if (Creature* minion = instance->SummonCreature(AsiraIntroAmbushSP[i].entry, AsiraIntroAmbushSP[i].pos))
                                            {
                                                if (minion->IsAIEnabled())
                                                    minion->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 4);

                                                asiraTrashGUID.push_back(minion->GetGUID());
                                            }
                                        }
                                    }
                                    break;
                                case ASIRA_EVENT_DRAKE_FLY:
                                    {
                                        if (Creature* drake = instance->SummonCreature(55415, AsiraDrakeSP))
                                        {
                                            asiraDrakeGUID = drake->GetGUID();

                                            if (drake->IsAIEnabled())
                                                drake->AI()->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_FLY);
                                        }
                                    }
                                    return;
                                case ASIRA_EVENT_DRAKE_NEAR_ASIRA:
                                    {
                                        if (Creature* asira = instance->SummonCreature(54968, AsiraSP))
                                        {
                                            asiraGUID = asira->GetGUID();

                                            if (asira->IsAIEnabled())
                                                asira->AI()->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_NEAR_ASIRA);
                                        }

                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                            if (thrall->IsAIEnabled())
                                                thrall->AI()->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DRAKE_NEAR_ASIRA);
                                    }
                                    return;
                                case ASIRA_EVENT_FAIL:
                                    ReloadAsiraEvent();
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_ASIRA_EVENT);
                                    return;
                                case ASIRA_EVENT_DONE:
                                    {
                                        events.CancelEvent(EVENT_CHECK_PLAYERS_ASIRA_EVENT);

                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                        {
                                            if (thrall->IsAIEnabled())
                                                thrall->AI()->SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_DONE);

                                            thrallGUID.Clear();
                                        }

                                        InitArchbishopEvent();
                                    }
                                    break;
                                case ASIRA_EVENT_SUMMON_DRAKES:
                                    {
                                        for (uint8 i = 0; i < 5; ++i)
                                            if (Creature* drake = instance->SummonCreature(55549, DrakeSP[i]))
                                                if (drake->IsAIEnabled())
                                                    drake->AI()->SetData(TYPE_SUMMONED_TRASH_ID, i);
                                    }
                                    return;
                            }

                            storableData[ID_ASIRA_EVENT] = data;
                            SaveToDB();
                        }
                        break;
                    case TYPE_ASIRA_MINION:
                        {
                            if (data == DONE)
                            {
                                --activeBossMinionsCount;

                                if (!activeBossMinionsCount)
                                {
                                    switch (storableData[ID_ASIRA_EVENT])
                                    {
                                        case ASIRA_EVENT_AMBUSH_1_SUMMONED:
                                            SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_1_DONE);
                                            break;
                                        case ASIRA_EVENT_AMBUSH_2_SUMMONED:
                                            SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_2_DONE);
                                            break;
                                        case ASIRA_EVENT_AMBUSH_3_SUMMONED:
                                            SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_3_DONE);
                                            break;
                                        case ASIRA_EVENT_AMBUSH_4_SUMMONED:
                                            SetData(TYPE_ASIRA_EVENT, ASIRA_EVENT_AMBUSH_4_DONE);
                                            break;
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_ARCHBISHOP_EVENT:
                        {
                            switch (data)
                            {
                                case ARCHBISHOP_EVENT_AMBUSH_3_DONE:
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_ARCHBIHSOP_EVENT);
                                case ARCHBISHOP_EVENT_START:
                                case ARCHBISHOP_EVENT_AMBUSH_1_DONE:
                                case ARCHBISHOP_EVENT_AMBUSH_2_DONE:
                                case ARCHBISHOP_EVENT_DONE:
                                    {
                                        if (Creature* thrall = instance->GetCreature(thrallGUID))
                                            if (thrall->IsAIEnabled())
                                                thrall->AI()->SetData(TYPE_ARCHBISHOP_EVENT, data);
                                    }
                                    break;
                                case ARCHBISHOP_EVENT_INITIALIZE:
                                    events.ScheduleEvent(EVENT_CHECK_PLAYERS_ARCHBIHSOP_EVENT, 0);
                                    return;
                                case ARCHBISHOP_EVENT_AMBUSH_1:
                                    {
                                        activeBossMinionsCount = 3;

                                        for (uint8 i = 0; i < 3; ++i)
                                            if (Creature* faceless = instance->GetCreature(facelessGUID[i]))
                                                faceless->m_Events.AddEvent(new DelayEventDoAction(faceless, ACTION_FACELESS_AMBUSH), faceless->m_Events.CalculateTime(2500));

                                        if (Creature* haze = instance->GetCreature(hazeGUID[0]))
                                            if (haze->IsAIEnabled())
                                                haze->AI()->DoAction(ACTION_FACELESS_AMBUSH);
                                    }
                                    break;
                                case ARCHBISHOP_EVENT_AMBUSH_2:
                                    {
                                        activeBossMinionsCount = 3;

                                        for (uint8 i = 3; i < 6; ++i)
                                            if (Creature* faceless = instance->GetCreature(facelessGUID[i]))
                                                faceless->m_Events.AddEvent(new DelayEventDoAction(faceless, ACTION_FACELESS_AMBUSH), faceless->m_Events.CalculateTime(2500));

                                        if (Creature* haze = instance->GetCreature(hazeGUID[1]))
                                            if (haze->IsAIEnabled())
                                                haze->AI()->DoAction(ACTION_FACELESS_AMBUSH);
                                    }
                                    break;
                                case ARCHBISHOP_EVENT_AMBUSH_3:
                                    {
                                        activeBossMinionsCount = 3;

                                        for (uint8 i = 6; i < 9; ++i)
                                            if (Creature* faceless = instance->GetCreature(facelessGUID[i]))
                                                faceless->m_Events.AddEvent(new DelayEventDoAction(faceless, ACTION_FACELESS_AMBUSH), faceless->m_Events.CalculateTime(2500));

                                        if (Creature* haze = instance->GetCreature(hazeGUID[2]))
                                            if (haze->IsAIEnabled())
                                                haze->AI()->DoAction(ACTION_FACELESS_AMBUSH);
                                    }
                                    break;
                                case ARCHBISHOP_EVENT_ARCHBISHOP:
                                    {
                                        if (Creature* archbishop = instance->GetCreature(archbishopGUID))
                                            if (archbishop->IsAIEnabled())
                                                archbishop->AI()->SetData(TYPE_ARCHBISHOP_EVENT, data);
                                    }
                                    break;
                                case ARCHBISHOP_EVENT_FAIL:
                                    {
                                        events.Reset();
                                        storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_NOT_STARTED;

                                        for (uint8 i = 0; i < 9; ++i)
                                        {
                                            DespawnCreature(facelessGUID[i]);

                                            if (Creature* faceless = instance->SummonCreature(ArchbishopIntroAmbushSP[i].entry, ArchbishopIntroAmbushSP[i].pos))
                                                facelessGUID[i] = faceless->GetGUID();
                                        }

                                        for (uint8 i = 0; i < 3; ++i)
                                        {
                                            DespawnCreature(hazeGUID[i]);

                                            if (Creature* haze = instance->SummonCreature(54628, HazeSP[i]))
                                                hazeGUID[i] = haze->GetGUID();
                                        }

                                        ReloadArchbishopEvent(true);
                                    }
                                    break;
                            }

                            storableData[ID_ARCHBISHOP_EVENT] = data;
                            SaveToDB();
                        }
                        break;
                    case TYPE_ARCHBISHOP_FACELESS:
                        {
                            if (data == DONE)
                            {
                                --activeBossMinionsCount;

                                if (!activeBossMinionsCount)
                                {
                                    switch (storableData[ID_ARCHBISHOP_EVENT])
                                    {
                                        case ARCHBISHOP_EVENT_AMBUSH_1:
                                            SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_1_DONE);
                                            break;
                                        case ARCHBISHOP_EVENT_AMBUSH_2:
                                            SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_2_DONE);
                                            break;
                                        case ARCHBISHOP_EVENT_AMBUSH_3:
                                            SetData(TYPE_ARCHBISHOP_EVENT, ARCHBISHOP_EVENT_AMBUSH_3_DONE);
                                            break;
                                    }
                                }
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ARCURION_EVENT: return storableData[ID_ARCURION_EVENT];
                    case TYPE_ASIRA_EVENT: return storableData[ID_ASIRA_EVENT];
                    case TYPE_ARCHBISHOP_EVENT: return storableData[ID_ARCHBISHOP_EVENT];
                }

                return 0;
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                if (type == TYPE_ARCURION_MINION_ATTACKER)
                {
                    if (Unit* troublemaker = instance->GetCreature(data))
                    {
                        for (auto itr = arcurionTrashGUID.begin(); itr != arcurionTrashGUID.end(); ++itr)
                        {
                            if (Creature* minion = instance->GetCreature(*itr))
                            {
                                if (minion->IsAlive() && !minion->IsInCombat())
                                {
                                    minion->CombatStart(troublemaker, true);
                                    minion->AddThreat(troublemaker, 0.0f);
                                    troublemaker->AddThreat(minion, 0.0f);
                                    minion->SetInCombatWithZone();
                                }
                            }
                        }
                    }
                }
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ARCURION: return arcurionGUID;
                    case TYPE_THRALL: return thrallGUID;
                    case TYPE_ASIRA_DRAKE: return asiraDrakeGUID;
                    case TYPE_DARK_HAZE:
                        {
                            switch (storableData[ID_ARCHBISHOP_EVENT])
                            {
                                case ARCHBISHOP_EVENT_AMBUSH_1:
                                    return hazeGUID[0];
                                case ARCHBISHOP_EVENT_AMBUSH_2:
                                    return hazeGUID[1];
                                case ARCHBISHOP_EVENT_AMBUSH_3:
                                    return hazeGUID[2];
                            }
                        }
                        break;
                    case TYPE_ARCHBISHOP_BENEDICTUS: return archbishopGUID;
                }

                return ObjectGuid::Empty;
            }

            void OnCreatureCreate(Creature* creature)
            {
                if (creature->GetEntry() == 54938)
                    archbishopGUID = creature->GetGUID();
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 210048:
                        {
                            arcurionFrostWallGUID = go->GetGUID();
                            go->setActive(true);

                            if (storableData[ID_ARCURION_EVENT] >= ARCURION_EVENT_FROST_WALL_DESTROYED)
                                HandleGameObject(arcurionFrostWallGUID, true, go);
                        }
                        break;
                    case 210049:
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                }
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHECK_PLAYERS_ARCRION_EVENT:
                            {
                                if (Creature* arcurion = instance->GetCreature(arcurionGUID))
                                {
                                    Map::PlayerList const &players = instance->GetPlayers();

                                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                    {
                                        if (Player* player = itr->GetSource())
                                        {
                                            if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) ||
                                                !(arcurion->canCreatureAttack(player) && arcurion->IsValidAttackTarget(player)))
                                                continue;

                                            events.ScheduleEvent(EVENT_CHECK_PLAYERS_ARCRION_EVENT, 1000);
                                            return;
                                        }
                                    }
                                }

                                ReloadArcurionEvent();
                            }
                            break;
                        case EVENT_SUMMON_ARCURION_MINIONS_WAVE_2:
                            {
                                for (uint8 i = 2; i < 5; ++i)
                                {
                                    if (Creature* elemental = instance->SummonCreature(FrozenElementalSP[i].entry, FrozenElementalSP[i].pos))
                                    {
                                        if (elemental->IsAIEnabled())
                                            elemental->AI()->SetData(TYPE_SUMMONED_TRASH_ID, 2);

                                        arcurionTrashGUID.push_back(elemental->GetGUID());
                                    }
                                }

                                activeBossMinionsCount = 3;
                                minionState = NOT_STARTED;
                            }
                            break;
                        case EVENT_SPAWN_THRALL_ARCURION:
                            {
                                if (Creature* thrall = instance->SummonCreature(55779, ThrallIntroSP[5]))
                                    thrallGUID = thrall->GetGUID();
                            }
                            break;
                        case EVENT_CHECK_PLAYERS_ASIRA_EVENT:
                            {
                                Map::PlayerList const &players = instance->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) || player->IsGameMaster())
                                            continue;

                                        events.ScheduleEvent(EVENT_CHECK_PLAYERS_ASIRA_EVENT, 1000);
                                        return;
                                    }
                                }

                                ReloadAsiraEvent();
                            }
                            break;
                        case EVENT_CHECK_PLAYERS_ARCHBIHSOP_EVENT:
                            {
                                Map::PlayerList const &players = instance->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) || player->IsGameMaster())
                                            continue;

                                        events.ScheduleEvent(EVENT_CHECK_PLAYERS_ARCHBIHSOP_EVENT, 1000);
                                        return;
                                    }
                                }

                                if (storableData[ID_ARCHBISHOP_EVENT] == ARCHBISHOP_EVENT_ARCHBISHOP)
                                {
                                    storableData[ID_ARCHBISHOP_EVENT] = ARCHBISHOP_EVENT_INTRO_DONE;

                                    if (Creature* archbishop = instance->GetCreature(archbishopGUID))
                                        if (archbishop->IsAIEnabled())
                                            archbishop->AI()->DoAction(ACTION_ENCOUNTER_FAIL);
                                }

                                ReloadArchbishopEvent();
                            }
                            break;
                    }
                }
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "H T " << GetBossSaveData();

                for (uint8 i = 0; i < TYPE_MAX_DATA; ++i)
                    saveStream << static_cast<uint32>(storableData[i]) << " ";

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

                char dataHead1, dataHead2;

                std::istringstream loadStream(str);
                loadStream >> dataHead1 >> dataHead2;

                if (dataHead1 == 'H' && dataHead2 == 'T')
                {
                    for (uint8 i = 0; i < EncounterCount; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < TYPE_MAX_DATA; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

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

void AddSC_instance_hour_of_twilight()
{
    new instance_hour_of_twilight();
}
