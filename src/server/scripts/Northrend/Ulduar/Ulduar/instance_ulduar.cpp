/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "Vehicle.h"
#include "ScriptMgr.h"
#include "Transport.h"
#include "TransportMgr.h"
#include "MoveSplineInit.h"
#include "CreatureTextMgr.h"
#include "ulduar.h"

static DoorData const doorData[] =
{
    { GO_LEVIATHAN_DOOR,                BOSS_LEVIATHAN,         DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_XT_002_DOOR,                   BOSS_XT002,             DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_IRON_COUNCIL_DOOR,             BOSS_ASSEMBLY_OF_IRON,  DOOR_TYPE_ROOM,         BOUNDARY_N      },
    { GO_ARCHIVUM_DOOR,                 BOSS_ASSEMBLY_OF_IRON,  DOOR_TYPE_PASSAGE,      BOUNDARY_S      },
    { GO_KOLOGARN_DOOR,                 BOSS_KOLOGARN,          DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
    { GO_THORIM_DOOR,                   BOSS_THORIM,            DOOR_TYPE_ROOM,         BOUNDARY_NONE },
    { GO_HODIR_ENTRANCE,                BOSS_HODIR,             DOOR_TYPE_ROOM,         BOUNDARY_E      },
    { GO_HODIR_DOOR,                    BOSS_HODIR,             DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_HODIR_ICE_DOOR,                BOSS_HODIR,             DOOR_TYPE_PASSAGE,      BOUNDARY_W      },
    { GO_MIMIRON_DOOR_1,                BOSS_MIMIRON,           DOOR_TYPE_ROOM,         BOUNDARY_W      },
    { GO_MIMIRON_DOOR_2,                BOSS_MIMIRON,           DOOR_TYPE_ROOM,         BOUNDARY_E      },
    { GO_MIMIRON_DOOR_3,                BOSS_MIMIRON,           DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_VEZAX_DOOR,                    BOSS_VEZAX,             DOOR_TYPE_PASSAGE,      BOUNDARY_E      },
    { GO_YOGG_SARON_DOOR,               BOSS_YOGG_SARON,        DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_DOODAD_UL_SIGILDOOR_03,        BOSS_ALGALON,           DOOR_TYPE_ROOM,         BOUNDARY_W      },
    { GO_DOODAD_UL_UNIVERSEFLOOR_01,    BOSS_ALGALON,           DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
    { GO_DOODAD_UL_UNIVERSEFLOOR_02,    BOSS_ALGALON,           DOOR_TYPE_SPAWN_HOLE,   BOUNDARY_NONE   },
    { GO_DOODAD_UL_UNIVERSEGLOBE01,     BOSS_ALGALON,           DOOR_TYPE_SPAWN_HOLE,   BOUNDARY_NONE   },
    { GO_DOODAD_UL_ULDUAR_TRAPDOOR_03,  BOSS_ALGALON,           DOOR_TYPE_SPAWN_HOLE,   BOUNDARY_NONE   },
    { 0,                                0,                      DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
};

MinionData const minionData[] =
{
    { NPC_STEELBREAKER,   BOSS_ASSEMBLY_OF_IRON },
    { NPC_MOLGEIM,        BOSS_ASSEMBLY_OF_IRON },
    { NPC_BRUNDIR,        BOSS_ASSEMBLY_OF_IRON },
    { NPC_AURIAYA,        BOSS_AURIAYA          },
    { NPC_SANCTUM_SENTRY, BOSS_AURIAYA          },
    { 0,                  0,                    }
};

const Position MechanoliftSP[24] =
{
    { -197.0118f, -225.5812f, 435.3372f },
    { -90.98926f, -220.8541f, 431.6984f },
    { -375.8252f, 13.914710f, 465.6233f },
    { -352.6684f, -111.5434f, 460.2899f },
    { -282.5771f, -80.13292f, 464.3054f },
    { -257.4545f, -22.57075f, 464.3331f },
    { -275.3568f, -7.686849f, 485.6665f },
    { -180.6254f, -42.81988f, 493.2773f },
    { -190.7038f, 16.543950f, 467.1111f },
    { -24.38552f, -12.49810f, 480.6039f },
    { -36.53396f, -15.37337f, 480.6039f },
    { -75.43772f, -9.785102f, 481.2153f },
    { 5.2411030f, -122.9952f, 487.8521f },
    { -76.85026f, -72.64589f, 473.2685f },
    { 9.5287540f, -64.00825f, 487.8521f },
    { -66.05849f, -64.24707f, 473.2685f },
    { 257.91620f, 298.47140f, 475.8652f },
    { 207.38750f, 318.52550f, 472.8990f },
    { 224.37670f, 308.77100f, 471.4912f },
    { 166.50970f, 313.94460f, 468.9357f },
    { 313.04360f, -167.2283f, 480.2624f },
    { 341.90210f, -85.50977f, 470.5127f },
    { 256.53130f, -349.8177f, 499.8414f },
    { 338.57170f, 163.65960f, 519.7580f },
};

Position const SiegeEngineSP[10] =
{
    // Base camp
    { -813.6979f, -86.89236f, 430.1584f, 6.091199f },
    { -814.5920f, -64.54362f, 429.9267f, 5.969026f },
    { -784.7465f, -33.76389f, 429.9267f, 5.096361f },
    { -756.9477f, -27.94189f, 429.9267f, 5.078908f },
    { -720.1268f, -14.50911f, 429.9267f, 4.852015f },
    // Leviathan
    { 102.38540f, -37.99306f, 409.8870f, 3.106686f },
    { 119.45710f, -28.86344f, 409.8870f, 3.141593f },
    { 137.70850f, -51.48584f, 409.8870f, 3.141593f },
    { 137.94260f, -21.30859f, 409.8870f, 3.141593f },
    { 118.78270f, -46.76601f, 409.8870f, 3.141593f },
};

Position const ChopperSP[10] =
{
    // Base camp
    { -718.3073f, -124.4219f, 430.1585f, 0.174532f },
    { -718.4514f, -118.2483f, 430.2697f, 0.052359f },
    { -718.4514f, -112.6094f, 430.2317f, 0.174532f },
    { -717.8327f, -106.5674f, 430.0239f, 0.122173f },
    { -718.7637f, -100.7456f, 429.9253f, 0.174532f },
    // Leviathan
    { 117.75610f, 2.4394530f, 409.8870f, 3.001966f },
    { 116.91990f, 8.4221470f, 409.8870f, 3.054326f },
    { 117.34000f, 14.301000f, 409.8932f, 3.106686f },
    { 118.00380f, -9.370985f, 409.8870f, 2.897247f },
    { 117.80590f, -3.198622f, 409.8870f, 2.949606f },
};

Position const DemolisherSP[10] =
{
    // Base camp
    { -793.6904f, -240.5745f, 430.9807f, 1.640610f },
    { -766.7025f, -225.0334f, 430.5032f, 1.710423f },
    { -746.2344f, -211.7483f, 431.7550f, 1.832596f },
    { -719.7465f, -165.8455f, 430.1348f, 1.954769f },
    { -729.5452f, -186.2691f, 430.1279f, 1.902409f },
    // Leviathan
    { 135.70950f, 36.255970f, 409.8870f, 3.141593f },
    { 135.35550f, 24.879830f, 409.8870f, 3.176499f },
    { 122.50420f, 42.991860f, 409.8870f, 3.176499f },
    { 121.94910f, 29.138620f, 410.4521f, 3.106686f },
    { 109.03480f, 35.022030f, 409.8870f, 3.141593f },
};

const Position LorekeeperSP = { -764.598999f, -147.707993f, 430.171997f, 3.19395f };

const Position LorekeeperUnitSP = { -759.844971f, -151.132996f, 438.609985f, 0.f };

const GOPosition TeleporterSP[9]=
{
    // Base Camp
    { -706.122009f, -92.602402f, 429.876007f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Concourse
    { 131.248001f, -35.380199f, 409.803986f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Forge
    { 553.232971f, -12.3247f, 409.678986f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Scrapyard
    { 926.291992f, -11.4635f, 418.595001f, -0.017452f, 0.f, 0.f, 0.f, 1.f },
    // Antechamber
    { 1498.050049f, -24.350901f, 420.966003f, 0.034906f, 0.f, 0.f, 0.f, 1.f },
    // Walkway
    { 1859.650024f, -24.9121f, 448.811005f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Conservatory
    { 2086.26001f, -23.994801f, 421.31601f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Spark
    { 2518.159912f, 2569.030029f, 412.299011f, 0.f, 0.f, 0.f, 0.f, 1.f },
    // Prison
    { 1854.819946f, -11.5608f, 334.174988f, 0.f, 0.f, 0.f, 0.f, 1.f },
};

const Position PyriteSP[20] =
{
    { 140.8561f, 17.635520f, 409.887f, 0.f },
    { 143.1526f, -90.43012f, 409.887f, 0.f },
    { 141.7839f, -137.5706f, 409.887f, 0.f },
    { 143.0716f, 20.270350f, 409.887f, 0.f },
    { 136.4947f, -139.5325f, 409.887f, 0.f },
    { 137.2772f, 70.501030f, 409.887f, 0.f },
    { 139.9721f, 20.016550f, 409.887f, 0.f },
    { 141.3270f, -88.49322f, 409.887f, 0.f },
    { 143.0855f, 70.535870f, 409.887f, 0.f },
    { 140.4964f, 70.387370f, 409.887f, 0.f },
    { 139.4150f, -90.46235f, 409.887f, 0.f },
    { 137.7593f, -88.09706f, 409.887f, 0.f },
    { 138.2711f, 17.424640f, 409.887f, 0.f },
    { 141.3230f, 67.985020f, 409.887f, 0.f },
    { 138.2185f, 67.805890f, 409.887f, 0.f },
    { 142.8065f, -139.3072f, 409.887f, 0.f },
    { 138.5749f, -137.5658f, 409.887f, 0.f },
    { 144.0766f, 17.599070f, 409.887f, 0.f },
    { 139.6289f, -139.4983f, 409.887f, 0.f },
    { 145.0191f, -88.62261f, 409.887f, 0.f },
};

const Position BattleMageSP[4]=
{
    { -673.130f, -77.4618f, 426.447f, 5.44543f },
    { -675.228f, -18.3325f, 426.382f, 0.94247f },
    { -672.987f, -86.3619f, 426.448f, 0.14247f },
    { -675.602f, -8.06510f, 426.350f, 0.14543f },
};

const Position ShieldBunnySP[3]=
{
    { -642.507996f, -101.338f, 518.981018f, 0.f },
    { -666.392029f, -4.95139f, 518.596008f, 0.f },
    { -689.106018f, -50.0527f, 428.213013f, 0.f },
};

const GOPosition ShieldSP = { -805.096985f, -78.2313f, 605.219971f, -2.65289f, 0.f, 0.f, 0.f, 1.f };

const Position ArchivumSP[2][2] =
{
    // Brann
    { { 1683.64f, 119.912f, 427.745f, 3.180607f }, { 1439.046f, 118.8712f, 423.6409f, 3.122133f } },
    // Prospector
    { { 1685.66f, 124.285f, 427.747f, 3.122133f }, { 1441.419f, 121.1335f, 423.6409f, 3.180607f } },
};

const Position ArchmageRhydianSP[2] =
{
    { -773.565f, -144.684f, 429.925f, 5.91667f },
    { 239.3158f, -123.644f, 409.817f, 3.08786f },
};

const Position BrannSP[2] =
{
    { -716.567f, -54.8669f, 429.924f, 4.01426f },
    { 233.9606f, -123.437f, 409.705f, 0.00467f },
};

const Position FlyingMachineSP[2] =
{
    { 162.3139f, -298.5704f, 499.2952f, 1.436f },
    { 246.4216f, -80.03793f, 409.8195f, 4.207f },
};

const Position LeviathanOutroBattleMageSP[2] =
{
    // Kirin Tor Battle - Mage
    { 230.508f, -137.1488f, 409.6508f, 5.846853f },
    { 240.250f, -136.4786f, 409.6524f, 3.455752f },
};

const CreatureSpawn LeviathanOutroMageLeftSideSP[6] =
{
    // Kirin Tor Mage
    { 33672, Position(213.432098f, -126.891899f, 409.664703f, 1.413717f) },
    { 33672, Position(215.502808f, -117.476303f, 409.651703f, 1.413717f) },
    { 33672, Position(217.123093f, -127.199203f, 409.659302f, 1.483530f) },
    { 33672, Position(219.193802f, -117.783600f, 409.651703f, 1.483530f) },
    { 33672, Position(220.890503f, -127.426598f, 409.650787f, 1.535890f) },
    { 33672, Position(222.961197f, -118.011101f, 409.694794f, 1.535890f) },
};

const CreatureSpawn LeviathanOutroExpeditionLeftSideSP[6] =
{
    // Expedition Engineer & Expedition Mercenary
    { 34144, Position(214.304993f, -97.7287900f, 409.803925f, 4.695569f) },
    { 34145, Position(224.660507f, -98.4238280f, 409.803925f, 4.686877f) },
    { 34144, Position(214.389404f, -92.3245470f, 409.803925f, 4.711589f) },
    { 34145, Position(224.787994f, -93.4254530f, 409.803925f, 4.687813f) },
    { 34144, Position(214.470993f, -87.3316880f, 409.803925f, 4.717818f) },
    { 34145, Position(224.915604f, -88.4270780f, 409.803925f, 4.691420f) },
};

const CreatureSpawn LeviathanOutroMageRightSideSP[6] =
{
    // Kirin Tor Mage
    { 33672, Position(257.875092f, -127.833099f, 409.886993f, 1.535890f) },
    { 33672, Position(254.107697f, -127.605598f, 409.886993f, 1.483530f) },
    { 33672, Position(255.384293f, -117.761902f, 409.886993f, 1.535890f) },
    { 33672, Position(250.417099f, -127.298698f, 409.886993f, 1.413717f) },
    { 33672, Position(251.617004f, -117.534500f, 409.886993f, 1.483530f) },
    { 33672, Position(247.925995f, -117.227203f, 409.886993f, 1.413717f) },
};

const CreatureSpawn LeviathanOutroExpeditionRightSideSP[6] =
{
    // Expedition Engineer & Expedition Mercenary
    { 34145, Position(256.192413f, -100.648300f, 409.817413f, 4.537513f) },
    { 34144, Position(244.562698f, -98.3617100f, 409.819489f, 4.686916f) },
    { 34145, Position(257.062286f, -95.7245330f, 409.819489f, 4.540576f) },
    { 34144, Position(244.690094f, -93.3633270f, 409.819489f, 4.843683f) },
    { 34145, Position(257.932312f, -90.8007970f, 409.819489f, 4.541533f) },
    { 34144, Position(244.817398f, -88.3649520f, 409.819489f, 4.926108f) },
};

const GOPosition LeviathatOutroPortalSP = { 235.4194f, -138.5261f, 409.5674f, 0.f, 0.f, 0.f, 0.f, 0.f };

const float LeviathanOutroWP[4][3] =
{
    { 231.313f, -131.091f, 409.568f },
    { 243.952f, -130.960f, 409.804f },
    { 206.253f, -81.3309f, 409.804f },
    { 235.858f, -81.3151f, 409.804f },
};

const GOPosition TramButtonSP = { 0.f, -10.30644f, 0.f, 1.570796f, 0.f, 0.f, 0.7071066f, 0.7071069f };

const GOPosition CallTramSP[2] =
{
    { 2277.419922f, 298.692993f, 419.246002f, 3.14159f, 0.f, 0.f, 0.f, 1.f },
    { 2338.320068f, 2565.080078f, 419.246002f, 0.f, 0.f, 0.f, 0.f, 1.f },
};

const GOPosition TrainTurnaroundSP[2] =
{
    { 2309.040039f, 288.705994f, 372.476013f, 0.f, 0.f, 0.f, 0.f, 1.f },
    { 2306.399902f, 2571.850098f, 372.476013f, 0.f, 0.f, 0.f, 0.f, 1.f },
};

class instance_ulduar : public InstanceMapScript
{
    public:
        instance_ulduar() : InstanceMapScript(UlduarScriptName, 603) { }

    private:
        class SummonMechanoliftEvent : public BasicEvent
        {
            public:
                SummonMechanoliftEvent(Unit* lift, uint32 timer, uint8 liftId, uint8 maxCallNumber, uint8 currCallId)
                    : m_lift(lift)
                    , m_timer(timer)
                    , m_liftId(liftId)
                    , m_maxCallNumber(maxCallNumber)
                    , m_currCallId(currCallId)
                { }

                bool Execute(uint64 execTime, uint32 /*diff*/)
                {
                    float dist = frand(25.f, 50.f);
                    float angle = frand(0, float(2 * M_PI));
                    float x = MechanoliftSP[m_liftId].GetPositionX() + dist * std::cos(angle);
                    float y = MechanoliftSP[m_liftId].GetPositionY() + dist * std::sin(angle);
                    float z = MechanoliftSP[m_liftId].GetPositionZ();

                    Trinity::NormalizeMapCoord(x);
                    Trinity::NormalizeMapCoord(y);

                    Position pos(x, y, z);

                    if (Creature* lift = m_lift->SummonCreature(33214, pos))
                        lift->GetMotionMaster()->MoveSplinePath(m_liftId, true, false, 0.f, true, true, true);

                    ++m_currCallId;

                    if (m_currCallId < m_maxCallNumber)
                        m_lift->m_Events.AddEvent(new SummonMechanoliftEvent(m_lift, m_timer, m_liftId, m_maxCallNumber, m_currCallId), m_lift->m_Events.CalculateTime(m_timer));

                    return true;
                }

            private:
                Unit* m_lift;
                uint32 m_timer;
                uint8 m_liftId;
                uint8 m_maxCallNumber;
                uint8 m_currCallId;
        };

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(InstanceMap* map) : InstanceScript(map) { }

            enum
            {
                EVENT_UPDATE_ALGALON_TIMER              = 100,
                EVENT_SPAWN_MECHANOLIFTS                = 200,
                EVENT_REMOVE_SHIELD                     = 300,
                EVENT_LEVIATHAN_INTRO                   = 400,
                EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT       = 500,
                EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT      = 600,
                EVENT_LEVIATHAN_OUTRO_SPAWNS_PENTARUS   = 700,
                EVENT_DESPAWN_LEVIATHAN_VEHICLES        = 800,
                EVENT_ALGALON_CHECK_WEAPON_LVL          = 900,
                EVENT_MIMIRON_TRAM_ACTIVATE             = 1000,
                EVENT_MIMIRON_TRAM_TURNAROUND_ACTIVATE  = 1001,
                EVENT_MIMIRON_TRAM_REACHED_DESTINATION  = 1002,
                EVENT_INITIALIZE_FACELESS_HORROR_LEFT   = 2000,
                EVENT_INITIALIZE_FACELESS_HORROR_RIGHT  = 2001,

                RADIO_SAY_BROKEN_DEFENSES               = 7,
                RADIO_SAY_SOMETHING_IS_COMING           = 8,
                RADIO_SAY_EVASIVE_ACTION                = 9,
                RADIO_SAY_GENERATORS                    = 10,

                SPELL_TELEPORT_VISUAL                   = 51347,

                LEVIATHAN_OUTRO_WP_MAGE_LEFT            = 0,
                LEVIATHAN_OUTRO_WP_MAGE_RIGHT           = 1,
                LEVIATHAN_OUTRO_WP_EXPEDITION_LEFT      = 2,
                LEVIATHAN_OUTRO_WPEXPEDITION_RIGHT      = 3,
            };

            // General
            EventMap events;
            uint32 steelforgedDefendersCount;
            uint32 generalEventsMask;
            uint32 coUAchivePlayerDeathMask;
            GuidList ulduarTowers;
            ObjectGuid teleporterGUID[9];
            ObjectGuid shieldBunnyGUID[3];
            ObjectGuid battleMageGUID[2];
            ObjectGuid shieldGUID;
            ObjectGuid dellorahGUID;
            ObjectGuid rhydianGUID;
            ObjectGuid lorekeeperGUID;
            ObjectGuid lorekeeperProjectionUnitGUID;
            ObjectGuid brannGUID;
            ObjectGuid pentarusGUID;
            ObjectGuid brannRadioGUID;
            ObjectGuid ancientGateGUID;

            // Flame Leviathan
            GuidList pyriteGUID;
            GuidList leviathanVehicleGUID;
            GuidList leviathanVehicleSeatGUID;
            ObjectGuid leviathanGUID;
            ObjectGuid leviathanGateGUID;
            ObjectGuid towerGUID[4];
            ObjectGuid crystalGUID[4];
            uint32 colossusData;
            uint8 unbroken;

            // Ignis the Furnace Master
            ObjectGuid ignisGUID;

            // Razorscale
            ObjectGuid razorscaleGUID;
            ObjectGuid expeditionCommanderGUID;

            // XT-002 Deconstructor
            ObjectGuid xt002GUID;
            ObjectGuid xtToyPileGUID[4];

            // Assembly of Iron
            ObjectGuid assemblyGUID[3];

            // Archivum System
            ObjectGuid archivumSystemGUID;
            ObjectGuid archivumProspectorGUID;
            ObjectGuid archivumConsoleGUID;

            // Kologarn
            ObjectGuid kologarnGUID;
            ObjectGuid kologarnChestGUID;
            ObjectGuid kologarnBridgeGUID;

            // Auriaya
            GuidList auriayaSentryGUID;
            ObjectGuid auriayaGUID;

            // Freya
            ObjectGuid freyaGUID;
            ObjectGuid elderGUID[3];
            ObjectGuid freyaAchieveTriggerGUID;
            bool lumberjacked;
            bool conSpeedAtory;

            // Hodir
            ObjectGuid hodirGUID;
            ObjectGuid hodirRareCacheGUID;
            ObjectGuid hodirChestGUID;
            uint32 hodirRareCacheData;

            // Mimiron
            ObjectGuid mimironGUID;
            ObjectGuid mimironVehicleGUIDs[3];
            ObjectGuid mimironComputerGUID;
            ObjectGuid mimironWorldTriggerGUID;
            ObjectGuid mimironDBTargetGUID;
            ObjectGuid mimironElevatorGUID;
            ObjectGuid mimironButtonGUID;
            ObjectGuid mimironTramGUID;
            ObjectGuid mimironTramButtonGUID;
            ObjectGuid mimironTramControllerGUID[2];
            ObjectGuid mimironTramTurnaroundGUID[2];

            bool tramActivated;

            // Thorim
            GuidList thorimSpectators;
            ObjectGuid thorimGUID;

            // General Vezax
            ObjectGuid vezaxGUID;
            ObjectGuid facelessHorrorRightGUID;
            ObjectGuid facelessHorrorLeftGUID;
            uint8 vezaxTrashRightCount;
            uint8 vezaxTrashLeftCount;

            // Yogg-Saron
            ObjectGuid yoggSaronGUID;
            ObjectGuid voiceOfYoggSaronGUID;
            ObjectGuid saraGUID;
            ObjectGuid brainOfYoggSaronGUID;
            ObjectGuid keeperGUID[4];
            ObjectGuid brainRoomDoorGUID[3];
            uint8 illusion;
            uint8 keepersCount;
            bool summonObservationRingKeeper[4];
            bool summonYSKeeper[4];
            bool isDriveMeCrazyEligible;

            // Algalon the Observer
            ObjectGuid algalonGUID;
            ObjectGuid brannAtAlgalonGUID;
            ObjectGuid algalonSigilDoorGUID[3];
            ObjectGuid algalonFloorGUID[2];
            ObjectGuid algalonUniverseGUID;
            ObjectGuid algalonTrapdoorGUID;
            ObjectGuid giftOfTheObserverGUID;
            time_t algalonActivationTime;
            uint32 algalonTimer;
            uint32 maxPlayerLevel;
            uint32 maxArmorItemLevel;
            uint32 maxWeaponItemLevel;
            bool summonAlgalon;
            bool algalonSummoned;

            void Initialize()
            {
                generalEventsMask = DATA_GENERAL_EVENT_MASK_NOT_STARTED;
                steelforgedDefendersCount = 0;
                algalonTimer = 61;
                algalonActivationTime = 0;
                maxPlayerLevel = 0;
                maxArmorItemLevel = 0;
                maxWeaponItemLevel = 0;
                hodirRareCacheData = 0;
                colossusData = 0;
                illusion = 0;
                keepersCount = 0;
                vezaxTrashRightCount = 0;
                vezaxTrashLeftCount = 0;
                coUAchivePlayerDeathMask = 0;
                unbroken = 1;
                conSpeedAtory = false;
                lumberjacked = false;
                isDriveMeCrazyEligible = true;
                algalonSummoned = false;
                summonAlgalon = false;
                tramActivated = false;

                memset(summonObservationRingKeeper, 0, sizeof(summonObservationRingKeeper));
                memset(summonYSKeeper, 0, sizeof(summonYSKeeper));
                memset(teleporterGUID, 0, sizeof(teleporterGUID));
                memset(shieldBunnyGUID, 0, sizeof(shieldBunnyGUID));
                memset(battleMageGUID, 0, sizeof(battleMageGUID));

                events.ScheduleEvent(EVENT_SPAWN_MECHANOLIFTS, 250);

                SetHeaders(DataHeader);
                SetBossNumber(MAX_ENCOUNTER);

                LoadDoorData(doorData);
                LoadMinionData(minionData);
            }

            void InitializeAfterLoad()
            {
                if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[0], 0, NULL, 1, GO_STATE_ACTIVE))
                    teleporterGUID[0] = go->GetGUID();

                if (Creature* radio = instance->SummonCreature(34054, ShieldBunnySP[2]))
                {
                    brannRadioGUID = radio->GetGUID();
                    radio->SetVisible(false);
                }

                if (!(generalEventsMask & DATA_GENERAL_EVENTS_MACHINES_ACTIVATED))
                {
                    for (uint8 i = 0; i < 2; ++i)
                    {
                        Creature* mage = instance->SummonCreature(33662, BattleMageSP[i]);
                        Creature* bunny = instance->SummonCreature(33779, ShieldBunnySP[i]);

                        if (mage && bunny)
                        {
                            battleMageGUID[i] = mage->GetGUID();
                            shieldBunnyGUID[i] = bunny->GetGUID();

                            mage->setActive(true);
                            bunny->setActive(true);

                            bunny->CastSpell(bunny, 48387, false);
                            mage->CastSpell(bunny, 48310, false);
                        }
                    }

                    if (GameObject* go = instance->SummonGameObject(194484, ShieldSP))
                        shieldGUID = go->GetGUID();
                }
                else
                {
                    for (uint8 i = 2; i < 4; ++i)
                    {
                        if (Creature* mage = instance->SummonCreature(33662, BattleMageSP[i]))
                        {
                            battleMageGUID[i - 2] = mage->GetGUID();
                            mage->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                        }
                    }

                    if (!(generalEventsMask & DATA_GENERAL_EVENTS_REMOVE_SHIELD))
                        generalEventsMask |= DATA_GENERAL_EVENTS_REMOVE_SHIELD;
                }

                if (Creature* bunny = instance->SummonCreature(33779, ShieldBunnySP[2]))
                    shieldBunnyGUID[2] = bunny->GetGUID();

                if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[1], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[1] = go->GetGUID();
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[1], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[1] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }

                if (GetBossState(BOSS_LEVIATHAN) != DONE)
                {
                    instance->SummonCreature(NPC_ARCHMAGE_RHYDIAN_BASE_CAMP, ArchmageRhydianSP[0]);
                    instance->SummonCreature(NPC_BRANN_BRONZBEARD_BASE_CAMP, BrannSP[0]);

                    if (!(generalEventsMask & (DATA_GENERAL_EVENTS_TOWER_ACTIVATED | DATA_GENERAL_EVENTS_MACHINES_ACTIVATED)))
                    {
                        instance->SummonCreature(NPC_LOREKEEPER_BASE_CAMP, LorekeeperSP);
                        instance->SummonCreature(NPC_LORE_KEEPER_PROJECTION_UNIT, LorekeeperUnitSP);
                    }

                    uint8 vehicleCount = instance->Is25ManRaid() ? 5 : 2;

                    if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                    {
                        for (uint8 i = 5; i < 5 + vehicleCount; ++i)
                        {
                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_SIEGE_ENGINE, SiegeEngineSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_CHOPPER, ChopperSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_DEMOLISHER, DemolisherSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                        }

                        for (uint8 i = 0; i < 20; ++i)
                            if (Creature* pyrite = instance->SummonCreature(NPC_PYRITE, PyriteSP[i]))
                                pyriteGUID.push_back(pyrite->GetGUID());
                    }
                    else
                    {
                        for (uint8 i = 0; i < vehicleCount; ++i)
                        {
                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_SIEGE_ENGINE, SiegeEngineSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_CHOPPER, ChopperSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                            if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_DEMOLISHER, DemolisherSP[i], NULL, 15000))
                                creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                        }
                    }

                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[2], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[2] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[2], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[2] = go->GetGUID();

                    instance->SummonGameObject(194481, LeviathatOutroPortalSP);
                    instance->SummonCreature(NPC_ARCHMAGE_RHYDIAN_BASE_CAMP, ArchmageRhydianSP[1]);
                    instance->SummonCreature(NPC_BRANN_BRONZBEARD_LEVIATHAN_OUTRO, BrannSP[1]);
                    instance->SummonCreature(NPC_BRANN_BRONZBEARD_MACHINE, FlyingMachineSP[1]);

                    for (uint8 i = 0; i < 2; ++i)
                        if (Creature* mage = instance->SummonCreature(33662, LeviathanOutroBattleMageSP[i]))
                            mage->CastSpell(mage, 39550, false);

                    for (uint8 i = 0; i < 6; ++i)
                    {
                        instance->SummonCreature(LeviathanOutroMageLeftSideSP[i].entry, LeviathanOutroMageLeftSideSP[i].spawnPos);
                        instance->SummonCreature(LeviathanOutroExpeditionLeftSideSP[i].entry, LeviathanOutroExpeditionLeftSideSP[i].spawnPos);
                        instance->SummonCreature(LeviathanOutroMageRightSideSP[i].entry, LeviathanOutroMageRightSideSP[i].spawnPos);
                        instance->SummonCreature(LeviathanOutroExpeditionRightSideSP[i].entry, LeviathanOutroExpeditionRightSideSP[i].spawnPos);
                    }
                }

                if (GetBossState(BOSS_XT002) != DONE)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[3], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[3] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }

                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[4], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[4] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[3], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[3] = go->GetGUID();

                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[4], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[4] = go->GetGUID();
                }

                if (GetBossState(BOSS_KOLOGARN) != DONE)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[5], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[5] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[5], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[5] = go->GetGUID();
                }

                if (GetBossState(BOSS_FREYA) != DONE)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[6], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[6] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[6], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[6] = go->GetGUID();
                }

                if (GetBossState(BOSS_MIMIRON) != DONE)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[7], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[7] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[7], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[7] = go->GetGUID();
                }

                if (GetBossState(BOSS_VEZAX) != DONE)
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[8], 0, NULL, 1, GO_STATE_READY))
                    {
                        teleporterGUID[8] = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    }
                }
                else
                {
                    if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[8], 0, NULL, 1, GO_STATE_ACTIVE))
                        teleporterGUID[8] = go->GetGUID();
                }

                if (GetBossState(BOSS_ASSEMBLY_OF_IRON) == DONE && !algalonSummoned)
                {
                    if (Creature* brann = instance->SummonCreature(NPC_ARCHIVUM_BRANN, ArchivumSP[0][1]))
                        if (brann->IsAIEnabled())
                            brann->AI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);

                    if (Creature* prospector = instance->SummonCreature(instance->Is25ManRaid() ? NPC_ARCHIVUM_PROSPECTOR_LOREN : NPC_ARCHIVUM_PROSPECTOR_DOREN, ArchivumSP[1][1]))
                    {
                        archivumProspectorGUID = prospector->GetGUID();

                        if (prospector->IsAIEnabled())
                            prospector->AI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);
                    }
                }

                // Keepers at Observation Ring
                if (GetBossState(BOSS_FREYA) == DONE && summonObservationRingKeeper[0] && !keeperGUID[0])
                {
                    summonObservationRingKeeper[0] = false;
                    instance->SummonCreature(NPC_FREYA_OBSERVATION_RING, ObservationRingKeepersPos[0]);
                }

                if (GetBossState(BOSS_HODIR) == DONE && summonObservationRingKeeper[1] && !keeperGUID[1])
                {
                    summonObservationRingKeeper[1] = false;
                    instance->SummonCreature(NPC_HODIR_OBSERVATION_RING, ObservationRingKeepersPos[1]);
                }

                if (GetBossState(BOSS_THORIM) == DONE && summonObservationRingKeeper[2] && !keeperGUID[2])
                {
                    summonObservationRingKeeper[2] = false;
                    instance->SummonCreature(NPC_THORIM_OBSERVATION_RING, ObservationRingKeepersPos[2]);
                }

                if (GetBossState(BOSS_MIMIRON) == DONE && summonObservationRingKeeper[3] && !keeperGUID[3])
                {
                    summonObservationRingKeeper[3] = false;
                    instance->SummonCreature(NPC_MIMIRON_OBSERVATION_RING, ObservationRingKeepersPos[3]);
                }

                // Keepers in Yogg-Saron's room
                if (summonYSKeeper[0])
                    instance->SummonCreature(NPC_FREYA_YS, YSKeepersPos[0]);

                if (summonYSKeeper[1])
                    instance->SummonCreature(NPC_HODIR_YS, YSKeepersPos[1]);

                if (summonYSKeeper[2])
                    instance->SummonCreature(NPC_THORIM_YS, YSKeepersPos[2]);

                if (summonYSKeeper[3])
                    instance->SummonCreature(NPC_MIMIRON_YS, YSKeepersPos[3]);

                if (summonAlgalon)
                {
                    summonAlgalon = false;
                    TempSummon* algalon = instance->SummonCreature(NPC_ALGALON, AlgalonLandPos);

                    if (algalon && algalon->IsAIEnabled() && algalonTimer && algalonTimer <= 60)
                        algalon->AI()->DoAction(ACTION_INIT_ALGALON);
                }

                if (GameObject* go = instance->SummonGameObject(GO_MIMIRON_CALL_TRAM_1, CallTramSP[0]))
                {
                    mimironTramControllerGUID[0] = go->GetGUID();
                    go->setActive(true);
                }

                if (GameObject* go = instance->SummonGameObject(GO_MIMIRON_CALL_TRAM_2, CallTramSP[1]))
                {
                    mimironTramControllerGUID[1] = go->GetGUID();
                    go->setActive(true);
                }

                if (GameObject* go = instance->SummonGameObject(GO_MIMIRON_TRAM_TURNAROUND1, TrainTurnaroundSP[0]))
                {
                    mimironTramTurnaroundGUID[0] = go->GetGUID();
                    go->setActive(true);
                }

                if (GameObject* go = instance->SummonGameObject(GO_MIMIRON_TRAM_TURNAROUND2, TrainTurnaroundSP[1]))
                {
                    mimironTramTurnaroundGUID[1] = go->GetGUID();
                    go->setActive(true);
                }
            }

            void FillInitialWorldStates(WorldPacket& packet) override
            {
                packet << uint32(WORLD_STATE_ALGALON_TIMER_ENABLED) << uint32(algalonTimer && algalonTimer <= 60);
                packet << uint32(WORLD_STATE_ALGALON_DESPAWN_TIMER) << uint32(std::min<uint32>(algalonTimer, 60));
            }

            void Update(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_UPDATE_ALGALON_TIMER:
                            {
                                DoUpdateWorldState(WORLD_STATE_ALGALON_DESPAWN_TIMER, --algalonTimer);

                                if (algalonTimer)
                                    events.ScheduleEvent(EVENT_UPDATE_ALGALON_TIMER, 60000);
                                else
                                {
                                    DoUpdateWorldState(WORLD_STATE_ALGALON_TIMER_ENABLED, 0);
                                    events.CancelEvent(EVENT_UPDATE_ALGALON_TIMER);

                                    if (Creature* algalon = instance->GetCreature(algalonGUID))
                                        algalon->AI()->DoAction(ACTION_DESPAWN_ALGALON);
                                }

                                SaveToDB();
                            }
                            break;
                        case EVENT_SPAWN_MECHANOLIFTS:
                            {
                                for (uint8 i = 0; i < 24; ++i)
                                {
                                    float dist = frand(25.f, 50.f);
                                    float angle = frand(0, float(2 * M_PI));
                                    float x = MechanoliftSP[i].GetPositionX() + dist * std::cos(angle);
                                    float y = MechanoliftSP[i].GetPositionY() + dist * std::sin(angle);
                                    float z = MechanoliftSP[i].GetPositionZ();

                                    Trinity::NormalizeMapCoord(x);
                                    Trinity::NormalizeMapCoord(y);

                                    Position pos(x, y, z);

                                    if (Creature* lift = instance->SummonCreature(33214, pos))
                                    {
                                        lift->GetMotionMaster()->MoveSplinePath(i, true, false, 0.f, true, true, true);

                                        uint32 m_timer = 25000;
                                        uint8 m_maxCallNumber = lift->GetSplineDuration() / m_timer;

                                        lift->m_Events.AddEvent(new SummonMechanoliftEvent(lift, m_timer, i, m_maxCallNumber, 1), lift->m_Events.CalculateTime(m_timer));
                                    }
                                }
                            }
                            break;
                        case EVENT_DESPAWN_LEVIATHAN_VEHICLES:
                            {
                                // Eject all players from vehicles and make them untargetable.
                                // They will be despawned after a while
                                for (auto const& vehicleGuid : leviathanVehicleGUID)
                                {
                                    if (Creature* vehicleCreature = instance->GetCreature(vehicleGuid))
                                    {
                                        if (Vehicle* vehicle = vehicleCreature->GetVehicleKit())
                                        {
                                            for (auto seat : vehicle->Seats)
                                                if (seat.second.Passenger.Guid.IsPlayer())
                                                    if (Player* player = instance->GetPlayer(seat.second.Passenger.Guid))
                                                        player->ExitVehicle();

                                            vehicleCreature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                                            vehicleCreature->DespawnOrUnsummon(60000);
                                        }
                                    }
                                }

                                for (auto const& vehicleGuid : leviathanVehicleSeatGUID)
                                {
                                    if (Creature* vehicleCreature = instance->GetCreature(vehicleGuid))
                                    {
                                        if (Vehicle* vehicle = vehicleCreature->GetVehicleKit())
                                        {
                                            for (auto seat : vehicle->Seats)
                                                if (seat.second.Passenger.Guid.IsPlayer())
                                                    if (Player* player = instance->GetPlayer(seat.second.Passenger.Guid))
                                                        player->ExitVehicle();

                                            vehicleCreature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                                        }
                                    }
                                }

                                if (GameObject* go = instance->GetGameObject(teleporterGUID[2]))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    go->SetGoState(GO_STATE_ACTIVE);
                                }
                            }
                            break;
                        case EVENT_REMOVE_SHIELD:
                            {
                                if (Creature* bunny = instance->GetCreature(shieldBunnyGUID[2]))
                                    bunny->CastSpell(bunny, 63660, false);

                                if (GameObject* go = instance->GetGameObject(shieldGUID))
                                {
                                    go->Delete();
                                    shieldGUID.Clear();
                                }

                                for (auto const& vehicleGuid : leviathanVehicleGUID)
                                    if (Creature* vehicleCreature = instance->GetCreature(vehicleGuid))
                                        vehicleCreature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);

                                for (auto const& vehicleGuid : leviathanVehicleSeatGUID)
                                    if (Creature* vehicleCreature = instance->GetCreature(vehicleGuid))
                                        vehicleCreature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);

                                leviathanVehicleSeatGUID.clear();
                                generalEventsMask |= DATA_GENERAL_EVENTS_REMOVE_SHIELD;
                                SaveToDB();
                            }
                            break;
                        case EVENT_LEVIATHAN_INTRO:
                            {
                                if (Creature* radio = instance->GetCreature(brannRadioGUID))
                                    sCreatureTextMgr->SendChat(radio, RADIO_SAY_BROKEN_DEFENSES, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_LEVIATHAN_INTRO + 1, 7000);
                            }
                            break;
                        case EVENT_LEVIATHAN_INTRO + 1:
                            {
                                if (Creature* radio = instance->GetCreature(brannRadioGUID))
                                    sCreatureTextMgr->SendChat(radio, RADIO_SAY_SOMETHING_IS_COMING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_LEVIATHAN_INTRO + 2, 5000);
                            }
                            break;
                        case EVENT_LEVIATHAN_INTRO + 2:
                            {
                                if (Creature* radio = instance->GetCreature(brannRadioGUID))
                                    sCreatureTextMgr->SendChat(radio, RADIO_SAY_EVASIVE_ACTION, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_LEVIATHAN_INTRO + 3, 6000);
                            }
                            break;
                        case EVENT_LEVIATHAN_INTRO + 3:
                            {
                                if (GameObject* go = instance->GetGameObject(leviathanGateGUID))
                                    go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                                if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                    if (leviathan->IsAIEnabled())
                                        leviathan->AI()->DoAction(ACTION_START_ENCOUNTER);

                                events.ScheduleEvent(EVENT_LEVIATHAN_INTRO + 4, 11000);
                            }
                            break;
                        case EVENT_LEVIATHAN_INTRO + 4:
                            {
                                if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED
                                    && !(generalEventsMask & (DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED | DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED
                                    | DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED | DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED)))
                                    if (Creature* radio = instance->GetCreature(brannRadioGUID))
                                        sCreatureTextMgr->SendChat(radio, RADIO_SAY_GENERATORS, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            }
                            break;
                        case EVENT_ALGALON_CHECK_WEAPON_LVL:
                            {
                                // get item level (recheck weapons)
                                auto const& players = instance->GetPlayers();

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                    if (Player* player = itr->GetSource())
                                        for (uint8 slot = EQUIPMENT_SLOT_MAINHAND; slot <= EQUIPMENT_SLOT_RANGED; ++slot)
                                            if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                                                if (item->GetTemplate()->ItemLevel > maxWeaponItemLevel)
                                                    maxWeaponItemLevel = item->GetTemplate()->ItemLevel;

                                events.ScheduleEvent(EVENT_ALGALON_CHECK_WEAPON_LVL, 1000);
                            }
                            break;
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 0:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 1:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 2:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 3:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 4:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 5:
                            {
                                uint32 index = eventId - EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT;

                                Position mageSP = { LeviathatOutroPortalSP.x, LeviathatOutroPortalSP.y, LeviathatOutroPortalSP.z, LeviathatOutroPortalSP.ang };

                                if (Creature* creature = instance->SummonCreature(LeviathanOutroMageLeftSideSP[index].entry, mageSP))
                                {
                                    creature->CastSpell(creature, SPELL_TELEPORT_VISUAL, false);
                                    MoveToLeaviathanOutro(creature, &LeviathanOutroMageLeftSideSP[index].spawnPos, LEVIATHAN_OUTRO_WP_MAGE_LEFT);
                                }

                                Position ExpeditionSP = { TeleporterSP[1].x, TeleporterSP[1].y, TeleporterSP[1].z, TeleporterSP[1].ang };

                                if (Creature* creature = instance->SummonCreature(LeviathanOutroExpeditionLeftSideSP[index].entry, ExpeditionSP))
                                    MoveToLeaviathanOutro(creature, &LeviathanOutroExpeditionLeftSideSP[index].spawnPos, LEVIATHAN_OUTRO_WP_EXPEDITION_LEFT);

                                events.ScheduleEvent(EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + index, 1000);
                            }
                            break;
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 0:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 1:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 2:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 3:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 4:
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT + 5:
                            {
                                uint32 index = eventId - EVENT_LEVIATHAN_OUTRO_SPAWNS_RIGHT;

                                Position mageSP = { LeviathatOutroPortalSP.x, LeviathatOutroPortalSP.y, LeviathatOutroPortalSP.z, LeviathatOutroPortalSP.ang };

                                if (Creature* creature = instance->SummonCreature(LeviathanOutroMageRightSideSP[index].entry, mageSP))
                                {
                                    creature->CastSpell(creature, SPELL_TELEPORT_VISUAL, false);
                                    MoveToLeaviathanOutro(creature, &LeviathanOutroMageRightSideSP[index].spawnPos, LEVIATHAN_OUTRO_WP_MAGE_RIGHT);
                                }

                                Position ExpeditionSP = { TeleporterSP[1].x, TeleporterSP[1].y, TeleporterSP[1].z, TeleporterSP[1].ang };

                                if (Creature* creature = instance->SummonCreature(LeviathanOutroExpeditionRightSideSP[index].entry, ExpeditionSP))
                                    MoveToLeaviathanOutro(creature, &LeviathanOutroExpeditionRightSideSP[index].spawnPos, LEVIATHAN_OUTRO_WPEXPEDITION_RIGHT);

                                ++index;

                                if (index < 6)
                                    events.ScheduleEvent(EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + index, 1000);
                                else
                                    events.ScheduleEvent(EVENT_LEVIATHAN_OUTRO_SPAWNS_PENTARUS, 1000);
                            }
                            break;
                        case EVENT_LEVIATHAN_OUTRO_SPAWNS_PENTARUS:
                            {
                                Position mageSP = { LeviathatOutroPortalSP.x, LeviathatOutroPortalSP.y, LeviathatOutroPortalSP.z, LeviathatOutroPortalSP.ang };

                                if (Creature* archmage = instance->SummonCreature(NPC_ARCHMAGE_RHYDIAN_BASE_CAMP, mageSP))
                                {
                                    archmage->CastSpell(archmage, SPELL_TELEPORT_VISUAL, false);
                                    archmage->GetMotionMaster()->MoveSplinePoint(ArchmageRhydianSP[1]);
                                }
                            }
                            break;
                        case EVENT_MIMIRON_TRAM_ACTIVATE:
                            {
                                                            //TODO: Fix needed
                                //if (GameObject* tram = instance->GetGameObject(mimironTramGUID))
                                //    if (SimpleTransport* transport = tram->ToSimpleTransport())
                                //        transport->EnableMoving();
                            }
                            break;
                        case EVENT_MIMIRON_TRAM_TURNAROUND_ACTIVATE:
                            {
                                if (GameObject* tram = instance->GetGameObject(mimironTramGUID))
                                {
                                    uint8 turnaroundIndex = tram->GetGoState() == GO_STATE_ACTIVE ? 1 : 0;

                                    if (GameObject* turnaround = instance->GetGameObject(mimironTramTurnaroundGUID[turnaroundIndex]))
                                        turnaround->UseDoorOrButton();
                                }
                            }
                            break;
                        case EVENT_MIMIRON_TRAM_REACHED_DESTINATION:
                            {
                                if (GameObject* button = instance->GetGameObject(mimironTramButtonGUID))
                                    button->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE | GO_FLAG_NOT_SELECTABLE);

                                if (GameObject* tram = instance->GetGameObject(mimironTramGUID))
                                {
                                    uint8 buttonIndex = tram->GetGoState() == GO_STATE_ACTIVE ? 0 : 1;

                                    if (GameObject* button = instance->GetGameObject(mimironTramControllerGUID[buttonIndex]))
                                        button->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE | GO_FLAG_NOT_SELECTABLE);
                                }
                            }
                            break;
                        case EVENT_INITIALIZE_FACELESS_HORROR_RIGHT:
                            {
                                if (!vezaxTrashRightCount)
                                    if (Creature* faceless = instance->GetCreature(facelessHorrorRightGUID))
                                        if (faceless->IsAIEnabled() && faceless->IsAlive())
                                            faceless->AI()->SetData(TYPE_FACELESS_PATROL_PATH_ID, 1);
                            }
                            break;
                        case EVENT_INITIALIZE_FACELESS_HORROR_LEFT:
                            {
                                if (!vezaxTrashLeftCount)
                                    if (Creature* faceless = instance->GetCreature(facelessHorrorLeftGUID))
                                        if (faceless->IsAIEnabled() && faceless->IsAlive())
                                            faceless->AI()->SetData(TYPE_FACELESS_PATROL_PATH_ID, 2);
                            }
                            break;
                    }
                }
            }

            void MoveToLeaviathanOutro(Creature* mover, const Position* finalPos, uint32 waypointIndex)
            {
                Movement::MoveSplineInit init(mover);

                // First waypoint for spline system, would be overrided for current unit coords
                G3D::Vector3 fake_point(0.f, 0.f, 0.f);
                init.Path().push_back(fake_point);

                G3D::Vector3 point(LeviathanOutroWP[waypointIndex][0], LeviathanOutroWP[waypointIndex][1], LeviathanOutroWP[waypointIndex][2]);
                init.Path().push_back(point);

                G3D::Vector3 final_point(finalPos->GetPositionX(),finalPos->GetPositionY(),finalPos->GetPositionZ());
                init.Path().push_back(final_point);

                init.SetFacing(finalPos->GetOrientation());
                init.Launch();
            }

            void UpdateDoorState(GameObject* door) override
            {
                // leviathan doors are set to DOOR_TYPE_ROOM except the one it uses to enter the room
                // which has to be set to DOOR_TYPE_PASSAGE
                if (door->GetEntry() == GO_LEVIATHAN_DOOR && door->GetPositionX() > 400.f)
                    door->SetGoState(GetBossState(BOSS_LEVIATHAN) == DONE ? GO_STATE_ACTIVE : GO_STATE_READY);
                else
                    InstanceScript::UpdateDoorState(door);
            }

            void AddDoor(GameObject* door, bool add, bool update = true) override
            {
                // leviathan doors are South except the one it uses to enter the room
                // which is North and should not be used for boundary checks in BossAI::CheckBoundary()
                if (door->GetEntry() == GO_LEVIATHAN_DOOR && door->GetPositionX() > 400.f)
                {
                    if (add)
                        GetBossInfo(BOSS_LEVIATHAN)->door[DOOR_TYPE_PASSAGE].insert(door->GetGUID());
                    else
                        GetBossInfo(BOSS_LEVIATHAN)->door[DOOR_TYPE_PASSAGE].erase(door->GetGUID());

                    if (add)
                        UpdateDoorState(door);
                }
                else
                    InstanceScript::AddDoor(door, add);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_DELORAH_BASE_CAMP:
                        dellorahGUID = creature->GetGUID();
                        break;
                    case NPC_ARCHMAGE_RHYDIAN_BASE_CAMP:
                        rhydianGUID = creature->GetGUID();
                        break;
                    case NPC_LOREKEEPER_BASE_CAMP:
                        lorekeeperGUID = creature->GetGUID();
                        break;
                    case NPC_BRANN_BRONZBEARD_BASE_CAMP:
                    case NPC_BRANN_BRONZBEARD_LEVIATHAN_OUTRO:
                    case NPC_ARCHIVUM_BRANN:
                        brannGUID = creature->GetGUID();
                        break;
                    case NPC_ARCHMAGE_PENTARUS_BASE_CAMP:
                        pentarusGUID = creature->GetGUID();
                        break;
                    case NPC_LORE_KEEPER_PROJECTION_UNIT:
                        lorekeeperProjectionUnitGUID = creature->GetGUID();
                        break;
                    case NPC_ARCHIVUM_SYSTEM:
                        archivumSystemGUID = creature->GetGUID();
                        break;

                    case NPC_LEVIATHAN:
                        leviathanGUID = creature->GetGUID();
                        break;
                    case NPC_SALVAGED_CHOPPER:
                    case NPC_SALVAGED_DEMOLISHER:
                    case NPC_SALVAGED_SIEGE_ENGINE:
                        {
                            leviathanVehicleGUID.push_back(creature->GetGUID());

                            if (!(generalEventsMask & DATA_GENERAL_EVENTS_MACHINES_ACTIVATED))
                                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                        }
                        break;
                    case NPC_SALVAGED_DEMOLISHER_SEAT:
                    case NPC_SALVAGED_SIEGE_ENGINE_TURRET:
                        {
                            if (!(generalEventsMask & DATA_GENERAL_EVENTS_MACHINES_ACTIVATED))
                            {
                                leviathanVehicleSeatGUID.push_back(creature->GetGUID());
                                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                            }
                        }
                        break;

                    case NPC_IGNIS:
                        ignisGUID = creature->GetGUID();
                        break;

                    // Razorscale
                    case NPC_RAZORSCALE:
                        razorscaleGUID = creature->GetGUID();
                        break;
                    case NPC_EXPEDITION_COMMANDER:
                        expeditionCommanderGUID = creature->GetGUID();
                        break;

                    // XT-002 Deconstructor
                    case NPC_XT002:
                        xt002GUID = creature->GetGUID();
                        break;
                    case NPC_XT_TOY_PILE:
                        {
                            for (uint8 i = 0; i < 4; ++i)
                            {
                                if (!xtToyPileGUID[i])
                                {
                                    xtToyPileGUID[i] = creature->GetGUID();
                                    break;
                                }
                            }
                        }
                        break;

                    // Assembly of Iron
                    case NPC_STEELBREAKER:
                        assemblyGUID[0] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_MOLGEIM:
                        assemblyGUID[1] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_BRUNDIR:
                        assemblyGUID[2] = creature->GetGUID();
                        AddMinion(creature, true);
                        break;

                    case NPC_KOLOGARN:
                        kologarnGUID = creature->GetGUID();
                        break;

                    case NPC_AURIAYA:
                        auriayaGUID = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_SANCTUM_SENTRY:
                        auriayaSentryGUID.push_back(creature->GetGUID());
                        AddMinion(creature, true);
                        break;

                    // Hodir
                    case NPC_HODIR:
                        hodirGUID = creature->GetGUID();
                        break;

                    case NPC_THORIM:
                        thorimGUID = creature->GetGUID();
                        break;
                    case 32922:
                    case 32923:
                    case 32924:
                    case 32925:
                        thorimSpectators.push_back(creature->GetGUID());
                        break;

                    // Freya
                    case NPC_FREYA:
                        freyaGUID = creature->GetGUID();
                        break;
                    case NPC_IRONBRANCH:
                        {
                            elderGUID[0] = creature->GetGUID();

                            if (GetBossState(BOSS_FREYA) == DONE)
                                creature->DespawnOrUnsummon();
                        }
                        break;
                    case NPC_BRIGHTLEAF:
                        {
                            elderGUID[1] = creature->GetGUID();

                            if (GetBossState(BOSS_FREYA) == DONE)
                                creature->DespawnOrUnsummon();
                        }
                        break;
                    case NPC_STONEBARK:
                        {
                            elderGUID[2] = creature->GetGUID();

                            if (GetBossState(BOSS_FREYA) == DONE)
                                creature->DespawnOrUnsummon();
                        }
                        break;
                    case NPC_FREYA_ACHIEVE_TRIGGER:
                        freyaAchieveTriggerGUID = creature->GetGUID();
                        break;

                    // Mimiron
                    case NPC_MIMIRON:
                        mimironGUID = creature->GetGUID();
                        break;
                    case NPC_LEVIATHAN_MKII:
                        mimironVehicleGUIDs[0] = creature->GetGUID();
                        break;
                    case NPC_VX_001:
                        mimironVehicleGUIDs[1] = creature->GetGUID();
                        break;
                    case NPC_AERIAL_COMMAND_UNIT:
                        mimironVehicleGUIDs[2] = creature->GetGUID();
                        break;
                    case NPC_COMPUTER:
                        mimironComputerGUID = creature->GetGUID();
                        break;
                    case NPC_WORLD_TRIGGER_MIMIRON:
                        mimironWorldTriggerGUID = creature->GetGUID();
                        break;
                    case NPC_DB_TARGET:
                        mimironDBTargetGUID = creature->GetGUID();
                        break;

                    case 33818:
                    case 33819:
                    case 33820:
                    case 33822:
                    case 33824:
                    case 33823:
                    case 33838:
                        {
                            if (creature->IsAlive() && creature->GetPositionZ() <= 350.f)
                            {
                                if (creature->GetPositionX() >= 1875.f)
                                    ++vezaxTrashRightCount;
                                else if (creature->GetPositionX() <= 1825.f)
                                    ++vezaxTrashLeftCount;
                            }
                        }
                        break;
                    case 33772:
                        {
                            if (creature->GetPositionZ() <= 350.f)
                            {
                                if (creature->GetPositionX() >= 1850.f)
                                {
                                    facelessHorrorRightGUID = creature->GetGUID();
                                    events.ScheduleEvent(EVENT_INITIALIZE_FACELESS_HORROR_RIGHT, 1000);
                                }
                                else
                                {
                                    facelessHorrorLeftGUID = creature->GetGUID();
                                    events.ScheduleEvent(EVENT_INITIALIZE_FACELESS_HORROR_LEFT, 1000);
                                }
                            }
                        }
                        break;
                    case NPC_VEZAX:
                        vezaxGUID = creature->GetGUID();
                        break;

                    // Yogg-Saron
                    case NPC_YOGG_SARON:
                        yoggSaronGUID = creature->GetGUID();
                        break;
                    case NPC_VOICE_OF_YOGG_SARON:
                        voiceOfYoggSaronGUID = creature->GetGUID();
                        break;
                    case NPC_BRAIN_OF_YOGG_SARON:
                        brainOfYoggSaronGUID = creature->GetGUID();
                        break;
                    case NPC_SARA:
                        saraGUID = creature->GetGUID();
                        break;
                    case NPC_FREYA_YS:
                        keeperGUID[0] = creature->GetGUID();
                        summonYSKeeper[0] = false;
                        SaveToDB();
                        ++keepersCount;
                        break;
                    case NPC_HODIR_YS:
                        keeperGUID[1] = creature->GetGUID();
                        summonYSKeeper[1] = false;
                        SaveToDB();
                        ++keepersCount;
                        break;
                    case NPC_THORIM_YS:
                        keeperGUID[2] = creature->GetGUID();
                        summonYSKeeper[2] = false;
                        SaveToDB();
                        ++keepersCount;
                        break;
                    case NPC_MIMIRON_YS:
                        keeperGUID[3] = creature->GetGUID();
                        summonYSKeeper[3] = false;
                        SaveToDB();
                        ++keepersCount;
                        break;
                    case NPC_SANITY_WELL:
                        creature->SetReactState(REACT_PASSIVE);
                        break;

                    // Algalon
                    case NPC_ALGALON:
                        algalonGUID = creature->GetGUID();
                        break;
                    case NPC_BRANN_BRONZBEARD_ALG:
                        brannAtAlgalonGUID = creature->GetGUID();
                        break;
                    //! These creatures are summoned by something else than Algalon
                    //! but need to be controlled/despawned by him - so they need to be
                    //! registered in his summon list
                    case NPC_ALGALON_VOID_ZONE_VISUAL_STALKER:
                    case NPC_ALGALON_STALKER_ASTEROID_TARGET_01:
                    case NPC_ALGALON_STALKER_ASTEROID_TARGET_02:
                    case NPC_UNLEASHED_DARK_MATTER:
                        {
                            if (Creature* algalon = instance->GetCreature(algalonGUID))
                                algalon->AI()->JustSummoned(creature);
                        }
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_XT_TOY_PILE:
                        {
                            for (uint8 i = 0; i < 4; ++i)
                            {
                                if (xtToyPileGUID[i] == creature->GetGUID())
                                {
                                    xtToyPileGUID[i].Clear();
                                    break;
                                }
                            }
                        }
                        break;
                    case NPC_STEELBREAKER:
                    case NPC_MOLGEIM:
                    case NPC_BRUNDIR:
                        AddMinion(creature, false);
                        break;
                    case NPC_BRANN_BRONZBEARD_ALG:
                        {
                            if (brannAtAlgalonGUID == creature->GetGUID())
                                brannAtAlgalonGUID.Clear();
                        }
                        break;
                        // Mimiron
                    case NPC_LEVIATHAN_MKII:
                        mimironVehicleGUIDs[0].Clear();
                        break;
                    case NPC_VX_001:
                        mimironVehicleGUIDs[1].Clear();
                        break;
                    case NPC_AERIAL_COMMAND_UNIT:
                        mimironVehicleGUIDs[2].Clear();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    // leviathan
                    case GO_LEVIATHAN_GATE:
                        {
                            leviathanGateGUID = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);
                        }
                        break;
                    case GO_MIMIRONS_STORM_GENERATOR:
                        {
                            towerGUID[0] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(towerGUID[0], true, go);
                        }
                        break;
                    case GO_FREYAS_STORM_GENERATOR:
                        {
                            towerGUID[1] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(towerGUID[1], true, go);
                        }
                        break;
                    case GO_THORIMS_STORM_GENERATOR:
                        {
                            towerGUID[2] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(towerGUID[2], true, go);
                        }
                        break;
                    case GO_HODIRS_STORM_GENERATOR:
                        {
                            towerGUID[3] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(towerGUID[3], true, go);
                        }
                        break;

                    case GO_MIMIRONS_TARGETTING_CRYSTAL:
                        {
                            crystalGUID[0] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(crystalGUID[0], true, go);
                        }
                        break;
                    case GO_FREYAS_TARGETTING_CRYSTAL:
                        {
                            crystalGUID[1] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(crystalGUID[1], true, go);
                        }
                        break;
                    case GO_THORIMS_TARGETTING_CRYSTAL:
                        {
                            crystalGUID[2] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(crystalGUID[2], true, go);
                        }
                        break;
                    case GO_HODIRS_TARGETTING_CRYSTAL:
                        {
                            crystalGUID[3] = go->GetGUID();
                            go->setActive(true);

                            if (generalEventsMask & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED
                                || !(generalEventsMask & DATA_GENERAL_EVENTS_TOWER_ACTIVATED))
                                HandleGameObject(crystalGUID[3], true, go);
                        }
                        break;
                    case 194403:
                    case 194408:
                    case 194411:
                    case 194375:
                    case 194398:
                    case 194401:
                    case 194402:
                    case 194404:
                    case 194410:
                    case 194413:
                    case 194406:
                    case 194414:
                    case 194405:
                    case 194370:
                    case 194412:
                    case 194399:
                    case 194377:
                    case 194371:
                    case 194415:
                    case 194400:
                    case 194407:
                    case 194409:
                    case 194506:
                        ulduarTowers.push_back(go->GetGUID());
                        go->setActive(true);
                        break;

                    case GO_KOLOGARN_CHEST_HERO:
                    case GO_KOLOGARN_CHEST:
                        kologarnChestGUID = go->GetGUID();
                        break;
                    case GO_KOLOGARN_BRIDGE:
                        {
                            kologarnBridgeGUID = go->GetGUID();

                            if (GetBossState(BOSS_KOLOGARN) == DONE)
                                HandleGameObject(ObjectGuid::Empty, false, go);
                        }
                        break;

                    case GO_HODIR_RARE_CACHE_OF_WINTER_HERO:
                    case GO_HODIR_RARE_CACHE_OF_WINTER:
                        hodirRareCacheGUID = go->GetGUID();
                        break;
                    case GO_HODIR_CHEST_HERO:
                    case GO_HODIR_CHEST:
                        hodirChestGUID = go->GetGUID();
                        break;

                    case GO_MIMIRON_ELEVATOR:
                        mimironElevatorGUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_MIMIRON_BUTTON:
                        mimironButtonGUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_MIMIRON_TRAM:
                        {
                            mimironTramGUID = go->GetGUID();

                            if (SimpleTransport* tram = go->ToSimpleTransport())
                            {
                                if (GameObject* button = tram->SummonGOPassenger(GO_MIMIRON_ACTIVATE_TRAM, TramButtonSP))
                                {
                                    mimironTramButtonGUID = button->GetGUID();
                                    button->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE | GO_FLAG_NOT_SELECTABLE);
                                }
                            }
                        }
                        break;

                    case GO_ANCIENT_GATE_OF_THE_KEEPERS:
                        {
                            if (GetBossState(BOSS_HODIR) == DONE &&
                                GetBossState(BOSS_THORIM) == DONE &&
                                GetBossState(BOSS_FREYA) == DONE &&
                                GetBossState(BOSS_MIMIRON) == DONE)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);

                            ancientGateGUID = go->GetGUID();
                        }
                        break;

                    case GO_BRAIN_ROOM_DOOR_1:
                        brainRoomDoorGUID[0] = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_BRAIN_ROOM_DOOR_2:
                        brainRoomDoorGUID[1] = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_BRAIN_ROOM_DOOR_3:
                        brainRoomDoorGUID[2] = go->GetGUID();
                        go->setActive(true);
                        break;

                    case GO_CELESTIAL_PLANETARIUM_ACCESS_10:
                    case GO_CELESTIAL_PLANETARIUM_ACCESS_25:
                        {
                            go->setActive(true);

                            if (algalonSummoned)
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE);
                        }
                        break;
                    case GO_DOODAD_UL_SIGILDOOR_01:
                        {
                            algalonSigilDoorGUID[0] = go->GetGUID();
                            go->setActive(true);

                            if (algalonSummoned)
                                go->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case GO_DOODAD_UL_SIGILDOOR_02:
                        {
                            algalonSigilDoorGUID[1] = go->GetGUID();
                            go->setActive(true);

                            if (algalonSummoned)
                                go->SetGoState(GO_STATE_ACTIVE);
                        }
                        break;
                    case GO_DOODAD_UL_SIGILDOOR_03:
                        algalonSigilDoorGUID[2] = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_DOODAD_UL_UNIVERSEFLOOR_01:
                        algalonFloorGUID[0] = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_DOODAD_UL_UNIVERSEFLOOR_02:
                        algalonFloorGUID[1] = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_DOODAD_UL_UNIVERSEGLOBE01:
                        algalonUniverseGUID = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_DOODAD_UL_ULDUAR_TRAPDOOR_03:
                        algalonTrapdoorGUID = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_GIFT_OF_THE_OBSERVER_10:
                    case GO_GIFT_OF_THE_OBSERVER_25:
                        giftOfTheObserverGUID = go->GetGUID();
                        break;

                    case GO_LEVIATHAN_DOOR:
                    case GO_XT_002_DOOR:
                    case GO_IRON_COUNCIL_DOOR:
                    case GO_ARCHIVUM_DOOR:
                    case GO_HODIR_ENTRANCE:
                    case GO_HODIR_DOOR:
                    case GO_HODIR_ICE_DOOR:
                    case GO_MIMIRON_DOOR_1:
                    case GO_MIMIRON_DOOR_2:
                    case GO_MIMIRON_DOOR_3:
                    case GO_VEZAX_DOOR:
                    case GO_YOGG_SARON_DOOR:
                    case GO_KOLOGARN_DOOR:
                    case GO_THORIM_DOOR:
                        AddDoor(go, true);
                        go->setActive(true);
                        break;

                    case GO_ULDUAR_SHIELD:
                        go->setActive(true);
                        break;
                    case GO_ARCHIVUM_CONSOLE:
                        archivumConsoleGUID = go->GetGUID();
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_LEVIATHAN_DOOR:
                    case GO_XT_002_DOOR:
                    case GO_IRON_COUNCIL_DOOR:
                    case GO_ARCHIVUM_DOOR:
                    case GO_HODIR_ENTRANCE:
                    case GO_HODIR_DOOR:
                    case GO_HODIR_ICE_DOOR:
                    case GO_MIMIRON_DOOR_1:
                    case GO_MIMIRON_DOOR_2:
                    case GO_MIMIRON_DOOR_3:
                    case GO_VEZAX_DOOR:
                    case GO_YOGG_SARON_DOOR:
                    case GO_DOODAD_UL_SIGILDOOR_03:
                    case GO_DOODAD_UL_UNIVERSEFLOOR_01:
                    case GO_DOODAD_UL_UNIVERSEFLOOR_02:
                    case GO_DOODAD_UL_UNIVERSEGLOBE01:
                    case GO_DOODAD_UL_ULDUAR_TRAPDOOR_03:
                        AddDoor(go, false);
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                // Champion/Conqueror of Ulduar
                if (unit->GetTypeId() == TYPEID_PLAYER)
                {
                    for (uint8 i = 0; i < BOSS_ALGALON; i++)
                    {
                        if (GetBossState(i) == IN_PROGRESS)
                        {
                            coUAchivePlayerDeathMask |= (1 << i);
                            SaveToDB();
                        }
                    }
                }

                Creature* creature = unit->ToCreature();

                if (!creature)
                    return;

                switch (creature->GetEntry())
                {
                    case NPC_CORRUPTED_SERVITOR:
                    case NPC_MISGUIDED_NYMPH:
                    case NPC_GUARDIAN_LASHER:
                    case NPC_FOREST_SWARMER:
                    case NPC_MANGROVE_ENT:
                    case NPC_IRONROOT_LASHER:
                    case NPC_NATURES_BLADE:
                    case NPC_GUARDIAN_OF_LIFE:
                        {
                            if (!conSpeedAtory)
                            {
                                DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, CRITERIA_CON_SPEED_ATORY);
                                conSpeedAtory = true;
                            }
                        }
                        break;
                    case NPC_IRONBRANCH:
                    case NPC_STONEBARK:
                    case NPC_BRIGHTLEAF:
                        {
                            if (!lumberjacked)
                            {
                                DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, CRITERIA_LUMBERJACKED);
                                lumberjacked = true;
                            }
                        }
                        break;
                    case NPC_SALVAGED_CHOPPER:
                    case NPC_SALVAGED_DEMOLISHER:
                    case NPC_SALVAGED_SIEGE_ENGINE:
                        {
                            leviathanVehicleGUID.remove(unit->GetGUID());

                            if (GetBossState(BOSS_LEVIATHAN) == NOT_STARTED)
                                if (TempSummon* summoned = instance->SummonCreature(creature->GetEntry(), creature->GetHomePosition(), NULL, 15000))
                                    summoned->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                        }
                        break;
                    case 33818:
                    case 33819:
                    case 33820:
                    case 33822:
                    case 33824:
                    case 33823:
                    case 33838:
                        {
                            float x, y, z;
                            creature->GetRespawnPosition(x, y, z);

                            if (z <= 350.f)
                            {
                                if (x >= 1875.f)
                                {
                                    --vezaxTrashRightCount;

                                    if (!vezaxTrashRightCount)
                                        if (Creature* faceless = instance->GetCreature(facelessHorrorRightGUID))
                                            if (faceless->IsAIEnabled() && faceless->IsAlive())
                                                faceless->AI()->SetData(TYPE_FACELESS_PATROL_PATH_ID, 1);
                                }
                                else if (x <= 1825.f)
                                {
                                    --vezaxTrashLeftCount;

                                    if (!vezaxTrashLeftCount)
                                        if (Creature* faceless = instance->GetCreature(facelessHorrorLeftGUID))
                                            if (faceless->IsAIEnabled() && faceless->IsAlive())
                                                faceless->AI()->SetData(TYPE_FACELESS_PATROL_PATH_ID, 2);
                                }
                            }
                        }
                        break;
                }
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/) override
            {
                switch (eventId)
                {
                    case 21605:
                        {
                            if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                leviathan->AI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);
                        }
                        break;
                    case 20964:
                        {
                            if (Creature* razorscale = instance->GetCreature(razorscaleGUID))
                                razorscale->AI()->DoAction(ACTION_HARPOON_SHOT);
                        }
                        break;
                    case 21606:
                        {
                            if (Creature* xt002 = instance->GetCreature(xt002GUID))
                                xt002->AI()->DoAction(ACTION_SCRAP_REPAIR);
                        }
                        break;
                    case 21045:
                        {
                            if (Creature* hodir = instance->GetCreature(hodirGUID))
                                hodir->AI()->DoAction(ACTION_START_ENCOUNTER);
                        }
                        break;
                    case 20896:
                        {
                            if (Creature* hodir = instance->GetCreature(hodirGUID))
                                hodir->AI()->DoAction(ACTION_HODIR_FLASH_FREEZE);
                        }
                        break;
                    case EVENT_ACTIVATE_SANITY_WELL:
                        {
                            if (Creature* freya = instance->GetCreature(keeperGUID[0]))
                                freya->AI()->DoAction(ACTION_SANITY_WELLS);
                        }
                        break;
                    case EVENT_HODIRS_PROTECTIVE_GAZE_PROC:
                        {
                            if (Creature* hodir = instance->GetCreature(keeperGUID[1]))
                                hodir->AI()->DoAction(ACTION_FLASH_FREEZE);
                        }
                        break;
                }
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ACTIVATE_TRAM)
                {
                    tramActivated = true;

                    for (uint8 i = 0; i < 2; ++i)
                        if (GameObject* go = instance->GetGameObject(mimironTramControllerGUID[i]))
                            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_IN_USE | GO_FLAG_NOT_SELECTABLE);

                    events.ScheduleEvent(EVENT_MIMIRON_TRAM_ACTIVATE, 4000);
                    events.ScheduleEvent(EVENT_MIMIRON_TRAM_TURNAROUND_ACTIVATE, 39000);
                    events.ScheduleEvent(EVENT_MIMIRON_TRAM_REACHED_DESTINATION, 70000);
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case BOSS_LEVIATHAN:
                        {
                            switch (state)
                            {
                                case NOT_STARTED:
                                    {
                                        if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                        {
                                            unbroken = 0;
                                            DespawnCreatureContainer(pyriteGUID);
                                            DespawnCreatureContainer(leviathanVehicleGUID);

                                            for (uint8 i = 0; i < 20; ++i)
                                                if (Creature* pyrite = instance->SummonCreature(NPC_PYRITE, PyriteSP[i]))
                                                    pyriteGUID.push_back(pyrite->GetGUID());

                                            uint8 vehicleCount = instance->Is25ManRaid() ? 5 : 2;

                                            for (uint8 i = 5; i < 5 + vehicleCount; ++i)
                                            {
                                                if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_SIEGE_ENGINE, SiegeEngineSP[i], NULL, 15000))
                                                    creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                                if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_CHOPPER, ChopperSP[i], NULL, 15000))
                                                    creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                                if (TempSummon* creature = instance->SummonCreature(NPC_SALVAGED_DEMOLISHER, DemolisherSP[i], NULL, 15000))
                                                    creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                            }
                                        }
                                    }
                                    break;
                                case DONE:
                                    {
                                        if (GameObject* go = instance->SummonGameObject(194569, TeleporterSP[2], 0, NULL, 1, GO_STATE_ACTIVE))
                                            teleporterGUID[2] = go->GetGUID();

                                        DespawnCreature(brannGUID);
                                        DespawnCreature(rhydianGUID);

                                        Creature* machine = instance->SummonCreature(NPC_BRANN_BRONZBEARD_MACHINE, FlyingMachineSP[0]);
                                        Creature* brann = instance->SummonCreature(NPC_BRANN_BRONZBEARD_LEVIATHAN_OUTRO, FlyingMachineSP[0]);

                                        if (machine && brann)
                                        {
                                            brann->EnterVehicle(machine);

                                            if (machine->IsAIEnabled())
                                                machine->AI()->DoAction(ACTION_START_ENCOUNTER);
                                        }

                                        events.ScheduleEvent(EVENT_LEVIATHAN_OUTRO_SPAWNS_LEFT + 0, 1000);

                                        for (uint8 i = 0; i < 2; ++i)
                                        {
                                            if (Creature* mage = instance->SummonCreature(33662, LeviathanOutroBattleMageSP[i]))
                                            {
                                                mage->CastSpell(mage, SPELL_TELEPORT_VISUAL, false);
                                                mage->CastSpell(mage, 39550, false);
                                            }
                                        }

                                        for (auto guid : ulduarTowers)
                                            if (GameObject* tower = instance->GetGameObject(guid))
                                                if (tower->GetDestructibleState() != GO_DESTRUCTIBLE_DESTROYED)
                                                    tower->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);

                                        instance->SummonGameObject(194481, LeviathatOutroPortalSP);
                                        ulduarTowers.clear();
                                        events.ScheduleEvent(EVENT_DESPAWN_LEVIATHAN_VEHICLES, 5 * IN_MILLISECONDS);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case BOSS_XT002:
                        {
                            if (GameObject* go = instance->GetGameObject(teleporterGUID[3]))
                            {
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                go->SetGoState(GO_STATE_ACTIVE);
                            }

                            if (GameObject* go = instance->GetGameObject(teleporterGUID[4]))
                            {
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                go->SetGoState(GO_STATE_ACTIVE);
                            }
                        }
                        break;
                    case BOSS_VEZAX:
                        {
                            if (GameObject* go = instance->GetGameObject(teleporterGUID[7]))
                            {
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                go->SetGoState(GO_STATE_ACTIVE);
                            }
                        }
                        break;
                    case BOSS_ASSEMBLY_OF_IRON:
                        {
                            if (state == DONE)
                            {
                                for (uint8 i = 0; i < 3; ++i)
                                    if (Creature* boss = instance->GetCreature(assemblyGUID[i]))
                                        if (boss->IsAIEnabled())
                                            boss->AI()->DoAction(ACTION_DONE_ENCOUNTER);

                                if (!algalonSummoned)
                                {
                                    algalonSummoned = true;
                                    DespawnCreature(brannGUID);

                                    if (Creature* brann = instance->SummonCreature(NPC_ARCHIVUM_BRANN, ArchivumSP[0][0]))
                                        if (brann->IsAIEnabled())
                                            brann->AI()->DoAction(ACTION_START_ENCOUNTER);

                                    if (Creature* prospector = instance->SummonCreature(instance->Is25ManRaid() ? NPC_ARCHIVUM_PROSPECTOR_LOREN : NPC_ARCHIVUM_PROSPECTOR_DOREN, ArchivumSP[1][0]))
                                    {
                                        archivumProspectorGUID = prospector->GetGUID();

                                        if (prospector->IsAIEnabled())
                                            prospector->AI()->DoAction(ACTION_START_ENCOUNTER);
                                    }
                                }
                            }
                        }
                        break;
                    case BOSS_IGNIS:
                    case BOSS_RAZORSCALE:
                    case BOSS_YOGG_SARON:
                        break;
                    case BOSS_AURIAYA:
                        {
                            if (state == NOT_STARTED)
                            {
                                for (auto const& guid : auriayaSentryGUID)
                                {
                                    if (Creature* sentry = instance->GetCreature(guid))
                                    {
                                        float x, y, z, o;
                                        sentry->GetRespawnPosition(x, y, z, &o);
                                        sentry->NearTeleportTo(x, y, z, o);
                                    }
                                }
                            }
                        }
                        break;
                    case BOSS_HODIR:
                        {
                            if (state == DONE)
                            {
                                if (GetBossState(BOSS_THORIM) == DONE &&
                                    GetBossState(BOSS_FREYA) == DONE &&
                                    GetBossState(BOSS_MIMIRON) == DONE)
                                {
                                    if (GameObject* door = instance->GetGameObject(ancientGateGUID))
                                        door->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                                }

                                if (GameObject* HodirRareCache = instance->GetGameObject(hodirRareCacheGUID))
                                    if (GetData(DATA_HODIR_RARE_CACHE))
                                        HodirRareCache->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                if (GameObject* HodirChest = instance->GetGameObject(hodirChestGUID))
                                    HodirChest->SetRespawnTime(HodirChest->GetRespawnDelay());

                                instance->SummonCreature(NPC_HODIR_OBSERVATION_RING, ObservationRingKeepersPos[1]);
                            }
                        }
                        break;
                    case BOSS_THORIM:
                        {
                            if (state == DONE)
                            {
                                if (GetBossState(BOSS_HODIR) == DONE &&
                                    GetBossState(BOSS_FREYA) == DONE &&
                                    GetBossState(BOSS_MIMIRON) == DONE)
                                {
                                    if (GameObject* door = instance->GetGameObject(ancientGateGUID))
                                        door->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                                }

                                for (auto guid : thorimSpectators)
                                    if (Creature* spectator = instance->GetCreature(guid))
                                        if (spectator->IsAIEnabled())
                                            spectator->AI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);

                                instance->SummonCreature(NPC_THORIM_OBSERVATION_RING, ObservationRingKeepersPos[2]);
                            }
                        }
                        break;
                    case BOSS_MIMIRON:
                        {
                            if (state == DONE)
                            {
                                if (GetBossState(BOSS_HODIR) == DONE &&
                                    GetBossState(BOSS_FREYA) == DONE &&
                                    GetBossState(BOSS_THORIM) == DONE)
                                {
                                    if (GameObject* door = instance->GetGameObject(ancientGateGUID))
                                        door->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                                }

                                if (GameObject* go = instance->GetGameObject(teleporterGUID[7]))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    go->SetGoState(GO_STATE_ACTIVE);
                                }

                                instance->SummonCreature(NPC_MIMIRON_OBSERVATION_RING, ObservationRingKeepersPos[3]);
                            }
                        }
                        break;
                    case BOSS_FREYA:
                        {
                            if (state == DONE)
                            {
                                if (GetBossState(BOSS_HODIR) == DONE &&
                                    GetBossState(BOSS_MIMIRON) == DONE &&
                                    GetBossState(BOSS_THORIM) == DONE)
                                {
                                    if (GameObject* door = instance->GetGameObject(ancientGateGUID))
                                        door->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                                }

                                if (GameObject* go = instance->GetGameObject(teleporterGUID[6]))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    go->SetGoState(GO_STATE_ACTIVE);
                                }

                                instance->SummonCreature(NPC_FREYA_OBSERVATION_RING, ObservationRingKeepersPos[0]);
                            }
                        }
                        break;
                    case BOSS_IRONBRANCH:
                    case BOSS_STONEBARK:
                    case BOSS_BRIGHTLEAF:
                        {
                            if (GetBossState(BOSS_BRIGHTLEAF) == DONE && GetBossState(BOSS_IRONBRANCH) == DONE && GetBossState(BOSS_STONEBARK) == DONE && GetBossState(BOSS_FREYA) != DONE)
                                if (Creature* trigger = instance->GetCreature(freyaAchieveTriggerGUID))
                                    trigger->CastSpell(trigger, SPELL_LUMBERJACKED_CREDIT, true);
                        }
                        break;
                    case BOSS_KOLOGARN:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* go = instance->GetGameObject(kologarnChestGUID))
                                {
                                    go->SetRespawnTime(go->GetRespawnDelay());
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                }

                                if (GameObject* go = instance->GetGameObject(teleporterGUID[5]))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    go->SetGoState(GO_STATE_ACTIVE);
                                }

                                HandleGameObject(kologarnBridgeGUID, false);
                            }
                        }
                        break;
                    case BOSS_ALGALON:
                        {
                            switch (state)
                            {
                                case DONE:
                                    {
                                        events.CancelEvent(EVENT_UPDATE_ALGALON_TIMER);
                                        DoUpdateWorldState(WORLD_STATE_ALGALON_TIMER_ENABLED, 0);
                                        algalonTimer = 61;

                                        if (GameObject* go = instance->GetGameObject(giftOfTheObserverGUID))
                                            go->SetRespawnTime(go->GetRespawnDelay());

                                        events.CancelEvent(EVENT_ALGALON_CHECK_WEAPON_LVL);
                                    }
                                    break;
                                case NOT_STARTED:
                                    events.CancelEvent(EVENT_ALGALON_CHECK_WEAPON_LVL);
                                    break;
                                case IN_PROGRESS:
                                    {
                                        // get item level (armor cannot be swapped in combat)
                                        auto const& players = instance->GetPlayers();

                                        for (auto itr = players.begin(); itr != players.end(); ++itr)
                                        {
                                            if (Player* player = itr->GetSource())
                                            {
                                                if (player->getLevel() > maxPlayerLevel)
                                                    maxPlayerLevel = player->getLevel();

                                                for (uint8 slot = EQUIPMENT_SLOT_START; slot < EQUIPMENT_SLOT_END; ++slot)
                                                {
                                                    if (slot == EQUIPMENT_SLOT_TABARD || slot == EQUIPMENT_SLOT_BODY)
                                                        continue;

                                                    if (Item* item = player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot))
                                                    {
                                                        if (slot >= EQUIPMENT_SLOT_MAINHAND && slot <= EQUIPMENT_SLOT_RANGED)
                                                        {
                                                            if (item->GetTemplate()->ItemLevel > maxWeaponItemLevel)
                                                                maxWeaponItemLevel = item->GetTemplate()->ItemLevel;
                                                        }
                                                        else if (item->GetTemplate()->ItemLevel > maxArmorItemLevel)
                                                            maxArmorItemLevel = item->GetTemplate()->ItemLevel;
                                                    }
                                                }
                                            }
                                        }

                                        events.ScheduleEvent(EVENT_ALGALON_CHECK_WEAPON_LVL, 1000);
                                    }
                                    break;
                                case SPECIAL:
                                    algalonTimer = 60;
                                    algalonActivationTime = sWorld->GetGameTime();
                                    DoUpdateWorldState(WORLD_STATE_ALGALON_TIMER_ENABLED, 1);
                                    DoUpdateWorldState(WORLD_STATE_ALGALON_DESPAWN_TIMER, 60);
                                    events.ScheduleEvent(EVENT_UPDATE_ALGALON_TIMER, 60000);
                                    break;
                                default:
                                    break;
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
                    case TYPE_ULDUAR_GENERAL_EVENT:
                        {
                            switch (data)
                            {
                                case DATA_GENERAL_EVENTS_INTRO:
                                    {
                                        if (!(generalEventsMask & (DATA_GENERAL_EVENTS_INTRO | DATA_GENERAL_EVENTS_TOWER_ACTIVATED | DATA_GENERAL_EVENTS_MACHINES_ACTIVATED)))
                                            if (Creature* dellorah = instance->GetCreature(dellorahGUID))
                                                if (dellorah->IsAIEnabled())
                                                    dellorah->AI()->DoAction(ACTION_START_ENCOUNTER);
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_TOWER_ACTIVATED:
                                    {
                                        for (uint8 i = 0; i < 4; ++i)
                                        {
                                            HandleGameObject(towerGUID[i], false);
                                            HandleGameObject(crystalGUID[i], false);
                                        }
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_MACHINES_ACTIVATED:
                                    {
                                        if (Creature* lorekeeper = instance->GetCreature(lorekeeperGUID))
                                            lorekeeper->DespawnOrUnsummon();

                                        if (Creature* unit = instance->GetCreature(lorekeeperProjectionUnitGUID))
                                        {
                                            unit->GetMotionMaster()->MoveSplinePath(1, true, false, 20.f);
                                            unit->DespawnOrUnsummon(unit->GetSplineDuration());
                                        }

                                        if (Creature* dellorah = instance->GetCreature(dellorahGUID))
                                            if (dellorah->IsAIEnabled())
                                                dellorah->AI()->DoAction(ACTION_PROCESS_ENCOUNTER_SPECIAL);
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_REMOVE_SHIELD:
                                    {
                                        for (uint8 i = 0; i < 2; ++i)
                                        {
                                            if (Creature* mage = instance->GetCreature(battleMageGUID[i]))
                                            {
                                                mage->GetMotionMaster()->MoveSplinePoint(BattleMageSP[i + 2], 0.f, false, false, NULL, 0.12f);
                                                mage->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                                            }

                                            if (Creature* bunny = instance->GetCreature(shieldBunnyGUID[i]))
                                                bunny->RemoveAllAurasOnEvade();
                                        }

                                        events.ScheduleEvent(EVENT_REMOVE_SHIELD, 2500);
                                    }
                                    return;
                                case DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED:
                                    {
                                        HandleGameObject(towerGUID[0], true);
                                        HandleGameObject(crystalGUID[0], true);

                                        if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                            if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                                leviathan->m_Events.AddEvent(new DelayEventDoAction(leviathan, ACTION_PROCESS_ENCOUNTER_SPECIAL), leviathan->m_Events.CalculateTime(1000));
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED:
                                    {
                                        HandleGameObject(towerGUID[1], true);
                                        HandleGameObject(crystalGUID[1], true);

                                        if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                            if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                                leviathan->m_Events.AddEvent(new DelayEventDoAction(leviathan, ACTION_PROCESS_ENCOUNTER_SPECIAL), leviathan->m_Events.CalculateTime(1000));
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED:
                                    {
                                        HandleGameObject(towerGUID[2], true);
                                        HandleGameObject(crystalGUID[2], true);

                                        if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                            if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                                leviathan->m_Events.AddEvent(new DelayEventDoAction(leviathan, ACTION_PROCESS_ENCOUNTER_SPECIAL), leviathan->m_Events.CalculateTime(1000));
                                    }
                                    break;
                                case DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED:
                                    {
                                        HandleGameObject(towerGUID[3], true);
                                        HandleGameObject(crystalGUID[3], true);

                                        if (generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                                            if (Creature* leviathan = instance->GetCreature(leviathanGUID))
                                                leviathan->m_Events.AddEvent(new DelayEventDoAction(leviathan, ACTION_PROCESS_ENCOUNTER_SPECIAL), leviathan->m_Events.CalculateTime(1000));
                                    }
                                    break;
                            }

                            if (!(generalEventsMask & data))
                            {
                                generalEventsMask |= data;
                                SaveToDB();
                            }
                        }
                        break;
                    case TYPE_STEELFORGED_DEFENDER:
                        {
                            switch (data)
                            {
                                case DATA_SUMMONED:
                                    ++steelforgedDefendersCount;
                                    break;
                                case DATA_DIED:
                                    {
                                        if (steelforgedDefendersCount)
                                            --steelforgedDefendersCount;
                                    }
                                    break;
                            }
                        }
                        break;
                    case DATA_COLOSSUS_DIED:
                        {
                           colossusData += data;

                            if (colossusData == 2 && !(generalEventsMask & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED))
                            {
                                generalEventsMask |= DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED;

                                if (GameObject* go = instance->GetGameObject(teleporterGUID[1]))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    go->SetGoState(GO_STATE_ACTIVE);
                                }

                                events.ScheduleEvent(EVENT_LEVIATHAN_INTRO, 1000);
                            }

                            SaveToDB();
                        }
                        break;
                    case DATA_HODIR_RARE_CACHE:
                        {
                            hodirRareCacheData = data;

                            if (!hodirRareCacheData)
                                if (GameObject* go = instance->GetGameObject(hodirRareCacheGUID))
                                    go->Delete();
                        }
                        break;
                    case DATA_UNBROKEN:
                        unbroken = data;
                        break;
                    case DATA_ILLUSION:
                        illusion = data;
                        break;
                    case DATA_DRIVE_ME_CRAZY:
                        isDriveMeCrazyEligible = data ? true : false;
                        break;
                    case DATA_ALGALON_SUMMON_STATE:
                        algalonSummoned = true;
                        SaveToDB();
                        DespawnCreature(brannGUID);
                        DespawnCreature(archivumProspectorGUID);
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_DELLORAH_BASE_CAMP:
                        return dellorahGUID;
                    case DATA_RHYDIAN_BASE_CAMP:
                        return rhydianGUID;
                    case DATA_LOREKEEPER_BASE_CAMP:
                        return lorekeeperGUID;
                    case DATA_LOREKEEPER_PROJECTION_UNIT:
                        return lorekeeperProjectionUnitGUID;
                    case DATA_BRANN_BASE_CAMP:
                        return brannGUID;
                    case DATA_PENTARUS_BASE_CAMP:
                        return pentarusGUID;
                    case DATA_BRANN_RADIO:
                        return brannRadioGUID;
                    case DATA_ARCHIVUM_SYSTEM:
                        return archivumSystemGUID;
                    case DATA_ARCHIVUM_BRANN:
                        return brannGUID;
                    case DATA_ARCHIVUM_PROSPECTOR:
                        return archivumProspectorGUID;
                    case DATA_ARCHIVUM_CONSOLE:
                        return archivumConsoleGUID;

                    case BOSS_LEVIATHAN:
                        return leviathanGUID;

                    case BOSS_IGNIS:
                        return ignisGUID;

                    // Razorscale
                    case BOSS_RAZORSCALE:
                        return razorscaleGUID;
                    case DATA_EXPEDITION_COMMANDER:
                        return expeditionCommanderGUID;

                    // XT-002 Deconstructor
                    case BOSS_XT002:
                        return xt002GUID;
                    case DATA_TOY_PILE_0:
                    case DATA_TOY_PILE_1:
                    case DATA_TOY_PILE_2:
                    case DATA_TOY_PILE_3:
                        return xtToyPileGUID[type - DATA_TOY_PILE_0];

                    // Assembly of Iron
                    case DATA_STEELBREAKER:
                        return assemblyGUID[0];
                    case DATA_MOLGEIM:
                        return assemblyGUID[1];
                    case DATA_BRUNDIR:
                        return assemblyGUID[2];

                    case BOSS_KOLOGARN:
                        return kologarnGUID;
                    case BOSS_AURIAYA:
                        return auriayaGUID;
                    case BOSS_HODIR:
                        return hodirGUID;
                    case BOSS_THORIM:
                        return thorimGUID;

                    // Freya
                    case BOSS_FREYA:
                        return freyaGUID;
                    case BOSS_BRIGHTLEAF:
                        return elderGUID[0];
                    case BOSS_IRONBRANCH:
                        return elderGUID[1];
                    case BOSS_STONEBARK:
                        return elderGUID[2];

                    // Mimiron
                    case BOSS_MIMIRON:
                        return mimironGUID;
                    case DATA_LEVIATHAN_MK_II:
                        return mimironVehicleGUIDs[0];
                    case DATA_VX_001:
                        return mimironVehicleGUIDs[1];
                    case DATA_AERIAL_COMMAND_UNIT:
                        return mimironVehicleGUIDs[2];
                    case DATA_COMPUTER:
                        return mimironComputerGUID;
                    case DATA_MIMIRON_WORLD_TRIGGER:
                        return mimironWorldTriggerGUID;
                    case DATA_MIMIRON_DB_TARGET:
                        return mimironDBTargetGUID;
                    case DATA_MIMIRON_ELEVATOR:
                        return mimironElevatorGUID;
                    case DATA_MIMIRON_BUTTON:
                        return mimironButtonGUID;
                    case DATA_MIMIRON_TRAM:
                        return mimironTramGUID;

                    case BOSS_VEZAX:
                        return vezaxGUID;

                    // Yogg-Saron
                    case BOSS_YOGG_SARON:
                        return yoggSaronGUID;
                    case DATA_VOICE_OF_YOGG_SARON:
                        return voiceOfYoggSaronGUID;
                    case DATA_BRAIN_OF_YOGG_SARON:
                        return brainOfYoggSaronGUID;
                    case DATA_SARA:
                        return saraGUID;
                    case GO_BRAIN_ROOM_DOOR_1:
                        return brainRoomDoorGUID[0];
                    case GO_BRAIN_ROOM_DOOR_2:
                        return brainRoomDoorGUID[1];
                    case GO_BRAIN_ROOM_DOOR_3:
                        return brainRoomDoorGUID[2];
                    case DATA_FREYA_YS:
                        return keeperGUID[0];
                    case DATA_HODIR_YS:
                        return keeperGUID[1];
                    case DATA_THORIM_YS:
                        return keeperGUID[2];
                    case DATA_MIMIRON_YS:
                        return keeperGUID[3];

                    // Algalon
                    case BOSS_ALGALON:
                        return algalonGUID;
                    case DATA_SIGILDOOR_01:
                        return algalonSigilDoorGUID[0];
                    case DATA_SIGILDOOR_02:
                        return algalonSigilDoorGUID[1];
                    case DATA_SIGILDOOR_03:
                        return algalonSigilDoorGUID[2];
                    case DATA_UNIVERSE_FLOOR_01:
                        return algalonFloorGUID[0];
                    case DATA_UNIVERSE_FLOOR_02:
                        return algalonFloorGUID[1];
                    case DATA_UNIVERSE_GLOBE:
                        return algalonUniverseGUID;
                    case DATA_ALGALON_TRAPDOOR:
                        return algalonTrapdoorGUID;
                    case DATA_BRANN_BRONZEBEARD_ALG:
                        return brannAtAlgalonGUID;
                }

                return ObjectGuid::Empty;
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_ULDUAR_GENERAL_EVENT:
                        return generalEventsMask;
                    case TYPE_STEELFORGED_DEFENDER_COUNT:
                        return steelforgedDefendersCount;
                    case DATA_COLOSSUS_DIED:
                        return colossusData;
                    case DATA_HODIR_RARE_CACHE:
                        return hodirRareCacheData;
                    case DATA_UNBROKEN:
                        return unbroken;
                    case DATA_ILLUSION:
                        return illusion;
                    case DATA_KEEPERS_COUNT:
                        return keepersCount;
                    case DATA_MIMIRON_TRAIN_ACTIVATED:
                        return tramActivated;
                }

                return 0;
            }

            bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const*, Unit const* /* = NULL */, uint32 /* = 0 */) override
            {
                switch (criteriaId)
                {
                    case CRITERIA_HERALD_OF_TITANS:
                        return maxArmorItemLevel <= MAX_HERALD_ARMOR_ITEMLEVEL && maxWeaponItemLevel <= MAX_HERALD_WEAPON_ITEMLEVEL && maxPlayerLevel == 80;
                    case CRITERIA_WAITS_DREAMING_STORMWIND_25:
                    case CRITERIA_WAITS_DREAMING_STORMWIND_10:
                        return illusion == STORMWIND_ILLUSION;
                    case CRITERIA_WAITS_DREAMING_CHAMBER_25:
                    case CRITERIA_WAITS_DREAMING_CHAMBER_10:
                        return illusion == CHAMBER_ILLUSION;
                    case CRITERIA_WAITS_DREAMING_ICECROWN_25:
                    case CRITERIA_WAITS_DREAMING_ICECROWN_10:
                        return illusion == ICECROWN_ILLUSION;
                    case CRITERIA_DRIVE_ME_CRAZY_10:
                    case CRITERIA_DRIVE_ME_CRAZY_25:
                        return isDriveMeCrazyEligible;
                    case CRITERIA_THREE_LIGHTS_IN_THE_DARKNESS_10:
                    case CRITERIA_THREE_LIGHTS_IN_THE_DARKNESS_25:
                        return keepersCount <= 3;
                    case CRITERIA_TWO_LIGHTS_IN_THE_DARKNESS_10:
                    case CRITERIA_TWO_LIGHTS_IN_THE_DARKNESS_25:
                        return keepersCount <= 2;
                    case CRITERIA_ONE_LIGHT_IN_THE_DARKNESS_10:
                    case CRITERIA_ONE_LIGHT_IN_THE_DARKNESS_25:
                        return keepersCount <= 1;
                    case CRITERIA_ALONE_IN_THE_DARKNESS_10:
                    case CRITERIA_ALONE_IN_THE_DARKNESS_25:
                    case CRITERIA_DEATHS_DEMISE:
                        return keepersCount == 0;
                    case CRITERIA_C_O_U_LEVIATHAN_10:
                    case CRITERIA_C_O_U_LEVIATHAN_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_LEVIATHAN)) == 0;
                    case CRITERIA_C_O_U_IGNIS_10:
                    case CRITERIA_C_O_U_IGNIS_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_IGNIS)) == 0;
                    case CRITERIA_C_O_U_RAZORSCALE_10:
                    case CRITERIA_C_O_U_RAZORSCALE_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_RAZORSCALE)) == 0;
                    case CRITERIA_C_O_U_XT002_10:
                    case CRITERIA_C_O_U_XT002_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_XT002)) == 0;
                    case CRITERIA_C_O_U_IRON_COUNCIL_10:
                    case CRITERIA_C_O_U_IRON_COUNCIL_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_ASSEMBLY_OF_IRON)) == 0;
                    case CRITERIA_C_O_U_KOLOGARN_10:
                    case CRITERIA_C_O_U_KOLOGARN_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_KOLOGARN)) == 0;
                    case CRITERIA_C_O_U_AURIAYA_10:
                    case CRITERIA_C_O_U_AURIAYA_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_AURIAYA)) == 0;
                    case CRITERIA_C_O_U_HODIR_10:
                    case CRITERIA_C_O_U_HODIR_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_HODIR)) == 0;
                    case CRITERIA_C_O_U_THORIM_10:
                    case CRITERIA_C_O_U_THORIM_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_THORIM)) == 0;
                    case CRITERIA_C_O_U_FREYA_10:
                    case CRITERIA_C_O_U_FREYA_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_FREYA)) == 0;
                    case CRITERIA_C_O_U_MIMIRON_10:
                    case CRITERIA_C_O_U_MIMIRON_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_MIMIRON)) == 0;
                    case CRITERIA_C_O_U_VEZAX_10:
                    case CRITERIA_C_O_U_VEZAX_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_VEZAX)) == 0;
                    case CRITERIA_C_O_U_YOGG_SARON_10:
                    case CRITERIA_C_O_U_YOGG_SARON_25:
                        return (coUAchivePlayerDeathMask & (1 << BOSS_YOGG_SARON)) == 0;
                }

                return false;
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                uint64 num = uint64(algalonActivationTime);
                uint32 hi, lo;
                hi = num >> 32;
                lo = num & 0xFFFFFFFF;

                data << generalEventsMask << ' ' << colossusData << ' ' << lo << ' ' << hi << ' ' << uint32(algalonSummoned ? 1 : 0);

                for (uint8 i = 0; i < 4; ++i)
                    data << ' ' << uint32(keeperGUID[i] ? 1 : 0);

                data << ' ' << coUAchivePlayerDeathMask << ' ' << uint32(tramActivated);
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> generalEventsMask;
                data >> colossusData;

                uint32 hi, lo;

                data >> lo;
                data >> hi;

                uint64 num = (uint64(hi) << 32) | uint64(lo);
                algalonActivationTime = time_t(num);

                uint32 tempState;
                data >> tempState;
                algalonSummoned = tempState != 0;

                time_t currTime = sWorld->GetGameTime();

                if (algalonSummoned && GetBossState(BOSS_ALGALON) != DONE)
                {
                    if (currTime > algalonActivationTime && (currTime - algalonActivationTime >= 3600))
                    {
                        summonAlgalon = false;
                        SetBossState(BOSS_ALGALON, DONE);
                    }
                    else
                    {
                        summonAlgalon = true;

                        if (currTime > algalonActivationTime)
                            algalonTimer = 60 - uint32((currTime - algalonActivationTime) / 60);

                        if (algalonTimer && algalonTimer <= 60)
                        {
                            events.ScheduleEvent(EVENT_UPDATE_ALGALON_TIMER, 60000);
                            DoUpdateWorldState(WORLD_STATE_ALGALON_TIMER_ENABLED, 1);
                            DoUpdateWorldState(WORLD_STATE_ALGALON_DESPAWN_TIMER, algalonTimer);
                        }
                    }
                }

                for (uint8 i = 0; i < 4; ++i)
                {
                    data >> tempState;
                    summonYSKeeper[i] = tempState != 0;
                }

                if (GetBossState(BOSS_FREYA) == DONE && !summonYSKeeper[0])
                    summonObservationRingKeeper[0] = true;

                if (GetBossState(BOSS_HODIR) == DONE && !summonYSKeeper[1])
                    summonObservationRingKeeper[1] = true;

                if (GetBossState(BOSS_THORIM) == DONE && !summonYSKeeper[2])
                    summonObservationRingKeeper[2] = true;

                if (GetBossState(BOSS_MIMIRON) == DONE && !summonYSKeeper[3])
                    summonObservationRingKeeper[3] = true;

                data >> coUAchivePlayerDeathMask;

                data >> tramActivated;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }
};

void AddSC_instance_ulduar()
{
    new instance_ulduar();
}
