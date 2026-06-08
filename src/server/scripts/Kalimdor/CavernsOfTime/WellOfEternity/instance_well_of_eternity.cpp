#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "UnitAI.h"
#include "G3D/CollisionDetection.h"
#include "Pet.h"
#include "GroupMgr.h"
#include "well_of_eternity.h"

const Position LegionDemonL = { 3455.477783f, -5084.148926f, 213.596954f, 2.142f };

const Position LegionDemonR = { 3461.446777f, -5080.208008f, 213.596939f, 2.142f };

const float PathRectangleLeft[4][3] =
{
    { 3324.098f, -4888.967f, 181.250f },
    { 3333.432f, -4902.627f, 181.250f },
    { 3245.898f, -4939.775f, 181.250f },
    { 3252.375f, -4956.727f, 181.250f },
};

const float PathRectangleRight[4][3] =
{
    { 3337.794f, -4880.600f, 181.250f },
    { 3417.625f, -4829.468f, 181.250f },
    { 3427.568f, -4841.715f, 181.250f },
    { 3347.708f, -4893.616f, 181.250f },
};

const float PathRectangleCenter[4][3] =
{
    { 3369.621f, -4958.933f, 181.250f },
    { 3288.683f, -4804.576f, 181.250f },
    { 3274.195f, -4812.261f, 181.250f },
    { 3383.472f, -4950.196f, 181.250f },
};

const Position GuardianDemonSP[4]=
{
    { 3257.785f, -4867.393f, 190.072f, 6.161f },
    { 3343.921f, -4811.943f, 190.072f, 4.381f },
    { 3358.816f, -4897.357f, 190.072f, 3.037f },
    { 3330.548f, -4916.088f, 190.072f, 1.536f },
};

struct CreaturetEntrySpawn
{
    uint32 entry;
    Position pos;
};

struct GameObjectEntrySpawn
{
    uint32 entry;
    GOPosition pos;
};

const CreaturetEntrySpawn PortalBeamsL[4] =
{
    { 55541, { 3290.122f, -4990.800f, 181.160f, 5.550f } },
    { 55542, { 3269.946f, -4984.476f, 181.235f, 5.288f } },
    { 55543, { 3255.839f, -4967.064f, 181.524f, 4.817f } },
    { 55541, { 3257.283f, -4950.939f, 181.101f, 5.306f } },
};

const CreaturetEntrySpawn PortalBeamsR[4] =
{
    { 55541, { 3448.942f, -4883.712f, 181.160f, 1.204f } },
    { 55542, { 3447.250f, -4868.499f, 181.160f, 6.248f } },
    { 55543, { 3437.934f, -4854.950f, 181.245f, 0.506f } },
    { 55541, { 3422.255f, -4848.050f, 180.560f, 1.082f } },
};

const CreaturetEntrySpawn PortalBeamsC[26] =
{
    { 55541, { 3478.309f, -4851.202f, 194.215f, 5.061f } },
    { 55542, { 3492.384f, -4845.038f, 194.215f, 6.196f } },
    { 55543, { 3493.069f, -4827.691f, 194.215f, 0.698f } },
    { 55541, { 3481.832f, -4814.450f, 194.685f, 0.454f } },
    { 55542, { 3476.315f, -4801.552f, 189.814f, 6.004f } },
    { 55543, { 3485.120f, -4790.462f, 189.814f, 5.568f } },
    { 55541, { 3495.240f, -4773.575f, 189.814f, 5.812f } },
    { 55542, { 3492.876f, -4758.944f, 189.814f, 0.244f } },
    { 55543, { 3481.536f, -4739.003f, 189.801f, 1.082f } },
    { 55541, { 3461.181f, -4735.478f, 189.814f, 1.309f } },
    { 55542, { 3447.354f, -4744.778f, 189.814f, 1.955f } },
    { 55543, { 3441.428f, -4760.143f, 189.837f, 2.182f } },
    { 55541, { 3429.096f, -4757.253f, 194.386f, 1.030f } },
    { 55542, { 3424.212f, -4752.713f, 194.207f, 0.559f } },
    { 55543, { 3425.272f, -4734.827f, 194.224f, 3.438f } },
    { 55541, { 3415.547f, -4722.288f, 194.224f, 1.676f } },
    { 55542, { 3399.021f, -4719.702f, 194.224f, 2.793f } },
    { 55543, { 3377.834f, -4736.681f, 194.224f, 3.054f } },
    { 55541, { 3372.604f, -4749.521f, 194.224f, 2.985f } },
    { 55542, { 3380.341f, -4767.668f, 194.224f, 2.880f } },
    { 55543, { 3375.887f, -4782.432f, 194.297f, 1.780f } },
    { 55541, { 3367.552f, -4800.866f, 184.067f, 1.100f } },
    { 55542, { 3360.291f, -4809.228f, 181.082f, 0.977f } },
    { 55543, { 3340.234f, -4799.441f, 181.160f, 2.025f } },
    { 55541, { 3313.911f, -4801.099f, 181.160f, 5.061f } },
    { 55542, { 3293.083f, -4806.592f, 181.160f, 5.061f } },
};

const CreaturetEntrySpawn Guards[9] =
{
    // First portal
    { 55654, { 3293.678f, -4986.118f, 181.160f, 4.311f } },
    { 55656, { 3299.325f, -4993.259f, 181.160f, 0.436f } },
    { 55656, { 3286.036f, -4982.757f, 181.160f, 1.763f } },
    // Second portal
    { 55654, { 3444.098f, -4886.302f, 181.160f, 0.733f } },
    { 55656, { 3449.758f, -4892.427f, 181.160f, 4.468f } },
    { 55656, { 3441.772f, -4877.495f, 181.160f, 3.142f } },
    // Third portal
    { 55654, { 3474.918f, -4845.972f, 194.215f, 5.445f } },
    { 55656, { 3483.639f, -4843.347f, 194.215f, 1.571f } },
    { 55656, { 3468.986f, -4851.830f, 194.215f, 2.897f } },
};

const Position IllidanHuntingSP[7] =
{
    { 3173.675f, -4875.510f, 194.439f, 5.358f },
    { 3197.438f, -4898.878f, 194.357f, 6.149f },
    { 3295.639f, -4980.003f, 181.078f, 4.258f },
    { 3441.314f, -4890.424f, 181.078f, 0.749f },
    { 3449.240f, -4799.750f, 189.732f, 5.201f },
    { 3472.974f, -4842.213f, 194.132f, 5.201f },
    { 3332.699f, -4886.181f, 181.077f, 5.270f },
};

const Position LegionPortalSP[3]=
{
    { 3257.211f, -4941.795f, 181.101f, 0.541f },
    { 3414.250f, -4842.986f, 181.160f, 3.735f },
    { 3287.822f, -4817.842f, 181.160f, 5.271f },
};

const Position FelCrystalSP[9]=
{
    // First Portal
    { 3286.941f, -4995.276f, 181.300f, 4.922f },
    { 3285.521f, -4990.271f, 181.160f, 2.478f },
    { 3292.267f, -4995.389f, 181.160f, 1.117f },
    // Second Portal
    { 3453.721f, -4881.160f, 181.220f, 1.274f },
    { 3453.329f, -4886.024f, 181.160f, 5.114f },
    { 3449.023f, -4878.662f, 181.160f, 3.752f },
    // Third Portal
    { 3475.962f, -4855.556f, 194.215f, 3.526f },
    { 3483.352f, -4851.309f, 194.215f, 2.164f },
    { 3480.826f, -4855.983f, 194.215f, 5.969f },
};

const Position FelCrystalStalkerSP[3] =
{
    { 3290.061f, -4990.847f, 181.157f, 0.157f },
    { 3448.935f, -4883.713f, 181.128f, 2.793f },
    { 3478.306f, -4851.177f, 193.777f, 1.204f },
};

const GameObjectEntrySpawn FellCrystalGO[3] =
{
    { 209366, { 3290.061f, -4990.847f, 181.0733f, 0.174532f, 0.f, 0, 0.0871553f, 0.9961947f } },
    { 209447, { 3448.935f, -4883.713f, 181.0443f, 3.019413f, 0.f, 0, 0.9981346f, 0.0610517f } },
    { 209448, { 3478.306f, -4851.177f, 194.1321f, 1.204277f, 0.f, 0, 0.5664063f, 0.8241262f } },
};

const Position MarchSoundStalkerL = { 3275.389f, -4930.077f, 181.101f, 0.000f };

const Position MarchSoundStalkerR[2] =
{
    { 3396.278f, -4852.002f, 181.160f, 0.000f },
    { 3367.398f, -4870.896f, 181.160f, 0.000f },
};

const Position MarchSoundStalkerC[5] =
{
    { 3354.415f, -4921.038f, 181.160f, 0.000f },
    { 3371.753f, -4947.662f, 181.160f, 0.000f },
    { 3314.605f, -4858.418f, 181.160f, 0.000f },
    { 3336.148f, -4891.580f, 181.160f, 0.000f },
    { 3297.726f, -4833.014f, 181.160f, 0.000f },
};

const Position FelguardSP[2]=
{
    { 3182.810f, -4938.696f, 189.608f, 6.266f },
    { 3452.156f, -4804.713f, 189.814f, 2.339f },
};

const GOPosition FireWallSP[3] =
{
    { 3193.821f, -4930.965f, 189.5749f, 1.064650f, 0.f, 0.f, 0.50753780f, 0.8616294f },
    { 3452.664f, -4822.936f, 186.5615f, 4.572764f, 0.f, 0.f, -0.7547092f, 0.6560594f },
    { 3471.331f, -4809.061f, 188.9171f, 4.642576f, 0.f, 0.f, -0.7313538f, 0.6819983f },
};

const GOPosition FirstInvisDoorSP = { 3194.840f, -4933.372f, 187.9906f, 3.141593f, 0.f, 0.f, -1.f, 0.f };

const GOPosition SecondInvisDoorSP = { 3390.494f, -4977.811f, 196.7824f, 3.735006f, 0.f, 0.f, -0.9563046f, 0.2923723f };

const CreaturetEntrySpawn FireWallCreatures[3] =
{
    // Dreadlord Defender & Corrupted Arcanist
    { 55656, { 3205.725f, -4946.146f, 189.608f, 2.670f } },
    { 55654, { 3198.974f, -4942.583f, 189.608f, 2.251f } },
    { 55656, { 3197.792f, -4950.243f, 189.608f, 1.518f } },
};

const Position NozdormuSP[3] =
{
    { 3231.565f, -4991.042f, 195.177f, 5.376f },
    { 3433.530f, -5017.490f, 197.782f, 3.036f },
    { 3094.930f, -5546.470f, 19.7159f, 4.014f },
};

const Position PerotharnSP[3]=
{
    { 3190.381f, -4922.245f, 194.440f, 4.904f },
    { 3471.090f, -5104.548f, 213.642f, 2.132f },
    { 3337.496f, -4894.032f, 181.078f, 2.163f },
};

const Position PortalStalkerSP = { 3455.802f, -5080.193f, 213.680f, 1.763f };

const Position AzsharaSP = { 3459.464f, -5239.582f, 230.658f, 4.555f };

const Position AnnihilatorsSP[15] =
{
    { 3131.570f, -5607.613f, 18.762f, 6.207f },
    { 3217.094f, -5654.419f, 18.145f, 2.232f },
    { 3129.382f, -5636.542f, 18.266f, 2.110f },
    { 3173.179f, -5567.588f, 17.289f, 5.162f },
    { 3132.431f, -5648.930f, 18.705f, 2.791f },
    { 3229.731f, -5623.431f, 14.596f, 3.241f },
    { 3214.195f, -5565.227f, 14.082f, 1.788f },
    { 3193.329f, -5613.084f, 16.969f, 0.823f },
    { 3192.067f, -5677.324f, 18.797f, 5.750f },
    { 3148.087f, -5630.675f, 19.177f, 1.046f },
    { 3201.876f, -5596.974f, 14.884f, 1.299f },
    { 3236.468f, -5644.668f, 15.014f, 1.370f },
    { 3177.607f, -5670.864f, 18.260f, 1.642f },
    { 3197.020f, -5660.169f, 18.120f, 5.898f },
    { 3202.125f, -5637.847f, 18.386f, 3.687f },
};

const Position TyrandeSP[4]=
{
    // Intro
    { 3119.220f, -5568.162f, 19.368f, 5.637f },
    // At Abyssal Doombringer
    { 3217.557f, -5684.670f, 18.117f, 5.555f },
    // At Shadowbats
    { 3254.248f, -5702.491f, 17.505f, 6.071f },
    // At Varothen
    { 3301.077f, -5699.260f, 15.648f, 6.131f },
};

const Position IllidanVarothenSP[4]=
{
    // Intro
    { 3125.569f, -5551.719f, 18.121f, 0.105f },
    // At Abyssal Doombringer
    { 3224.791f, -5682.012f, 18.773f, 5.926f },
    // At Shadowbats
    { 3256.833f, -5693.681f, 17.031f, 6.172f },
    // At Varothen
    { 3299.845f, -5707.927f, 15.994f, 5.990f },
};

const Position MalfurionSP = { 3125.555f, -5557.314f, 18.094f, 0.349f };

const Position AbyssalDoombringerSP = { 3257.824f, -5702.807f, 17.401f, 4.765f };

const Position CaptainVarothenSP = { 3319.672f, -5716.471f, 16.177f, 2.688f };

const Position MannorothSP = { 3353.072f, -5736.212f, 15.215f, 1.536f };

const Position TwistingNetherPortalSP = { 3424.074f, -5459.351f, 18.056f, 6.248f };

const Position ChromieSP = { 3355.967f, -5743.554f, 15.242f, 3.211f };

const Position AlurmiSP[2] =
{
    { 3245.437f, -4983.919f, 194.094f, 4.221f },
    { 3351.137f, -5750.162f, 15.0450f, 2.119f },
};

class instance_well_of_eternity : public InstanceMapScript
{
    public:
        instance_well_of_eternity() : InstanceMapScript(WoEScriptName, 939) { }

    private:
        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(EncounterCount);
            }

            enum
            {
                EVENT_SUMMON_LEGION_DEMONS_M            = 1,
                EVENT_SUMMON_LEGION_DEMONS_A_F          = 2,
                EVENT_SUMMON_LEGION_DEMONS_A_S          = 3,
                EVENT_CHECK_PLAYERS_INSIDE_DEMONS_PATH  = 4,
                EVENT_CLOSING_PORTAL_L                  = 5,
                EVENT_CLOSING_PORTAL_R                  = 6,
                EVENT_CLOSING_PORTAL_C                  = 7,
                EVENT_CLOSE_PORTAL_L                    = 8,
                EVENT_CLOSE_PORTAL_R                    = 9,
                EVENT_CLOSE_PORTAL_C                    = 10,
                EVENT_CHECK_PLAYERS_PEROTHARN_EVENT     = 11,
                EVENT_CLOSE_SUMMONING_PORTAL            = 12,
                EVENT_SUMMON_PEROTHARN                  = 13,
                EVENT_CHECK_PLAYERS_MANNOROTH_EVENT     = 14,
                EVENT_SPAWN_MANNOROTH_OUTRO_OBJECTS     = 15,
                EVENT_RELOAD_MANNOROTH_ENCOUNTER        = 16,
                EVENT_RESPAWN_ILLIDAN_HUNTING           = 17,

                ID_LEFT                                 = 0,
                ID_RIGHT                                = 1,
                ID_CENTER                               = 2,
                ID_MAX                                  = 3,

                ID_ILLIDAN_HUNTING                      = 0,
                ID_MANNOROTH_EVENT                      = 1,
                ID_MAX_EVENT_ENCOUNTER                  = 2,
            };

            EventMap events;
            uint8 pathState[ID_MAX];
            uint8 portalGuardsCount[ID_MAX];
            uint8 fireWallBeforeLastPortalState;
            uint8 pauseAtSecondPortal;
            ObjectGuid felCrystalGOGUID[ID_MAX];
            ObjectGuid felCrystalStalkerGUID[ID_MAX];
            ObjectGuid illidanHuntingGUID;
            ObjectGuid guardianDemonsGUID[4];
            ObjectGuid legionPortalGUID[3];
            ObjectGuid portalBeamsLGUID[4];
            ObjectGuid portalBeamsRGUID[4];
            ObjectGuid portalBeamsCGUID[26];
            ObjectGuid fireWallGUID[3];
            ObjectGuid fireWallGuardsGUID[3];
            ObjectGuid firstInvisDoorGUID;
            ObjectGuid secondInvisDoorGUID;
            ObjectGuid nozdormuGUID;
            ObjectGuid felguardGUID;
            ObjectGuid perotharnGUID;
            ObjectGuid portalStalkerGUID;
            ObjectGuid royalCacheGUID;
            ObjectGuid azsharaGUID;
            ObjectGuid mannorothIllidanGUID;
            ObjectGuid mannorothMalfurionGUID;
            ObjectGuid mannorothTyrandeGUID;
            ObjectGuid annihilatorsGUID[15];
            ObjectGuid abyssalDoombringerGUID;
            ObjectGuid varothenGUID;
            ObjectGuid mannorothGUID;
            ObjectGuid twistingNetherPortalGUID;
            ObjectGuid mannorothCacheGUID;
            ObjectGuid alurmiGUID;
            ObjectGuid palaceDoorGUID;
            uint8 annihilatorEvent;
            uint8 annihilatorsCount;
            uint8 storableData[ID_MAX_EVENT_ENCOUNTER];
            GuidList MarchStalkersL;
            GuidList MarchStalkersR;
            GuidList MarchStalkersC;

            void Initialize()
            {
                annihilatorsCount = 15;
                pauseAtSecondPortal = NOT_STARTED;
                fireWallBeforeLastPortalState = NOT_STARTED;
                storableData[ID_ILLIDAN_HUNTING] = ILLIDAN_HUNTING_NOT_STARTED;
                storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_NOT_STARTED;
                annihilatorEvent = NOT_STARTED;
                memset(&pathState, PATH_STATE_CLOSED, sizeof(pathState));
            }

            void InitializeAfterLoad()
            {
                if (GetBossState(TYPE_PEROTHARN) != DONE)
                {
                    RespawnIllidanHunting();

                    if (storableData[ID_ILLIDAN_HUNTING] != ILLIDAN_HUNTING_DONE)
                    {
                        if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_NOT_STARTED)
                        {
                            if (Creature* creature = instance->SummonCreature(55085, PerotharnSP[0]))
                                perotharnGUID = creature->GetGUID();

                            if (Creature* demon = instance->SummonCreature(55503, FelguardSP[0]))
                            {
                                if (demon->IsAIEnabled())
                                    demon->AI()->SetData(TYPE_LEGION_DEMON_DOOR_GUARD_ID, DATA_FIRST_FIRE_WALL_GUARD);

                                felguardGUID = demon->GetGUID();
                                demon->SetReactState(REACT_PASSIVE);
                                demon->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            }

                            for (uint8 i = 0; i < 3; ++i)
                            {
                                if (Creature* creature = instance->SummonCreature(FireWallCreatures[i].entry, FireWallCreatures[i].pos))
                                {
                                    fireWallGuardsGUID[i] = creature->GetGUID();
                                    creature->SetReactState(REACT_PASSIVE);
                                    creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                }
                            }

                            if (GameObject* door = instance->SummonGameObject(210084, FirstInvisDoorSP))
                            {
                                door->setActive(true);
                                firstInvisDoorGUID = door->GetGUID();
                            }

                            if (GameObject* door = instance->SummonGameObject(210234, FireWallSP[0]))
                            {
                                door->setActive(true);
                                fireWallGUID[0] = door->GetGUID();
                                HandleGameObject(fireWallGUID[0], true, door);
                            }
                        }

                        if (storableData[ID_ILLIDAN_HUNTING] < ILLIDAN_HUNTING_FIRST_PORTAL)
                        {
                            SummonPortalBeams(PortalBeamsL, 4, portalBeamsLGUID);

                            if (Creature* stalker = instance->SummonCreature(54506, MarchSoundStalkerL))
                                MarchStalkersL.push_back(stalker->GetGUID());

                            if (Creature* demon = instance->SummonCreature(54927, GuardianDemonSP[0]))
                                guardianDemonsGUID[0] = demon->GetGUID();

                            if (GameObject* crystal = instance->SummonGameObject(FellCrystalGO[0].entry, FellCrystalGO[ID_LEFT].pos))
                            {
                                crystal->setActive(true);
                                felCrystalGOGUID[ID_LEFT] = crystal->GetGUID();
                            }

                            for (uint8 i = 0; i < 3; ++i)
                                if (Creature* guard = instance->SummonCreature(Guards[i].entry, Guards[i].pos))
                                    if (guard->IsAIEnabled())
                                        guard->AI()->SetData(TYPE_LEGION_PORTAL_ID, ID_LEFT);

                            for (uint8 i = 0; i < 3; ++i)
                                if (Creature* crystal = instance->SummonCreature(55917, FelCrystalSP[i]))
                                    crystal->setActive(true);

                            if (Creature* portal = instance->SummonCreature(54513, LegionPortalSP[ID_LEFT]))
                            {
                                legionPortalGUID[0] = portal->GetGUID();
                                portal->setActive(true);
                                portal->CastSpell(portal, 102456, false);
                                portal->CastSpell(portal, 101856, false);
                            }

                            pathState[ID_LEFT] = PATH_STATE_OPEN;
                            portalGuardsCount[ID_LEFT] = 3;
                        }

                        if (storableData[ID_ILLIDAN_HUNTING] < ILLIDAN_HUNTING_SECOND_PORTAL)
                        {
                            SummonPortalBeams(PortalBeamsR, 4, portalBeamsRGUID);

                            for (uint8 i = 0; i < 2; ++i)
                                if (Creature* stalker = instance->SummonCreature(54506, MarchSoundStalkerR[i]))
                                    MarchStalkersR.push_back(stalker->GetGUID());

                            if (Creature* demon = instance->SummonCreature(54927, GuardianDemonSP[1]))
                                guardianDemonsGUID[1] = demon->GetGUID();

                            if (GameObject* crystal = instance->SummonGameObject(FellCrystalGO[ID_RIGHT].entry, FellCrystalGO[ID_RIGHT].pos))
                            {
                                crystal->setActive(true);
                                felCrystalGOGUID[ID_RIGHT] = crystal->GetGUID();
                            }

                            for (uint8 i = 3; i < 6; ++i)
                                if (Creature* guard = instance->SummonCreature(Guards[i].entry, Guards[i].pos))
                                    if (guard->IsAIEnabled())
                                        guard->AI()->SetData(TYPE_LEGION_PORTAL_ID, ID_RIGHT);

                            for (uint8 i = 3; i < 6; ++i)
                                if (Creature* crystal = instance->SummonCreature(55917, FelCrystalSP[i]))
                                    crystal->setActive(true);

                            if (Creature* portal = instance->SummonCreature(54513, LegionPortalSP[ID_RIGHT]))
                            {
                                legionPortalGUID[ID_RIGHT] = portal->GetGUID();
                                portal->setActive(true);
                                portal->CastSpell(portal, 102456, false);
                                portal->CastSpell(portal, 101856, false);
                            }

                            pathState[ID_RIGHT] = PATH_STATE_OPEN;
                            portalGuardsCount[ID_RIGHT] = 3;
                        }
                        else
                            pauseAtSecondPortal = DONE;

                        if (storableData[ID_ILLIDAN_HUNTING] < ILLIDAN_HUNTING_THIRD_PORTAL)
                        {
                            SummonPortalBeams(PortalBeamsC, 26, portalBeamsCGUID);

                            for (uint8 i = 0; i < 5; ++i)
                                if (Creature* stalker = instance->SummonCreature(54506, MarchSoundStalkerC[i]))
                                    MarchStalkersC.push_back(stalker->GetGUID());

                            for (uint8 i = ID_CENTER; i < 4; ++i)
                                if (Creature* demon = instance->SummonCreature(54927, GuardianDemonSP[i]))
                                    guardianDemonsGUID[i] = demon->GetGUID();

                            if (GameObject* crystal = instance->SummonGameObject(FellCrystalGO[ID_CENTER].entry, FellCrystalGO[ID_CENTER].pos))
                            {
                                crystal->setActive(true);
                                felCrystalGOGUID[ID_CENTER] = crystal->GetGUID();
                            }

                            for (uint8 i = 6; i < 9; ++i)
                                if (Creature* guard = instance->SummonCreature(Guards[i].entry, Guards[i].pos))
                                    if (guard->IsAIEnabled())
                                        guard->AI()->SetData(TYPE_LEGION_PORTAL_ID, ID_CENTER);

                            for (uint8 i = 6; i < 9; ++i)
                                if (Creature* crystal = instance->SummonCreature(55917, FelCrystalSP[i]))
                                    crystal->setActive(true);

                            if (Creature* portal = instance->SummonCreature(54506, PortalStalkerSP))
                            {
                                portalStalkerGUID = portal->GetGUID();
                                portal->setActive(true);
                                portal->CastSpell(portal, 102456, false);
                            }

                            if (Creature* portal = instance->SummonCreature(54513, LegionPortalSP[ID_CENTER]))
                            {
                                legionPortalGUID[ID_CENTER] = portal->GetGUID();
                                portal->setActive(true);
                                portal->CastSpell(portal, 102456, false);
                                portal->CastSpell(portal, 101856, false);
                            }

                            pathState[ID_CENTER] = PATH_STATE_OPEN;
                            portalGuardsCount[ID_CENTER] = 3;
                            events.ScheduleEvent(EVENT_SUMMON_LEGION_DEMONS_M, 1000);
                            events.ScheduleEvent(EVENT_CHECK_PLAYERS_INSIDE_DEMONS_PATH, 5000);
                        }

                        if (storableData[ID_ILLIDAN_HUNTING] < ILLIDAN_HUNTING_THIRD_PORTAL_FIRE_WALL)
                        {
                            if (GameObject* door = instance->SummonGameObject(210097, SecondInvisDoorSP))
                            {
                                door->setActive(true);
                                secondInvisDoorGUID = door->GetGUID();
                            }

                            for (uint8 i = 1; i < 3; ++i)
                            {
                                if (GameObject* door = instance->SummonGameObject(210234, FireWallSP[i]))
                                {
                                    door->setActive(true);
                                    fireWallGUID[i] = door->GetGUID();
                                }
                            }

                            if (Creature* demon = instance->SummonCreature(55503, FelguardSP[1]))
                                if (demon->IsAIEnabled())
                                    demon->AI()->SetData(TYPE_LEGION_DEMON_DOOR_GUARD_ID, DATA_SECOND_FIRE_WALL_GUARD);
                        }
                        else
                            fireWallBeforeLastPortalState = DONE;
                    }
                    else
                    {
                        if (Creature* perotharn = instance->SummonCreature(55085, PerotharnSP[2]))
                        {
                            perotharnGUID = perotharn->GetGUID();

                            if (perotharn->IsAIEnabled())
                                perotharn->AI()->DoAction(ACTION_INIT_PRE_FIGHT);
                        }

                        events.RescheduleEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT, 1000);
                    }

                    for (uint8 i = 0; i < 3; ++i)
                    {
                        if (Creature* crystal = instance->SummonCreature(55965, FelCrystalStalkerSP[i]))
                        {
                            crystal->setActive(true);
                            felCrystalStalkerGUID[i] = crystal->GetGUID();
                        }
                    }

                    if (Creature* nozdormu = instance->SummonCreature(55624, NozdormuSP[0]))
                        nozdormuGUID = nozdormu->GetGUID();
                }

                if (GetBossState(TYPE_QUEEN_AZSHARA) != DONE)
                    if (Creature* azshara = instance->SummonCreature(54853, AzsharaSP))
                        azsharaGUID = azshara->GetGUID();

                if (storableData[ID_MANNOROTH_EVENT] != MANNOROTH_EVENT_DONE)
                {
                    if (Creature* alurmi = instance->SummonCreature(57864, AlurmiSP[0]))
                        alurmiGUID = alurmi->GetGUID();
                }
                else
                {
                    instance->SummonCreature(57913, ChromieSP);

                    if (Creature* alurmi = instance->SummonCreature(57864, AlurmiSP[1]))
                    {
                        alurmiGUID = alurmi->GetGUID();
                        alurmi->AddAura(109297, alurmi);
                        alurmi->CastSpell(alurmi, 107493, false);
                    }
                }

                if (GetBossState(TYPE_MANNOROTH) != DONE)
                {
                    if (storableData[ID_MANNOROTH_EVENT] <= MANNOROTH_EVENT_INTRO)
                    {
                        storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_NOT_STARTED;

                        for (uint8 i = 0; i < 15; ++i)
                            if (Creature* creature = instance->SummonCreature(55519, AnnihilatorsSP[i]))
                                annihilatorsGUID[i] = creature->GetGUID();

                        annihilatorsCount = 15;

                        if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[0]))
                            mannorothTyrandeGUID = tyrande->GetGUID();

                        if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[0]))
                            mannorothIllidanGUID = illidan->GetGUID();

                        if (Creature* doombringer = instance->SummonCreature(55510, AbyssalDoombringerSP))
                            abyssalDoombringerGUID = doombringer->GetGUID();
                    }
                    else if (storableData[ID_MANNOROTH_EVENT] == MANNOROTH_EVENT_ANNIHILATORS)
                    {
                        for (uint8 i = 0; i < 15; ++i)
                            if (Creature* creature = instance->SummonCreature(55519, AnnihilatorsSP[i]))
                                annihilatorsGUID[i] = creature->GetGUID();

                        annihilatorsCount = 15;

                        if (Creature* doombringer = instance->SummonCreature(55510, AbyssalDoombringerSP))
                            abyssalDoombringerGUID = doombringer->GetGUID();

                        if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[0]))
                        {
                            mannorothTyrandeGUID = tyrande->GetGUID();

                            if (tyrande->IsAIEnabled())
                                tyrande->AI()->SetData(TYPE_MANNOROTH_EVENT_RELOAD, MANNOROTH_EVENT_ANNIHILATORS);
                        }

                        if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[0]))
                        {
                            mannorothIllidanGUID = illidan->GetGUID();

                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                        }
                    }
                    else if (storableData[ID_MANNOROTH_EVENT] == MANNOROTH_EVENT_DOOMBRINGER)
                    {
                        if (Creature* doombringer = instance->SummonCreature(55510, AbyssalDoombringerSP))
                            abyssalDoombringerGUID = doombringer->GetGUID();

                        if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[1]))
                            mannorothTyrandeGUID = tyrande->GetGUID();

                        if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[1]))
                        {
                            mannorothIllidanGUID = illidan->GetGUID();

                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                        }
                    }
                    else if (storableData[ID_MANNOROTH_EVENT] == MANNOROTH_EVENT_SHADOWBATS)
                    {
                        if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[2]))
                            mannorothTyrandeGUID = tyrande->GetGUID();

                        if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[2]))
                        {
                            mannorothIllidanGUID = illidan->GetGUID();

                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                        }
                    }
                    else if (storableData[ID_MANNOROTH_EVENT] < MANNOROTH_EVENT_DONE)
                    {
                        storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_VAROTHEN;

                        if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[3]))
                            mannorothTyrandeGUID = tyrande->GetGUID();

                        if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[3]))
                        {
                            mannorothIllidanGUID = illidan->GetGUID();

                            if (illidan->IsAIEnabled())
                                illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                        }
                    }

                    if (storableData[ID_MANNOROTH_EVENT] < MANNOROTH_EVENT_DONE)
                    {
                        if (Creature* mannoroth = instance->SummonCreature(54969, MannorothSP))
                            mannorothGUID = mannoroth->GetGUID();

                        if (Creature* varothen = instance->SummonCreature(55419, CaptainVarothenSP))
                            varothenGUID = varothen->GetGUID();

                        if (Creature* portal = instance->SummonCreature(56087, TwistingNetherPortalSP))
                            twistingNetherPortalGUID = portal->GetGUID();
                    }

                    if (Creature* malfurion = instance->SummonCreature(55570, MalfurionSP))
                        mannorothMalfurionGUID = malfurion->GetGUID();
                }
            }

            void RespawnIllidanHunting()
            {
                if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                {
                    if (illidan->IsAIEnabled())
                        illidan->AI()->DoAction(ACTION_PLAYERS_DIED);

                    illidan->DespawnOrUnsummon();
                }

                events.ScheduleEvent(EVENT_RESPAWN_ILLIDAN_HUNTING, 5000);
            }

            void SummonPortalBeams(CreaturetEntrySpawn const * BeamsData, uint8 N, ObjectGuid * BeamsGUID)
            {
                if (Creature* beamA = instance->SummonCreature(BeamsData[0].entry, BeamsData[0].pos))
                {
                    BeamsGUID[0] = beamA->GetGUID();

                    for (uint8 i = 1; i < N; ++i)
                    {
                        if (Creature* beamB = instance->SummonCreature(BeamsData[i].entry, BeamsData[i].pos))
                        {
                            BeamsGUID[i] = beamB->GetGUID();
                            beamA->CastSpell(beamB, 104034, false);
                            beamB->CastSpell(beamB, 104038, false);
                            beamB->CastSpell(beamB, 105192, false);
                            beamA = beamB;
                        }
                    }
                }
            }

            void DisablePortalBeams(ObjectGuid * BeamsGUID, uint8 N)
            {
                for (uint8 i = 0; i < N; ++i)
                {
                    if (Creature* beam = instance->GetCreature(BeamsGUID[i]))
                    {
                        beam->RemoveAura(104034);
                        beam->RemoveAura(104038);
                        beam->CastSpell(beam, 105201, false);
                    }
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case TYPE_PEROTHARN:
                        {
                            switch (state)
                            {
                                case DONE:
                                    {
                                        DespawnCreature(nozdormuGUID);

                                        if (Creature* nozdormu = instance->SummonCreature(55624, NozdormuSP[1]))
                                            nozdormuGUID = nozdormu->GetGUID();

                                        if (GameObject* door = instance->GetGameObject(secondInvisDoorGUID))
                                            door->Delete();

                                        if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                                            if (illidan->IsAIEnabled())
                                                illidan->AI()->DoAction(ACTION_PEROTHARN_DIED);

                                        events.CancelEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT);
                                    }
                                    break;
                                case NOT_STARTED:
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT);
                                    RespawnIllidanHunting();
                                    break;
                            }
                        }
                        break;
                    case TYPE_QUEEN_AZSHARA:
                        {
                            if (state == DONE)
                            {
                                DespawnCreature(nozdormuGUID);

                                if (Creature* nozdormu = instance->SummonCreature(55624, NozdormuSP[2]))
                                    nozdormuGUID = nozdormu->GetGUID();

                                if (GameObject* go = instance->GetGameObject(royalCacheGUID))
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
                    case TYPE_MANNOROTH:
                        {
                            if (state == DONE)
                            {
                                events.CancelEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT);
                                events.ScheduleEvent(EVENT_SPAWN_MANNOROTH_OUTRO_OBJECTS, 15000);
                            }
                        }
                        break;
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_PATH_LEFT_STATUS:
                        pathState[ID_LEFT] = data;
                        break;
                    case TYPE_PATH_CENTER_STATUS:
                        pathState[ID_CENTER] = data;
                        break;
                    case TYPE_PATH_RIGHT_STATUS:
                        pathState[ID_RIGHT] = data;
                        break;
                    case TYPE_PORTAL_GUARD_SLAIN_ID:
                        {
                            --portalGuardsCount[data];

                            if (!portalGuardsCount[data])
                            {
                                if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                                {
                                    if (illidan->IsAIEnabled())
                                    {
                                        switch (data)
                                        {
                                            case 0:
                                                illidan->AI()->SetData(TYPE_PORTAL_L_STATE, DATA_PORTAL_UNPROTECTED);
                                                break;
                                            case 1:
                                                illidan->AI()->SetData(TYPE_PORTAL_R_STATE, DATA_PORTAL_UNPROTECTED);
                                                break;
                                            case 2:
                                                illidan->AI()->SetData(TYPE_PORTAL_C_STATE, DATA_PORTAL_UNPROTECTED);
                                                break;
                                        }
                                    }
                                }
                            }
                        }
                        break;
                    case TYPE_PORTAL_REMOVE_LOCK_ID:
                        {
                            if (Creature* stalker = instance->GetCreature(felCrystalStalkerGUID[data]))
                                stalker->CastSpell(stalker, 98122, false);

                            if (GameObject* crystal = instance->GetGameObject(felCrystalGOGUID[data]))
                                crystal->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                        }
                        break;
                    case TYPE_DEACTIVATE_CRYSTAL_ID:
                        {
                            if (Creature* stalker = instance->GetCreature(felCrystalStalkerGUID[data]))
                                if (stalker->IsAIEnabled())
                                    stalker->AI()->SetData(TYPE_DEACTIVATE_CRYSTAL_ID, data);
                        }
                        break;
                    case TYPE_DESTROYED_CRYSTAL_ID:
                        {
                            if (GameObject* crystal = instance->GetGameObject(felCrystalGOGUID[data]))
                                crystal->Delete();

                            if (Creature* portal = instance->GetCreature(legionPortalGUID[data]))
                                portal->CastSpell(portal, 102457, false);

                            if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                                if (illidan->IsAIEnabled())
                                    illidan->AI()->DoAction(ACTION_PORTAL_CLOSED);

                            switch (data)
                            {
                                case 0:
                                    {
                                        storableData[ID_ILLIDAN_HUNTING] = ILLIDAN_HUNTING_FIRST_PORTAL;
                                        DisablePortalBeams(portalBeamsLGUID, 4);
                                        events.ScheduleEvent(EVENT_CLOSING_PORTAL_L, 5000);

                                        if (Creature* demon = instance->GetCreature(guardianDemonsGUID[0]))
                                            if (demon->IsAIEnabled())
                                                demon->AI()->SetData(TYPE_GUARDIAN_DEMON_ESCAPE_ID, 0);
                                    }
                                    break;
                                case 1:
                                    {
                                        storableData[ID_ILLIDAN_HUNTING] = ILLIDAN_HUNTING_SECOND_PORTAL;
                                        DisablePortalBeams(portalBeamsRGUID, 4);
                                        events.ScheduleEvent(EVENT_CLOSING_PORTAL_R, 5000);

                                        if (Creature* demon = instance->GetCreature(guardianDemonsGUID[1]))
                                            if (demon->IsAIEnabled())
                                                demon->AI()->SetData(TYPE_GUARDIAN_DEMON_ESCAPE_ID, 1);
                                    }
                                    break;
                                case 2:
                                    {
                                        storableData[ID_ILLIDAN_HUNTING] = ILLIDAN_HUNTING_THIRD_PORTAL;
                                        DisablePortalBeams(portalBeamsCGUID, 26);
                                        events.CancelEvent(EVENT_SUMMON_LEGION_DEMONS_M);
                                        events.CancelEvent(EVENT_SUMMON_LEGION_DEMONS_A_F);
                                        events.CancelEvent(EVENT_SUMMON_LEGION_DEMONS_A_S);
                                        events.ScheduleEvent(EVENT_CLOSING_PORTAL_C, 0);

                                        for (uint8 i = 2; i < 4; ++i)
                                            if (Creature* demon = instance->GetCreature(guardianDemonsGUID[i]))
                                                if (demon->IsAIEnabled())
                                                    demon->AI()->SetData(TYPE_GUARDIAN_DEMON_ESCAPE_ID, i);
                                    }
                                    break;
                            }

                            SaveToDB();
                        }
                        break;
                    case TYPE_ILLIDAN_HUNTING_EVENT:
                        {
                            switch (data)
                            {
                                case ILLIDAN_HUNTING_INIT_NOZDORMU:
                                    {
                                        if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_NOT_STARTED)
                                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID))
                                                if (nozdormu->IsAIEnabled())
                                                    nozdormu->AI()->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_NOZDORMU);
                                    }
                                    break;
                                case ILLIDAN_HUNTING_INIT_PEROTHARN:
                                    {
                                        if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_INIT_NOZDORMU)
                                        {
                                            if (Creature* nozdormu = instance->GetCreature(nozdormuGUID))
                                                if (nozdormu->IsAIEnabled())
                                                    nozdormu->AI()->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_PEROTHARN);

                                            if (Creature* perotharn = instance->GetCreature(perotharnGUID))
                                                if (perotharn->IsAIEnabled())
                                                    perotharn->AI()->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_PEROTHARN);
                                        }
                                    }
                                    break;
                                case ILLIDAN_HUNTING_INIT_ILLIDAN:
                                    {
                                        if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_INIT_PEROTHARN)
                                        {
                                            storableData[ID_ILLIDAN_HUNTING] = data;

                                            if (Creature* perotharn = instance->SummonCreature(55085, PerotharnSP[1]))
                                                perotharnGUID = perotharn->GetGUID();
                                        }

                                        if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                                            if (illidan->IsAIEnabled())
                                                illidan->AI()->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_INIT_ILLIDAN);
                                    }
                                    return;
                                case ILLIDAN_HUNTING_IN_PROGRESS:
                                    events.RescheduleEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT, 1000);
                                    break;
                                case ILLIDAN_HUNTING_DONE:
                                    {
                                        if (Creature* perotharn = instance->GetCreature(perotharnGUID))
                                            if (perotharn->IsAIEnabled())
                                                perotharn->AI()->SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_DONE);

                                        HandleGameObject(palaceDoorGUID, false);
                                    }
                                    break;
                                case ILLIDAN_HUNTING_RELOAD:
                                    events.RescheduleEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT, 1000);
                                    return;
                            }

                            storableData[ID_ILLIDAN_HUNTING] = data;
                            SaveToDB();
                        }
                        break;
                    case TYPE_PEROTHARN_ENTRANCE_INTRO:
                        {
                            switch (data)
                            {
                                case SPECIAL:
                                    {
                                        if (Creature* felguard = instance->GetCreature(felguardGUID))
                                            felguard->HandleEmoteCommand(EMOTE_ONESHOT_SALUTE);
                                    }
                                    break;
                                case TO_BE_DECIDED:
                                    {
                                        for (uint8 i = 0; i < 3; ++i)
                                        {
                                            if (Creature* guard = instance->GetCreature(fireWallGuardsGUID[i]))
                                            {
                                                guard->GetMotionMaster()->MoveSplinePath(i, false, false, 0.f, false, false);
                                                guard->DespawnOrUnsummon(guard->GetSplineDuration());
                                            }
                                        }

                                        if (Creature* felguard = instance->GetCreature(felguardGUID))
                                            if (felguard->IsAIEnabled())
                                                felguard->AI()->SetData(TYPE_PEROTHARN_ENTRANCE_INTRO, TO_BE_DECIDED);
                                    }
                                    break;
                                case DONE:
                                    HandleGameObject(fireWallGUID[0], false);
                                    break;
                            }
                        }
                        break;
                    case TYPE_SLAIN_DEMON_DOOR_GUARD_ID:
                        {
                            if (data == 0)
                            {
                                if (GameObject* door = instance->GetGameObject(fireWallGUID[0]))
                                    door->Delete();

                                if (GameObject* door = instance->GetGameObject(firstInvisDoorGUID))
                                    door->Delete();
                            }
                            else if (data == 1)
                            {
                                fireWallBeforeLastPortalState = DONE;
                                SetData(TYPE_ILLIDAN_HUNTING_EVENT, ILLIDAN_HUNTING_THIRD_PORTAL_FIRE_WALL);

                                for (uint8 i = 1; i < 3; ++i)
                                    if (GameObject* door = instance->GetGameObject(fireWallGUID[i]))
                                        door->Delete();

                                if (Creature* illidan = instance->GetCreature(illidanHuntingGUID))
                                    if (illidan->IsAIEnabled())
                                        illidan->AI()->SetData(TYPE_FIRE_WALL_LAST_PORTAL, DONE);
                            }
                        }
                        break;
                    case TYPE_PAUSE_AT_SECOND_PORTAL:
                        pauseAtSecondPortal = data;
                        break;
                    case TYPE_MANNOROTH_EVENT:
                        {
                            switch (data)
                            {
                                case MANNOROTH_EVENT_INTRO:
                                case MANNOROTH_EVENT_DOOMBRINGER:
                                case MANNOROTH_EVENT_SHADOWBATS:
                                case MANNOROTH_EVENT_MANNOROTH:
                                    {
                                        storableData[ID_MANNOROTH_EVENT] = data;
                                        events.RescheduleEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT, 1000);

                                        if (Creature* illidan = instance->GetCreature(mannorothIllidanGUID))
                                            if (illidan->IsAIEnabled())
                                                illidan->AI()->SetData(TYPE_MANNOROTH_EVENT, data);
                                    }
                                    break;
                                case MANNOROTH_EVENT_VAROTHEN:
                                    {
                                        storableData[ID_MANNOROTH_EVENT] = data;
                                        events.RescheduleEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT, 1000);

                                        if (Creature* illidan = instance->GetCreature(mannorothIllidanGUID))
                                            if (illidan->IsAIEnabled())
                                                illidan->AI()->SetData(TYPE_MANNOROTH_EVENT, data);

                                        if (Creature* mannoroth = instance->GetCreature(mannorothGUID))
                                            if (mannoroth->IsAIEnabled())
                                                mannoroth->AI()->SetData(TYPE_MANNOROTH_EVENT, data);
                                    }
                                    break;
                                case MANNOROTH_EVENT_ANNIHILATORS_SPECIAL:
                                    {
                                        if (Creature* illidan = instance->GetCreature(mannorothIllidanGUID))
                                        {
                                            for (uint8 i = 0; i < 15; ++i)
                                            {
                                                if (Creature* annihilator = instance->GetCreature(annihilatorsGUID[i]))
                                                {
                                                    if (annihilator->IsAlive())
                                                    {
                                                        illidan->SetInCombatWith(annihilator);
                                                        illidan->AddThreat(annihilator, 0.0f);
                                                    }
                                                }
                                            }
                                        }
                                    }
                                    return;
                                case MANNOROTH_EVENT_INITIALIZE:
                                    events.RescheduleEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT, 1000);
                                    return;
                                case MANNOROTH_EVENT_DONE:
                                    {
                                        storableData[ID_MANNOROTH_EVENT] = data;

                                        if (Creature* illidan = instance->GetCreature(mannorothIllidanGUID))
                                            if (illidan->IsAIEnabled())
                                                illidan->AI()->SetData(TYPE_MANNOROTH_EVENT, data);

                                        if (Creature* portal = instance->GetCreature(twistingNetherPortalGUID))
                                            if (portal->IsAIEnabled())
                                                portal->AI()->SetData(TYPE_MANNOROTH_EVENT, data);
                                    }
                                    break;
                                case MANNOROTH_EVENT_FAIL:
                                    ReloadMannorothEvent();
                                    events.CancelEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT);
                                    break;
                                default:
                                    storableData[ID_MANNOROTH_EVENT] = data;
                                    break;
                            }

                            SaveToDB();
                        }
                        break;
                    case TYPE_DOOMGUARD_ANNIHILATOR:
                        {
                            switch (data)
                            {
                                case IN_PROGRESS:
                                    annihilatorEvent = data;
                                    break;
                                case DONE:
                                    {
                                        --annihilatorsCount;

                                        if (!annihilatorsCount)
                                            SetData(TYPE_MANNOROTH_EVENT, MANNOROTH_EVENT_DOOMBRINGER);
                                    }
                                    break;
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_PATH_LEFT_STATUS: return pathState[ID_LEFT];
                    case TYPE_PATH_CENTER_STATUS: return pathState[ID_CENTER];
                    case TYPE_PATH_RIGHT_STATUS: return pathState[ID_RIGHT];
                    case TYPE_PORTAL_L_STATE: return portalGuardsCount[ID_LEFT] ? DATA_PORTAL_PROTECTED : DATA_PORTAL_UNPROTECTED;
                    case TYPE_PORTAL_R_STATE: return portalGuardsCount[ID_RIGHT] ? DATA_PORTAL_PROTECTED : DATA_PORTAL_UNPROTECTED;
                    case TYPE_PORTAL_C_STATE: return portalGuardsCount[ID_CENTER] ? DATA_PORTAL_PROTECTED : DATA_PORTAL_UNPROTECTED;
                    case TYPE_ILLIDAN_HUNTING_EVENT: return storableData[ID_ILLIDAN_HUNTING];
                    case TYPE_FIRE_WALL_LAST_PORTAL: return fireWallBeforeLastPortalState;
                    case TYPE_PAUSE_AT_SECOND_PORTAL: return pauseAtSecondPortal;
                    case TYPE_MANNOROTH_EVENT: return storableData[ID_MANNOROTH_EVENT];
                    case TYPE_DOOMGUARD_ANNIHILATOR: return annihilatorEvent;
                }

                return 0;
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                switch (type)
                {
                    case TYPE_TROUBLEMAKER_GUID:
                        {
                            if (Unit* troublemaker = instance->GetCreature(data))
                                DemonAttackTarget(troublemaker);
                        }
                        break;
                    case TYPE_DOOMGUARD_ANNIHILATOR_ATTACKER:
                        {
                            if (Unit* troublemaker = instance->GetCreature(data))
                            {
                                for (uint8 i = 0; i < 15; ++i)
                                {
                                    if (Creature* annihilator = instance->GetCreature(annihilatorsGUID[i]))
                                    {
                                        if (annihilator->IsAlive() && !annihilator->IsInCombat())
                                        {
                                            annihilator->SetInCombatWith(troublemaker);
                                            troublemaker->SetInCombatWith(annihilator);
                                            annihilator->AddThreat(troublemaker, 0.0f);
                                            troublemaker->AddThreat(annihilator, 0.0f);
                                            annihilator->SetInCombatWithZone();
                                        }
                                    }
                                }
                            }

                            annihilatorEvent = NOT_STARTED;
                        }
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ILLIDAN_HUNTING: return illidanHuntingGUID;
                    case TYPE_PEROTHARN: return perotharnGUID;
                    case TYPE_MANNOROTH_MALFURION: return mannorothMalfurionGUID;
                    case TYPE_MANNOROTH_LLIDAN: return mannorothIllidanGUID;
                    case TYPE_MANNOROTH_TYRANDE: return mannorothTyrandeGUID;
                    case TYPE_MANNOROTH_DOOMBRINGER: return abyssalDoombringerGUID;
                    case TYPE_MANNOROTH: return mannorothGUID;
                    case TYPE_MANNOROTH_VAROTHEN: return varothenGUID;
                }

                return ObjectGuid::Empty;
            }

            void DemonAttackTarget(Unit* target)
            {
                if (target->HasAura(102561))
                    return;

                float dist = std::numeric_limits<float>::max();
                Creature* demon = NULL;

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* m_demon = instance->GetCreature(guardianDemonsGUID[i]))
                    {
                        float m_dist = m_demon->GetExactDist2dSq(target);

                        if (m_dist < dist && !m_demon->HasUnitState(UNIT_STATE_CASTING))
                        {
                            dist = m_dist;
                            demon = m_demon;
                        }
                    }
                }

                if (demon && demon->IsAIEnabled())
                    demon->Attack(target, true);
            }

            void CheckPlayersInRectangle(const float (&rectangle)[4][3])
            {
                G3D::Vector3 v0(rectangle[0][0], rectangle[0][1], rectangle[0][2]);
                G3D::Vector3 v1(rectangle[1][0], rectangle[1][1], rectangle[1][2]);
                G3D::Vector3 v2(rectangle[2][0], rectangle[2][1], rectangle[2][2]);
                G3D::Vector3 v3(rectangle[3][0], rectangle[3][1], rectangle[3][2]);

                G3D::Plane plane(v0, v1, v2);

                Map::PlayerList const &players = instance->GetPlayers();

                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        if (!player->IsAlive() || player->IsGameMaster())
                            continue;

                        float x, y, z;
                        player->GetPosition(x, y, z);
                        G3D::Vector3 location(x, y, z);

                        if (G3D::CollisionDetection::isPointInsideRectangle(v0, v1, v2, v3, plane.normal(), location))
                            DemonAttackTarget(player);
                    }
                }
            }

            void PlayDemonMarch(GuidList const & stalkers)
            {
                for (auto itr = stalkers.begin(); itr != stalkers.end(); ++itr)
                    if (Creature* stalker = instance->GetCreature(*itr))
                        stalker->CastSpell(stalker, 110249, false);
            }

            void ReloadMannorothEvent()
            {
                DespawnCreature(mannorothMalfurionGUID);

                if (Creature* malfurion = instance->SummonCreature(55570, MalfurionSP))
                    mannorothMalfurionGUID = malfurion->GetGUID();

                switch (storableData[ID_MANNOROTH_EVENT])
                {
                    case MANNOROTH_EVENT_NOT_STARTED:
                        {
                            DespawnCreature(mannorothIllidanGUID);
                            DespawnCreature(mannorothTyrandeGUID);
                            DespawnCreature(abyssalDoombringerGUID);
                            DespawnCreature(mannorothGUID);
                            DespawnCreature(varothenGUID);

                            for (uint8 i = 0; i < 15; ++i)
                                DespawnCreature(annihilatorsGUID[i]);

                            for (uint8 i = 0; i < 15; ++i)
                                if (Creature* creature = instance->SummonCreature(55519, AnnihilatorsSP[i]))
                                    annihilatorsGUID[i] = creature->GetGUID();

                            annihilatorsCount = 15;

                            if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[0]))
                                mannorothTyrandeGUID = tyrande->GetGUID();

                            if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[0]))
                                mannorothIllidanGUID = illidan->GetGUID();

                            if (Creature* doombringer = instance->SummonCreature(55510, AbyssalDoombringerSP))
                                abyssalDoombringerGUID = doombringer->GetGUID();

                            if (Creature* mannoroth = instance->SummonCreature(54969, MannorothSP))
                                mannorothGUID = mannoroth->GetGUID();

                            if (Creature* varothen = instance->SummonCreature(55419, CaptainVarothenSP))
                                varothenGUID = varothen->GetGUID();
                        }
                        break;
                    case MANNOROTH_EVENT_INTRO:
                        {
                            storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_NOT_STARTED;
                            DespawnCreature(mannorothIllidanGUID);
                            DespawnCreature(mannorothTyrandeGUID);

                            for (uint8 i = 0; i < 15; ++i)
                                DespawnCreature(annihilatorsGUID[i]);

                            for (uint8 i = 0; i < 15; ++i)
                                if (Creature* creature = instance->SummonCreature(55519, AnnihilatorsSP[i]))
                                    annihilatorsGUID[i] = creature->GetGUID();

                            annihilatorsCount = 15;

                            if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[0]))
                                mannorothTyrandeGUID = tyrande->GetGUID();

                            if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[0]))
                                mannorothIllidanGUID = illidan->GetGUID();
                        }
                        break;
                    case MANNOROTH_EVENT_ANNIHILATORS:
                        {
                            DespawnCreature(mannorothIllidanGUID);
                            DespawnCreature(mannorothTyrandeGUID);

                            for (uint8 i = 0; i < 15; ++i)
                                DespawnCreature(annihilatorsGUID[i]);

                            for (uint8 i = 0; i < 15; ++i)
                                if (Creature* creature = instance->SummonCreature(55519, AnnihilatorsSP[i]))
                                    annihilatorsGUID[i] = creature->GetGUID();

                            annihilatorsCount = 15;

                            if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[0]))
                            {
                                mannorothTyrandeGUID = tyrande->GetGUID();

                                if (tyrande->IsAIEnabled())
                                    tyrande->AI()->SetData(TYPE_MANNOROTH_EVENT_RELOAD, MANNOROTH_EVENT_ANNIHILATORS);
                            }

                            if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[0]))
                            {
                                mannorothIllidanGUID = illidan->GetGUID();

                                if (illidan->IsAIEnabled())
                                    illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                            }
                        }
                        break;
                    case MANNOROTH_EVENT_DOOMBRINGER:
                        {
                            DespawnCreature(mannorothIllidanGUID);
                            DespawnCreature(mannorothTyrandeGUID);

                            if (Creature* doombringer = instance->GetCreature(abyssalDoombringerGUID))
                            {
                                if (doombringer->IsAIEnabled())
                                    doombringer->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                doombringer->DespawnOrUnsummon();
                            }

                            if (Creature* doombringer = instance->SummonCreature(55510, AbyssalDoombringerSP))
                                abyssalDoombringerGUID = doombringer->GetGUID();

                            if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[1]))
                                mannorothTyrandeGUID = tyrande->GetGUID();

                            if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[1]))
                            {
                                mannorothIllidanGUID = illidan->GetGUID();

                                if (illidan->IsAIEnabled())
                                    illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                            }
                        }
                        break;
                    case MANNOROTH_EVENT_SHADOWBATS:
                        {
                            DespawnCreature(mannorothIllidanGUID);
                            DespawnCreature(mannorothTyrandeGUID);

                            if (Creature* varothen = instance->GetCreature(varothenGUID))
                            {
                                if (varothen->IsAIEnabled())
                                    varothen->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                varothen->DespawnOrUnsummon();
                            }

                            if (Creature* varothen = instance->SummonCreature(55419, CaptainVarothenSP))
                                varothenGUID = varothen->GetGUID();

                            if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[2]))
                                mannorothTyrandeGUID = tyrande->GetGUID();

                            if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[2]))
                            {
                                mannorothIllidanGUID = illidan->GetGUID();

                                if (illidan->IsAIEnabled())
                                    illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                            }
                        }
                        break;
                    case MANNOROTH_EVENT_MANNOROTH:
                    case MANNOROTH_EVENT_MANNOROTH_PHASE_2:
                        storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_VAROTHEN;
                    case MANNOROTH_EVENT_VAROTHEN:
                        {
                            if (Creature* mannoroth = instance->GetCreature(mannorothGUID))
                            {
                                if (mannoroth->IsAIEnabled())
                                    mannoroth->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                mannoroth->DespawnOrUnsummon();
                            }

                            if (Creature* varothen = instance->GetCreature(varothenGUID))
                            {
                                if (varothen->IsAIEnabled())
                                    varothen->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                varothen->DespawnOrUnsummon();
                            }

                            if (Creature* tyrande = instance->GetCreature(mannorothTyrandeGUID))
                            {
                                if (tyrande->IsAIEnabled())
                                    tyrande->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                tyrande->DespawnOrUnsummon();
                            }

                            if (Creature* illidan = instance->GetCreature(mannorothIllidanGUID))
                            {
                                if (illidan->IsAIEnabled())
                                    illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_FAIL);

                                illidan->DespawnOrUnsummon();
                            }

                            events.ScheduleEvent(EVENT_RELOAD_MANNOROTH_ENCOUNTER, 5000);
                        }
                        break;
                }
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/)
            {
                if (eventId == 29493)
                    if (Creature* mannoroth = instance->GetCreature(mannorothGUID))
                        if (mannoroth->IsAIEnabled())
                            mannoroth->AI()->DoAction(ACTION_MANNOROTH_NETHER_PORTAL);
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_LEGION_DEMONS_M:
                            {
                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonL))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_C_L);

                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonR))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_C_R);

                                if (pathState[ID_LEFT] == PATH_STATE_OPEN)
                                    PlayDemonMarch(MarchStalkersL);

                                if (pathState[ID_RIGHT] == PATH_STATE_OPEN)
                                    PlayDemonMarch(MarchStalkersR);

                                if (pathState[ID_CENTER] == PATH_STATE_OPEN)
                                    PlayDemonMarch(MarchStalkersC);

                                events.ScheduleEvent(EVENT_SUMMON_LEGION_DEMONS_A_F, 1000);
                            }
                            break;
                        case EVENT_SUMMON_LEGION_DEMONS_A_F:
                            {
                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonL))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_L_R);

                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonR))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_R_R);

                                events.ScheduleEvent(EVENT_SUMMON_LEGION_DEMONS_A_S, 1000);
                            }
                            break;
                        case EVENT_SUMMON_LEGION_DEMONS_A_S:
                            {
                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonL))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_L_L);

                                if (Creature* demon = instance->SummonCreature(54500, LegionDemonR))
                                    if (demon->IsAIEnabled())
                                        demon->AI()->SetData(TYPE_LEGION_DEMON_ID, DATA_LEGION_DEMON_R_L);

                                events.ScheduleEvent(EVENT_SUMMON_LEGION_DEMONS_M, 1000);
                            }
                            break;
                        case EVENT_CHECK_PLAYERS_INSIDE_DEMONS_PATH:
                            {
                                if (pathState[ID_LEFT] == PATH_STATE_OPEN)
                                    CheckPlayersInRectangle(PathRectangleLeft);

                                if (pathState[ID_CENTER] == PATH_STATE_OPEN)
                                    CheckPlayersInRectangle(PathRectangleCenter);

                                if (pathState[ID_RIGHT] == PATH_STATE_OPEN)
                                    CheckPlayersInRectangle(PathRectangleRight);

                                events.ScheduleEvent(EVENT_CHECK_PLAYERS_INSIDE_DEMONS_PATH, 500);
                            }
                            break;
                        case EVENT_CLOSING_PORTAL_L:
                            pathState[ID_LEFT] = PATH_STATE_CLOSED;
                            events.ScheduleEvent(EVENT_CLOSE_PORTAL_L, 21000);
                            break;
                        case EVENT_CLOSING_PORTAL_R:
                            pathState[ID_RIGHT] = PATH_STATE_CLOSED;
                            events.ScheduleEvent(EVENT_CLOSE_PORTAL_R, 21000);
                            break;
                        case EVENT_CLOSING_PORTAL_C:
                            {
                                if (Creature* portal = instance->GetCreature(portalStalkerGUID))
                                    portal->CastSpell(portal, 102457, false);

                                pathState[ID_CENTER] = PATH_STATE_CLOSED;
                                events.ScheduleEvent(EVENT_SUMMON_PEROTHARN, 1500);
                                events.ScheduleEvent(EVENT_CLOSE_PORTAL_C, 52500);
                                events.ScheduleEvent(EVENT_CLOSE_SUMMONING_PORTAL, 75000);
                            }
                            break;
                        case EVENT_CLOSE_PORTAL_L:
                            {
                                if (Creature* portal = instance->GetCreature(legionPortalGUID[0]))
                                {
                                    portal->RemoveAllAuras();
                                    portal->DespawnOrUnsummon(2000);
                                }
                            }
                            break;
                        case EVENT_CLOSE_PORTAL_R:
                            {
                                if (Creature* portal = instance->GetCreature(legionPortalGUID[1]))
                                {
                                    portal->RemoveAllAuras();
                                    portal->DespawnOrUnsummon(2000);
                                }
                            }
                            break;
                        case EVENT_CLOSE_PORTAL_C:
                            {
                                if (Creature* portal = instance->GetCreature(legionPortalGUID[2]))
                                {
                                    portal->RemoveAllAuras();
                                    portal->DespawnOrUnsummon(2000);
                                }
                            }
                            break;
                        case EVENT_CLOSE_SUMMONING_PORTAL:
                            {
                                if (Creature* portal = instance->GetCreature(portalStalkerGUID))
                                {
                                    portal->RemoveAllAuras();
                                    portal->DespawnOrUnsummon(2000);
                                }
                            }
                            break;
                        case EVENT_SUMMON_PEROTHARN:
                            {
                                if (Creature* perotharn = instance->GetCreature(perotharnGUID))
                                    if (perotharn->IsAIEnabled())
                                        perotharn->AI()->DoAction(ACTION_ALL_PORTALS_CLOSED);
                            }
                            break;
                        case EVENT_CHECK_PLAYERS_PEROTHARN_EVENT:
                            {
                                bool playerFound = false;

                                Map::PlayerList const &players = instance->GetPlayers();

                                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) || player->IsGameMaster())
                                            continue;

                                        playerFound = true;

                                        if (!player->IsInCombat() && !player->IsBeingTeleported())
                                        {
                                            if (!player->HasAura(102994))
                                                player->CastSpell(player, 102994, true);
                                            else if (Pet* pet = player->GetPet())
                                                if (pet->IsAlive() && !pet->HasAura(110231))
                                                    player->CastSpell(pet, 110231, true);
                                        }
                                    }
                                }

                                if (!playerFound)
                                {
                                    if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_DONE)
                                    {
                                        if (Creature* perotharn = instance->GetCreature(perotharnGUID))
                                            if (perotharn->IsAIEnabled() && perotharn->IsInCombat())
                                                perotharn->AI()->EnterEvadeMode();

                                        if (pathState[ID_LEFT] == PATH_STATE_CLOSED && portalGuardsCount[ID_LEFT] > 0)
                                            pathState[ID_LEFT] = PATH_STATE_OPEN;
                                    }
                                    else
                                        RespawnIllidanHunting();
                                }
                                else
                                    events.ScheduleEvent(EVENT_CHECK_PLAYERS_PEROTHARN_EVENT, 1000);
                            }
                            break;
                        case EVENT_CHECK_PLAYERS_MANNOROTH_EVENT:
                            {
                                if (Creature* mannoroth = instance->GetCreature(mannorothGUID))
                                {
                                    Map::PlayerList const &players = instance->GetPlayers();

                                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                                    {
                                        if (Player* player = itr->GetSource())
                                        {
                                            if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) ||
                                                !(mannoroth->canCreatureAttack(player) && mannoroth->IsValidAttackTarget(player)))
                                                continue;

                                            events.ScheduleEvent(EVENT_CHECK_PLAYERS_MANNOROTH_EVENT, 1000);
                                            return;
                                        }
                                    }
                                }

                                ReloadMannorothEvent();
                            }
                            break;
                        case EVENT_SPAWN_MANNOROTH_OUTRO_OBJECTS:
                            {
                                if (GameObject* go = instance->GetGameObject(mannorothCacheGUID))
                                {
                                    if (!go->isSpawned())
                                    {
                                        go->SetRespawnTime(7 * DAY);
                                        go->SetLootRecipient(GetValidLootRecipient());
                                    }
                                }

                                instance->SummonCreature(57913, ChromieSP);

                                if (Creature* alurmi = instance->GetCreature(alurmiGUID))
                                    alurmi->DespawnOrUnsummon();

                                if (Creature* alurmi = instance->SummonCreature(57864, AlurmiSP[1]))
                                {
                                    alurmiGUID = alurmi->GetGUID();
                                    alurmi->AddAura(109297, alurmi);
                                    alurmi->CastSpell(alurmi, 107493, false);
                                }
                            }
                            break;
                        case EVENT_RELOAD_MANNOROTH_ENCOUNTER:
                            {
                                if (Creature* mannoroth = instance->SummonCreature(54969, MannorothSP))
                                    mannorothGUID = mannoroth->GetGUID();

                                if (Creature* varothen = instance->SummonCreature(55419, CaptainVarothenSP))
                                    varothenGUID = varothen->GetGUID();

                                if (Creature* tyrande = instance->SummonCreature(55524, TyrandeSP[3]))
                                    mannorothTyrandeGUID = tyrande->GetGUID();

                                if (Creature* illidan = instance->SummonCreature(55532, IllidanVarothenSP[3]))
                                {
                                    mannorothIllidanGUID = illidan->GetGUID();

                                    if (illidan->IsAIEnabled())
                                        illidan->AI()->DoAction(ACTION_MANNOROTH_EVENT_RELOAD);
                                }
                            }
                            break;
                        case EVENT_RESPAWN_ILLIDAN_HUNTING:
                            {
                                uint8 positionId = 0;

                                switch (storableData[ID_ILLIDAN_HUNTING])
                                {
                                    case ILLIDAN_HUNTING_IN_PROGRESS:
                                        positionId = 1;
                                        break;
                                    case ILLIDAN_HUNTING_FIRST_PORTAL:
                                        positionId = 2;
                                        break;
                                    case ILLIDAN_HUNTING_SECOND_PORTAL:
                                        positionId = 3;
                                        break;
                                    case ILLIDAN_HUNTING_THIRD_PORTAL_FIRE_WALL:
                                        positionId = 4;
                                        break;
                                    case ILLIDAN_HUNTING_THIRD_PORTAL:
                                        positionId = 5;
                                        break;
                                    case ILLIDAN_HUNTING_DONE:
                                        positionId = 6;
                                        break;
                                    default:
                                        positionId = 0;
                                        break;
                                }

                                if (Creature* illidan = instance->SummonCreature(55500, IllidanHuntingSP[positionId]))
                                {
                                    illidanHuntingGUID = illidan->GetGUID();

                                    if (illidan->IsAIEnabled() && storableData[ID_ILLIDAN_HUNTING] >= ILLIDAN_HUNTING_IN_PROGRESS)
                                        illidan->AI()->DoAction(ACTION_ILLIDAN_HUNTING_EVENT_RELOAD);
                                }
                            }
                            break;
                    }
                }
            }

            void OnPlayerEnter(Player* player) override
            {
                player->CastSpell(player, 108424, true);
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 210025:
                        royalCacheGUID = go->GetGUID();
                        break;
                    case 209541:
                        mannorothCacheGUID = go->GetGUID();
                        break;
                    case 209937:
                        {
                            palaceDoorGUID = go->GetGUID();

                            if (storableData[ID_ILLIDAN_HUNTING] == ILLIDAN_HUNTING_DONE)
                                HandleGameObject(palaceDoorGUID, false, go);
                        }
                        break;
                }
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "W E " << GetBossSaveData();

                for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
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

                if (dataHead1 == 'W' && dataHead2 == 'E')
                {
                    for (uint8 i = 0; i < EncounterCount; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                    for (uint8 i = 0; i < ID_MAX_EVENT_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        storableData[i] = tmpState;
                    }

                    if (storableData[ID_ILLIDAN_HUNTING] < ILLIDAN_HUNTING_IN_PROGRESS || storableData[ID_ILLIDAN_HUNTING] > ILLIDAN_HUNTING_DONE)
                        storableData[ID_ILLIDAN_HUNTING] = ILLIDAN_HUNTING_NOT_STARTED;

                    if (storableData[ID_MANNOROTH_EVENT] < MANNOROTH_EVENT_ANNIHILATORS || storableData[ID_MANNOROTH_EVENT] > MANNOROTH_EVENT_DONE)
                        storableData[ID_MANNOROTH_EVENT] = MANNOROTH_EVENT_NOT_STARTED;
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

void AddSC_instance_well_of_eternity()
{
    new instance_well_of_eternity();
}

