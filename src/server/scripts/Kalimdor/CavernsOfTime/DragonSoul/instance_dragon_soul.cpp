#include "dragon_soul.h"
#include "AchievementMgr.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "InstanceScript.h"
#include "ScriptMgr.h"

DoorData const doorData[] =
{
    {0, 0, DOOR_TYPE_ROOM, BOUNDARY_NONE},
};

struct DSCreature
{
    uint32 entry;
    Position pos;
};

const DSCreature DefendersBM[43]=
{
    // Wyrmrest Defender
    {57334, {-2305.002f, -2413.450f, 83.955f, 6.144f}},
    {57334, {-2302.771f, -2418.724f, 83.888f, 6.144f}},
    {57334, {-2309.089f, -2417.193f, 83.946f, 6.144f}},
    {57334, {-2307.030f, -2421.792f, 83.873f, 6.144f}},
    {57334, {-2291.253f, -2371.380f, 83.890f, 6.144f}},
    {57334, {-2298.405f, -2370.260f, 83.753f, 6.144f}},
    {57334, {-2304.556f, -2426.267f, 83.735f, 6.144f}},
    {57334, {-2294.144f, -2367.378f, 83.601f, 6.144f}},
    {57334, {-2310.634f, -2424.674f, 83.898f, 6.144f}},
    {57334, {-2289.733f, -2364.556f, 83.422f, 6.144f}},
    {57334, {-2297.127f, -2363.186f, 83.299f, 6.144f}},
    {57334, {-2292.670f, -2360.484f, 83.101f, 6.144f}},
    {57334, {-2311.118f, -2439.582f, 82.608f, 6.144f}},
    {57334, {-2308.887f, -2444.856f, 82.406f, 6.144f}},
    {57334, {-2315.205f, -2443.325f, 82.082f, 6.144f}},
    {57334, {-2313.146f, -2447.924f, 81.839f, 6.144f}},
    {57334, {-2310.672f, -2452.399f, 82.012f, 6.144f}},
    {57334, {-2316.660f, -2450.861f, 81.418f, 6.144f}},
    // Wyrmrest Defender
    {57348, {-2301.561f, -2414.328f, 83.968f, 6.144f}},
    {57348, {-2308.182f, -2412.924f, 83.853f, 6.144f}},
    {57348, {-2306.054f, -2417.875f, 83.872f, 6.144f}},
    {57348, {-2303.670f, -2422.486f, 83.835f, 6.144f}},
    {57348, {-2294.802f, -2370.807f, 83.806f, 6.144f}},
    {57348, {-2310.021f, -2421.113f, 84.110f, 6.144f}},
    {57348, {-2307.859f, -2425.273f, 83.738f, 6.144f}},
    {57348, {-2290.510f, -2367.970f, 83.666f, 6.144f}},
    {57348, {-2297.946f, -2366.771f, 83.551f, 6.144f}},
    {57348, {-2293.340f, -2363.931f, 83.355f, 6.144f}},
    {57348, {-2289.052f, -2361.061f, 83.185f, 6.144f}},
    {57348, {-2296.316f, -2359.668f, 83.040f, 6.144f}},
    {57348, {-2307.677f, -2440.460f, 82.691f, 6.144f}},
    {57348, {-2314.299f, -2439.056f, 82.531f, 6.144f}},
    {57348, {-2312.170f, -2444.007f, 82.177f, 6.144f}},
    {57348, {-2309.786f, -2448.618f, 82.243f, 6.144f}},
    {57348, {-2316.137f, -2447.245f, 81.683f, 6.144f}},
    {57348, {-2313.976f, -2451.405f, 81.601f, 6.144f}},
    // Wyrmrest Captain
    {57380, {-2287.240f, -2366.741f, 83.600f, 6.091f}},
    {57380, {-2305.380f, -2447.533f, 82.649f, 6.091f}},
    // Wyrmrest Protector
    {57398, {-2290.903f, -2351.738f, 82.608f, 0.000f}},
    {57398, {-2316.036f, -2458.448f, 81.498f, 0.000f}},
    // Lord Afrasastrasz
    {55476, {-2300.122f, -2420.988f, 83.905f, 6.091f}},
    // Crimson Lifebinder
    {57632, {-2297.564f, -2417.405f, 83.844f, 5.096f}},
    {57632, {-2299.445f, -2425.509f, 83.877f, 0.541f}},
};

const DSCreature DefendersAM[46]=
{
    // Wyrmrest Defender
    {57348, {-1883.167f, -2408.457f, 52.330f, 3.229f}},
    {57348, {-1883.262f, -2400.033f, 52.323f, 3.229f}},
    {57348, {-1879.750f, -2403.866f, 52.315f, 3.229f}},
    {57348, {-1879.939f, -2396.255f, 52.335f, 3.229f}},
    {57348, {-1876.410f, -2408.089f, 52.331f, 3.229f}},
    {57348, {-1876.764f, -2399.700f, 52.322f, 3.229f}},
    {57348, {-1801.740f, -2307.391f, 52.344f, 1.710f}},
    {57348, {-1782.754f, -2482.028f, 52.339f, 4.817f}},
    {57348, {-1779.352f, -2478.799f, 52.354f, 4.817f}},
    {57348, {-1770.972f, -2478.321f, 52.340f, 4.817f}},
    {57348, {-1775.144f, -2481.726f, 52.375f, 4.817f}},
    {57348, {-1778.924f, -2485.293f, 52.365f, 4.817f}},
    {57348, {-1770.502f, -2485.071f, 52.351f, 4.817f}},
    {57348, {-1793.372f, -2306.760f, 52.371f, 1.710f}},
    {57348, {-1790.028f, -2303.478f, 52.343f, 1.710f}},
    {57348, {-1797.627f, -2303.911f, 52.365f, 1.710f}},
    {57348, {-1793.915f, -2300.283f, 52.356f, 1.710f}},
    {57348, {-1802.333f, -2300.649f, 52.329f, 1.710f}},
    // Wyrmrest Defender
    {57334, {-1883.141f, -2403.908f, 52.314f, 3.229f}},
    {57334, {-1883.382f, -2396.158f, 52.337f, 3.229f}},
    {57334, {-1879.615f, -2408.411f, 52.331f, 3.229f}},
    {57334, {-1879.830f, -2399.832f, 52.323f, 3.229f}},
    {57334, {-1876.646f, -2403.731f, 52.316f, 3.229f}},
    {57334, {-1877.106f, -2396.106f, 52.335f, 3.229f}},
    {57334, {-1782.944f, -2479.196f, 52.332f, 4.817f}},
    {57334, {-1802.167f, -2304.195f, 52.337f, 1.710f}},
    {57334, {-1797.394f, -2307.012f, 52.370f, 1.710f}},
    {57334, {-1779.179f, -2481.866f, 52.361f, 4.817f}},
    {57334, {-1775.325f, -2478.623f, 52.366f, 4.817f}},
    {57334, {-1770.602f, -2481.521f, 52.347f, 4.817f}},
    {57334, {-1782.799f, -2485.472f, 52.341f, 4.817f}},
    {57334, {-1775.054f, -2485.111f, 52.370f, 4.817f}},
    {57334, {-1789.786f, -2306.307f, 52.348f, 1.710f}},
    {57334, {-1793.595f, -2303.701f, 52.364f, 1.710f}},
    {57334, {-1790.042f, -2300.030f, 52.332f, 1.710f}},
    {57334, {-1797.778f, -2300.524f, 52.358f, 1.710f}},
    // Wyrmrest Protector
    {57398, {-1808.266f, -2298.978f, 52.311f, 1.693f}},
    {57398, {-1763.311f, -2487.589f, 52.311f, 5.480f}},
    {57398, {-1763.311f, -2487.589f, 52.311f, 5.480f}},
    // Wyrmrest Captain
    {57380, {-1886.632f, -2402.198f, 52.317f, 3.281f}},
    {57380, {-1796.450f, -2295.799f, 52.358f, 1.693f}},
    {57380, {-1776.483f, -2490.073f, 52.357f, 4.765f}},
    // Crimson Lifebinder
    {57632, {-1811.970f, -2373.344f, 47.288f, 1.278f}},
    {57632, {-1790.922f, -2398.988f, 45.688f, 0.541f}},
    {57632, {-1791.004f, -2389.255f, 45.685f, 5.707f}},
    // Lord Afrasastrasz
    {55476, {-1790.444f, -2394.031f, 45.677f, 0.052f}},
};

const Position PortalSP[4]=
{
    {-1968.877f, -2487.974f, 63.671f, 0.332f},
    {-1941.608f, -2542.945f, 64.037f, 0.873f},
    {-1909.446f, -2249.814f, 58.844f, 5.585f},
    {-1971.200f, -2310.622f, 64.175f, 6.039f},
};

const DSCreature DSTeleporterSP[11] =
{
    // From Gorath to Wyrmrest Temple
    { 57328, { -1733.017f, -1810.595f, -213.360f, 4.538f } },
    // From Shuma to Wyrmrest Temple
    { 57328, { -1878.422f, -3081.372f, -169.203f, 0.454f } },
    // From Hagara to Wyrmrest Summit
    { 57379, { 13634.420f, 13612.110f, 126.6370f, 3.142f } },
    // From Summit to Wyrmrest Temple
    { 57882, { -1817.639f, -2383.533f, 343.8790f, 5.934f } },
    // From Madness to Wyrmrest Temple
    { 57882, { -12128.200f, 12181.180f, 0.318f, 5.585f } },
    // From Skyfire to Wyrmrest Temple
    { 57882, { 13496.370f, -12130.360f, 158.573f, 3.037f } },
    // From Madness to Skyfire
    { 57378, { -12132.630f, 12172.890f, 0.318f, 5.777f } },
    // From Summit to Hagara
    { 57377, { -1815.502f, -2408.234f, 343.8790f, 0.471f } },
    // From Wyrmrest to Skyfire
    { 57378, { -1761.821f, -2372.148f, 50.371f, 3.770f } },
    // From Path of the Titans to Madness
    { 57443, { -2279.859f, -2359.979f, 87.303f, 6.14f } },
    // From Summit to Madness
    { 57443, { -1732.26f, -2387.64f, 343.9373f, 3.141593f } },
};

const Position JumpPadSP[6]=
{
    {-11972.800f, 12272.760f, 1.3840f, 4.014f},
    {-12023.020f, 12228.500f, -6.069f, 1.082f},
    {-12047.930f, 12213.880f, -5.943f, 4.782f},
    {-12087.500f, 12165.710f, -2.651f, 1.082f},
    {-12099.640f, 12152.820f, -2.651f, 1.082f},
    {-12118.420f, 12084.900f, 2.3900f, 1.082f},
};

const Position HagaraSP = {13549.96f, 13613.25f, 134.3266f, 0.f};

const Position MadnessSP = {-11903.930f, 11989.140f, -113.204f, 2.164f};

const Position SpineSP = {-13855.010f, -13669.590f, 265.178f, 1.536f};

const Position DeathwingSP[2]=
{
    {-1947.670f, -1996.633f, 191.6032f, 5.165277f},
    {-1417.895f, -2194.700f, 374.8918f, 4.313854f},
};

struct DSAspectTower
{
    uint32 entry[2];
    Position pos;
};

const DSAspectTower AspectsOnTower[5]=
{
    // Thrall
    {{57946, 56667}, {-1793.587f, -2388.050f, 341.438f, 5.585f}},
    // Kalecgos
    {{57947, 56664}, {-1792.264f, -2399.795f, 341.438f, 0.855f}},
    // Ysera the Awakened
    {{57943, 56665}, {-1779.828f, -2392.604f, 341.438f, 3.211f}},
    // Nozdormu the Timeless One
    {{57945, 56666}, {-1784.790f, -2384.856f, 341.438f, 4.433f}},
    // Alexstrasza the Life-Binder
    {{57944, 56630}, {-1782.686f, -2400.441f, 341.438f, 2.147f}},
};

const DSCreature UltraxionIntro[2]=
{
    // Ultraxion Gauntlet
    {56305, {-1786.913f, -2393.549f, 380.350f, 0.000f}},
    // The Dragon Soul
    {56668, {-1786.717f, -2393.231f, 343.603f, 0.175f}},
};

const DSCreature SkyfireAspects[5]=
{
    // Thrall
    {57266, {13393.200f, -12130.710f, 153.948f, 3.054f}},
    // Kalecgos
    {56664, {13397.490f, -12125.670f, 153.862f, 3.822f}},
    // Ysera the Awakened
    {56665, {13387.690f, -12134.790f, 153.894f, 0.628f}},
    // Nozdormu the Timeless One
    {56666, {13387.670f, -12126.240f, 153.902f, 5.428f}},
    // Alexstrasza the Life-Binder
    {56630, {13397.520f, -12136.460f, 153.862f, 2.217f}},
};

const DSCreature SkyfireNearTower[2]=
{
    // Sky Captain Swayze
    {55870, {-1695.599f, -2353.720f, 339.814f, 4.695f}},
    // Ka'anu Reevs
    {55891, {-1692.078f, -2353.514f, 339.810f, 4.660f}},
};

const Position SkyfireSP = {13444.930f, -12133.320f, 151.210f, 0.f};

const uint32 PoASpellEntry[2]=
{
    109251,
    109247,
};

class instance_dragon_soul : public InstanceMapScript
{
    public:
        instance_dragon_soul() : InstanceMapScript(DSScriptName, 967) { }

        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instnace_script_impl(map);
        }

        struct instnace_script_impl : public InstanceScript
        {
            instnace_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum
            {
                ID_HAGARA_INTRO         = 0,
                ID_HAGARA_OUTRO         = 1,
                ID_HAGARA_TRASH         = 2,
                ID_ULTRAXION_INTRO      = 3,
                ID_MAX_EVENT_ENCOUNTER  = 4,
            };

            uint8 storableData[ID_MAX_EVENT_ENCOUNTER];
            std::map<uint32, ObjectGuid> guidData;
            GuidList summons;
            GuidList puddles;
            GuidList createdCreatures;
            ObjectGuid morchokGUID;
            ObjectGuid hagaraGUID;
            ObjectGuid zonozzGUID;
            ObjectGuid yorsahjGUID;
            ObjectGuid ultraxionGUID;
            ObjectGuid deathwingGUID;
            ObjectGuid blackhornGUID;
            ObjectGuid nethestraszGUID;
            ObjectGuid eiendormiGUID;
            ObjectGuid valeeraGUID;
            ObjectGuid skyfireGUID;
            ObjectGuid spineGUID;
            ObjectGuid teleporterGUID[11];
            ObjectGuid jumpPadGUID[6];
            ObjectGuid thrallGUID;
            ObjectGuid alexstraszaGUID;
            ObjectGuid yseraGUID;
            ObjectGuid kalecgosGUID;
            ObjectGuid nozdormuGUID;
            ObjectGuid ultraxionGauntletGUID;
            ObjectGuid ultraxionDragonSoulGUID;
            ObjectGuid eventDeathwingGUID;
            ObjectGuid shipHordeGUID;
            ObjectGuid shipAllianceGUID[2];
            ObjectGuid skyfireTowerCreaturesGUID[2];
            ObjectGuid lesserCacheGUID;
            ObjectGuid greaterCacheGUID;
            ObjectGuid elementiumFragmentGUID;
            ObjectGuid tyrygosaGUID;
            uint8 ultraxionOutroEvent;
            uint8 ultraxionEvent;
            uint8 blackhornEvent;
            uint8 spineEvent;
            uint8 madnessEvent;
            bool powerOfTheAspects;
            bool teleportEnable;
            bool wardenStatues[2];
            std::map<uint32, GuidSet> creaturesMap;

            void Initialize()
            {
                shipAllianceGUID[0].Clear();
                shipAllianceGUID[1].Clear();
                storableData[ID_HAGARA_INTRO] = NOT_STARTED;
                storableData[ID_HAGARA_TRASH] = NOT_STARTED;
                storableData[ID_HAGARA_OUTRO] = NOT_STARTED;
                storableData[ID_ULTRAXION_INTRO] = NOT_STARTED;
                ultraxionOutroEvent = NOT_STARTED;
                ultraxionEvent = NOT_STARTED;
                blackhornEvent = NOT_STARTED;
                spineEvent = NOT_STARTED;
                madnessEvent = NOT_STARTED;
                powerOfTheAspects = true;
                teleportEnable = true;
                wardenStatues[0] = false;
                wardenStatues[1] = false;
            }

            void InitializeAfterLoad()
            {
                for (int i = 0; i < 7; ++i)
                {
                    if (Creature* creature = instance->SummonCreature(DSTeleporterSP[i].entry, DSTeleporterSP[i].pos))
                    {
                        teleporterGUID[i] = creature->GetGUID();
                        InitializePortal(creature);
                    }
                }

                if (storableData[ID_HAGARA_INTRO] == DONE)
                {
                    if (Creature* creature = instance->SummonCreature(DSTeleporterSP[7].entry, DSTeleporterSP[7].pos))
                    {
                        teleporterGUID[7] = creature->GetGUID();
                        InitializePortal(creature);
                    }
                }

                if (GetBossState(TYPE_MORCHOK) != DONE)
                {
                    for (int i = 0; i < 43; ++i)
                        if (Creature* creature = instance->SummonCreature(DefendersBM[i].entry, DefendersBM[i].pos))
                            summons.push_back(creature->GetGUID());

                    for (int i = 0; i < 4; ++i)
                        if (Creature* creature = instance->SummonCreature(57231, PortalSP[i]))
                            if (creature->IsAIEnabled())
                                creature->GetAI()->SetData(TYPE_PORTAL_ID, i);
                }
                else
                {
                    for (int i = 0; i < 46; ++i)
                        if (Creature* creature = instance->SummonCreature(DefendersAM[i].entry, DefendersAM[i].pos))
                            summons.push_back(creature->GetGUID());
                }

                if (GetBossState(TYPE_HAGARA_THE_STORMBINDER) != DONE)
                {
                    DespawnAspects();
                    SpawnAspectsOnTower(0);

                    if (Creature* hagara = instance->SummonCreature(55689, HagaraSP))
                        hagaraGUID = hagara->GetGUID();
                }
                else if (GetBossState(TYPE_ULTRAXION) != DONE)
                {
                    DespawnAspects();
                    SpawnAspectsOnTower(1, 17);
                }
                else if (GetBossState(TYPE_SPINE_OF_DEATHWING) != DONE)
                {
                    DespawnAspects();
                    SpawnAspectsOnShip();
                }

                if (GetBossState(TYPE_ULTRAXION) != DONE)
                {
                    if (Creature* deathwing = instance->SummonCreature(55971, DeathwingSP[1]))
                    {
                        eventDeathwingGUID = deathwing->GetGUID();

                        if (deathwing->IsAIEnabled())
                            deathwing->GetAI()->SetData(TYPE_WYRMREST_DEATHWING_ID, 1);
                    }

                    if (GameObject* ship = instance->SummonGameObject(210211, -1500.045f, -2562.457f, 343.203f, 1.004f, 0.f, 0.f, 0.4809885f, 0.8767269f, 0))
                    {
                        shipAllianceGUID[0] = ship->GetGUID();
                        ship->setActive(true);
                    }

                    if (GameObject* ship = instance->SummonGameObject(210061, -2059.583f, -2263.646f, 303.082f, 4.3020f, 0.f, 0.f, -0.8362856f, 0.5482941f, 0))
                    {
                        shipHordeGUID = ship->GetGUID();
                        ship->setActive(true);
                    }

                    if (Creature* soul = instance->SummonCreature(UltraxionIntro[1].entry, UltraxionIntro[1].pos))
                    {
                        soul->SetPhaseMask(17, true);
                        soul->CastSpell(soul, 108544, false);
                        ultraxionDragonSoulGUID = soul->GetGUID();
                    }

                    if (Creature* gauntlet = instance->SummonCreature(UltraxionIntro[0].entry, UltraxionIntro[0].pos))
                    {
                        gauntlet->SetPhaseMask(17, true);
                        ultraxionGauntletGUID = gauntlet->GetGUID();

                        if (gauntlet->IsAIEnabled())
                        {
                            if (storableData[ID_ULTRAXION_INTRO] == DONE)
                                gauntlet->GetAI()->SetData(TYPE_ULTRAXION_INTRO_EVENT, SPECIAL);
                            else if (storableData[ID_HAGARA_OUTRO] == DONE)
                                gauntlet->GetAI()->SetData(TYPE_HAGARA_OUTRO_EVENT, SPECIAL);
                        }
                    }
                }
                else
                {
                    if (Creature* creature = instance->SummonCreature(DSTeleporterSP[8].entry, DSTeleporterSP[8].pos))
                    {
                        teleporterGUID[8] = creature->GetGUID();
                        InitializePortal(creature);
                    }
                }

                if (GetBossState(TYPE_SPINE_OF_DEATHWING) != DONE)
                {
                    if (Creature* spine = instance->SummonCreature(53879, SpineSP))
                        spineGUID = spine->GetGUID();
                }
                else
                {
                    for (uint8 i = 9; i <= 10; ++i)
                    {
                        if (Creature* creature = instance->SummonCreature(DSTeleporterSP[i].entry, DSTeleporterSP[i].pos))
                        {
                            teleporterGUID[i] = creature->GetGUID();
                            InitializePortal(creature);
                        }
                    }
                }

                if (GetBossState(TYPE_MADNESS_OF_DEATHWING) != DONE)
                {
                    if (Creature* deathwing = instance->SummonCreature(56173, MadnessSP))
                        deathwingGUID = deathwing->GetGUID();
                }

                for (uint8 i = 0; i < 6; ++i)
                    if (Creature* jumpPad = instance->SummonCreature(56699, JumpPadSP[i]))
                        jumpPadGUID[i] = jumpPad->GetGUID();

                instance->SummonCreature(56598, SkyfireSP);
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() == TYPEID_PLAYER && (GetBossState(TYPE_SPINE_OF_DEATHWING) == IN_PROGRESS || GetBossState(TYPE_MADNESS_OF_DEATHWING) == IN_PROGRESS))
                {
                    if (Player* player = unit->ToPlayer())
                    {
                        if (player->HasAchieved(5518))
                            return;

                        if (AchievementEntry const* achievementEntry = sAchievementMgr->GetAchievement(5518))
                            player->CompletedAchievement(achievementEntry);
                    }
                }
            }

            void InitializePortal(Creature* portal)
            {
                portal->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                portal->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                portal->setActive(true);
                portal->CastSpell(portal, 108227, false);
                portal->CastSpell(portal, 108203, false);
            }

            void DespawnSummons()
            {
                for (auto itr = summons.begin(); itr != summons.end(); ++itr)
                    if (Creature* creature = instance->GetCreature(*itr))
                        creature->DespawnOrUnsummon();

                summons.clear();
            }

            void OnCreatureCreate(Creature* creature)
            {
                if (powerOfTheAspects)
                {
                    creature->CastSpell(creature, PoASpellEntry[0], false);
                    creature->CastSpell(creature, PoASpellEntry[1], false);
                    createdCreatures.push_back(creature->GetGUID());
                }

                switch (creature->GetEntry())
                {
                    case 55265:
                        morchokGUID = creature->GetGUID();
                        break;
                    case 55308:
                        zonozzGUID = creature->GetGUID();
                        break;
                    case 55312:
                        yorsahjGUID = creature->GetGUID();
                        break;
                    case 55294:
                        ultraxionGUID = creature->GetGUID();
                        break;
                    case 57287:
                        nethestraszGUID = creature->GetGUID();
                        break;
                    case 57288:
                        creature->setActive(true);
                        eiendormiGUID = creature->GetGUID();
                        break;
                    case 57289:
                        creature->setActive(true);
                        valeeraGUID = creature->GetGUID();
                        break;
                    case 55971:
                    case 57280:
                    case 57231:
                    case 57158:
                    case 57159:
                    case 57160:
                        creature->setActive(true);
                        break;
                    case 56427:
                        blackhornGUID = creature->GetGUID();
                        break;
                    case 56598:
                        skyfireGUID = creature->GetGUID();
                        break;
                    case 57206:
                        puddles.push_back(creature->GetGUID());
                        break;
                    case 57682:
                        tyrygosaGUID = creature->GetGUID();
                        break;
                }
                creaturesMap[creature->GetEntry()].insert(creature->GetGUID());
            }

            void OnCreatureRemove(Creature* creature) { creaturesMap[creature->GetEntry()].erase(creature->GetGUID()); }

            void DespawnCreatureEntry(uint32 entry, uint32 delay = 0)
            {
                const auto itr = creaturesMap.find(entry);
                if (itr != creaturesMap.cend())
                {
                    auto guids = itr->second;
                    for (ObjectGuid guid : guids)
                        if (auto creature = instance->GetCreature(guid))
                            creature->DespawnOrUnsummon(delay);
                }
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 210160:
                    case 210161:
                    case 210162:
                    case 210163:
                        lesserCacheGUID = go->GetGUID();
                        break;
                    case 209894:
                    case 209895:
                    case 209896:
                    case 209897:
                        greaterCacheGUID = go->GetGUID();
                        break;
                    case 210079:
                    case 210217:
                    case 210218:
                    case 210219:
                        elementiumFragmentGUID = go->GetGUID();
                        break;
                }
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/)
            {
                if (eventId == 29749)
                    if (Creature* ultraxion = instance->GetCreature(ultraxionGUID))
                        if (ultraxion->IsAIEnabled())
                            ultraxion->GetAI()->SetData(TYPE_ACHIEVEMENT_DATA, FAIL);
            }

            void UpdateDrakeState()
            {
                if (Creature* eiendormi = instance->GetCreature(eiendormiGUID))
                    if (eiendormi->IsAIEnabled())
                        eiendormi->AI()->Reset();

                if (Creature* valeera = instance->GetCreature(valeeraGUID))
                    if (valeera->IsAIEnabled())
                        valeera->AI()->Reset();

                if (Creature* nethestrasz = instance->GetCreature(nethestraszGUID))
                    if (nethestrasz->IsAIEnabled())
                        nethestrasz->AI()->Reset();
            }

            bool IsEncounterInProgress() const
            {
                if (storableData[ID_HAGARA_TRASH] == IN_PROGRESS || storableData[ID_ULTRAXION_INTRO] == IN_PROGRESS ||
                    !(spineEvent == DONE || spineEvent == NOT_STARTED))
                    return true;

                return InstanceScript::IsEncounterInProgress();
            }

            void UpdateTeleporters()
            {
                if (IsEncounterInProgress())
                {
                    if (teleportEnable)
                    {
                        teleportEnable = false;

                        for (int i = 0; i < 9; ++i)
                        {
                            if (Creature* teleporter = instance->GetCreature(teleporterGUID[i]))
                            {
                                teleporter->RemoveAura(108203);
                                teleporter->CastSpell(teleporter, 108227, false);
                                teleporter->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                teleporter->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            }
                        }

                        if (!puddles.empty())
                        {
                            for (auto itr = puddles.begin(); itr != puddles.end(); ++itr)
                            {
                                if (Creature* creature = instance->GetCreature(*itr))
                                {
                                    creature->RemoveAllAuras();
                                    creature->DespawnOrUnsummon(2000);
                                }
                            }

                            puddles.clear();
                        }
                    }
                }
                else if (!teleportEnable)
                {
                    teleportEnable = true;

                    for (int i = 0; i < 9; ++i)
                    {
                        if (Creature* teleporter = instance->GetCreature(teleporterGUID[i]))
                        {
                            teleporter->CastSpell(teleporter, 108203, false);
                            teleporter->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            teleporter->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        }
                    }
                }
            }

            void PlayersDoneEncounter()
            {
                const Map::PlayerList &players = instance->GetPlayers();

                for(Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    Player * player = itr->GetSource();

                    if (player->IsInCombat() && player->getAttackers().empty())
                        player->CombatStop();
                }
            }

            void DespawnAspects()
            {
                if (Creature* aspect = instance->GetCreature(thrallGUID))
                    aspect->DespawnOrUnsummon();

                if (Creature* aspect = instance->GetCreature(kalecgosGUID))
                    aspect->DespawnOrUnsummon();

                if (Creature* aspect = instance->GetCreature(yseraGUID))
                    aspect->DespawnOrUnsummon();

                if (Creature* aspect = instance->GetCreature(nozdormuGUID))
                    aspect->DespawnOrUnsummon();

                if (Creature* aspect = instance->GetCreature(alexstraszaGUID))
                    aspect->DespawnOrUnsummon();
            }

            void SpawnAspectsOnTower(uint8 index, uint32 phaseMask = 0)
            {
                if (Creature* aspect = instance->SummonCreature(AspectsOnTower[0].entry[index], AspectsOnTower[0].pos))
                {
                    thrallGUID = aspect->GetGUID();

                    if (phaseMask)
                        aspect->SetPhaseMask(phaseMask, true);
                }

                if (Creature* aspect = instance->SummonCreature(AspectsOnTower[1].entry[index], AspectsOnTower[1].pos))
                {
                    kalecgosGUID = aspect->GetGUID();

                    if (phaseMask)
                        aspect->SetPhaseMask(phaseMask, true);
                }

                if (Creature* aspect = instance->SummonCreature(AspectsOnTower[2].entry[index], AspectsOnTower[2].pos))
                {
                    yseraGUID = aspect->GetGUID();

                    if (phaseMask)
                        aspect->SetPhaseMask(phaseMask, true);
                }

                if (Creature* aspect = instance->SummonCreature(AspectsOnTower[3].entry[index], AspectsOnTower[3].pos))
                {
                    nozdormuGUID = aspect->GetGUID();

                    if (phaseMask)
                        aspect->SetPhaseMask(phaseMask, true);
                }

                if (Creature* aspect = instance->SummonCreature(AspectsOnTower[4].entry[index], AspectsOnTower[4].pos))
                {
                    alexstraszaGUID = aspect->GetGUID();

                    if (phaseMask)
                        aspect->SetPhaseMask(phaseMask, true);
                }
            }

            void SpawnAspectsOnShip()
            {
                if (Creature* thrall = instance->SummonCreature(SkyfireAspects[0].entry, SkyfireAspects[0].pos))
                {
                    thrallGUID = thrall->GetGUID();
                    thrall->SetStandState(UNIT_STAND_STATE_KNEEL);
                    thrall->CastSpell(thrall, 108035, false);
                }

                if (Creature* alexstrasza = instance->SummonCreature(SkyfireAspects[4].entry, SkyfireAspects[4].pos))
                {
                    alexstraszaGUID = alexstrasza->GetGUID();
                    alexstrasza->CastSpell((Unit*)NULL, 108837, false);
                }

                if (Creature* ysera = instance->SummonCreature(SkyfireAspects[2].entry, SkyfireAspects[2].pos))
                {
                    yseraGUID = ysera->GetGUID();
                    ysera->CastSpell((Unit*)NULL, 108833, false);
                }

                if (Creature* kalecgos = instance->SummonCreature(SkyfireAspects[1].entry, SkyfireAspects[1].pos))
                {
                    kalecgosGUID = kalecgos->GetGUID();
                    kalecgos->CastSpell((Unit*)NULL, 108836, false);
                }

                if (Creature* nozdormu = instance->SummonCreature(SkyfireAspects[3].entry, SkyfireAspects[3].pos))
                {
                    nozdormuGUID = nozdormu->GetGUID();
                    nozdormu->CastSpell((Unit*)NULL, 108838, false);
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (GetBossState(type) == DONE)
                    return false;

                if (!InstanceScript::SetBossState(type, state))
                    return false;

                UpdateTeleporters();

                if (state == DONE)
                    PlayersDoneEncounter();

                switch (type)
                {
                    case TYPE_MORCHOK:
                        {
                            if (state == DONE)
                            {
                                DespawnSummons();

                                for (int i = 0; i < 46; ++i)
                                    if (Creature* creature = instance->SummonCreature(DefendersAM[i].entry, DefendersAM[i].pos))
                                        summons.push_back(creature->GetGUID());

                                DespawnCreatureEntry(57280);
                                DespawnCreatureEntry(57231);
                                DespawnCreatureEntry(57158);
                                DespawnCreatureEntry(57160);
                                DespawnCreatureEntry(57159);
                            }

                            UpdateDrakeState();
                        }
                        break;
                    case TYPE_WARLORD_ZONOZZ:
                    case TYPE_YORSAHJ_THE_UNSLEEPING:
                        UpdateDrakeState();
                        break;
                    case TYPE_HAGARA_THE_STORMBINDER:
                        {
                            if (state == DONE)
                            {
                                DespawnAspects();
                                SpawnAspectsOnTower(1, 17);
                            }
                        }
                        break;
                    case TYPE_ULTRAXION:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(lesserCacheGUID))
                                {
                                    if (!go->isSpawned())
                                    {
                                        go->SetRespawnTime(7 * DAY);
                                        go->SetLootRecipient(GetValidLootRecipient());
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_MADNESS_OF_DEATHWING:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(elementiumFragmentGUID))
                                {
                                    if (!go->isSpawned())
                                    {
                                        go->SetRespawnTime(7 * DAY);
                                        go->SetLootRecipient(GetValidLootRecipient());
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_SPINE_OF_DEATHWING:
                        {
                            if (state == DONE)
                            {
                                DespawnAspects();

                                for (uint8 i = 9; i <= 10; ++i)
                                {
                                    if (Creature* portal = instance->GetCreature(teleporterGUID[i]))
                                        portal->DespawnOrUnsummon();

                                    if (Creature* creature = instance->SummonCreature(DSTeleporterSP[i].entry, DSTeleporterSP[i].pos))
                                    {
                                        teleporterGUID[i] = creature->GetGUID();
                                        InitializePortal(creature);
                                    }
                                }

                                if (Creature* skyfire = instance->GetCreature(skyfireGUID))
                                    if (skyfire->IsAIEnabled())
                                        skyfire->GetAI()->SetData(TYPE_SPINE_OF_DEATHWING, DONE);
                            }
                        }
                        break;
                }

                return true;
            }

            void SetGuidData(uint32 data, ObjectGuid guid)
            {
                guidData[data] = guid;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_HAGARA_INTRO_EVENT:
                        {
                            if (data != storableData[ID_HAGARA_INTRO] && storableData[ID_HAGARA_INTRO] != DONE)
                            {
                                storableData[ID_HAGARA_INTRO] = data;

                                if (data == IN_PROGRESS)
                                    if (Creature* gauntlet = instance->GetCreature(ultraxionGauntletGUID))
                                        if (gauntlet->IsAIEnabled())
                                            gauntlet->GetAI()->SetData(TYPE_HAGARA_INTRO_EVENT, IN_PROGRESS);

                                if (data == DONE)
                                {
                                    if (Creature* teleporter = instance->GetCreature(teleporterGUID[7]))
                                        teleporter->DespawnOrUnsummon();

                                    if (Creature* creature = instance->SummonCreature(DSTeleporterSP[7].entry, DSTeleporterSP[7].pos))
                                    {
                                        teleporterGUID[7] = creature->GetGUID();
                                        InitializePortal(creature);
                                    }

                                    SaveToDB();
                                    PlayersDoneEncounter();
                                }
                            }
                        }
                        break;
                    case TYPE_HAGARA_THE_STORMBINDER:
                        {
                            if (data != storableData[ID_HAGARA_TRASH])
                                storableData[ID_HAGARA_TRASH] = data;
                        }
                        break;
                    case TYPE_HAGARA_OUTRO_EVENT:
                        {
                            if (data != storableData[ID_HAGARA_OUTRO] && storableData[ID_HAGARA_OUTRO] != DONE)
                            {
                                storableData[ID_HAGARA_OUTRO] = data;

                                if (data == IN_PROGRESS)
                                    if (Creature* gauntlet = instance->GetCreature(ultraxionGauntletGUID))
                                        if (gauntlet->IsAIEnabled())
                                            gauntlet->GetAI()->SetData(TYPE_HAGARA_OUTRO_EVENT, IN_PROGRESS);

                                if (data == DONE)
                                    SaveToDB();
                            }
                        }
                        break;
                    case TYPE_ULTRAXION_INTRO_EVENT:
                        {
                            if (storableData[ID_ULTRAXION_INTRO] != DONE && data != storableData[ID_ULTRAXION_INTRO])
                            {
                                storableData[ID_ULTRAXION_INTRO] = data;

                                switch (data)
                                {
                                    case IN_PROGRESS:
                                        {
                                            if (Creature* gauntlet = instance->GetCreature(ultraxionGauntletGUID))
                                                if (gauntlet->IsAIEnabled())
                                                    gauntlet->GetAI()->SetData(TYPE_ULTRAXION_INTRO_EVENT, IN_PROGRESS);
                                        }
                                        break;
                                    case DONE:
                                        SaveToDB();
                                        PlayersDoneEncounter();
                                        break;
                                }
                            }
                        }
                        break;
                    case TYPE_ULTRAXION:
                        {
                            if (data != ultraxionEvent)
                            {
                                switch (data)
                                {
                                    case NOT_STARTED:
                                        ultraxionGUID.Clear();
                                        break;
                                    case IN_PROGRESS:
                                        {
                                            if (Creature* gauntlet = instance->GetCreature(ultraxionGauntletGUID))
                                                if (gauntlet->IsAIEnabled())
                                                    gauntlet->GetAI()->SetData(TYPE_ULTRAXION, IN_PROGRESS);
                                        }
                                        break;
                                }

                                ultraxionEvent = data;
                            }
                        }
                        break;
                    case TYPE_ULTRAXION_OUTRO_EVENT:
                        {
                            if (ultraxionOutroEvent != DONE && data != ultraxionOutroEvent)
                            {
                                ultraxionOutroEvent = data;

                                switch (data)
                                {
                                    case IN_PROGRESS:
                                        {
                                            if (GameObject* ship = instance->GetGameObject(shipHordeGUID))
                                                ship->Delete();

                                            if (GameObject* ship = instance->GetGameObject(shipAllianceGUID[0]))
                                                ship->Delete();

                                            if (GameObject* ship = instance->SummonGameObject(210210, -1700.040f, -2370.623f, 319.294f, 1.632f, 0.f, 0.f, 0.7283707f, 0.6851833f, 0))
                                            {
                                                shipAllianceGUID[1] = ship->GetGUID();
                                                ship->setActive(true);
                                            }

                                            for (uint8 i = 0; i < 2; ++i)
                                                if (Creature* creature = instance->SummonCreature(SkyfireNearTower[i].entry, SkyfireNearTower[i].pos))
                                                    skyfireTowerCreaturesGUID[i] = creature->GetGUID();

                                            if (Creature* creature = instance->GetCreature(ultraxionDragonSoulGUID))
                                                creature->DespawnOrUnsummon();

                                            if (Creature* thrall = instance->GetCreature(thrallGUID))
                                            {
                                                if (Creature* newThrall = instance->SummonCreature(57266, *thrall))
                                                    thrallGUID = newThrall->GetGUID();

                                                thrall->DespawnOrUnsummon();
                                            }
                                        }
                                        break;
                                    case DONE:
                                        {
                                            DespawnAspects();
                                            SpawnAspectsOnShip();

                                            if (Creature* creature = instance->GetCreature(ultraxionGauntletGUID))
                                                creature->DespawnOrUnsummon();

                                            if (GameObject* ship = instance->GetGameObject(shipAllianceGUID[1]))
                                                ship->Delete();

                                            for (uint8 i = 0; i < 2; ++i)
                                                if (Creature* creature = instance->GetCreature(skyfireTowerCreaturesGUID[i]))
                                                    creature->DespawnOrUnsummon();

                                            if (Creature* teleporter = instance->GetCreature(teleporterGUID[8]))
                                                teleporter->DespawnOrUnsummon();

                                            if (Creature* creature = instance->SummonCreature(DSTeleporterSP[8].entry, DSTeleporterSP[8].pos))
                                            {
                                                teleporterGUID[8] = creature->GetGUID();
                                                InitializePortal(creature);
                                            }
                                        }
                                        break;
                                }
                            }
                        }
                        break;
                    case TYPE_WARMASTER_BLACKHORN:
                        {
                            if (blackhornEvent != DONE && data != blackhornEvent)
                            {
                                blackhornEvent = data;

                                switch (data)
                                {
                                    case IN_PROGRESS:
                                    case SPECIAL:
                                        {
                                            if (Creature* skyfire = instance->GetCreature(skyfireGUID))
                                                if (skyfire->IsAIEnabled())
                                                    skyfire->GetAI()->SetData(TYPE_WARMASTER_BLACKHORN, data);
                                        }
                                        break;
                                }
                            }
                        }
                        break;
                    case TYPE_SPINE_OF_DEATHWING:
                        {
                            if (spineEvent != DONE && data != spineEvent)
                            {
                                spineEvent = data;

                                switch (data)
                                {
                                    case NOT_STARTED:
                                        {
                                            if (Creature* skyfire = instance->GetCreature(skyfireGUID))
                                                if (skyfire->IsAIEnabled())
                                                    skyfire->GetAI()->SetData(TYPE_SPINE_OF_DEATHWING, NOT_STARTED);
                                        }
                                        break;
                                    case IN_PROGRESS:
                                    case SPECIAL:
                                    case TO_BE_DECIDED:
                                        {
                                            if (Creature* spine = instance->GetCreature(spineGUID))
                                                if (spine->IsAIEnabled())
                                                    spine->GetAI()->SetData(TYPE_SPINE_OF_DEATHWING, data);
                                        }
                                        break;
                                }
                            }
                        }
                        break;
                    case TYPE_MADNESS_OF_DEATHWING:
                        {
                            if (madnessEvent != DONE && data != madnessEvent)
                            {
                                switch (data)
                                {
                                    case FAIL:
                                        {
                                            if (Creature* deathwing = instance->SummonCreature(56173, MadnessSP))
                                                deathwingGUID = deathwing->GetGUID();

                                            madnessEvent = NOT_STARTED;
                                        }
                                        return;
                                    case SPECIAL:
                                    case IN_PROGRESS:
                                        {
                                            if (Creature* deathwing = instance->GetCreature(deathwingGUID))
                                                if (deathwing->IsAIEnabled())
                                                    deathwing->GetAI()->SetData(TYPE_MADNESS_OF_DEATHWING, data);
                                        }
                                        break;
                                    case DONE:
                                        break;
                                }

                                madnessEvent = data;
                            }
                        }
                        break;
                    case TYPE_GREATER_CACHE:
                        {
                            if (data == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(greaterCacheGUID))
                                {
                                    if (!go->isSpawned())
                                    {
                                        go->SetRespawnTime(7 * DAY);
                                        go->SetLootRecipient(GetValidLootRecipient());
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_POWER_OF_THE_ASPECTS:
                        {
                            if (data == DONE && powerOfTheAspects)
                            {
                                powerOfTheAspects = false;

                                for (auto itr = createdCreatures.begin(); itr != createdCreatures.end(); ++itr)
                                {
                                    if (Creature* creature = instance->GetCreature(*itr))
                                    {
                                        creature->RemoveAura(PoASpellEntry[0]);
                                        creature->RemoveAura(PoASpellEntry[1]);
                                    }
                                }

                                createdCreatures.clear();
                            }
                        }
                        break;
                    case TYPE_WARDEN_GORATH:
                        wardenStatues[0] = bool(data);
                        break;
                    case TYPE_WARDEN_SHUMA:
                        wardenStatues[1] = bool(data);
                        break;
                }

                UpdateTeleporters();
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ULTRAXION:                return ultraxionEvent;
                    case TYPE_WARMASTER_BLACKHORN:      return blackhornEvent;
                    case TYPE_HAGARA_THE_STORMBINDER:   return storableData[ID_HAGARA_TRASH];
                    case TYPE_SPINE_OF_DEATHWING:       return spineEvent;
                    case TYPE_MADNESS_OF_DEATHWING:     return madnessEvent;
                    case TYPE_ULTRAXION_INTRO_EVENT:    return storableData[ID_ULTRAXION_INTRO];
                    case TYPE_ULTRAXION_OUTRO_EVENT:    return ultraxionOutroEvent;
                    case TYPE_HAGARA_INTRO_EVENT:       return storableData[ID_HAGARA_INTRO];
                    case TYPE_HAGARA_OUTRO_EVENT:       return storableData[ID_HAGARA_OUTRO];
                    case TYPE_POWER_OF_THE_ASPECTS:
                        return powerOfTheAspects ? IN_PROGRESS : DONE;
                    case TYPE_WARDEN_GORATH: return wardenStatues[0];
                    case TYPE_WARDEN_SHUMA:  return wardenStatues[1];
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_MORCHOK:                  return morchokGUID;
                    case TYPE_HAGARA_THE_STORMBINDER:   return hagaraGUID;
                    case TYPE_WARLORD_ZONOZZ:           return zonozzGUID;
                    case TYPE_YORSAHJ_THE_UNSLEEPING:   return yorsahjGUID;
                    case TYPE_ULTRAXION:                return ultraxionGUID;
                    case TYPE_WARMASTER_BLACKHORN:      return blackhornGUID;
                    case TYPE_SPINE_OF_DEATHWING:       return spineGUID;
                    case TYPE_MADNESS_OF_DEATHWING:     return deathwingGUID;
                    case TYPE_ULTRAXION_THRALL:         return thrallGUID;
                    case TYPE_ULTRAXION_ALEXSTRASZA:    return alexstraszaGUID;
                    case TYPE_ULTRAXION_YSERA:          return yseraGUID;
                    case TYPE_ULTRAXION_KALECGOS:       return kalecgosGUID;
                    case TYPE_ULTRAXION_NOZDORMU:       return nozdormuGUID;
                    case TYPE_ULTRAXION_DRAGON_SOUL:    return ultraxionDragonSoulGUID;
                    case TYPE_SKYFIRE_GUID:             return skyfireGUID;
                    case TYPE_WYRMREST_DEATHWING_ID:    return eventDeathwingGUID;
                    case TYPE_ULTRAXION_GAUNTLET:       return ultraxionGauntletGUID;
                    case TYPE_TYRYGOSA:                 return tyrygosaGUID;
                }

                if (type >= TYPE_JUMP_PAD && type <= TYPE_JUMP_PAD + 5)
                    return jumpPadGUID[type - TYPE_JUMP_PAD];
                
                auto temp = guidData.find(type);
                if (temp != guidData.end())
                    return temp->second;

                return ObjectGuid::Empty;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "D S " << GetBossSaveData();

                for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    saveStream << static_cast<uint32>(storableData[i]) << " ";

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

                if (dataHead1 == 'D' && dataHead2 == 'S')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == DONE)
                        {
                            switch (i)
                            {
                                case TYPE_ULTRAXION:
                                case TYPE_WARMASTER_BLACKHORN:
                                case TYPE_SPINE_OF_DEATHWING:
                                case TYPE_MADNESS_OF_DEATHWING:
                                    SetData(i, tmpState);
                                    break;
                            }
                        }
                        else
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
};

void AddSC_instance_dragon_soul()
{
    new instance_dragon_soul();
}
