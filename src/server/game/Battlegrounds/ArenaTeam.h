/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#ifndef TRINITYCORE_ARENATEAM_H
#define TRINITYCORE_ARENATEAM_H

#include "Define.h"
#include "ObjectGuid.h"
#include "MySQLPtrTypesFwd.h"

#include <list>
#include <string>

class Battleground;
class WorldSession;
class WorldPacket;
class Player;
class Group;

enum ArenaTeamCommandResult
{
    AT_RES_TEAM_CREATED_S                  = 0,  // "%s created. To disband, use /teamdisband [2v2, 3v3, 5v5]"
    AT_RES_INTERNAL_ERROR                  = 1,  // "Internal arena team error"
    AT_RES_YOU_ARE_ALREADY_IN_TEAM         = 2,  // "You are already in an arena team of that size"
    AT_RES_ALREADY_IN_TEAM_S               = 3,  // "%s is already in an arena team of that size"
    AT_RES_YOU_ARE_ALREADY_INVITED_TO_TEAM = 4,  // "You have already been invited into an arena team"
    AT_RES_ALREADY_INVITED_TO_TEAM_S       = 5,  // "%s has already been invited to an arena team"
    AT_RES_TEAM_NAME_INVALID               = 6,  // "That name contains invalid characters, please enter a new name"
    AT_RES_TEAM_ALREADY_EXISTS_S           = 7,  // "There is already an arena team named \"%s\""
    AT_RES_INSUFFICIENT_PERMISSIONS        = 8,  // "You don't have permission to do that"
    AT_RES_YOU_ARE_NOT_IN_TEAM             = 9,  // "You are not in an arena team of that size"
    AT_RES_NOT_IN_TEAM_SS                  = 10, // "%s is not in %s"
    AT_RES_PLAYER_NOT_FOUND_S              = 11, // "\"%s\" not found"
    AT_RES_ENEMY_INVITED                   = 12, // "You cannot invite players from the opposing alliance"
    AT_RES_PLAYER_IS_IGNORING_YOU_S        = 19, // "%s is ignoring you"
    AT_RES_TARGET_LEVEL_TOO_LOW_S          = 21, // "%s is not high enough level to join your team"
    AT_RES_TARGET_LEVEL_TOO_HIGH_S         = 22, // "%s's level is too high to join your team"
    AT_RES_TEAM_FULL_S                     = 23, // "%s is full"
    AT_RES_TEAM_NOT_FOUND                  = 27, // "This arena team is not online"
    AT_RES_TEAMS_LOCKED                    = 30, // "Arena team commands are locked now"
    AT_RES_TOO_MANY_CREATE_ATTEMPTS        = 33  // "You have done too many attempts to create an arena team. Please wait a bit and try again"
};

enum ArenaTeamEvents
{
    AT_EV_PLAYER_JOINED_SS   = 4, // player name + arena team name
    AT_EV_PLAYER_LEFT_SS     = 5, // player name + arena team name
    AT_EV_PLAYER_REMOVED_SSS = 6, // player name + arena team name + captain name
    AT_EV_LEADER_IS_SS       = 7, // player name + arena team name
    AT_EV_LEADER_CHANGED_SSS = 8, // old captain + new captain + arena team name
    AT_EV_TEAM_DISBANDED_SS  = 9  // captain name + arena team name
};

enum ArenaTeamTypes
{
    ARENA_TEAM_2v2      = 2,
    ARENA_TEAM_3v3      = 3,
    ARENA_TEAM_5v5      = 5
};

struct ArenaTeamMember final
{
    ObjectGuid Guid;
    std::string Name;
    uint8 Class;
    uint16 WeekGames;
    uint16 WeekWins;
    uint16 SeasonGames;
    uint16 SeasonWins;
    uint16 PersonalRating;
    uint16 MatchMakerRating;

    void ModifyPersonalRating(Player* player, int32 mod, uint32 type);
    void ModifyMatchmakerRating(int32 mod, uint32 slot);
};

struct ArenaTeamStats final
{
    uint16 Rating;
    uint16 WeekGames;
    uint16 WeekWins;
    uint16 SeasonGames;
    uint16 SeasonWins;
    uint32 Rank;
};

#define MAX_ARENA_SLOT 3                                    // 0..2 slots

struct RatingChangeData final
{
    RatingChangeData()
        : teamRating(0)
        , matchmakerRating(0)
    { }

    int32 teamRating;
    int32 matchmakerRating;
};

class ArenaTeam final
{
public:
    typedef std::pair<int32, int32> MatchMmrData;

public:
    ArenaTeam();

    ArenaTeamCommandResult Create(ObjectGuid captainGuid, uint8 type, std::string const& teamName,
                                  uint32 backgroundColor, uint8 emblemStyle, uint32 emblemColor,
                                  uint8 borderStyle, uint32 borderColor);
    void Disband(WorldSession* session);
    void Disband();

    typedef std::list<ArenaTeamMember> MemberList;

    uint32 GetId() const { return teamId_; }
    uint32 GetType() const { return type_; }
    uint8  GetSlot() const { return GetSlotByType(GetType()); }
    static uint8 GetSlotByType(uint32 type);
    static uint8 GetTypeBySlot(uint8 slot);
    ObjectGuid GetCaptain() const { return captainGuid_; }
    std::string const& GetName() const { return teamName_; }
    const ArenaTeamStats& GetStats() const { return stats_; }

    uint16 GetRating() const { return stats_.Rating; }
    uint32 GetTeamMMR(Group const &group) const;

    void SetCaptain(ObjectGuid guid);
    bool SetName(std::string const& name);
    bool AddMember(ObjectGuid PlayerGuid);
    void DelMember(ObjectGuid guid, bool cleanDb);

    size_t GetMembersSize() const { return members_.size(); }
    bool Empty() const { return members_.empty(); }
    MemberList const & GetMembers() const { return members_; }
    bool IsMember(ObjectGuid guid) const;

    ArenaTeamMember* GetMember(ObjectGuid guid);
    ArenaTeamMember* GetMember(std::string const& name);

    bool IsFighting() const;

    bool LoadArenaTeamFromDB(QueryResult arenaTeamDataResult);
    bool LoadMembersFromDB(QueryResult arenaTeamMembersResult);
    void LoadStatsFromDB(uint32 ArenaTeamId);
    void SaveToDB();

    void BroadcastPacket(WorldPacket* packet);
    void BroadcastEvent(ArenaTeamEvents event, ObjectGuid guid, uint8 strCount, std::string const& str1, std::string const& str2, std::string const& str3);
    void NotifyStatsChanged();

    void MassInviteToEvent(WorldSession* session);

    void Roster(WorldSession* session);
    void Query(WorldSession* session);
    void SendStats(WorldSession* session);
    void Inspect(WorldSession* session, ObjectGuid guid);

    static int32 GetRatingMod(uint32 ownRating, uint32 opponentRating, bool won);
    static float GetChanceAgainst(uint32 ownRating, uint32 opponentRating);

    RatingChangeData WonMatch(Battleground &bg, MatchMmrData const &teamMmr, MatchMmrData const &totalMmr);
    RatingChangeData LostMatch(Battleground &bg, MatchMmrData const &teamMmr, MatchMmrData const &totalMmr);

    void FinishWeek();
    void FinishGame(int32 mod);

private:
    void MemberWon(ArenaTeamMember &member, int32 mmrChange, int32 personalChange);
    void MemberLost(ArenaTeamMember &member, int32 mmrChange, int32 personalChange);

    uint32 teamId_;
    uint8  type_;
    std::string teamName_;
    ObjectGuid captainGuid_;

    uint32 backgroundColor_; // ARGB format
    uint8  emblemStyle_;     // icon id
    uint32 emblemColor_;     // ARGB format
    uint8  borderStyle_;     // border image id
    uint32 borderColor_;     // ARGB format

    MemberList members_;
    ArenaTeamStats stats_;
};

#endif
