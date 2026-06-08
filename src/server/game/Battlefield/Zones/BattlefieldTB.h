#ifndef BATTLEFIELD_TB_H_
#define BATTLEFIELD_TB_H_

#include "Battlefield.h"
#include "CreatureAI.h"
#include "CreatureTextMgr.h"
#include "ScriptedCreature.h"

// At 20 minutes = http://i.imgur.com/LKnyfBb.png
// At 16 minutes = http://i.imgur.com/bKXuL1B.png
// At 15 minutes = main gate shut, mining ores despawned, all quest givers/mobs despawned, starts allowing pre-queue
// Reward: http://i.imgur.com/JUG8hRK.png

static const std::vector<uint32> TBPrepStages =
{
    1200000,
    1020000,
    960000,
    900000,
    60000
};

enum TBTimersAndStages
{
    BATTLEFIELD_TB_WAR_TIME                 = 900000,  // 15 minutes (in milliseconds),
    BATTLEFIELD_TB_WAIT_TIME                = 8100000, // 2 hours and 15 minutes (in milliseconds)

    BATTLEFIELD_TB_PREP_STAGE_IN_5_MINUTES  = 0,
    BATTLEFIELD_TB_PREP_STAGE_IN_2_MINUTES,
    BATTLEFIELD_TB_PREP_STAGE_IN_1_MINUTE,
    BATTLEFIELD_TB_PREP_STAGE_START,
    BATTLEFIELD_TB_BATTLE_IN_1_MINUTE
};

enum TBWorldLocations
{
    BATTLEFIELD_TB_BH_TELEPORT_LOCATION,
    BATTLEFIELD_TB_ATTACKER_START_LOCATION,
    BATTLEFIELD_TB_DEFENDER_START_LOCATION,
    BATTLEFIELD_TB_NOT_IN_WAR_TELEPORT_LOCATION,
    BATTLEFIELD_TB_MAX_LOCATION
};

const WorldLocation TBLocations[BATTLEFIELD_TB_MAX_LOCATION] =
{
    WorldLocation(732, -1211.488f, 981.282f, 119.729f, 3.242f),
    WorldLocation(732, -853.5670f, 1189.40f, 114.276f, 3.083f),
    WorldLocation(732, -1228.526f, 974.994f, 155.352f, 5.532f),
    WorldLocation(732, -618.2873f, 1184.37f, 95.5976f, 6.149f)
};

const Position AbandonedSiegeEnginePositions[6] =
{
    { -1442.300f, 1141.07f, 123.632f, 4.241f },
    { -1106.570f, 1196.34f, 121.802f, 0.401f },
    { -1258.260f, 780.497f, 122.441f, 1.484f },
    { -1438.300f, 1095.24f, 121.136f, 5.288f },
    { -1108.520f, 1111.33f, 121.278f, 1.379f },
    { -1213.010f, 782.236f, 121.447f, 1.676f }
};

enum TolbaradMapData
{
    BATTLEFIELD_TB_ZONEID = 5095,
    BATTLEFIELD_TB_MAPID  = 732
};

enum TolbaradAreaData
{
    BATTLEFIELD_TB_AREA_D_BLOCK                 = 5657,
    BATTLEFIELD_TB_AREA_BARADIN_HOLD            = 5399,
    BATTLEFIELD_TB_AREA_THE_HOLE                = 5659,
    BATTLEFIELD_TB_AREA_CURSED_DEPTHS           = 5658,

    BATTLEFIELD_TB_WMO_AREA_BH                  = 52582,

    BATTLEFIELD_TB_PLAYER_TP_D_BLOCK            = 0,
    BATTLEFIELD_TB_PLAYER_TP_THE_HOLE,
    BATTLEFIELD_TB_PLAYER_TP_CURSED_DEPTHS,
    BATTLEFIELD_TB_PLAYER_TP_MAX
};

const Position TBPlayerTeleportPositions[BATTLEFIELD_TB_PLAYER_TP_MAX] =
{
    { -1093.686f, 1150.772f, 120.437f, 3.133f },
    { -1486.263f, 1124.944f, 124.604f, 6.272f },
    { -1233.296f, 788.9350f, 119.422f, 1.560f }
};

enum TBSpellData
{
    BATTLEFIELD_TB_SPELL_WAITING_TO_RESSURECT           = 2584,
    BATTLEFIELD_TB_SPELL_SPIRIT_HEAL_CHANNEL            = 22011,
    BATTLEFIELD_TB_SPELL_SPIRIT_HEAL                    = 22012,
    BATTLEFIELD_TB_SPELL_RESSURECTION_IMPACT_VISUAL     = 24171,
    BATTLEFIELD_TB_SPELL_VETERAN                        = 84655,
    BATTLEFIELD_TB_SPELL_RIDE_TOL_BARAD_VEHICLE         = 84754,
    BATTLEFIELD_TB_SPELL_SLOW_FALL                      = 88473,
    BATTLEFIELD_TB_SPELL_TOWER_ATTACK_BONUS             = 82629,
    BATTLEFIELD_TB_SPELL_DEFENDER_CONTROL_BONUS         = 84606,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_VICTORY_A            = 89789,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_VICTORY_A_2          = 94665,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_VICTORY_H            = 89791,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_VICTORY_H_2          = 94763,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_DEFEAT               = 89793,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_TOWER_DEFENDED       = 89794,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_TOWER_DAMAGED        = 89795,
    BATTLEFIELD_TB_SPELL_TOL_BARAD_TOWER_DESTROYED      = 89796
};

const Position TBAnnouncerPosition = { -1296.852f, 945.3472f, 119.8113f, 0.0f };

enum TolbaradMisc
{
    BATTLEFIELD_TB_NPC_ANNOUNCER                    = 43679,
    BATTLEFIELD_TB_NPC_ABANDONED_SIEGE_ENGINE       = 45344,
    BATTLEFIELD_TB_NPC_SIEGE_ENGINE_TURRET          = 45564,
    BATTLEFIELD_TB_NPC_TOWER_RANGE_FINDER           = 45492,
    BATTLEFIELD_TB_NPC_TOWER_CANNON_TARGET          = 45561,
    BATTLEFIELD_TB_NPC_BARADIN_GUARD_1              = 47324,
    BATTLEFIELD_TB_NPC_BARADIN_GUARD_2              = 47325,
    BATTLEFIELD_TB_NPC_BARADIN_GRUNT_1              = 47335,
    BATTLEFIELD_TB_NPC_BARADIN_GRUNT_2              = 47336,
    BATTLEFIELD_TB_NPC_A_HUNTER_INFANTRY            = 47595,
    BATTLEFIELD_TB_NPC_A_MAGE_INFANTRY              = 47598,
    BATTLEFIELD_TB_NPC_A_WARRIOR_INFANTRY           = 47599,
    BATTLEFIELD_TB_NPC_A_PALADIN_INFANTRY           = 47600,
    BATTLEFIELD_TB_NPC_H_DRUID_INFANTRY             = 47607,
    BATTLEFIELD_TB_NPC_H_MAGE_INFANTRY              = 47608,
    BATTLEFIELD_TB_NPC_H_ROGUE_INFANTRY             = 47609,
    BATTLEFIELD_TB_NPC_H_SHAMAN_INFANTRY            = 47610,
    BATTLEFIELD_TB_NPC_WANSWORTH                    = 48061,
    BATTLEFIELD_TB_NPC_PARKER                       = 48066,
    BATTLEFIELD_TB_NPC_ZANOTH                       = 48069,
    BATTLEFIELD_TB_NPC_GARNOTH                      = 48071,
    BATTLEFIELD_TB_NPC_RHAGHA                       = 50167,
    BATTLEFIELD_TB_NPC_MAVEN_ZARA                   = 50173,
    BATTLEFIELD_TB_NPC_BARADIN_GUARD                = 51165,
    BATTLEFIELD_TB_NPC_HELLSCREAMS_SENTRY           = 51166,

    BATTLEFIELD_TB_GO_BARADINS_WARDENS_BANNER       = 207391,
    BATTLEFIELD_TB_GO_HELLSCREAMS_REACH_BANNER      = 207400,
    BATTLEFIELD_TB_GO_PORTAL_TO_ORGRIMMAR           = 208226,
    BATTLEFIELD_TB_GO_PORTAL_TO_STORMWIND           = 208227,

    BATTLEFIELD_TB_SPIRE_DESTRUCTION_EXTEND_TIME    = 300000,
    BATTLEFIELD_TB_RESSURECT_TIME                   = 30000,
    BATTLEFIELD_TB_MINIMUM_LEVEL                    = 85,
    BATTLEFIELD_TB_MINIMUM_PLAYERS                  = 10,
    BATTLEFIELD_TB_MAXIMUM_PLAYERS                  = 40
};

enum TolbaradWorldStates
{
    BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_CONTROLLED                   = 5385,
    BATTLEFIELD_TB_WORLDSTATE_HORDE_CONTROLLED                      = 5384,
    BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_ATTACKING                    = 5546,
    BATTLEFIELD_TB_WORLDSTATE_HORDE_ATTACKING                       = 5547,
    BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_A                      = 5422,
    BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_H                      = 5418,
    BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_A_CONFLICT             = 5421,
    BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_H_CONFLICT             = 5419,
    BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_A                       = 5427,
    BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_H                       = 5423,
    BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_A_CONFLICT              = 5426,
    BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_H_CONFLIFT              = 5424,
    BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_A                       = 5432,
    BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_H                       = 5428,
    BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_A_CONFLICT              = 5431,
    BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_H_CONFLICT              = 5429,
    BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_A               = 5436,
    BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_A_DAMAGED       = 5437,
    BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_H               = 5433,
    BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_H_DAMAGED       = 5434,
    BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_DESTROYED       = 5435,
    BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_A              = 5441,
    BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_A_DAMAGED      = 5442,
    BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_H              = 5438,
    BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_H_DAMAGED      = 5439,
    BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_DESTROYED      = 5400,
    BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_A               = 5446,
    BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_A_DAMAGED       = 5447,
    BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_H               = 5443,
    BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_H_DAMAGED       = 5444,
    BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_DESTROYED       = 5445,
    BATTLEFIELD_TB_WORLDSTATE_BARADIN_HOLD_CONTROLLED_A             = 5470,
    BATTLEFIELD_TB_WORLDSTATE_BARADIN_HOLD_CONTROLLED_H             = 5469,
    BATTLEFIELD_TB_WORLDSTATE_NEXT_BATTLE_TIMER                     = 5332,
    BATTLEFIELD_TB_WORLDSTATE_TIME_REMAINING_TIMER                  = 5333,
    BATTLEFIELD_TB_WORLDSTATE_SHOW_NEXT_BATTLE_TIMER                = 5387,
    BATTLEFIELD_TB_WORLDSTATE_SHOW_TIME_REMAINING_TIMER             = 5346,
    BATTLEFIELD_TB_WORLDSTATE_SHOW_BUILDINGS_CAPTURED               = 5349,
    BATTLEFIELD_TB_WORLDSTATE_BUILDINGS_CAPTURED                    = 5348
};

enum TolbaradMessages
{
    BATTLEFIELD_TB_MESSAGE_PREP_IN_5,
    BATTLEFIELD_TB_MESSAGE_PREP_IN_2,
    BATTLEFIELD_TB_MESSAGE_PREP_IN_1,
    
    BATTLEFIELD_TB_MESSAGE_A_LOST_ICG,
    BATTLEFIELD_TB_MESSAGE_A_GAINED_ICG,
    BATTLEFIELD_TB_MESSAGE_H_TAKEN_ICG,
    BATTLEFIELD_TB_MESSAGE_H_LOST_ICG,

    BATTLEFIELD_TB_MESSAGE_A_LOST_WV,
    BATTLEFIELD_TB_MESSAGE_A_GAINED_WV,
    BATTLEFIELD_TB_MESSAGE_H_TAKEN_WV,
    BATTLEFIELD_TB_MESSAGE_H_LOST_WV,
    
    BATTLEFIELD_TB_MESSAGE_A_LOST_SW,
    BATTLEFIELD_TB_MESSAGE_A_GAINED_SW,
    BATTLEFIELD_TB_MESSAGE_H_TAKEN_SW,
    BATTLEFIELD_TB_MESSAGE_H_LOST_SW,

    BATTLEFIELD_TB_MESSAGE_EAST_SPIRE_DAMAGED,
    BATTLEFIELD_TB_MESSAGE_EAST_SPIRE_DESTROYED,
    BATTLEFIELD_TB_MESSAGE_WEST_SPIRE_DAMAGED,
    BATTLEFIELD_TB_MESSAGE_WEST_SPIRE_DESTROYED,
    BATTLEFIELD_TB_MESSAGE_SOUTH_SPIRE_DAMAGED,
    BATTLEFIELD_TB_MESSAGE_SOUTH_SPIRE_DESTROYED,

    BATTLEFIELD_TB_MESSAGE_ALLIANCE_DEFENDED,
    BATTLEFIELD_TB_MESSAGE_HORDE_DEFENDED,
    BATTLEFIELD_TB_MESSAGE_ALLIANCE_TAKEN,
    BATTLEFIELD_TB_MESSAGE_HORDE_TAKEN,

    BATTLEFIELD_TB_MESSAGE_BATTLE_BEGIN_1_MIN,
    BATTLEFIELD_TB_MESSAGE_BATTLE_STARTED
};

enum TolbaradGameObjectsGates
{
    BATTLEFIELD_TB_GAMEOBJECT_GATE,
    BATTLEFIELD_TB_GAMEOBJECT_BH_DOOR,
    BATTLEFIELD_TB_GAMEOBJECT_CURSED_DEPTHS_DOOR,
    BATTLEFIELD_TB_GAMEOBJECT_D_BLOCK_GATE,
    BATTLEFIELD_TB_GAMEOBJECT_GATE_TO_THE_HOLE,
    BATTLEFIELD_TB_GAMEOBJECT_MAX_GATES
};

enum TolbaradGameObjectsSpires
{
    BATTLEFIELD_TB_GAMEOBJECT_WEST_SPIRE,
    BATTLEFIELD_TB_GAMEOBJECT_EAST_SPIRE,
    BATTLEFIELD_TB_GAMEOBJECT_SOUTH_SPIRE,
    BATTLEFIELD_TB_GAMEOBJECT_MAX_SPIRES
};

enum TolbaradGameObjectFaction
{
    BATTLEFIELD_TB_GAMEOBJECT_ICG_CAPTURE_POINT,
    BATTLEFIELD_TB_GAMEOBJECT_WV_CAPTURE_POINT,
    BATTLEFIELD_TB_GAMEOBJECT_SW_CAPTURE_POINT,
    BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS
};

enum CapturePointState
{
    CP_STATE_ALLIANCE_LOST_CONTROL,
    CP_STATE_ALLIANCE_GAINED_CONTROL,
    CP_STATE_HORDE_LOST_CONTROL,
    CP_STATE_HORDE_GAINED_CONTROL,
    CP_STATE_NONE
};

enum CapturePointArtKit
{
    CP_ART_KIT_NEUTRAL          = 145,
    CP_ART_KIT_ALLIANCE         = 146,
    CP_ART_KIT_HORDE            = 147
};

struct TBGameObjectDataNeutral
{
    uint32 Type;
    uint32 Entry;
    GOPosition Position;
};

struct TBGameObjectData
{
    uint32 Type;
    uint32 EntryA;
    uint32 EntryH;
    GOPosition Position;
};

const TBGameObjectDataNeutral TBSpires[BATTLEFIELD_TB_GAMEOBJECT_MAX_SPIRES] =
{
    { BATTLEFIELD_TB_GAMEOBJECT_WEST_SPIRE, 204588, { -950.4097f, 1469.101f, 176.596f, -2.1f, 0.f, 0.f, -0.8681984f, 0.4962173f } },
    { BATTLEFIELD_TB_GAMEOBJECT_EAST_SPIRE, 204589, { -1013.279f, 529.5382f, 146.427f, 2.0f, 0.f, 0.f, 0.8338852f, 0.5519379f } },
    { BATTLEFIELD_TB_GAMEOBJECT_SOUTH_SPIRE, 204590, { -1618.91f, 954.5417f, 168.601f, 0.f, 0.f, 0.f, 0.03489876f, 0.9993908f } }
};

const TBGameObjectDataNeutral TBGates[BATTLEFIELD_TB_GAMEOBJECT_MAX_GATES] =
{
    { BATTLEFIELD_TB_GAMEOBJECT_GATE, 206598, { -834.201f, 1188.167f, 114.1249f, 4.694937f, 0.f, 0.f, -0.7132502f, 0.7009096f } },
    { BATTLEFIELD_TB_GAMEOBJECT_BH_DOOR, 206576, { -1204.353f, 1075.035f, 123.682f, 0.026f, 0.0f, 0.0f, 0.0130892f, 0.999914f } },
    { BATTLEFIELD_TB_GAMEOBJECT_CURSED_DEPTHS_DOOR, 206843, { -1233.360f, 783.554f, 125.206f, 6.274f, 0.0f, 0.0f, -0.00436306f, 0.999991f } },
    { BATTLEFIELD_TB_GAMEOBJECT_D_BLOCK_GATE, 206844, { -1087.148f, 1150.346f, 125.737f, 1.536f, 0.0f, 0.0f, 0.694657f, 0.719341f } },
    { BATTLEFIELD_TB_GAMEOBJECT_GATE_TO_THE_HOLE, 206845, { -1491.677f, 1125.159f, 130.985f, 4.704f, 0.0f, 0.0f, -0.710185f, 0.704015f } }
};

const TBGameObjectData TBCapturePoints[BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS] =
{
    { BATTLEFIELD_TB_GAMEOBJECT_ICG_CAPTURE_POINT, 205068, 205096, { -896.96f, 979.497f, 121.441f, 3.124123f, 0.0f, 0.0f, 0.9999619f, 0.008734641f } },
    { BATTLEFIELD_TB_GAMEOBJECT_WV_CAPTURE_POINT, 205101, 205103, { -1492.34f, 1309.87f, 152.961f, 5.462882f, 0.0f, 0.0f, -0.3987484f, 0.9170604f } },
    { BATTLEFIELD_TB_GAMEOBJECT_SW_CAPTURE_POINT, 205138, 205139, { -1437.0f, 685.556f, 123.421f, 0.802851f, 0.0f, 0.0f, 0.3907309f, 0.920505f } }
};

struct CapturePointAnnounceData
{
    uint32 Message[4];
    uint32 WorldState[4];
};

const CapturePointAnnounceData CapturePointAnnounce[3] =
{
    {
        {
            BATTLEFIELD_TB_MESSAGE_A_LOST_ICG,
            BATTLEFIELD_TB_MESSAGE_A_GAINED_ICG,
            BATTLEFIELD_TB_MESSAGE_H_TAKEN_ICG,
            BATTLEFIELD_TB_MESSAGE_H_LOST_ICG
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_H_CONFLICT,
            BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_A_CONFLICT
        }
    },
    {
        {
            BATTLEFIELD_TB_MESSAGE_A_LOST_WV,
            BATTLEFIELD_TB_MESSAGE_A_GAINED_WV,
            BATTLEFIELD_TB_MESSAGE_H_TAKEN_WV,
            BATTLEFIELD_TB_MESSAGE_H_LOST_WV
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_H_CONFLIFT,
            BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_A_CONFLICT
        }
    },
    {
        {
            BATTLEFIELD_TB_MESSAGE_A_LOST_SW,
            BATTLEFIELD_TB_MESSAGE_A_GAINED_SW,
            BATTLEFIELD_TB_MESSAGE_H_TAKEN_SW,
            BATTLEFIELD_TB_MESSAGE_H_LOST_SW
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_H_CONFLICT,
            BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_A_CONFLICT
        }
    }
};


struct SpireAnnounceData
{
    uint32 Message[4];
    uint32 WorldState[5];
};

const SpireAnnounceData SpireAnnounce[3] =
{
    {
        {
            0,
            BATTLEFIELD_TB_MESSAGE_WEST_SPIRE_DAMAGED,
            BATTLEFIELD_TB_MESSAGE_WEST_SPIRE_DESTROYED,
            0
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_A_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_H_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_WEST_SPIRE_CONTROLLED_DESTROYED
        }
    },
    {
        {
            0,
            BATTLEFIELD_TB_MESSAGE_SOUTH_SPIRE_DAMAGED,
            BATTLEFIELD_TB_MESSAGE_SOUTH_SPIRE_DESTROYED,
            0
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_A_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_H_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_SOUTH_SPIRE_CONTROLLED_DESTROYED
        }
    },
    {
        {
            0,
            BATTLEFIELD_TB_MESSAGE_EAST_SPIRE_DAMAGED,
            BATTLEFIELD_TB_MESSAGE_EAST_SPIRE_DESTROYED,
            0
        },
        {
            BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_A,
            BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_A_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_H,
            BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_H_DAMAGED,
            BATTLEFIELD_TB_WORLDSTATE_EAST_SPIRE_CONTROLLED_DESTROYED
        }
    }
};

enum TBWorldSafeLocs
{
    BATTLEFIELD_TB_WSL_IRONCLAD_GARRISON        = 1783,
    BATTLEFIELD_TB_WSL_WEST_SPIRE               = 1784,
    BATTLEFIELD_TB_WSL_WARDENS_VIGIL            = 1785,
    BATTLEFIELD_TB_WSL_SOUTH_SPIRE              = 1786,
    BATTLEFIELD_TB_WSL_SLAGWORKS                = 1787,
    BATTLEFIELD_TB_WSL_EAST_SPIRE               = 1788,
    BATTLEFIELD_TB_WSL_BARADIN_HOLD             = 1789,
    BATTLEFIELD_TB_WSL_HORDE_DAILY              = 1807,
    BATTLEFIELD_TB_WSL_ALLIANCE_DAILY           = 1808
};

enum TBSpiritGuides
{
    BATTLEFIELD_TB_SPIRIT_GUIDE_IRONCLAD_GARRISON,
    BATTLEFIELD_TB_SPIRIT_GUIDE_WEST_SPIRE,
    BATTLEFIELD_TB_SPIRIT_GUIDE_WARDENS_VIGIL,
    BATTLEFIELD_TB_SPIRIT_GUIDE_SOUTH_SPIRE,
    BATTLEFIELD_TB_SPIRIT_GUIDE_SLAGWORKS,
    BATTLEFIELD_TB_SPIRIT_GUIDE_EAST_SPIRE,
    BATTLEFIELD_TB_SPIRIT_GUIDE_BARADIN_HOLD,
    BATTLEFIELD_TB_SPIRIT_GUIDE_MAX,

    BATTLEFIELD_TB_NPC_ALLIANCE_SPIRIT_GUIDE_DAILY          = 45066,
    BATTLEFIELD_TB_NPC_HORDE_SPIRIT_GUIDE_DAILY             = 45067
};

struct SpiritGuideData
{
    uint32 EntryA;
    uint32 EntryH;
    Position Pos;
};

struct PeninsulaSpiritGuideData
{
    uint32 Entry;
    Position Pos;
};

const SpiritGuideData TBSpiritGuide[BATTLEFIELD_TB_SPIRIT_GUIDE_MAX] =
{
    { 45068, 45074, { -968.6500f, 1080.482f, 132.991f, 1.9636f } },
    { 45072, 45077, { -1052.992f, 1483.144f, 191.071f, 1.4955f } },
    { 45069, 45075, { -1565.237f, 1167.486f, 159.323f, 2.7490f } },
    { 45071, 45079, { -1565.237f, 1167.486f, 159.323f, 2.7490f } },
    { 45073, 45076, { -1340.312f, 558.2170f, 138.980f, 1.8880f } },
    { 45070, 45078, { -944.5500f, 575.9530f, 157.543f, 6.2660f } },
    { 45066, 45067, { -1246.820f, 981.3020f, 155.508f, 0.0000f } },
};

const PeninsulaSpiritGuideData TBPeninsulaSpiritGuide[2] =
{
    { 45066, { -466.947f, 1168.179f, 15.811f, 6.267f } },
    { 45067, { -546.119f, 1322.894f, 22.031f, 0.903f } }
};

class BattlefieldTB;

class TolbaradCapturePoint
{
public:
    TolbaradCapturePoint()
    {
        m_OwnerTeam = TEAM_NEUTRAL;
        m_Value = 0;
        m_State = CP_STATE_NONE;
    }

    TolbaradCapturePoint(GameObject* flag, TeamId ownerTeam, BattlefieldTB* _tb);

    void Clear();

    TeamId GetTeam() { return m_OwnerTeam; }
    float GetValue() { return m_Value; }

    CapturePointState GetLastState() { return m_State; }
    CapturePointState Update(uint32 diff);

private:
    ObjectGuid m_FlagGUID;
    GuidUnorderedSet m_PlayersInRange[2];
    TeamId m_OwnerTeam;
    float m_Value;
    float m_MaxValue;
    float m_MinValue;
    float m_MaxSpeed;
    uint32 m_NeutralValuePct;
    CapturePointState m_State;
    BattlefieldTB* tb;
};

class BattlefieldTB : public Battlefield
{
public:
    void Init() override;

    bool IsDisabled() override;

    void FillOutOfZoneInitialWorldStates(WorldPacket&) override;
    void FillInZoneInitialWorldStates(WorldPacket&) override;

    void OnPrepStage(uint32) override;
    void OnBattleStart() override;
    void OnBattleEnd() override;

    void SetDefenderTeam(TeamId team, bool save = true);

    void HandlePlayerEnterZone(Player*) override;
    void HandlePlayerLeaveZone(Player*) override;

    void OnPlayerJoinWar(Player* player) override;
    void OnPlayerLeaveWar(Player* player) override;

    WorldSafeLocsEntry const* GetClosestGraveYard(Player* player) override;

    void HandleKill(Player* player, Unit* victim) override;

    void Update(uint32 diff) override;

    void OnCreatureCreate(Creature* creature) override;
    void OnGameObjectCreate(GameObject* go) override;

    void HidePrespawnedObjectsAndNPCs(bool apply);

    void Announce(uint8 message);

    void TeleportPlayerIfNeeded(Player* player); 
    void TeleportPlayer(Player* player, Position pos);

    void HandleGates(bool open);

    void HideNPC(Creature* creature, bool apply);
    void HideGO(GameObject* go, bool apply);

    void SpawnOrRespawnSpiritGuides(bool init = false);
    void SendAreaSpiritHealerQueryOpcode(Player* player, ObjectGuid guid) override;
    void AddPlayerToResurrectQueue(ObjectGuid spiritGuideGUID, ObjectGuid playerGUID);
    void RemovePlayerFromResurrectQueue(ObjectGuid playerGUID);

    bool IsInPrepStage() { return Timer.GetPrepStage() > BATTLEFIELD_TB_PREP_STAGE_START; }

    void RelocateDeadPlayers();

    void OnGODestructibleStateChanged(GameObject* go, GameObjectDestructibleState state) override;

    const Map::PlayerList& GetPlayersInMap();

    const WorldLocation GetKickLocation() { return TBLocations[BATTLEFIELD_TB_NOT_IN_WAR_TELEPORT_LOCATION]; }

    void PlayerAskToLeave(Player* player) override { player->TeleportTo(GetKickLocation()); }

private:
    ObjectGuid Gates[BATTLEFIELD_TB_GAMEOBJECT_MAX_GATES];
    ObjectGuid Spires[BATTLEFIELD_TB_GAMEOBJECT_MAX_SPIRES];
    ObjectGuid AnnouncerGUID;
    TolbaradCapturePoint CapturePoint[BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS];
    GuidVector PrespawnedCreatures[3];
    GuidVector PrespawnedObjects[3];
    GuidVector SiegeEngines;
    GuidVector SpiritGuides[2];
    ObjectGuid PeninsulaSpiritGuides[2];
    uint8 m_BuildingsCaptured;
    CapturePointState m_State;
    uint32 m_RessurectTimer;
};

#endif