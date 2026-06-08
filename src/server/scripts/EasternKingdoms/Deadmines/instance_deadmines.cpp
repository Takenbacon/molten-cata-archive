#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "Vehicle.h"
#include "SpellScript.h"
#include "ScriptedGossip.h"
#include "CreatureTextMgr.h"
#include "deadmines.h"

DoorData const doorData[] =
{
    {13965,  TYPE_GLUBTOK,           DOOR_TYPE_PASSAGE,   BOUNDARY_NONE},
    {17153,  TYPE_HELIX_GEARBREAKER, DOOR_TYPE_ROOM,      BOUNDARY_NONE},
    {16400,  TYPE_HELIX_GEARBREAKER, DOOR_TYPE_PASSAGE,   BOUNDARY_NONE},
    {17154,  TYPE_FOE_REAPER_5000,   DOOR_TYPE_ROOM,      BOUNDARY_NONE},
    {16399,  TYPE_FOE_REAPER_5000,   DOOR_TYPE_PASSAGE,   BOUNDARY_NONE},
    {0,      0,                      DOOR_TYPE_ROOM,      BOUNDARY_NONE},
};

const Position EngineerSP = { -208.083f, -606.835f, 28.4378f, 6.104f };

const Position NigtmaresGlubtokFireSP[41] =
{
    { -181.2379f, -555.3177f, 19.38980f, 0.3141593f },
    { -185.2083f, -562.4844f, 19.38980f, 0.9599311f },
    { -187.3333f, -550.8143f, 19.38980f, 3.3859390f },
    { -194.1302f, -548.3055f, 19.38980f, 4.1538830f },
    { -205.3056f, -563.6285f, 21.06016f, 5.2534410f },
    { -214.8958f, -546.7136f, 19.38980f, 4.7123890f },
    { -207.8004f, -570.6441f, 21.06016f, 1.7627830f },
    { -221.4653f, -549.9358f, 19.38980f, 3.2114060f },
    { -229.9635f, -559.2552f, 19.38980f, 0.0000000f },
    { -216.8438f, -568.9011f, 21.06016f, 3.9095380f },
    { -235.9045f, -563.3906f, 19.38980f, 0.0000000f },
    { -226.6736f, -580.8316f, 20.43056f, 2.7750740f },
    { -227.5226f, -595.1979f, 20.42358f, 4.2062440f },
    { -215.0399f, -576.3941f, 21.06016f, 3.7350050f },
    { -210.5920f, -583.4739f, 21.06016f, 0.0000000f },
    { -225.6962f, -601.3871f, 21.82762f, 4.5553090f },
    { -220.4879f, -596.3820f, 21.95116f, 0.0000000f },
    { -221.8629f, -607.2205f, 23.75420f, 4.9392820f },
    { -215.7205f, -608.4722f, 25.87703f, 2.5307270f },
    { -216.5399f, -602.6528f, 24.88029f, 2.6878070f },
    { -210.7431f, -603.2813f, 27.17259f, 4.9043750f },
    { -201.9757f, -611.8663f, 30.62297f, 2.8972470f },
    { -197.1007f, -609.7257f, 32.38494f, 0.0000000f },
    { -191.2205f, -581.4965f, 21.06015f, 2.0071290f },
    { -198.4653f, -580.7570f, 21.06015f, 0.8901179f },
    { -196.5504f, -587.7031f, 21.06015f, 1.2740900f },
    { -241.5938f, -578.6858f, 19.38980f, 2.7750740f },
    { -226.1615f, -573.8021f, 20.40991f, 5.2185340f },
    { -220.6250f, -577.9618f, 21.06016f, 2.5132740f },
    { -186.9792f, -556.8472f, 19.38980f, 4.1538830f },
    { -201.2240f, -570.6788f, 21.06016f, 3.5779250f },
    { -196.8767f, -574.9688f, 21.06016f, 4.2935100f },
    { -228.5920f, -553.1684f, 19.38980f, 5.5501470f },
    { -192.2031f, -595.9636f, 36.37407f, 2.8099800f },
    { -178.2031f, -594.9965f, 40.65010f, 4.4156830f },
    { -183.4236f, -577.2674f, 46.87183f, 3.9444440f },
    { -184.6528f, -572.3663f, 49.27317f, 3.1590460f },
    { -190.4774f, -552.2778f, 51.31293f, 5.3058010f },
    { -195.6267f, -550.4393f, 51.31293f, 3.7524580f },
    { -187.9531f, -567.0469f, 51.31293f, 5.3058010f },
    { -209.7257f, -557.1042f, 51.31293f, 3.5255650f },
};

const Position NigtmaresSkitterlingSP[92] =
{
    { -199.312f, -578.200f, 21.0602f, 0.f },
    { -184.962f, -552.913f, 19.3898f, 0.f },
    { -190.109f, -557.472f, 19.3898f, 0.f },
    { -195.964f, -560.889f, 20.5814f, 0.f },
    { -202.406f, -563.134f, 21.0602f, 0.f },
    { -192.116f, -550.102f, 19.3898f, 0.f },
    { -196.240f, -553.693f, 19.3898f, 0.f },
    { -200.872f, -557.252f, 19.3898f, 0.f },
    { -208.929f, -563.609f, 21.0602f, 0.f },
    { -211.984f, -569.542f, 21.0602f, 0.f },
    { -224.274f, -592.792f, 20.2958f, 0.f },
    { -230.377f, -592.858f, 19.3898f, 0.f },
    { -234.061f, -598.000f, 19.9506f, 0.f },
    { -236.512f, -591.991f, 19.3898f, 0.f },
    { -226.521f, -587.257f, 19.5327f, 0.f },
    { -232.451f, -586.252f, 19.3898f, 0.f },
    { -238.802f, -584.859f, 19.3898f, 0.f },
    { -238.906f, -578.153f, 19.3898f, 0.f },
    { -231.880f, -578.568f, 19.3898f, 0.f },
    { -231.566f, -572.198f, 19.3898f, 0.f },
    { -237.580f, -571.590f, 19.3898f, 0.f },
    { -236.571f, -565.557f, 19.3898f, 0.f },
    { -219.708f, -588.609f, 21.0602f, 0.f },
    { -213.464f, -591.625f, 21.0602f, 0.f },
    { -207.654f, -594.809f, 21.0602f, 0.f },
    { -201.259f, -593.309f, 21.0602f, 0.f },
    { -199.335f, -586.795f, 21.0602f, 0.f },
    { -206.078f, -588.071f, 21.0602f, 0.f },
    { -213.200f, -585.125f, 21.0602f, 0.f },
    { -181.401f, -561.684f, 19.3898f, 0.f },
    { -185.762f, -566.606f, 19.3898f, 0.f },
    { -193.326f, -569.809f, 21.0602f, 0.f },
    { -194.585f, -578.339f, 21.0602f, 0.f },
    { -199.141f, -573.689f, 21.0602f, 0.f },
    { -197.741f, -564.302f, 21.0602f, 0.f },
    { -190.641f, -561.441f, 19.3898f, 0.f },
    { -185.212f, -557.641f, 19.3898f, 0.f },
    { -190.137f, -553.062f, 19.3898f, 0.f },
    { -195.255f, -557.009f, 19.3898f, 0.f },
    { -199.323f, -550.378f, 19.3898f, 0.f },
    { -202.545f, -546.118f, 19.3898f, 0.f },
    { -206.161f, -553.351f, 19.3898f, 0.f },
    { -205.635f, -559.156f, 21.0602f, 0.f },
    { -202.726f, -572.517f, 21.0602f, 0.f },
    { -208.545f, -568.115f, 21.0602f, 0.f },
    { -193.370f, -581.866f, 21.0602f, 0.f },
    { -189.019f, -571.267f, 21.0602f, 0.f },
    { -182.800f, -569.368f, 19.3917f, 0.f },
    { -178.639f, -564.448f, 19.3900f, 0.f },
    { -188.179f, -578.372f, 21.0602f, 0.f },
    { -193.767f, -574.701f, 21.0602f, 0.f },
    { -179.646f, -557.906f, 19.3898f, 0.f },
    { -185.339f, -562.592f, 19.3898f, 0.f },
    { -204.684f, -569.354f, 21.0602f, 0.f },
    { -197.858f, -569.349f, 21.0602f, 0.f },
    { -191.766f, -565.856f, 21.0602f, 0.f },
    { -216.122f, -564.882f, 21.0602f, 0.f },
    { -221.826f, -562.279f, 19.3898f, 0.f },
    { -227.906f, -559.566f, 19.3898f, 0.f },
    { -234.521f, -559.481f, 19.3898f, 0.f },
    { -227.024f, -552.674f, 19.3898f, 0.f },
    { -198.247f, -546.929f, 19.3898f, 0.f },
    { -203.123f, -550.828f, 19.3898f, 0.f },
    { -208.325f, -556.583f, 19.3898f, 0.f },
    { -206.872f, -545.384f, 19.3898f, 0.f },
    { -221.257f, -549.332f, 19.3898f, 0.f },
    { -215.125f, -546.049f, 19.3898f, 0.f },
    { -210.385f, -550.674f, 19.3898f, 0.f },
    { -216.502f, -553.972f, 19.3898f, 0.f },
    { -221.814f, -556.398f, 19.3898f, 0.f },
    { -213.877f, -559.312f, 20.0281f, 0.f },
    { -213.234f, -561.858f, 21.0602f, 0.f },
    { -212.172f, -555.023f, 19.3898f, 0.f },
    { -215.262f, -549.654f, 19.3065f, 0.f },
    { -221.406f, -553.141f, 19.3898f, 0.f },
    { -219.134f, -559.790f, 19.3898f, 0.f },
    { -197.649f, -582.465f, 21.0602f, 0.f },
    { -195.438f, -586.293f, 21.0602f, 0.f },
    { -220.517f, -581.814f, 21.0602f, 0.f },
    { -226.128f, -581.059f, 20.7911f, 0.f },
    { -216.109f, -576.826f, 21.0602f, 0.f },
    { -223.748f, -574.990f, 21.0602f, 0.f },
    { -224.562f, -568.148f, 19.9267f, 0.f },
    { -230.495f, -566.019f, 19.3898f, 0.f },
    { -218.887f, -570.564f, 21.0602f, 0.f },
    { -198.832f, -591.724f, 21.0602f, 0.f },
    { -204.009f, -590.839f, 21.0602f, 0.f },
    { -204.102f, -596.752f, 21.0602f, 0.f },
    { -208.385f, -571.800f, 21.0602f, 0.f },
    { -213.856f, -574.609f, 21.0602f, 0.f },
    { -226.122f, -563.038f, 19.3898f, 0.f },
    { -232.446f, -562.884f, 19.3898f, 0.f },
};

const Position NigtmaresChatteringHorrorSP[9] =
{
    { -185.929f, -558.125f, 19.3898f, 0.f },
    { -196.476f, -573.083f, 21.0602f, 0.f },
    { -202.866f, -590.137f, 21.0602f, 0.f },
    { -203.918f, -551.061f, 19.3898f, 0.f },
    { -212.606f, -567.224f, 21.0602f, 0.f },
    { -222.154f, -555.108f, 19.3898f, 0.f },
    { -233.625f, -570.587f, 19.3898f, 0.f },
    { -218.877f, -581.228f, 20.9768f, 0.f },
    { -232.800f, -591.180f, 19.3898f, 0.f },
};

const Position NightmaresDarkwebDevourerSP[3] =
{
    { -216.4510f, -553.979f, 51.3078f, 0.f },
    { -229.9610f, -569.414f, 51.3163f, 0.f },
    { -231.8390f, -584.967f, 51.3173f, 0.f },
};

const Position NightmaresGlubtokSP[2] =
{
    { -229.340f, -560.363f, 51.3129f, 5.7421f },
    { -174.821f, -579.755f, 19.396f, 3.19395f },
};

const Position NightmaresNoteSP = { -74.36111f, -820.0139f, 40.37145f, 4.014257f };

const Position NightmaresTrapSP = { -205.757f, -579.097f, 42.9862f, 0.f };

const float NightmaresTrapDeadPos[3] = { -205.7569f, -579.0972f, 35.98623f };

const Position NightmaresAnchorSP = { -205.7691f, -579.092f, 51.10293f, 5.986479f };

const Position NightmaresHelixSP = { -172.686f, -580.047f, 19.3975f, 3.1765f };

const Position NightmaresValveSP[4] =
{
    { -212.352f, -575.398f, 37.3316f, 5.70723f },
    { -209.682f, -585.892f, 37.3316f, 0.95993f },
    { -199.194f, -583.154f, 37.3316f, 2.60054f },
    { -201.809f, -572.622f, 37.3316f, 4.17134f },
};

const Position NightmaresReaperSP[2] =
{
    { -155.471f, -580.695f, 19.3978f, 0.00000f },
    { -101.455f, -663.649f, 7.50581f, 1.85005f },
};

const Position NightmaresVanessaSP[] =
{
    { -75.58507f, -819.9636f, 47.06727f, 6.17846f },
    { -230.7170f, -563.0140f, 51.31290f, 1.04720f },
    { -172.8090f, -576.9110f, 19.39760f, 4.81710f },
    { -159.3920f, -580.5170f, 19.39820f, 6.19592f },
    { -98.58160f, -662.6630f, 7.498010f, 3.49066f },
};

const Position NightmaresSpeakerSP = { -96.04688f, -694.4340f, 8.508634f, 0.f };

const Position NightmaresIcecleCasterSP = { -211.918f, -581.821f, 21.0601f, 0.0f };

const Position NightmaresLightningPlatterSP[7] =
{
    { -134.4479f, -623.0521f, 16.38484f, 0.f },
    { -135.7899f, -604.6667f, 17.47415f, 0.f },
    { -142.0538f, -574.9202f, 21.08911f, 0.f },
    { -100.5799f, -648.5573f, 9.023273f, 0.f },
    { -120.0434f, -638.3785f, 14.28754f, 0.f },
    { -119.2101f, -617.6198f, 16.18771f, 0.f },
    { -129.5313f, -586.5018f, 20.52248f, 0.f },
};

const Position NightmaresRipsnarSP[2] =
{
    { -101.214f, -663.453f, 7.50482f, 1.86750f },
    { -83.1632f, -774.964f, 26.9035f, 1.71042f },
};

const Position NightmaresEmmeSP = { -98.6319f, -721.627f, 8.54707f, 1.53589f };

const Position NightmaresErikSP = { 5.23958f, -763.087f, 9.80043f, 2.00713f };

const Position NightmaresCalissaSP = { -83.8641f, -775.284f, 28.3791f, 1.71042f };

const Position NightmaresBurningSP = { -218.307f, -575.835f, 20.977f, 5.968f };

const Position VanessaSP = { -79.44965f, -819.8351f, 39.89838f, 0.01745329f };

const Position HoratioLaineSP[2]=
{
    { -71.3333f, -406.488f, 55.116f, 0.891f },
    { -101.301f, -802.710f, 30.707f, 5.207f },
};

const Position AlarmoBotSP[3] =
{
    { -74.9618f, -781.691f, 26.42143f, 2.813992f },
    { -74.9097f, -784.958f, 26.25463f, 2.813992f },
    { -72.1597f, -783.497f, 26.11173f, 2.813992f },
};

const Position InvestigatorSP[2] =
{
    { -80.008f, -781.320f, 26.577f, 3.394f },
    { -79.310f, -784.656f, 26.391f, 3.225f },
};

const Position KagthaSP[2] =
{
    { -66.25174f, -401.2413f, 54.27557f, 1.518436f },
    { -100.8455f, -818.6135f, 38.27773f, 4.630892f },
};

const Position MayhemReaperSP[4] =
{
    { -59.48438f, -405.8368f, 55.09322f, 1.815142f },
    { -53.50347f, -402.8941f, 55.53400f, 2.408554f },
    { -79.99268f, -784.4637f, 26.46673f, 3.286519f },
    { -80.20967f, -781.2187f, 26.66303f, 3.325249f },
};

const Position MissMayhemSP[2] =
{
    { -57.02778f, -403.2135f, 54.33129f, 2.373648f },
    { -83.1877f, -782.91110f, 26.54733f, 3.423861f },
};

const Position SlinkySharpshivSP[2] =
{
    { -66.62327f, -398.5729f, 54.69274f, 4.852015f },
    { -66.72570f, -804.8130f, 41.02563f, 4.974188f },
};

const Position ShatteredHandAssassinSP[3] =
{
    { -87.4740f, -819.863f, 39.29133f, 0.00000000f },
    { -75.7500f, -825.137f, 40.22473f, 0.01745329f },
    { -75.6493f, -814.500f, 40.21763f, 6.26573200f },
};

class instance_deadmines : public InstanceMapScript
{
    public:
        instance_deadmines() : InstanceMapScript(DMScriptName, 36){ }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSS_ENCOUNTER);
                LoadDoorData(doorData);
            }

            enum
            {
                EVENT_NIGHTMARES_START_NIGHTMARE_EVENT          = 1,
                EVENT_NIGHTMARES_TELEPORT_PLAYERS               = 2,
                EVENT_NIGHTMARES_RIDE_MAGMA_VEHICLE             = 3,
                EVENT_NIGHTMARES_VEHICLE_EMOTE_ACTIVATE_VALVES  = 4,
                EVENT_NIGHTMARES_MAGMA_TRAP_THROW               = 5,
                EVENT_NIGHTMARES_PLAYERS_JUMP                   = 6,
                EVENT_NIGHTMARES_START_GLUBTOK_NIGHTMARE        = 7,
                EVENT_NIGHTMARES_ICICLE_TARGETING               = 8,
                EVENT_NIGHTMARES_START_HELIX_NIGHTMARE          = 9,
                EVENT_NIGHTMARES_ACTIVATE_SPIDERS               = 10,
                EVENT_NIGHTMARES_START_REAPER_NIGHTMARE         = 11,
                EVENT_NIGHTMARES_START_RIPSNARL_NIGHTMARE       = 12,
                EVENT_NIGHTMARES_EMOTE_SAVE_EMME                = 13,
                EVENT_NIGHTMARES_EMOTE_SAVE_ERIK                = 14,
                EVENT_NIGHTMARES_EMOTE_SAVE_CALISSA             = 15,
                EVENT_NIGHTMARES_NIGHTMARE_OVER                 = 16,
                EVENT_NIGHTMARES_CHECK_VALID_PLAYER             = 17,
                EVENT_NIGHTMARES_RELOAD_NIGHTMARE               = 18,
                EVENT_NIGHTMARES_FADE_TO_BLACK                  = 19,
                EVENT_NIGHTMARES_BURN_IN_MAGMA                  = 20,

                NIGHTMARES_NOTE_INFORM_APPEAR                   = 1,
                NIGHTMARES_TRAP_INFORM_ACTIVATE_VALVES          = 1,

                NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_TAKES_HOLD  = 5,
                NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_SHIFTS      = 6,
                NIGHTMARES_SPEAKER_INFORM_SAVE_EMME             = 7,
                NIGHTMARES_SPEAKER_INFORM_SAVE_ERIK             = 8,
                NIGHTMARES_SPEAKER_INFORM_SAVE_CALISSA          = 9,
                NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_WEARS_OFF   = 10,
                NIGHTMARES_SPEAKER_INFORM_YOU_ARE_BURNING       = 11,

                PARROT_ID_ALBINO_EYEGOUGER                      = 1,
                PARROT_ID_BRILLIANT_MACAW                       = 2,
            };

            EventMap events;

            // Nightmare event
            GuidList valveGUID;
            GuidList nightmaresTrashGUID;
            ObjectGuid nightmaresVanessaGUID;
            ObjectGuid nightmaresNoteGUID;
            ObjectGuid nightmaresTrapGUID;
            ObjectGuid nightmaresAnchorGUID;
            ObjectGuid nightmaresSpeakerGUID;
            ObjectGuid nightmaresGlubtokGUID;
            ObjectGuid nightmaresHelixGUID;
            ObjectGuid nightmaresReaperGUID;
            ObjectGuid nightmaresRipsnarlGUID;
            ObjectGuid nightmaresIcicleCasterGUID;
            ObjectGuid nightmaresEmmeGUID;
            ObjectGuid nightmaresErikGUID;
            ObjectGuid nightmaresCalissaGUID;
            uint32 nightmaresEvent;
            uint8 nightmaresActiveValveCount;

            GuidList hordeGUID;
            GuidList cannonGUID;
            ObjectGuid DoorGUID[3];
            ObjectGuid glubtokGUID;
            ObjectGuid helixGUID;
            ObjectGuid foeReaper5000GUID;
            ObjectGuid cookieGUID;
            ObjectGuid horatioLaineGUID;
            uint8 rareParrotId;
            bool reaperEngineer;

            void Initialize()
            {
                nightmaresActiveValveCount = 0;
                nightmaresEvent = NIGHTMARES_EVENT_NOT_STARTED;
                rareParrotId = urand(1, 10);
                reaperEngineer = false;
                events.Reset();
            }

            void InitializeAfterLoad()
            {
                if (GetBossState(TYPE_CAPTAIN_COOKIE) == DONE && instance->GetDifficulty() == DUNGEON_DIFFICULTY_HEROIC)
                {
                    if (nightmaresEvent != NIGHTMARES_EVENT_DONE)
                        ReloadNightmaresEvent();
                    else
                        instance->SummonCreature(49541, VanessaSP);
                }
            }

            void PlayersExitNightmare()
            {
                Map::PlayerList const& players = instance->GetPlayers();

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        player->SetPhaseMask(1, true);
                        player->RemoveAura(92113);
                        player->RemoveAura(92604);
                        player->RemoveAurasByType(SPELL_AURA_SCREEN_EFFECT);
                    }
                }
            }

            void ReloadNightmaresEvent()
            {
                DespawnNightmaresEvent();

                if (Creature* note = instance->SummonCreature(49564, NightmaresNoteSP))
                {
                    nightmaresNoteGUID = note->GetGUID();
                    sCreatureTextMgr->SendChat(note, NIGHTMARES_NOTE_INFORM_APPEAR);
                }

                nightmaresEvent = NIGHTMARES_EVENT_NOT_STARTED;
            }

            void DespawnNightmaresEvent()
            {
                DespawnCreatureContainer(nightmaresTrashGUID);
                DespawnCreature(nightmaresVanessaGUID);
                DespawnCreature(nightmaresNoteGUID);
                DespawnCreature(nightmaresTrapGUID);
                DespawnCreature(nightmaresAnchorGUID);
                DespawnCreature(nightmaresSpeakerGUID);
                DespawnCreature(nightmaresGlubtokGUID);
                DespawnCreature(nightmaresHelixGUID);
                DespawnCreature(nightmaresReaperGUID);
                DespawnCreature(nightmaresRipsnarlGUID);
                DespawnCreature(nightmaresIcicleCasterGUID);
                DespawnCreature(nightmaresEmmeGUID);
                DespawnCreature(nightmaresErikGUID);
                DespawnCreature(nightmaresCalissaGUID);
            }

            bool IsEncounterInProgress() const
            {
                if (!(nightmaresEvent == NIGHTMARES_EVENT_NOT_STARTED || nightmaresEvent == NIGHTMARES_EVENT_DONE))
                    return true;

                return InstanceScript::IsEncounterInProgress();
            }

            void SetOwnerTeam(uint32 team)
            {
                InstanceScript::SetOwnerTeam(team);

                if (instance->GetDifficulty() == DUNGEON_DIFFICULTY_NORMAL)
                {
                    if (team == ALLIANCE)
                    {
                        if (Creature* laine = instance->SummonCreature(46612, HoratioLaineSP[0]))
                            horatioLaineGUID = laine->GetGUID();
                    }
                    else
                    {
                        if (Creature* kagtha = instance->SummonCreature(46889, KagthaSP[0]))
                            hordeGUID.push_back(kagtha->GetGUID());

                        if (Creature* mayhem = instance->SummonCreature(46902, MissMayhemSP[0]))
                            hordeGUID.push_back(mayhem->GetGUID());

                        if (Creature* slinky = instance->SummonCreature(46906, SlinkySharpshivSP[0]))
                            hordeGUID.push_back(slinky->GetGUID());

                        for (int i = 0; i < 2; ++i)
                            if (Creature* reaper = instance->SummonCreature(46903, MayhemReaperSP[i]))
                                hordeGUID.push_back(reaper->GetGUID());
                    }
                }
            }

            void OnPlayerExit(Player* player)
            {
                player->SetPhaseMask(1, true);
            }

            void Update(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_NIGHTMARES_START_NIGHTMARE_EVENT:
                            {
                                if (Creature* vanessa = instance->SummonCreature(49429, NightmaresVanessaSP[0]))
                                {
                                    nightmaresVanessaGUID = vanessa->GetGUID();

                                    if (vanessa->IsAIEnabled())
                                        vanessa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_INTRO);
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_TELEPORT_PLAYERS:
                            {
                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (player->IsAlive())
                                        {
                                            player->SetPhaseMask(2, true);
                                            player->RemovePet(PET_REMOVE_DISMISS, PET_REMOVE_FLAG_RETURN_REAGENT | PET_REMOVE_FLAG_RESET_CURRENT);
                                            player->NearTeleportTo(-205.757f, -579.097f, 42.9862f, 0.0f, false);
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_NIGHTMARES_RIDE_MAGMA_VEHICLE, 1500);
                            }
                            break;
                        case EVENT_NIGHTMARES_RIDE_MAGMA_VEHICLE:
                            {
                                if (Creature* trap = instance->SummonCreature(49454, NightmaresTrapSP))
                                {
                                    nightmaresTrapGUID = trap->GetGUID();
                                    trap->SetPhaseMask(2, true);
                                    trap->CastSpell((Unit*)NULL, 92378, true);

                                    if (Creature* anchor = instance->SummonCreature(51624, NightmaresAnchorSP))
                                    {
                                        nightmaresAnchorGUID = anchor->GetGUID();
                                        anchor->SetPhaseMask(2, true);
                                        anchor->CastSpell(trap, 43785, true);
                                    }
                                }

                                for (int i = 0; i < 4; ++i)
                                {
                                    if (Creature* valve = instance->SummonCreature(49457, NightmaresValveSP[i]))
                                    {
                                        valveGUID.push_back(valve->GetGUID());
                                        valve->SetPhaseMask(2, true);
                                        valve->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                    }
                                }

                                nightmaresActiveValveCount = 0;
                                events.ScheduleEvent(EVENT_NIGHTMARES_VEHICLE_EMOTE_ACTIVATE_VALVES, 10000);
                            }
                            break;
                        case EVENT_NIGHTMARES_VEHICLE_EMOTE_ACTIVATE_VALVES:
                            {
                                if (Creature* trap = instance->GetCreature(nightmaresTrapGUID))
                                {
                                    sCreatureTextMgr->SendChat(trap, NIGHTMARES_TRAP_INFORM_ACTIVATE_VALVES);
                                    trap->GetMotionMaster()->MoveSplinePoint(NightmaresTrapDeadPos[0], NightmaresTrapDeadPos[1], NightmaresTrapDeadPos[2], 0.5f, false, true);
                                    events.ScheduleEvent(EVENT_NIGHTMARES_FADE_TO_BLACK, 12500);

                                    for (auto itr = valveGUID.begin(); itr != valveGUID.end(); ++itr)
                                        if (Creature* valve = instance->GetCreature(*itr))
                                            valve->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_FADE_TO_BLACK:
                            {
                                if (Creature* speaker = instance->SummonCreature(45979, NightmaresSpeakerSP))
                                {
                                    nightmaresSpeakerGUID = speaker->GetGUID();
                                    speaker->SetPhaseMask(PHASEMASK_ANYWHERE, true);
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_YOU_ARE_BURNING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                }

                                for (auto itr = valveGUID.begin(); itr != valveGUID.end(); ++itr)
                                    if (Creature* valve = instance->GetCreature(*itr))
                                        valve->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                                nightmaresActiveValveCount = 0;

                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                    if (Player* player = itr->GetSource())
                                        player->CastSpell(player, 91966, false);

                                events.ScheduleEvent(EVENT_NIGHTMARES_BURN_IN_MAGMA, 1500);
                            }
                            break;
                        case EVENT_NIGHTMARES_BURN_IN_MAGMA:
                            {
                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->ExitVehicle();
                                        player->CastSpell(player, 98950, false);

                                        if (Aura* aura = player->GetAura(98950))
                                            aura->SetDuration(5000);

                                        float x, y, z, angle = frand(-M_PI, M_PI);
                                        x = NightmaresBurningSP.GetPositionX() + 5.f * std::cos(angle);
                                        y = NightmaresBurningSP.GetPositionY() + 5.f * std::sin(angle);
                                        z = player->GetMap()->GetHeight(x, y, NightmaresBurningSP.GetPositionZ());
                                        player->NearTeleportTo(x, y, z, frand(-M_PI, M_PI));
                                    }
                                }

                                events.Reset();
                                ReloadNightmaresEvent();
                            }
                            break;
                        case EVENT_NIGHTMARES_MAGMA_TRAP_THROW:
                            {
                                if (Creature* trap = instance->GetCreature(nightmaresTrapGUID))
                                    trap->CastSpell(trap, 68576, true);

                                events.CancelEvent(EVENT_NIGHTMARES_FADE_TO_BLACK);
                                events.ScheduleEvent(EVENT_NIGHTMARES_PLAYERS_JUMP, 0);
                            }
                            break;
                        case EVENT_NIGHTMARES_PLAYERS_JUMP:
                            {
                                if (Creature* trap = instance->GetCreature(nightmaresTrapGUID))
                                {
                                    Map::PlayerList const& players = instance->GetPlayers();

                                    for (auto itr = players.begin(); itr != players.end(); ++itr)
                                        if (Player* player = itr->GetSource())
                                            trap->CastSpell(player, 92489, false);
                                }

                                events.ScheduleEvent(EVENT_NIGHTMARES_START_GLUBTOK_NIGHTMARE, 1000);
                            }
                            break;
                        case EVENT_NIGHTMARES_START_GLUBTOK_NIGHTMARE:
                            {
                                DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, 27527);

                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->SetPhaseMask(4, true);
                                        player->CastSpell(player, 92559, false);
                                        player->CastSpell(player, 92563, false);
                                    }
                                }

                                if (Creature* vanessa = instance->SummonCreature(49671, NightmaresVanessaSP[1]))
                                {
                                    vanessa->SetPhaseMask(4, true);
                                    nightmaresVanessaGUID = vanessa->GetGUID();

                                    if (vanessa->IsAIEnabled())
                                        vanessa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE);
                                }

                                if (Creature* speaker = instance->SummonCreature(45979, NightmaresSpeakerSP))
                                {
                                    nightmaresSpeakerGUID = speaker->GetGUID();
                                    speaker->SetPhaseMask(PHASEMASK_ANYWHERE, true);
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_TAKES_HOLD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                }

                                if (Creature* glubtokImage = instance->SummonCreature(49670, NightmaresGlubtokSP[0], NULL, 14000))
                                {
                                    glubtokImage->SetPhaseMask(4, true);
                                    glubtokImage->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    glubtokImage->SetReactState(REACT_PASSIVE);
                                }

                                if (Creature* glubtok = instance->SummonCreature(49670, NightmaresGlubtokSP[1]))
                                {
                                    nightmaresGlubtokGUID = glubtok->GetGUID();
                                    glubtok->SetPhaseMask(4, true);
                                }

                                for (uint8 i = 0; i < 41; ++i)
                                {
                                    if (Creature* fire = instance->SummonCreature(51594, NigtmaresGlubtokFireSP[i]))
                                    {
                                        fire->SetPhaseMask(4, true);
                                        fire->CastSpell(fire, 92169, false);
                                        nightmaresTrashGUID.push_back(fire->GetGUID());
                                    }
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_ICICLE_TARGETING:
                            {
                                if (Creature* icecleCaster = instance->GetCreature(nightmaresIcicleCasterGUID))
                                    icecleCaster->CastSpell((Unit*)NULL, 92210, false);

                                events.ScheduleEvent(EVENT_NIGHTMARES_ICICLE_TARGETING, urand(3000, 10000));
                            }
                            break;
                        case EVENT_NIGHTMARES_START_HELIX_NIGHTMARE:
                            {
                                if (Creature* icecleCaster = instance->GetCreature(nightmaresIcicleCasterGUID))
                                {
                                    icecleCaster->CastSpell((Unit*)NULL, 92584, false);
                                    icecleCaster->SetPhaseMask(8, true);
                                }

                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->SetPhaseMask(8, true);
                                        player->CastSpell(player, 92563, false);
                                    }
                                }

                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_SHIFTS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* vanessa = instance->SummonCreature(49671, NightmaresVanessaSP[2]))
                                {
                                    nightmaresVanessaGUID = vanessa->GetGUID();
                                    vanessa->SetPhaseMask(8, true);

                                    if (vanessa->IsAIEnabled())
                                        vanessa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_HELIX_NIGHTMARE);
                                }

                                if (Creature* helix = instance->SummonCreature(49674, NightmaresHelixSP))
                                {
                                    nightmaresHelixGUID = helix->GetGUID();
                                    helix->SetPhaseMask(8, true);
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_ACTIVATE_SPIDERS:
                            {
                                for (auto itr = nightmaresTrashGUID.begin(); itr != nightmaresTrashGUID.end(); ++itr)
                                {
                                    if (Creature* spider = instance->GetCreature(*itr))
                                    {
                                        spider->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                        spider->SetReactState(REACT_AGGRESSIVE);
                                        spider->SetInCombatWithZone();
                                    }
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_START_REAPER_NIGHTMARE:
                            {
                                HandleGameObject(DoorGUID[1], true);

                                if (Creature* icecleCaster = instance->GetCreature(nightmaresIcicleCasterGUID))
                                    icecleCaster->CastSpell((Unit*)NULL, 92585, false);

                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->SetPhaseMask(16, true);
                                        player->CastSpell(player, 92563, false);
                                    }
                                }

                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_SHIFTS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* vanessa = instance->SummonCreature(49671, NightmaresVanessaSP[3]))
                                {
                                    vanessa->SetPhaseMask(16, true);
                                    nightmaresVanessaGUID = vanessa->GetGUID();

                                    if (vanessa->IsAIEnabled())
                                        vanessa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_REAPER_NIGHTMARE);
                                }

                                if (Creature* reaperImage = instance->SummonCreature(49681, NightmaresReaperSP[0], NULL, 12000))
                                {
                                    reaperImage->SetPhaseMask(16, true);
                                    reaperImage->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    reaperImage->SetReactState(REACT_PASSIVE);
                                    reaperImage->CastSpell(reaperImage, 88348, false);
                                }

                                if (Creature* reaper = instance->SummonCreature(49681, NightmaresReaperSP[1]))
                                {
                                    nightmaresReaperGUID = reaper->GetGUID();
                                    reaper->SetPhaseMask(16, true);
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_START_RIPSNARL_NIGHTMARE:
                            {
                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                {
                                    speaker->CastSpell((Unit*)NULL, 92586, false);
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_SHIFTS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                }

                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        player->SetPhaseMask(32, true);
                                        player->CastSpell(player, 92563, false);
                                    }
                                }

                                if (Creature* vanessa = instance->SummonCreature(49671, NightmaresVanessaSP[4]))
                                {
                                    vanessa->SetPhaseMask(32, true);
                                    nightmaresVanessaGUID = vanessa->GetGUID();

                                    if (vanessa->IsAIEnabled())
                                        vanessa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE);
                                }

                                if (Creature* ripsnarlImage = instance->SummonCreature(49682, NightmaresRipsnarSP[0], NULL, 18000))
                                    ripsnarlImage->SetPhaseMask(32, true);

                                if (Creature* emme = instance->SummonCreature(49534, NightmaresEmmeSP))
                                {
                                    nightmaresEmmeGUID = emme->GetGUID();
                                    emme->SetPhaseMask(32, true);
                                }

                                if (Creature* erik = instance->SummonCreature(49535, NightmaresErikSP))
                                {
                                    nightmaresErikGUID = erik->GetGUID();
                                    erik->SetPhaseMask(32, true);
                                }

                                if (Creature* ripsnarl = instance->SummonCreature(49539, NightmaresRipsnarSP[1]))
                                {
                                    nightmaresRipsnarlGUID = ripsnarl->GetGUID();
                                    ripsnarl->setActive(true);
                                    ripsnarl->SetPhaseMask(32, true);

                                    if (Creature* calissa = instance->SummonCreature(49536, NightmaresCalissaSP))
                                    {
                                        nightmaresCalissaGUID = calissa->GetGUID();
                                        calissa->SetPhaseMask(32, true);
                                        calissa->setActive(true);
                                        calissa->EnterVehicle(ripsnarl);
                                    }
                                }
                            }
                            break;
                        case EVENT_NIGHTMARES_EMOTE_SAVE_EMME:
                            {
                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_SAVE_EMME, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* emme = instance->GetCreature(nightmaresEmmeGUID))
                                    if (emme->IsAIEnabled())
                                        emme->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_EMME);
                            }
                            break;
                        case EVENT_NIGHTMARES_EMOTE_SAVE_ERIK:
                            {
                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_SAVE_ERIK, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* erik = instance->GetCreature(nightmaresErikGUID))
                                    if (erik->IsAIEnabled())
                                        erik->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_ERIK);
                            }
                            break;
                        case EVENT_NIGHTMARES_EMOTE_SAVE_CALISSA:
                            {
                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_SAVE_CALISSA, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                if (Creature* calissa = instance->GetCreature(nightmaresCalissaGUID))
                                    if (calissa->IsAIEnabled())
                                        calissa->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_CALISSA);

                                if (Creature* james = instance->GetCreature(nightmaresRipsnarlGUID))
                                    if (james->IsAIEnabled())
                                        james->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_RIPSNARL_CALISSA);
                            }
                            break;
                        case EVENT_NIGHTMARES_NIGHTMARE_OVER:
                            {
                                instance->SummonCreature(49541, VanessaSP);

                                for (int i = 0; i < 3; ++i)
                                    HandleGameObject(DoorGUID[i], true);

                                if (Creature* speaker = instance->GetCreature(nightmaresSpeakerGUID))
                                {
                                    sCreatureTextMgr->SendChat(speaker, NIGHTMARES_SPEAKER_INFORM_NIGHTMARE_WEARS_OFF, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                    speaker->CastSpell((Unit*)NULL, 92587, false);
                                    speaker->CastSpell((Unit*)NULL, 92609, false);
                                    speaker->DespawnOrUnsummon(2000);
                                    nightmaresSpeakerGUID.Clear();
                                }

                                PlayersExitNightmare();
                                DespawnNightmaresEvent();
                                nightmaresEvent = NIGHTMARES_EVENT_DONE;
                                SaveToDB();
                            }
                            break;
                        case EVENT_NIGHTMARES_CHECK_VALID_PLAYER:
                            {
                                Map::PlayerList const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* player = itr->GetSource())
                                    {
                                        if (!player->IsAlive() || player->HasUnitState(UNIT_STATE_DIED) || player->IsGameMaster())
                                            continue;

                                        events.ScheduleEvent(EVENT_NIGHTMARES_CHECK_VALID_PLAYER, 1000);
                                        return;
                                    }
                                }

                                PlayersExitNightmare();
                                ReloadNightmaresEvent();
                                events.Reset();
                            }
                            break;
                        case EVENT_NIGHTMARES_RELOAD_NIGHTMARE:
                            ReloadNightmaresEvent();
                            break;
                    }
                }
            }

            uint32 GetCreatureEntry(uint32 /*guidLow*/, CreatureData const* data)
            {
                uint32 entry = data->id;

                switch (data->id)
                {
                    case 46612:
                    case 491:
                    case 46614:
                    case 46613:
                    case 50595:
                        {
                            if (GetOwnerTeam() == HORDE)
                                entry = 0;
                        }
                        break;
                    case 24935:
                    case 46890:
                        {
                            if (GetOwnerTeam() == ALLIANCE)
                                entry = 0;
                        }
                        break;
                    case 48448:
                        {
                            if (rareParrotId != PARROT_ID_ALBINO_EYEGOUGER)
                                entry = 0;
                        }
                        break;
                    case 48449:
                        {
                            if (rareParrotId != PARROT_ID_BRILLIANT_MACAW)
                                entry = 0;
                        }
                        break;
                }

                return entry;
            }

            void OnCreatureCreate(Creature *creature)
            {
                switch (creature->GetEntry())
                {
                    case BOSS_GLUBTOK:
                        glubtokGUID = creature->GetGUID();
                        break;
                    case BOSS_HELIX:
                        helixGUID = creature->GetGUID();
                        break;
                    case BOSS_FOE_REAPER_5000:
                        foeReaper5000GUID = creature->GetGUID();
                        break;
                    case BOSS_CAPTAIN_COOKIE:
                        cookieGUID = creature->GetGUID();
                        break;
                    case 49481:
                    case 49521:
                    case 49532:
                        nightmaresTrashGUID.push_back(creature->GetGUID());
                        break;
                    case 48266:
                        cannonGUID.push_back(creature->GetGUID());
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go)
            {
                switch (go->GetEntry())
                {
                    case 208002:
                        go->setActive(true);
                        break;
                    case 13965:
                    case 17153:
                    case 16400:
                        AddDoor(go, true);
                        break;
                    case 17154:
                        {
                            if (go->GetPhaseMask() == 1)
                                AddDoor(go, true);
                            else
                                DoorGUID[0] = go->GetGUID();
                        }
                        break;
                    case 16399:
                        {
                            if (go->GetPhaseMask() == 1)
                                AddDoor(go, true);
                            else
                                DoorGUID[1] = go->GetGUID();
                        }
                        break;
                    case 16397:
                        {
                            if (go->GetPhaseMask() == 1)
                                AddDoor(go, true);
                            else
                                DoorGUID[2] = go->GetGUID();
                        }
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 13965:
                    case 17153:
                    case 16400:
                        AddDoor(go, false);
                        break;
                    case 17154:
                        {
                            if (go->GetPhaseMask() == 1)
                                AddDoor(go, false);
                        }
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state)
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case TYPE_ADMIRA_RIPSNARL:
                        {
                            if (state == DONE)
                                if (Creature* cookie = instance->GetCreature(cookieGUID))
                                    if (cookie->IsAIEnabled())
                                        cookie->AI()->SetData(TYPE_ADMIRA_RIPSNARL, DONE);
                        }
                        break;
                    case TYPE_CAPTAIN_COOKIE:
                        {
                            if (state == DONE)
                            {
                                if (instance->GetDifficulty() == DUNGEON_DIFFICULTY_HEROIC)
                                    ReloadNightmaresEvent();
                                else
                                {
                                    if (GetOwnerTeam() == ALLIANCE)
                                    {
                                        DespawnCreature(horatioLaineGUID);

                                        if (Creature* laine = instance->SummonCreature(46612, HoratioLaineSP[1]))
                                        {
                                            horatioLaineGUID = laine->GetGUID();

                                            if (laine->IsAIEnabled())
                                                laine->AI()->SetData(TYPE_CAPTAIN_COOKIE, DONE);
                                        }

                                        for (uint8 i = 0; i < 3; ++i)
                                            if (Creature* bot = instance->SummonCreature(46613, AlarmoBotSP[i]))
                                                bot->GetMotionMaster()->MoveSplinePath(i, false, true, 3.5f);

                                        for (uint8 i = 0; i < 2; ++i)
                                            if (Creature* investigator = instance->SummonCreature(46614, InvestigatorSP[i]))
                                                if (investigator->IsAIEnabled())
                                                    investigator->AI()->SetData(TYPE_INVESTIGATOR_ID, i);
                                    }
                                    else
                                    {
                                        DespawnCreatureContainer(hordeGUID);

                                        if (Creature* kagtha = instance->SummonCreature(46889, KagthaSP[1]))
                                            if (kagtha->IsAIEnabled())
                                                kagtha->AI()->SetData(TYPE_CAPTAIN_COOKIE, DONE);

                                        if (Creature* mayhem = instance->SummonCreature(46902, MissMayhemSP[1]))
                                            if (mayhem->IsAIEnabled())
                                                mayhem->AI()->SetData(TYPE_CAPTAIN_COOKIE, DONE);

                                        if (Creature* slinky = instance->SummonCreature(46906, SlinkySharpshivSP[1]))
                                            hordeGUID.push_back(slinky->GetGUID());

                                        for (int i = 2; i < 4; ++i)
                                            if (Creature* reaper = instance->SummonCreature(46903, MayhemReaperSP[i]))
                                                reaper->GetMotionMaster()->MoveSplinePath(i);

                                        for (int i = 0; i < 3; ++i)
                                            instance->SummonCreature(46890, ShatteredHandAssassinSP[i]);
                                    }
                                }
                            }
                        }
                        break;
                }

                if (state == IN_PROGRESS)
                {
                    for (auto itr = cannonGUID.begin(); itr != cannonGUID.end(); ++itr)
                    {
                        if (Creature* cannon = instance->GetCreature(*itr))
                        {
                            if (Vehicle* vehicle = cannon->GetVehicleKit())
                            {
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                {
                                    if (passenger->GetTypeId() == TYPEID_PLAYER)
                                    {
                                        passenger->ExitVehicle();
                                        cannon->Kill(passenger);
                                        cannon->Kill(cannon);
                                    }
                                }
                            }
                        }
                    }
                }

                return true;
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_NIGHTMARES_EVENT:
                        {
                            switch (data)
                            {
                                case NIGHTMARES_EVENT_INTRO:
                                    {
                                        events.ScheduleEvent(EVENT_NIGHTMARES_START_NIGHTMARE_EVENT, 3000);
                                        events.ScheduleEvent(EVENT_NIGHTMARES_CHECK_VALID_PLAYER, 1000);

                                        for (int i = 0; i < 3; ++i)
                                            HandleGameObject(DoorGUID[i], false);
                                    }
                                    break;
                                case NIGHTMARES_EVENT_INTRO_DONE:
                                    events.ScheduleEvent(EVENT_NIGHTMARES_TELEPORT_PLAYERS, 2000);
                                    break;
                                case NIGHTMARES_EVENT_STEAM_VALVE_ACTIVATED:
                                    {
                                        ++nightmaresActiveValveCount;

                                        if (nightmaresActiveValveCount == 4)
                                        {
                                            nightmaresActiveValveCount = 0;
                                            events.ScheduleEvent(EVENT_NIGHTMARES_MAGMA_TRAP_THROW, 1000);

                                            for (auto itr = valveGUID.begin(); itr != valveGUID.end(); ++itr)
                                                if (Creature* valve = instance->GetCreature(*itr))
                                                    valve->CastSpell(valve, 92401, false);
                                        }
                                    }
                                    break;
                                case NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_SPEACH_DONE:
                                    {
                                        if (Creature* icecleCaster = instance->SummonCreature(45979, NightmaresIcecleCasterSP))
                                        {
                                            nightmaresIcicleCasterGUID = icecleCaster->GetGUID();
                                            icecleCaster->SetPhaseMask(4, true);
                                            events.ScheduleEvent(EVENT_NIGHTMARES_ICICLE_TARGETING, 5000);
                                        }
                                    }
                                    break;
                                case NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_DONE:
                                    {
                                        DespawnCreatureContainer(nightmaresTrashGUID);

                                        for (uint8 i = 0; i < 92; ++i)
                                        {
                                            if (Creature* spider = instance->SummonCreature(49493, NigtmaresSkitterlingSP[i]))
                                            {
                                                spider->SetPhaseMask(8, true);
                                                spider->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                                spider->SetReactState(REACT_PASSIVE);
                                                spider->GetMotionMaster()->MoveRandom(5.f);
                                                nightmaresTrashGUID.push_back(spider->GetGUID());
                                            }
                                        }

                                        for (uint8 i = 0; i < 9; ++i)
                                        {
                                            if (Creature* spider = instance->SummonCreature(49495, NigtmaresChatteringHorrorSP[i]))
                                            {
                                                spider->SetPhaseMask(8, true);
                                                spider->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                                spider->SetReactState(REACT_PASSIVE);
                                                spider->GetMotionMaster()->MoveRandom(5.f);
                                                nightmaresTrashGUID.push_back(spider->GetGUID());
                                            }
                                        }

                                        for (uint8 i = 0; i < 3; ++i)
                                        {
                                            if (Creature* spider = instance->SummonCreature(49494, NightmaresDarkwebDevourerSP[i]))
                                            {
                                                spider->SetPhaseMask(8, true);
                                                spider->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                                spider->SetReactState(REACT_PASSIVE);
                                                nightmaresTrashGUID.push_back(spider->GetGUID());
                                            }
                                        }

                                        events.CancelEvent(EVENT_NIGHTMARES_ICICLE_TARGETING);
                                        events.ScheduleEvent(EVENT_NIGHTMARES_START_HELIX_NIGHTMARE, 500);
                                    }
                                    break;
                                case NIGHTMARES_EVENT_HELIX_NIGHTMARE_SPEACH_DONE:
                                    {
                                        if (Creature* helix = instance->GetCreature(nightmaresHelixGUID))
                                            if (helix->IsAIEnabled())
                                                helix->AI()->SetData(TYPE_NIGHTMARES_EVENT, NIGHTMARES_EVENT_HELIX_NIGHTMARE);

                                        events.ScheduleEvent(EVENT_NIGHTMARES_ACTIVATE_SPIDERS, 4000);
                                    }
                                    break;
                                case NIGHTMARES_EVENT_HELIX_NIGHTMARE_DONE:
                                    {
                                        DespawnCreatureContainer(nightmaresTrashGUID);

                                        for (uint8 i = 0; i < 7; ++i)
                                        {
                                            if (Creature* platter = instance->SummonCreature(49520, NightmaresLightningPlatterSP[i]))
                                            {
                                                nightmaresTrashGUID.push_back(platter->GetGUID());
                                                platter->SetPhaseMask(16, true);
                                                platter->GetMotionMaster()->MoveSplinePath(i, true, true, 0.25f, true, true, true, true);
                                            }
                                        }

                                        events.ScheduleEvent(EVENT_NIGHTMARES_START_REAPER_NIGHTMARE, 500);
                                    }
                                    break;
                                case NIGHTMARES_EVENT_REAPER_NIGHTMARE_DONE:
                                    DespawnCreatureContainer(nightmaresTrashGUID);
                                    events.ScheduleEvent(EVENT_NIGHTMARES_START_RIPSNARL_NIGHTMARE, 500);
                                    break;
                                case NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_SPEACH_DONE:
                                    HandleGameObject(DoorGUID[2], true);
                                    events.ScheduleEvent(EVENT_NIGHTMARES_EMOTE_SAVE_EMME, 500);
                                    break;
                                case NIGHTMARES_EVENT_RIPSNARL_EMME_DONE:
                                    events.ScheduleEvent(EVENT_NIGHTMARES_EMOTE_SAVE_ERIK, 3000);
                                    break;
                                case NIGHTMARES_EVENT_RIPSNARL_ERIK_DONE:
                                    events.ScheduleEvent(EVENT_NIGHTMARES_EMOTE_SAVE_CALISSA, 4000);
                                    break;
                                case NIGHTMARES_EVENT_FAIL:
                                    PlayersExitNightmare();
                                    events.Reset();
                                    events.ScheduleEvent(EVENT_NIGHTMARES_RELOAD_NIGHTMARE, 1000);
                                    break;
                                case NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_DONE:
                                    events.CancelEvent(EVENT_NIGHTMARES_CHECK_VALID_PLAYER);
                                    events.ScheduleEvent(EVENT_NIGHTMARES_NIGHTMARE_OVER, 3000);
                                    break;
                            }

                            nightmaresEvent = data;
                        }
                        break;
                    case TYPE_ENGINEER_RUN:
                        {
                            if (data == DONE && !reaperEngineer && GetBossState(TYPE_FOE_REAPER_5000) != DONE)
                            {
                                reaperEngineer = true;

                                if (Creature* engineer = instance->SummonCreature(48439, EngineerSP))
                                    if (engineer->IsAIEnabled())
                                        engineer->AI()->DoAction(ACTION_ENGINEER_START_RUN);
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_NIGHTMARES_EVENT)
                    return nightmaresEvent;

                return 0;
            }

            ObjectGuid GetGuidData(uint32 data) const
            {
                switch (data)
                {
                    case TYPE_GLUBTOK:           return glubtokGUID;
                    case TYPE_HELIX_GEARBREAKER: return helixGUID;
                    case TYPE_FOE_REAPER_5000:   return foeReaper5000GUID;
                    case TYPE_CAPTAIN_COOKIE:    return cookieGUID;
                }

                return ObjectGuid::Empty;
            }

            std::string GetSaveData()
            {
                OUT_SAVE_INST_DATA;

                std::ostringstream saveStream;
                saveStream << "D M " << GetBossSaveData() << " " << nightmaresEvent;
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

                if (dataHead1 == 'D' && dataHead2 == 'M')
                {
                    for (uint8 i = 0; i < MAX_BOSS_ENCOUNTER; ++i)
                    {
                        uint32 tmpState;
                        loadStream >> tmpState;

                        if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                            tmpState = NOT_STARTED;

                        SetBossState(i, EncounterState(tmpState));
                    }

                } else OUT_LOAD_INST_DATA_FAIL;

                loadStream >> nightmaresEvent;

                if (nightmaresEvent != NIGHTMARES_EVENT_DONE)
                    nightmaresEvent = NIGHTMARES_EVENT_NOT_STARTED;

                OUT_LOAD_INST_DATA_COMPLETE;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const
        {
            return new instance_script_impl(map);
        }
};

void AddSC_instance_deadmines()
{
    new instance_deadmines();
}
