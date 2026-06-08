#ifndef BATTLEFIELD_H_
#define BATTLEFIELD_H_

#include "WorldZoneScript.h"
#include "GroupMgr.h"

typedef GuidList BattlefieldPlayers;

enum BattlefieldId
{
    BATTLEFIELDID_WG  = 1,
    BATTLEFIELDID_TB  = 21
};

enum BattlefieldState
{
    BATTLEFIELD_INACTIVE    = 0,
    BATTLEFIELD_WARMUP      = 1,
    BATTLEFIELD_IN_PROGRESS = 2
};

enum BattlefieldTimerState
{
    BATTLEFIELD_TIMER_STATE_PREP_STAGE,
    BATTLEFIELD_TIMER_STATE_START_BATTLE,
    BATTLEFIELD_TIMER_STATE_END_BATTLE,
    BATTLEFIELD_TIMER_STATE_NONE
};

struct BattlefieldTimer
{
    BattlefieldTimer() : m_WaitTime(0), m_WarTime(0), m_Timer(0), m_PrepStage(0), m_Running(false) { }
    void Fill(std::vector<uint32> prepStages, uint32 waitTime, uint32 warTime);

    void Start();
    uint8 GetPrepStage() { return m_PrepStage; }
    BattlefieldTimerState Update(uint32 diff);
    uint32 GetTime() { return m_Timer; }
    void Extend(uint32 time) { m_Timer += time; }

private:
    std::vector<uint32> m_PreparationStages;
    uint32 m_WaitTime;
    uint32 m_WarTime;
    uint32 m_Timer;
    uint8 m_PrepStage;
    bool m_Running;
};

class Battlefield : public ZoneScript
{
    public:
        /// Constructor
        Battlefield();

        ObjectGuid GetGUID() { return m_Guid; }
        void SetGUID(ObjectGuid guid) { m_Guid = guid; }

        /// Called to check if a specific Battlefield is disabled
        virtual bool IsDisabled() { return false; }

        /// Called when player enters zone
        virtual void HandlePlayerEnterZone(Player* player);

        /// Called when player leaves zone
        virtual void HandlePlayerLeaveZone(Player* player);

        /// Called when a Unit is kill in battlefield zone
        virtual void HandleKill(Player* /*killer*/, Unit* /*killed*/) { }

        /// Called to choose a graveyard for a dead player
        virtual WorldSafeLocsEntry const* GetClosestGraveYard(Player* player);

        /// Called on every new world update
        virtual void Update(uint32 diff);

        virtual const WorldLocation GetKickLocation() { return WorldLocation(); }

        virtual void OnPlayerJoinWar(Player* player) { }
        virtual void OnPlayerLeaveWar(Player* player) { }

        void StartBattle();
        void EndBattle();

        /// Called when a battlefield is created at server start
        virtual void Init() { }
        virtual void FillOutOfZoneInitialWorldStates(WorldPacket&) { }
        virtual void FillInZoneInitialWorldStates(WorldPacket&) { }
        virtual void OnPrepStage(uint32) { }
        virtual void OnBattleStart() { }
        virtual void OnBattleEnd() { }

        void HandlePrepStage(uint32 stage);
        Creature* SpawnCreature(uint32 entry, Position pos) { return SpawnCreature(entry, pos.m_positionX, pos.m_positionY, pos.m_positionZ, pos.m_orientation); }
        Creature* SpawnCreature(uint32 entry, float x, float y, float z, float o);
        GameObject* SpawnGameObject(uint32 entry, GOPosition pos, GOState state = GO_STATE_READY) { return SpawnGameObject(entry, pos.x, pos.y, pos.z, pos.ang, pos.rotation0, pos.rotation1, pos.rotation2, pos.rotation3, state); }
        GameObject* SpawnGameObject(uint32 entry, float x, float y, float z, float o, float rotation0, float rotation1, float rotation2, float rotation3, GOState state = GO_STATE_READY);
        Player* GetPlayer(ObjectGuid guid);
        Creature* GetCreature(ObjectGuid guid);
        GameObject* GetGameObject(ObjectGuid guid);
        const BattlefieldPlayers& GetBattlefieldPlayers() { return m_playersInBattlefield; }

        uint32 GetBattlefieldId() { return m_battlefieldId; }
        uint32 GetZoneId() { return m_zoneId; }
        bool IsInProgress() { return m_isInProgress; }
        uint32 GetPrepStage() { return Timer.GetPrepStage(); }

        void SendWorldStateUpdate(uint32 field, uint32 value);

        virtual void SendAreaSpiritHealerQueryOpcode(Player* player, ObjectGuid guid) { }
        virtual void AddPlayerToResurrectQueue(ObjectGuid spiritGuideGUID, ObjectGuid playerGUID) { }
        virtual void RemovePlayerFromResurrectQueue(ObjectGuid playerGUID) { }

        virtual void OnGODestructibleStateChanged(GameObject* go, GameObjectDestructibleState state) { }

        TeamId GetDefenderTeam() { return m_DefenderTeam; }
        TeamId GetAttackerTeam() { return TeamId(1 - m_DefenderTeam); }
        void SetDefenderTeam(TeamId team) { m_DefenderTeam = team; }

        void InvitePlayersInZoneToQueue();
        void InvitePlayerToQueue(Player* player);
        void InvitePlayersInQueueToWar();
        void InvitePlayersInZoneToWar();
        void InvitePlayerToWar(Player* player);
        void PlayerAcceptInviteToWar(Player* player);
        void PlayerAcceptInviteToQueue(Player* player);
        void AskToLeaveQueue(Player* player);
        void KickPlayerFromBattlefield(ObjectGuid guid, bool sendMessage);

        bool IsBattlefieldTeamFull(TeamId team) { return m_PlayersInWar[team].size() + m_InvitedPlayers[team].size() >= m_MaxPlayer; }
        Group* GetFreeBfRaid(TeamId TeamId);
        bool AddOrSetPlayerToCorrectBfGroup(Player* player);

        virtual bool IsInPrepStage() { return false; }

        virtual void PlayerAskToLeave(Player* player) { }

    protected:
        ObjectGuid m_Guid;

        uint32 m_battlefieldId;
        uint32 m_zoneId;
        uint32 m_mapId;
        uint32 m_MinLevel;
        uint32 m_MinPlayer;
        uint32 m_MaxPlayer;
        bool m_isInProgress;

        uint32 m_KickPlayersTimer;

        // Players in the zone are stored for fast access
        typedef std::map<ObjectGuid, time_t> PlayerTimerMap;
        BattlefieldPlayers m_playersInBattlefield;
        GuidDeque m_PlayersInQueue[2];
        PlayerTimerMap m_InvitedPlayers[2];
        PlayerTimerMap m_PlayersToBeKicked[2];
        GuidUnorderedSet m_PlayersInWar[2];
        GuidUnorderedSet m_Groups[2];

        BattlefieldTimer Timer;

        typedef std::unordered_map<ObjectGuid, GuidSet> ReviveQueue;
        ReviveQueue m_ReviveQueue;

        TeamId m_DefenderTeam;

        EventProcessor m_Events;
};

#endif
