/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef _LFG_H
#define _LFG_H

#include "Define.h"
#include "ObjectGuid.h"
#include "DBCEnums.h"

#include <list>
#include <map>
#include <set>
#include <string>
#include <unordered_map>

#include <ctime>

class ByteBuffer;
class Field;
class Quest;
class WorldPacket;

namespace lfg
{

enum LfgOpcodes
{
    SS2S_FORWARD_OPCODE,
    SS2S_LFG_SET_DATA,
    CS2S_LFG_FINISH_DUNGEON,
    CS2S_LFG_INIT_BOOT,
    CS2S_LFG_UPDATE_BOOT,
    CS2S_LFG_UPDATE_PROPOSAL,
    CS2S_LFG_UPDATE_ROLECHECK,
    CS2S_LFG_JOIN_LFG,
    CS2S_LFG_LEAVE_LFG,
    CS2S_LFG_HANDLE_STATUS,
    SS2S_LFG_MAKE_NEW_GROUP,
    SS2S_LFG_BOOT_PASSED,
    SS2S_LFG_DUNGEON_FINISHED
};

enum LfgFlags
{
    LFG_FLAG_UNK1                                = 0x1,
    LFG_FLAG_UNK2                                = 0x2,
    LFG_FLAG_SEASONAL                            = 0x4,
    LFG_FLAG_UNK3                                = 0x8
};

/// Determines the type of instance
enum LfgType
{
    LFG_TYPE_NONE                                = 0,
    LFG_TYPE_DUNGEON                             = 1,
    LFG_TYPE_RAID                                = 2,
    LFG_TYPE_RANDOM                              = 6
};

enum LfgOptions
{
    LFG_OPTION_ENABLE_DUNGEON_FINDER             = 0x01,
    LFG_OPTION_ENABLE_RAID_FINDER                = 0x02,
    LFG_OPTION_ENABLE_ILEVEL_DIFF                = 0x08,
};

enum LFGEnum
{
    LFG_TIME_ROLECHECK                           = 45 * IN_MILLISECONDS,
    LFG_TIME_BOOT                                = 30,
    LFG_TIME_PROPOSAL                            = 45,
    LFG_QUEUEUPDATE_INTERVAL                     = 15 * IN_MILLISECONDS,
    LFG_SPELL_DUNGEON_COOLDOWN                   = 71328,
    LFG_SPELL_DUNGEON_DESERTER                   = 71041,
    LFG_SPELL_LUCK_OF_THE_DRAW                   = 72221,
    LFG_GROUP_KICK_VOTES_NEEDED                  = 3,
    LFG_MAX_ILEVEL_DIFF                          = 32,
    LFG_TANKS_NEEDED                             = 1,
    LFG_HEALERS_NEEDED                           = 1,
    LFG_DPS_NEEDED                               = 3
};

enum LfgRoles
{
    PLAYER_ROLE_NONE                             = 0x00,
    PLAYER_ROLE_LEADER                           = 0x01,
    PLAYER_ROLE_TANK                             = 0x02,
    PLAYER_ROLE_HEALER                           = 0x04,
    PLAYER_ROLE_DAMAGE                           = 0x08
};

enum LfgUpdateType
{
    LFG_UPDATETYPE_DEFAULT                       = 0,      // Internal Use
    LFG_UPDATETYPE_UNK1                          = 1,
    LFG_UPDATETYPE_UNK4                          = 4,
    LFG_UPDATETYPE_UNK5                          = 5,
    LFG_UPDATETYPE_UNK6                          = 6,
    LFG_UPDATETYPE_PLAYER_NOT_MEET_REQUIREMENTS  = 7,
    LFG_UPDATETYPE_REMOVED_FROM_QUEUE            = 8,
    LFG_UPDATETYPE_PROPOSAL_FAILED               = 9,
    //LFG_UPDATETYPE_PROPOSAL_DECLINED             = 10,
    LFG_UPDATETYPE_GROUP_FOUND                   = 11,
    LFG_UPDATETYPE_UNK12                         = 12,
    LFG_UPDATETYPE_ADDED_TO_QUEUE                = 13,
    LFG_UPDATETYPE_LEAVE_QUEUE_TENTATIVE         = 14,
    LFG_UPDATETYPE_UPDATE_STATUS                 = 15,
    //LFG_UPDATETYPE_GROUP_MEMBER_OFFLINE          = 16,
    LFG_UPDATETYPE_UNK17                         = 17,
    LFG_UPDATETYPE_JOIN_QUEUE_TENTATIVE          = 24, // LFG_UPDATETYPE_JOIN_QUEUE_INITIAL TC
    LFG_UPDATETYPE_REWARDED                      = 25, // LFG_UPDATETYPE_DUNGEON_FINISHED  TC
    LFG_UPDATETYPE_PARTY_ROLE_NOT_AVAILABLE      = 43,
    LFG_UPDATETYPE_JOIN_LFG_OBJECT_FAILED        = 45,
};

enum LfgState
{
    LFG_STATE_NONE,                                        // Not using LFG / LFR
    LFG_STATE_ROLECHECK,                                   // Rolecheck active
    LFG_STATE_QUEUED,                                      // Queued
    LFG_STATE_PROPOSAL,                                    // Proposal active
    LFG_STATE_BOOT,                                        // Vote kick active
    LFG_STATE_DUNGEON,                                     // In LFG Group, in a Dungeon
    LFG_STATE_FINISHED_DUNGEON,                            // In LFG Group, in a finished Dungeon
    LFG_STATE_RAIDBROWSER                                  // Using Raid finder
};

/// Instance lock types
enum LfgLockStatusType
{
    LFG_LOCKSTATUS_INSUFFICIENT_EXPANSION        = 1,
    LFG_LOCKSTATUS_TOO_LOW_LEVEL                 = 2,
    LFG_LOCKSTATUS_TOO_HIGH_LEVEL                = 3,
    LFG_LOCKSTATUS_TOO_LOW_GEAR_SCORE            = 4,
    LFG_LOCKSTATUS_TOO_HIGH_GEAR_SCORE           = 5,
    LFG_LOCKSTATUS_RAID_LOCKED                   = 6,
    LFG_LOCKSTATUS_ATTUNEMENT_TOO_LOW_LEVEL      = 1001,
    LFG_LOCKSTATUS_ATTUNEMENT_TOO_HIGH_LEVEL     = 1002,
    LFG_LOCKSTATUS_QUEST_NOT_COMPLETED           = 1022,
    LFG_LOCKSTATUS_MISSING_ITEM                  = 1025,
    LFG_LOCKSTATUS_NOT_IN_SEASON                 = 1031,
    LFG_LOCKSTATUS_MISSING_ACHIEVEMENT           = 1034
};

enum LfgSetDataFlags
{
    LFG_SETDATAFLAGS_STATE,
    LFG_SETDATAFLAGS_LEADER,
    LFG_SETDATAFLAGS_SET_PLAYERS,
    LFG_SETDATAFLAGS_ADD_PLAYER,
    LFG_SETDATAFLAGS_DEL_PLAYER,
    LFG_SETDATAFLAGS_AVG_ILVL,
    LFG_SETDATAFLAGS_SET_ILVL,
    LFG_SETDATAFLAGS_DUNGEON,
    LFG_SETDATAFLAGS_KICKSLEFT,
    LFG_SETDATAFLAGS_QUEUE_ID,
    LFG_SETDATAFLAGS_JOIN_TIME,
    LFG_SETDATAFLAGS_TEAM,
    LFG_SETDATAFLAGS_GROUP,
    LFG_SETDATAFLAGS_ROLES,
    LFG_SETDATAFLAGS_COMMENT,
    LFG_SETDATAFLAGS_SELECTED_DUNGEONS,
    LFG_SETDATAFLAGS_LOCKED_DUNGEONS,
    LFG_SETDATAFLAGS_REMOVE_PLAYER,
    LFG_SETDATAFLAGS_REMOVE_GROUP
};

/// Answer state (Also used to check compatibilites)
enum LfgAnswer
{
    LFG_ANSWER_PENDING                           = -1,
    LFG_ANSWER_DENY                              = 0,
    LFG_ANSWER_AGREE                             = 1
};

/// Role check states
enum LfgRoleCheckState
{
    LFG_ROLECHECK_DEFAULT                        = 0,      // Internal use = Not initialized.
    LFG_ROLECHECK_FINISHED                       = 1,      // Role check finished
    LFG_ROLECHECK_INITIALITING                   = 2,      // Role check begins
    LFG_ROLECHECK_MISSING_ROLE                   = 3,      // Someone didn't selected a role after 2 mins
    LFG_ROLECHECK_WRONG_ROLES                    = 4,      // Can't form a group with that role selection
    LFG_ROLECHECK_ABORTED                        = 5,      // Someone leave the group
    LFG_ROLECHECK_NO_ROLE                        = 6       // Someone selected no role
};

/// Queue join results
enum LfgJoinResult
{
    LFG_JOIN_OK                                  = 0,      // Joined (no client msg)
    LFG_JOIN_FAILED                              = 27,     // RoleCheck Failed
    LFG_JOIN_GROUPFULL                           = 28,     // Your group is full
    LFG_JOIN_INTERNAL_ERROR                      = 30,     // Internal LFG Error
    LFG_JOIN_NOT_MEET_REQS                       = 31,     // You do not meet the requirements for the chosen dungeons
    LFG_JOIN_MIXED_RAID_DUNGEON                  = 32,     // You cannot mix dungeons, raids, and random when picking dungeons
    LFG_JOIN_MULTI_REALM                         = 33,     // The dungeon you chose does not support players from multiple realms
    LFG_JOIN_DISCONNECTED                        = 34,     // One or more party members are pending invites or disconnected
    LFG_JOIN_PARTY_INFO_FAILED                   = 35,     // Could not retrieve information about some party members
    LFG_JOIN_DUNGEON_INVALID                     = 36,     // One or more dungeons was not valid
    LFG_JOIN_DESERTER                            = 37,     // You can not queue for dungeons until your deserter debuff wears off
    LFG_JOIN_PARTY_DESERTER                      = 38,     // One or more party members has a deserter debuff
    LFG_JOIN_RANDOM_COOLDOWN                     = 39,     // You can not queue for random dungeons while on random dungeon cooldown
    LFG_JOIN_PARTY_RANDOM_COOLDOWN               = 40,     // One or more party members are on random dungeon cooldown
    LFG_JOIN_TOO_MUCH_MEMBERS                    = 41,     // You can not enter dungeons with more that 5 party members
    LFG_JOIN_USING_BG_SYSTEM                     = 42      // You can not use the dungeon system while in BG or arenas
};

/// Proposal states
enum LfgProposalState
{
    LFG_PROPOSAL_INITIATING                      = 0,
    LFG_PROPOSAL_FAILED                          = 1,
    LFG_PROPOSAL_SUCCESS                         = 2
};

class LfgGroupData;
class LfgPlayerData;
struct LfgProposalPlayer;
struct LFGDungeonData;

typedef std::set<uint32> LfgDungeonSet;
typedef std::map<uint32, uint64> LfgLockMap;
typedef std::map<ObjectGuid, LfgLockMap> LfgLockPartyMap;
typedef std::map<ObjectGuid, uint8> LfgRolesMap;
typedef std::map<ObjectGuid, ObjectGuid> LfgGroupsMap;
typedef std::map<ObjectGuid, LfgGroupData> LfgGroupDataContainer;
typedef std::map<ObjectGuid, LfgPlayerData> LfgPlayerDataContainer;
typedef std::map<ObjectGuid, LfgProposalPlayer> LfgProposalPlayerContainer;
typedef std::map<ObjectGuid, LfgAnswer> LfgAnswerContainer;
typedef std::map<uint8, LfgDungeonSet> LfgCachedDungeonContainer;
typedef std::unordered_map<uint32, LFGDungeonData> LFGDungeonContainer;

/// Stores information of item level
struct LfgILvl
{
    LfgILvl() : minLevel(0), maxLevel(0), Level(0) { };
    uint16 minLevel;                                       ///< Min item level
    uint16 maxLevel;                                       ///< Max item level
    uint16 Level;                                          ///< Average/Recommended item level
};

// Data needed by SMSG_LFG_UPDATE_STATUS
struct LfgUpdateData
{
    LfgUpdateData(LfgUpdateType _type = LFG_UPDATETYPE_DEFAULT):
        updateType(_type), state(LFG_STATE_NONE), comment(""), queueId(0), guid()
    {
        joinTime = time(NULL);
        group = false;
        queued = false;
        joined = false;
        lfgJoined = false;
        switch (_type)
        {
            case LFG_UPDATETYPE_JOIN_QUEUE_TENTATIVE: // 24 - FIXME 0-0-0-0 seen
                joined = true;
                lfgJoined = true;
                break;
            case LFG_UPDATETYPE_ADDED_TO_QUEUE:
                queued = true;
                joined = true;
                lfgJoined = true;
                break;
            case LFG_UPDATETYPE_LEAVE_QUEUE_TENTATIVE:
                joined = true;
                lfgJoined = true;
                break;
            case LFG_UPDATETYPE_REMOVED_FROM_QUEUE:
            case LFG_UPDATETYPE_PROPOSAL_FAILED:
                break;
            case LFG_UPDATETYPE_UNK1:
            case LFG_UPDATETYPE_UNK5:
            case LFG_UPDATETYPE_UNK17:
            case LFG_UPDATETYPE_REWARDED:
                group = true;
                break;
            case LFG_UPDATETYPE_GROUP_FOUND:
            case LFG_UPDATETYPE_UNK4:
            case LFG_UPDATETYPE_PLAYER_NOT_MEET_REQUIREMENTS:
            case LFG_UPDATETYPE_UNK12:
                break;
            case LFG_UPDATETYPE_UNK6:
                joined = true;
                lfgJoined = true;
                break;
            case LFG_UPDATETYPE_UPDATE_STATUS:
                // FIXME 15_0_0_0,1 En Mapa
                // FIXME 15_1_1_0,1 Proposal continue
                // FIXME 15_1_1_1,0 En Cola
                // FIXME 15_1_1_1,1
                break;
            default:
                break;
        }
    }

    void SetUpdateData(LfgUpdateType _type, bool _queued, bool _joined, bool _lfgJoined, bool _group)
    {
        updateType = _type;
        queued = _queued;
        joined = _joined;
        lfgJoined = _lfgJoined;
        group = _group;
    }

    LfgUpdateType updateType;
    LfgState state;
    LfgDungeonSet dungeons;
    std::string comment;
    uint32 queueId;
    time_t joinTime;
    bool queued;
    bool joined;
    bool lfgJoined;
    bool group;
    ObjectGuid guid;
};

// Data needed by SMSG_LFG_JOIN_RESULT
struct LfgJoinResultData
{
    LfgJoinResultData(LfgJoinResult _result = LFG_JOIN_OK, LfgRoleCheckState _state = LFG_ROLECHECK_DEFAULT,
        uint32 _queueId = 0, uint32 _joinTime = time_t(time(NULL))):
        result(_result), state(_state), queueId(_queueId), joinTime(_joinTime) { }
    LfgJoinResult result;
    LfgRoleCheckState state;
    LfgLockPartyMap lockmap;
    uint32 queueId;
    uint32 joinTime;
};


/// Reward info
struct LfgReward
{
    LfgReward(uint32 _maxLevel = 0, uint32 _firstQuest = 0, uint32 _otherQuest = 0):
        maxLevel(_maxLevel), firstQuest(_firstQuest), otherQuest(_otherQuest) { }

    uint32 maxLevel;
    uint32 firstQuest;
    uint32 otherQuest;
};

/// Stores all rolecheck info of a group that wants to join
struct LfgRoleCheck
{
    time_t cancelTime;                                     ///< Time when the rolecheck will fail
    LfgRolesMap roles;                                     ///< Player selected roles
    LfgRolesMap levels;                                    ///< Player level (to avoid calls to FindPlayer)
    LfgRoleCheckState state;                               ///< State of the rolecheck
    LfgDungeonSet dungeons;                                ///< Dungeons group is applying for (expanded random dungeons)
    uint32 rDungeonId;                                     ///< Random Dungeon Id.
    ObjectGuid leader;                                     ///< Leader of the group
};

// Data needed by SMSG_LFG_QUEUE_STATUS
struct LfgQueueStatusData
{
    LfgQueueStatusData(uint32 _dungeonId = 0, uint32 _joinTime = time_t(time(NULL)), uint32 _queueId = 0, int32 _waitTime = -1,
        int32 _waitTimeAvg = -1, int32 _waitTimeTank = -1, int32 _waitTimeHealer = -1,
        int32 _waitTimeDps = -1, uint32 _queuedTime = 0, uint8 _tanks = 0, uint8 _healers = 0, uint8 _dps = 0) :
        dungeonId(_dungeonId), queueId(_queueId), joinTime(_joinTime), waitTime(_waitTime), waitTimeAvg(_waitTimeAvg),
        waitTimeTank(_waitTimeTank), waitTimeHealer(_waitTimeHealer), waitTimeDps(_waitTimeDps),
        queuedTime(_queuedTime), tanks(_tanks), healers(_healers), dps(_dps) { }

    uint32 dungeonId;
    uint32 queueId;
    uint32 joinTime;
    int32 waitTime;
    int32 waitTimeAvg;
    int32 waitTimeTank;
    int32 waitTimeHealer;
    int32 waitTimeDps;
    uint32 queuedTime;
    uint8 tanks;
    uint8 healers;
    uint8 dps;
};

struct LfgPlayerRewardData
{
    LfgPlayerRewardData(uint32 random, uint32 current, bool _done, Quest const* _quest):
        rdungeonEntry(random), sdungeonEntry(current), done(_done), quest(_quest) { }
    uint32 rdungeonEntry;
    uint32 sdungeonEntry;
    bool done;
    Quest const* quest;
};

/// Stores player data related to proposal to join
struct LfgProposalPlayer
{
    LfgProposalPlayer(): role(0), accept(LFG_ANSWER_PENDING), group() { }
    uint8 role;                                            ///< Proposed role
    LfgAnswer accept;                                      ///< Accept status (-1 not answer | 0 Not agree | 1 agree)
    ObjectGuid group;                                          ///< Original group guid. 0 if no original group
};

/// Stores group data related to proposal to join
struct LfgProposal
{
    LfgProposal(): id(0), dungeonId(0), state(LFG_PROPOSAL_INITIATING),
        group(), leader(), instance(0), cancelTime(0), encounters(0), isNew(true), queueId(0), joinTime(0)
        { }

    uint32 id;                                             ///< Proposal Id
    uint32 dungeonId;                                      ///< Dungeon to join
    LfgProposalState state;                                ///< State of the proposal
    ObjectGuid group;                                      ///< Proposal group (0 if new)
    ObjectGuid leader;                                     ///< Leader guid.
    uint64 instance;                                       ///< Instance save
    time_t cancelTime;                                     ///< Time when we will cancel this proposal
    uint32 encounters;                                     ///< Dungeon Encounters
    bool isNew;                                            ///< Determines if it's new group or not
    GuidList queues;                                    ///< Queue Ids to remove/readd
    GuidList showorder;                                 ///< Show order in update window
    LfgProposalPlayerContainer players;                    ///< Players data

    // Temporal - Only using when sending data
    uint32 queueId;
    time_t joinTime;
};

/// Stores information of a current vote to kick someone from a group
struct LfgPlayerBoot
{
    LfgPlayerBoot(): votesNeeded(LFG_GROUP_KICK_VOTES_NEEDED),
        cancelTime(time_t(time(NULL)) + LFG_TIME_BOOT), inProgress(true),
        victim() { }

    uint8 votesNeeded;
    time_t cancelTime;                                     ///< Time left to vote
    bool inProgress;                                       ///< Vote in progress
    LfgAnswerContainer votes;                              ///< Player votes (-1 not answer | 0 Not agree | 1 agree)
    ObjectGuid victim;                                     ///< Player guid to be kicked (can't vote)
    std::string reason;                                    ///< kick reason
};

struct LFGDungeonData
{
    LFGDungeonData(): id(0), name(""), map(0), type(0), expansion(0), group(0), minlevel(0),
        maxlevel(0), difficulty(REGULAR_DIFFICULTY), seasonal(false), x(0.0f), y(0.0f), z(0.0f), o(0.0f),
        itemlevel(0)
        { }

    uint32 id;
    std::string name;
    uint16 map;
    uint8 type;
    uint8 expansion;
    uint8 group;
    uint8 minlevel;
    uint8 maxlevel;
    Difficulty difficulty;
    bool seasonal;
    float x, y, z, o;
    uint16 itemlevel;

    // Helpers
    uint32 Entry() const { return id + (type << 24); }
};

class LFGBaseMgr
{
    public:
        LFGBaseMgr(std::string const& _name);
        virtual ~LFGBaseMgr();

        virtual void LoadLFGDungeons(bool reload = false);
        virtual void SendLfgPacket(WorldPacket& /*data*/) { };
        virtual void HandleLfgPacket(WorldPacket& /*data*/) { };

        std::string GetLogger(std::string const& sufix);
        void HandleLfgSetData(WorldPacket& recvData);

        bool selectedRandomLfgDungeon(ObjectGuid guid);
        bool inLfgDungeonMap(ObjectGuid guid, uint32 map, Difficulty difficulty);
        uint8 GetDungeonLevel(uint32 map, Difficulty difficulty);
        uint32 GetLFGDungeonEntry(uint32 id);
        LFGDungeonData const* GetLFGDungeon(uint32 id);
        LfgDungeonSet const& GetDungeonsByRandom(uint32 randomdungeon);
        LfgType GetDungeonType(uint32 dungeon);

        bool IsLfgGroup(ObjectGuid guid);
        bool AllQueued(GuidList const& check);
        static bool CheckGroupRoles(LfgRolesMap &groles);

        uint32 GetOptions();
        bool isOptionEnabled(uint32 option);

        LfgLockMap const& GetLockedDungeons(ObjectGuid guid);
        LfgDungeonSet const& GetSelectedDungeons(ObjectGuid guid);
        LfgState GetState(ObjectGuid guid);
        LfgState GetOldState(ObjectGuid guid);
        uint32 GetDungeon(ObjectGuid guid, bool asId = true);
        uint32 GetDungeonMapId(ObjectGuid guid);
        uint8 GetRoles(ObjectGuid guid);
        std::string const& GetComment(ObjectGuid gguid);
        uint8 GetKicksLeft(ObjectGuid gguid);
        void RestoreState(ObjectGuid guid, char const* debugMsg);
        time_t GetJoinTime(ObjectGuid guid);
        uint32 GetQueueId(ObjectGuid guid);
        uint8 GetTeam(ObjectGuid guid);
        ObjectGuid GetGroup(ObjectGuid guid);
        uint16 GetAvgILvl(ObjectGuid guid);
        LfgILvl GetILvl(ObjectGuid guid);
        GuidSet const& GetPlayers(ObjectGuid guid);
        uint8 GetPlayerCount(ObjectGuid guid);
        ObjectGuid GetLeader(ObjectGuid guid);

        void RemovePlayerData(ObjectGuid guid, bool update = true);
        void RemoveGroupData(ObjectGuid guid, bool update = true);
        void SetState(ObjectGuid guid, LfgState state, bool update = true);
        void SetLeader(ObjectGuid gguid, ObjectGuid leader, bool update = true);
        uint8 RemovePlayerFromGroup(ObjectGuid gguid, ObjectGuid guid, bool update = true);
        void AddPlayerToGroup(ObjectGuid gguid, ObjectGuid guid, bool update = true);
        void SetAvgILvl(ObjectGuid guid, uint16 ilevel, bool update = true);
        void SetILvl(ObjectGuid guid, LfgILvl &IL, bool update = true);
        void SetDungeon(ObjectGuid guid, uint32 dungeon, bool update = true);
        void DecreaseKicksLeft(ObjectGuid guid, bool update = true);
        void SetQueueId(ObjectGuid guid, uint32 queueId, bool update = true);
        void SetJoinTime(ObjectGuid guid, time_t time, bool update = true);
        void SetTeam(ObjectGuid guid, uint8 team, bool update = true);
        void SetGroup(ObjectGuid guid, ObjectGuid group, bool update = true);
        void SetRoles(ObjectGuid guid, uint8 roles, bool update = true);
        void SetComment(ObjectGuid guid, std::string const& comment, bool update = true);
        void SetSelectedDungeons(ObjectGuid guid, LfgDungeonSet const& dungeons, bool update = true);
        void SetLockedDungeons(ObjectGuid guid, LfgLockMap const& lock, bool update = true);

        void BuildLfgJoinResultPacket(ObjectGuid pguid, LfgJoinResultData const& joinData, ByteBuffer* buffer);
        void BuildLfgUpdateStatus(ObjectGuid guid, LfgUpdateData const& updateData, ByteBuffer* buffer);

    protected:
        uint32 m_options;                                  ///< Stores config options
        std::string name;                                  ///< Stores singleton name (used for logging)
        LFGDungeonContainer  LfgDungeonStore;
        LfgCachedDungeonContainer CachedDungeonMapStore;   ///< Stores all dungeons by groupType
        LfgPlayerDataContainer PlayersStore;               ///< Player data
        LfgGroupDataContainer GroupsStore;                 ///< Group data
};

std::string ConcatenateDungeons(LfgDungeonSet const& dungeons);
std::string GetRolesString(uint8 roles);
std::string GetStateString(LfgState state);

} // namespace lfg

#endif
