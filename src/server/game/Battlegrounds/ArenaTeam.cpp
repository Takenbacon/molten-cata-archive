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

#include "ObjectMgr.h"
#include "WorldPacket.h"
#include "ArenaTeam.h"
#include "World.h"
#include "Group.h"
#include "ArenaTeamMgr.h"
#include "Player.h"
#include "WorldSession.h"
#include "Opcodes.h"
#include "GenericArena.hpp"

#include <cmath>

namespace {

// Used to scale MMR rating gain in ArenaTeam::WonGame and ArenaTeam::LostGame
float const BASE_K = 32.f;

// Used in chance to win calculations in ArenaTeam::WonGame and ArenaTeam::LostGame
float const RANGE_K = 600.f;

} // namespace

ArenaTeam::ArenaTeam() :
    teamId_(0), type_(0), teamName_(), captainGuid_(), backgroundColor_(0),
    emblemStyle_(0), emblemColor_(0), borderStyle_(0), borderColor_(0)
{
    stats_.WeekGames   = 0;
    stats_.SeasonGames = 0;
    stats_.Rank        = 0;
    stats_.Rating      = sWorld->getIntConfig(CONFIG_ARENA_START_RATING);
    stats_.WeekWins    = 0;
    stats_.SeasonWins  = 0;
}

ArenaTeamCommandResult ArenaTeam::Create(ObjectGuid captainGuid, uint8 type, std::string const& arenaTeamName,
                                         uint32 backgroundColor, uint8 emblemStyle, uint32 emblemColor,
                                         uint8 borderStyle, uint32 borderColor)
{
    // Check if captain is present
    if (!ObjectAccessor::FindPlayer(captainGuid))
        return AT_RES_INTERNAL_ERROR;

    // Check if arena team name is already taken
    if (sArenaTeamMgr->GetArenaTeamByName(arenaTeamName))
        return AT_RES_TEAM_ALREADY_EXISTS_S;

    // Generate new arena team id
    teamId_ = sArenaTeamMgr->GenerateArenaTeamId();

    // Assign member variables
    captainGuid_ = captainGuid;
    type_ = type;
    teamName_ = arenaTeamName;
    backgroundColor_ = backgroundColor;
    emblemStyle_ = emblemStyle;
    emblemColor_ = emblemColor;
    borderStyle_ = borderStyle;
    borderColor_ = borderColor;

    uint32 const captainLowGuid = captainGuid.GetCounter();

    // Save arena team to db
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_ARENA_TEAM);
    stmt->setUInt32(0, GetId());
    stmt->setString(1, GetName());
    stmt->setUInt32(2, captainLowGuid);
    stmt->setUInt8(3, GetType());
    stmt->setUInt16(4, GetRating());
    stmt->setUInt32(5, backgroundColor_);
    stmt->setUInt8(6, emblemStyle_);
    stmt->setUInt32(7, emblemColor_);
    stmt->setUInt8(8, borderStyle_);
    stmt->setUInt32(9, borderColor_);
    CharacterDatabase.Execute(stmt);

    // Add captain as member
    AddMember(GetCaptain());

    TC_LOG_DEBUG("bg.arena", "New ArenaTeam created [Id: %u, Name: %s] [Type: %u] [Captain low GUID: %u]",
                 GetId(), GetName().c_str(), GetType(), captainLowGuid);

    return AT_RES_TEAM_CREATED_S;
}

bool ArenaTeam::AddMember(ObjectGuid playerGuid)
{
    std::string playerName;
    uint8 playerClass;

    // Check if arena team is full (Can't have more than type * 2 players)
    if (GetMembersSize() >= GetType() * 2)
        return false;

    // Get player name and class either from db or ObjectMgr
    Player* player = ObjectAccessor::FindPlayer(playerGuid);
    if (player)
    {
        playerClass = player->getClass();
        playerName = player->GetName();
    }
    else
    {
        //          0     1
        // SELECT name, class FROM characters WHERE guid = ?
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CHARACTER_NAME_CLASS);
        stmt->setUInt32(0, playerGuid.GetCounter());
        PreparedQueryResult result = CharacterDatabase.Query(stmt);

        if (!result)
            return false;

        playerName = (*result)[0].GetString();
        playerClass = (*result)[1].GetUInt8();
    }

    // Check if player is already in a similar arena team
    if ((player && player->GetArenaTeamId(GetSlot())) || Player::GetArenaTeamIdFromDB(playerGuid, GetType()) != 0)
    {
        TC_LOG_DEBUG("bg.arena", "Arena: Player %s (guid: %u) already has an arena team of type %u", playerName.c_str(), playerGuid.GetCounter(), GetType());
        return false;
    }

    // Set player's personal rating
    uint32 personalRating = 0;

    if (sWorld->getIntConfig(CONFIG_ARENA_START_PERSONAL_RATING) > 0)
        personalRating = sWorld->getIntConfig(CONFIG_ARENA_START_PERSONAL_RATING);
    else if (GetRating() >= 1000)
        personalRating = 1000;

    // Try to get player's match maker rating from db and fall back to config setting if not found
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_MATCH_MAKER_RATING);
    stmt->setUInt32(0, playerGuid.GetCounter());
    stmt->setUInt8(1, GetSlot());
    PreparedQueryResult result = CharacterDatabase.Query(stmt);

    uint32 matchMakerRating;
    if (result)
        matchMakerRating = (*result)[0].GetUInt16();
    else
        matchMakerRating = sWorld->getIntConfig(CONFIG_ARENA_START_MATCHMAKER_RATING);

    // Feed data to the struct
    ArenaTeamMember newMember;
    newMember.Name             = playerName;
    newMember.Guid             = playerGuid;
    newMember.Class            = playerClass;
    newMember.SeasonGames      = 0;
    newMember.WeekGames        = 0;
    newMember.SeasonWins       = 0;
    newMember.WeekWins         = 0;
    newMember.PersonalRating   = personalRating;
    newMember.MatchMakerRating = matchMakerRating;

    members_.push_back(newMember);

    // Save player's arena team membership to db
    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_ARENA_TEAM_MEMBER);
    stmt->setUInt32(0, GetId());
    stmt->setUInt32(1, playerGuid.GetCounter());
    CharacterDatabase.Execute(stmt);

    // Inform player if online
    if (player)
    {
        player->SetInArenaTeam(GetId(), GetSlot(), GetType());
        player->SetArenaTeamIdInvited(0);

        // Hide promote/remove buttons
        if (captainGuid_ != playerGuid)
            player->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_MEMBER, 1);
    }

    TC_LOG_DEBUG("bg.arena", "Player: %s [GUID: %u] joined arena team type: %u [Id: %u, Name: %s].", playerName.c_str(), playerGuid.GetCounter(), GetType(), GetId(), GetName().c_str());

    return true;
}

bool ArenaTeam::LoadArenaTeamFromDB(QueryResult result)
{
    if (!result)
        return false;

    Field* fields = result->Fetch();

    teamId_            = fields[0].GetUInt32();
    teamName_          = fields[1].GetString();
    captainGuid_       = ObjectGuid(HighGuid::Player, fields[2].GetUInt32());
    type_              = fields[3].GetUInt8();
    backgroundColor_   = fields[4].GetUInt32();
    emblemStyle_       = fields[5].GetUInt8();
    emblemColor_       = fields[6].GetUInt32();
    borderStyle_       = fields[7].GetUInt8();
    borderColor_       = fields[8].GetUInt32();
    stats_.Rating      = fields[9].GetUInt16();
    stats_.WeekGames   = fields[10].GetUInt16();
    stats_.WeekWins    = fields[11].GetUInt16();
    stats_.SeasonGames = fields[12].GetUInt16();
    stats_.SeasonWins  = fields[13].GetUInt16();
    stats_.Rank        = fields[14].GetUInt32();

    return true;
}

bool ArenaTeam::LoadMembersFromDB(QueryResult result)
{
    if (!result)
        return false;

    bool captainPresentInTeam = false;

    do
    {
        Field* fields = result->Fetch();

        // Prevent crash if db records are broken when all members in result are already processed and current team doesn't have any members
        if (!fields)
            break;

        uint32 arenaTeamId = fields[0].GetUInt32();

        // We loaded all members for this arena_team already, break cycle
        if (arenaTeamId > GetId())
            break;

        ArenaTeamMember newMember;
        newMember.Guid             = ObjectGuid(HighGuid::Player, fields[1].GetUInt32());
        newMember.WeekGames        = fields[2].GetUInt16();
        newMember.WeekWins         = fields[3].GetUInt16();
        newMember.SeasonGames      = fields[4].GetUInt16();
        newMember.SeasonWins       = fields[5].GetUInt16();
        newMember.Name             = fields[6].GetString();
        newMember.Class            = fields[7].GetUInt8();
        newMember.PersonalRating   = fields[8].GetUInt16();
        newMember.MatchMakerRating = fields[9].GetUInt16() > 0 ? fields[9].GetUInt16() : 1500;

        // Delete member if character information is missing
        if (newMember.Name.empty())
        {
            TC_LOG_ERROR("sql.sql", "ArenaTeam %u has member with empty name - probably player %u doesn't exist, deleting him from memberlist!", arenaTeamId, newMember.Guid.GetCounter());
            DelMember(newMember.Guid, true);
            continue;
        }

        // Check if team team has a valid captain
        if (newMember.Guid == GetCaptain())
            captainPresentInTeam = true;

        // Put the player in the team
        members_.push_back(newMember);
    }
    while (result->NextRow());

    if (Empty() || !captainPresentInTeam)
    {
        // Arena team is empty or captain is not in team, delete from db
        TC_LOG_DEBUG("bg.arena", "ArenaTeam %u does not have any members or its captain is not in team, disbanding it...", GetId());
        return false;
    }

    return true;
}

bool ArenaTeam::SetName(std::string const& name)
{
    if (name.empty() || name.length() > 24 || GetName() == name || sObjectMgr->IsReservedName(name) || !ObjectMgr::IsValidCharterName(name))
        return false;

    teamName_ = name;
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_ARENA_TEAM_NAME);
    stmt->setString(0, GetName());
    stmt->setUInt32(1, GetId());
    CharacterDatabase.Execute(stmt);
    return true;
}

void ArenaTeam::SetCaptain(ObjectGuid guid)
{
    // Disable remove/promote buttons
    Player* oldCaptain = ObjectAccessor::FindPlayer(GetCaptain());
    if (oldCaptain)
        oldCaptain->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_MEMBER, 1);

    // Set new captain
    captainGuid_ = guid;

    // Update database
    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_ARENA_TEAM_CAPTAIN);
    stmt->setUInt32(0, guid.GetCounter());
    stmt->setUInt32(1, GetId());
    CharacterDatabase.Execute(stmt);

    // Enable remove/promote buttons
    if (Player* newCaptain = ObjectAccessor::FindPlayer(guid))
    {
        newCaptain->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_MEMBER, 0);
        if (oldCaptain)
        {
            TC_LOG_DEBUG("bg.arena", "Player: %s [GUID: %u] promoted player: %s [GUID: %u] to leader of arena team [Id: %u, Name: %s] [Type: %u].",
                oldCaptain->GetName().c_str(), oldCaptain->GetGUID().GetCounter(), newCaptain->GetName().c_str(),
                newCaptain->GetGUID().GetCounter(), GetId(), GetName().c_str(), GetType());
        }
    }
}

void ArenaTeam::DelMember(ObjectGuid guid, bool cleanDb)
{
    // Remove member from team
    for (MemberList::iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (itr->Guid == guid)
        {
            members_.erase(itr);
            break;
        }

    // Remove arena team info from player data
    if (Player* player = ObjectAccessor::FindPlayer(guid))
    {
        // delete all info regarding this team
        for (uint32 i = 0; i < ARENA_TEAM_END; ++i)
            player->SetArenaTeamInfoField(GetSlot(), ArenaTeamInfoType(i), 0);
        TC_LOG_DEBUG("bg.arena", "Player: %s [GUID: %u] left arena team type: %u [Id: %u, Name: %s].", player->GetName().c_str(), player->GetGUID().GetCounter(), GetType(), GetId(), GetName().c_str());
    }

    // Only used for single member deletion, for arena team disband we use a single query for more efficiency
    if (cleanDb)
    {
        PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_ARENA_TEAM_MEMBER);
        stmt->setUInt32(0, GetId());
        stmt->setUInt32(1, guid.GetCounter());
        CharacterDatabase.Execute(stmt);
    }
}

void ArenaTeam::Disband(WorldSession* session)
{
    // Broadcast update
    if (session)
    {
        BroadcastEvent(AT_EV_TEAM_DISBANDED_SS, ObjectGuid::Empty, 2, session->GetPlayerName(), GetName(), "");
        if (Player* player = session->GetPlayer())
            TC_LOG_DEBUG("bg.arena", "Player: %s [GUID: %u] disbanded arena team type: %u [Id: %u, Name: %s].", player->GetName().c_str(), player->GetGUID().GetCounter(), GetType(), GetId(), GetName().c_str());
    }

    Disband();
}

void ArenaTeam::Disband()
{
    // Remove all members from arena team
    while (!members_.empty())
        DelMember(members_.front().Guid, false);

    // Update database
    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_ARENA_TEAM);
    stmt->setUInt32(0, GetId());
    trans->Append(stmt);

    CharacterDatabase.CommitTransaction(trans);

    // Remove arena team from ObjectMgr
    sArenaTeamMgr->RemoveArenaTeam(GetId());
}

void ArenaTeam::Roster(WorldSession* session)
{
    Player* player = NULL;

    uint8 unk308 = 0;

    WorldPacket data(SMSG_ARENA_TEAM_ROSTER, 100);
    data << uint32(GetId());                                    // team id
    data << uint8(unk308);                                      // 3.0.8 unknown value but affect packet structure
    data << uint32(GetMembersSize());                           // members count
    data << uint32(GetType());                                  // arena team type?

    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
    {
        player = ObjectAccessor::FindPlayer(itr->Guid);

        data << uint64(itr->Guid);                              // guid
        data << uint8((player ? 1 : 0));                        // online flag
        data << itr->Name;                                      // member name
        data << uint32((itr->Guid == GetCaptain() ? 0 : 1));    // captain flag 0 captain 1 member
        data << uint8((player ? player->getLevel() : 0));       // unknown, level?
        data << uint8(itr->Class);                              // class
        data << uint32(itr->WeekGames);                         // played this week
        data << uint32(itr->WeekWins);                          // wins this week
        data << uint32(itr->SeasonGames);                       // played this season
        data << uint32(itr->SeasonWins);                        // wins this season
        data << uint32(itr->PersonalRating);                    // personal rating
        //if (unk308)
        //{
        //    data << float(0.0f);                              // 308 unk
        //    data << float(0.0f);                              // 308 unk
        //}
    }

    session->SendPacket(&data);
    TC_LOG_DEBUG("network", "WORLD: Sent SMSG_ARENA_TEAM_ROSTER");
}

void ArenaTeam::Query(WorldSession* session)
{
    WorldPacket data(SMSG_ARENA_TEAM_QUERY_RESPONSE, 4*7+GetName().size()+1);
    data << uint32(GetId());                                // team id
    data << GetName();                                      // team name
    data << uint32(GetType());                              // arena team type (2=2x2, 3=3x3 or 5=5x5)
    data << uint32(backgroundColor_);                       // background color
    data << uint32(emblemStyle_);                           // emblem style
    data << uint32(emblemColor_);                           // emblem color
    data << uint32(borderStyle_);                           // border style
    data << uint32(borderColor_);                           // border color
    session->SendPacket(&data);
    TC_LOG_DEBUG("network", "WORLD: Sent SMSG_ARENA_TEAM_QUERY_RESPONSE");
}

void ArenaTeam::SendStats(WorldSession* session)
{
    WorldPacket data(SMSG_ARENA_TEAM_STATS, 4*7);
    data << uint32(GetId());                                // team id
    data << uint32(GetRating());                            // rating
    data << uint32(stats_.WeekGames);                       // games this week
    data << uint32(stats_.WeekWins);                        // wins this week
    data << uint32(stats_.SeasonGames);                     // played this season
    data << uint32(stats_.SeasonWins);                      // wins this season
    data << uint32(stats_.Rank);                            // rank
    session->SendPacket(&data);
}

void ArenaTeam::NotifyStatsChanged()
{
    // This is called after a rated match ended
    // Updates arena team stats for every member of the team (not only the ones who participated!)
    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (Player* player = ObjectAccessor::FindPlayer(itr->Guid))
            SendStats(player->GetSession());
}

void ArenaTeam::Inspect(WorldSession* session, ObjectGuid guid)
{
    ArenaTeamMember* member = GetMember(guid);
    if (!member)
        return;

    WorldPacket data(MSG_INSPECT_ARENA_TEAMS, 8+1+4*6);
    data << uint64(guid);                                   // player guid
    data << uint8(GetSlot());                               // slot (0...2)
    data << uint32(GetId());                                // arena team id
    data << uint32(GetRating());                            // rating
    data << uint32(stats_.SeasonGames);                     // season played
    data << uint32(stats_.SeasonWins);                      // season wins
    data << uint32(member->SeasonGames);                    // played (count of all games, that the inspected member participated...)
    data << uint32(member->PersonalRating);                 // personal rating
    session->SendPacket(&data);
}

void ArenaTeamMember::ModifyPersonalRating(Player* player, int32 mod, uint32 type)
{
    if (int32(PersonalRating) + mod < 0)
        PersonalRating = 0;
    else
        PersonalRating += mod;

    if (player)
    {
        player->SetArenaTeamInfoField(ArenaTeam::GetSlotByType(type), ARENA_TEAM_PERSONAL_RATING, PersonalRating);
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_HIGHEST_PERSONAL_RATING, PersonalRating, type);
    }
}

void ArenaTeamMember::ModifyMatchmakerRating(int32 mod, uint32 /*slot*/)
{
    if (int32(MatchMakerRating) + mod < 0)
        MatchMakerRating = 0;
    else
        MatchMakerRating += mod;
}

void ArenaTeam::BroadcastPacket(WorldPacket* packet)
{
    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (Player* player = ObjectAccessor::FindPlayer(itr->Guid))
            player->SendDirectMessage(packet);
}

void ArenaTeam::BroadcastEvent(ArenaTeamEvents event, ObjectGuid guid, uint8 strCount, std::string const& str1, std::string const& str2, std::string const& str3)
{
    WorldPacket data(SMSG_ARENA_TEAM_EVENT, 1+1+1);
    data << uint8(event);
    data << uint8(strCount);
    switch (strCount)
    {
        case 0:
            break;
        case 1:
            data << str1;
            break;
        case 2:
            data << str1 << str2;
            break;
        case 3:
            data << str1 << str2 << str3;
            break;
        default:
            TC_LOG_ERROR("bg.arena", "Unhandled strCount %u in ArenaTeam::BroadcastEvent", strCount);
            return;
    }

    if (guid)
        data << uint64(guid);

    BroadcastPacket(&data);

    TC_LOG_DEBUG("network", "WORLD: Sent SMSG_ARENA_TEAM_EVENT");
}

void ArenaTeam::MassInviteToEvent(WorldSession* session)
{
    WorldPacket data(SMSG_CALENDAR_ARENA_TEAM, (members_.size() - 1) * (4 + 8 + 1));
    data << uint32(members_.size() - 1);

    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
    {
        if (itr->Guid != session->GetPlayer()->GetGUID())
        {
            data << itr->Guid.WriteAsPacked();
            data << uint8(0); // unk
        }
    }

    session->SendPacket(&data);
}

uint8 ArenaTeam::GetSlotByType(uint32 type)
{
    switch (type)
    {
        case ARENA_TEAM_2v2: return 0;
        case ARENA_TEAM_3v3: return 1;
        case ARENA_TEAM_5v5: return 2;
        default:
            break;
    }
    TC_LOG_ERROR("bg.arena", "FATAL: Unknown arena team type %u for some arena team", type);
    return 0xFF;
}

uint8 ArenaTeam::GetTypeBySlot(uint8 slot)
{
    switch (slot)
    {
        case 0: return ARENA_TEAM_2v2;
        case 1: return ARENA_TEAM_3v3;
        case 2: return ARENA_TEAM_5v5;
        default:
            break;
    }
    TC_LOG_ERROR("bg.arena", "FATAL: Unknown arena team slot %u for some arena team", slot);
    return 0xFF;
}

bool ArenaTeam::IsMember(ObjectGuid guid) const
{
    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (itr->Guid == guid)
            return true;

    return false;
}

uint32 ArenaTeam::GetTeamMMR(Group const &group) const
{
    uint32 matchMakerRating = 0;
    uint32 count = 0;

    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
    {
        if (group.IsMember(itr->Guid)) {
            matchMakerRating += itr->MatchMakerRating;
            ++count;
        }
    }

    return matchMakerRating / count;
}

float ArenaTeam::GetChanceAgainst(uint32 ownRating, uint32 opponentRating)
{
    // Returns the chance to win against a team with the given rating, used in the rating adjustment calculation
    // ELO system
    return 1.0f / (1.0f + exp(log(10.0f) * (float)((float)opponentRating - (float)ownRating) / 650.0f));
}

int32 ArenaTeam::GetRatingMod(uint32 ownRating, uint32 opponentRating, bool won /*, float confidence_factor*/)
{
    // 'Chance' calculation - to beat the opponent
    // This is a simulation. Not much info on how it really works
    float chance = GetChanceAgainst(ownRating, opponentRating);
    float won_mod = (won) ? 1.0f : 0.0f;

    // Calculate the rating modification
    float mod;

    /// @todo Replace this hack with using the confidence factor (limiting the factor to 2.0f)
    if (won && ownRating < 1300)
    {
        if (ownRating < 1000)
            mod = 48.0f * (won_mod - chance);
        else
            mod = (24.0f + (24.0f * (1300.0f - float(ownRating)) / 300.0f)) * (won_mod - chance);
    }
    else
        mod = 24.0f * (won_mod - chance);

    return (int32)ceil(mod);
}

void ArenaTeam::FinishGame(int32 mod)
{
    // Rating can only drop to 0
    if (int32(GetRating()) + mod < 0)
        stats_.Rating = 0;
    else
    {
        stats_.Rating += mod;

        // Check if rating related achivements are met
        for (MemberList::iterator itr = members_.begin(); itr != members_.end(); ++itr)
            if (Player* member = ObjectAccessor::FindPlayer(itr->Guid))
                member->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_HIGHEST_TEAM_RATING, GetRating(), GetType());
    }

    // Update number of games played per season or week
    ++stats_.WeekGames;
    ++stats_.SeasonGames;

    // Update team's rank, start with rank 1 and increase until no team with more rating was found
    stats_.Rank = 1;
    ArenaTeamMgr::ArenaTeamContainer::const_iterator i = sArenaTeamMgr->GetArenaTeamMapBegin();
    for (; i != sArenaTeamMgr->GetArenaTeamMapEnd(); ++i)
    {
        if (i->second->GetType() == GetType() && i->second->GetStats().Rating > GetRating())
            ++stats_.Rank;
    }
}

RatingChangeData ArenaTeam::WonMatch(Battleground &bg, MatchMmrData const &teamMmr, MatchMmrData const &totalMmr)
{
    int32 const winnerTeamMmr = teamMmr.first;
    int32 const loserTeamMmr = teamMmr.second;

    int32 const winnerTotalMmr = totalMmr.first;
    int32 const loserTotalMmr = totalMmr.second;

    int32 const winnerTeamRating = GetRating();

    // Compute new team matchmaker rating

    float const winnerChanceToWin = 1.f / (1 + std::pow(10, (loserTotalMmr - winnerTotalMmr) / (RANGE_K * GetType())));

    float const effectiveK = std::max(BASE_K * (RANGE_K + loserTeamMmr - winnerTeamMmr) / RANGE_K, 0.f);

    int32 const winnerTeamMmrChange = std::lround(effectiveK * (1.f - winnerChanceToWin));
    int32 const newWinnerTeamMmr = winnerTeamMmr + winnerTeamMmrChange;

    // Compute new team rating

    int32 winnerTeamRatingChange = 1;
    if (winnerTeamRating + 128 < newWinnerTeamMmr)
        winnerTeamRatingChange = 96;
    else if (winnerTeamRating < newWinnerTeamMmr)
        winnerTeamRatingChange = std::lround((newWinnerTeamMmr - winnerTeamRating) * 0.75f);

    // Modify the team stats accordingly
    FinishGame(winnerTeamRatingChange);

    // Used to display rating change on results screen
    RatingChangeData ret;

    ret.teamRating = winnerTeamRatingChange;
    ret.matchmakerRating = winnerTeamMmrChange;

    bool needPersonalNormalization[ARENA_TEAM_5v5];
    bool *shouldNormalizeItr = needPersonalNormalization;
    int32 activeNormalizations = 0;
    int32 sumNormalizedMmr = 0;

    for (auto i = members_.cbegin(); i != members_.cend(); ++i) {
        if (!bg.hasScoreDataFor(i->Guid))
            continue;

        int32 const normalizedPersonalMmr = i->MatchMakerRating + std::lround((winnerTeamMmr - i->MatchMakerRating) * 0.05f);

        if (normalizedPersonalMmr < newWinnerTeamMmr) {
            *shouldNormalizeItr++ = true;
            ++activeNormalizations;
            sumNormalizedMmr += normalizedPersonalMmr;
        } else {
            *shouldNormalizeItr++ = false;
        }
    }

    shouldNormalizeItr = needPersonalNormalization;

    int32 const pointsToDistribute = GetType() * winnerTeamMmrChange;
    float const mmrNormalizationScaling = (pointsToDistribute != 0 && activeNormalizations != 0)
            ? static_cast<float>(pointsToDistribute) / (newWinnerTeamMmr * activeNormalizations - sumNormalizedMmr)
            : 0;

    for (auto i = members_.begin(); i != members_.end(); ++i) {
        auto const bsc = static_cast<Trinity::ArenaScore *>(bg.getScoreDataFor(i->Guid));
        if (!bsc)
            continue;

        int32 const normalizedPersonalMmr = i->MatchMakerRating + std::lround((winnerTeamMmr - i->MatchMakerRating) * 0.05f);

        int32 newPersonalMmr = normalizedPersonalMmr;
        if (*shouldNormalizeItr++) {
            auto const boost = 1.f + (i->SeasonGames <= 100 ? 1.f / std::exp(i->SeasonGames * 0.05f) : 0.f);
            newPersonalMmr += std::lround(mmrNormalizationScaling * (newWinnerTeamMmr - normalizedPersonalMmr) * boost);
        }

        if (i->PersonalRating + 128 < newWinnerTeamMmr)
            bsc->personalChange = 96;
        else if (i->PersonalRating <= newWinnerTeamMmr)
            bsc->personalChange = std::lround((newWinnerTeamMmr - i->PersonalRating) * 0.75f);
        else
            bsc->personalChange = 1;

        bsc->matchmakingChange = newPersonalMmr - i->MatchMakerRating;

        MemberWon(*i, bsc->matchmakingChange, bsc->personalChange);
    }

    ++stats_.WeekWins;
    ++stats_.SeasonWins;

    return ret;
}

RatingChangeData ArenaTeam::LostMatch(Battleground &bg, MatchMmrData const &teamMmr, MatchMmrData const &totalMmr)
{
    int32 const winnerTeamMmr = teamMmr.first;
    int32 const loserTeamMmr = teamMmr.second;

    int32 const winnerTotalMmr = totalMmr.first;
    int32 const loserTotalMmr = totalMmr.second;

    int32 const loserTeamRating = GetRating();

    // Compute new team matchmaker rating

    float const loserChanceToWin = 1.f / (1 + std::pow(10, (winnerTotalMmr - loserTotalMmr) / (RANGE_K * GetType())));

    float const effectiveK = std::max(BASE_K * (RANGE_K + loserTeamMmr - winnerTeamMmr) / RANGE_K, 0.f);

    int32 const loserTeamMmrChange = std::lround(effectiveK * (0.f - loserChanceToWin));
    int32 const newLoserTeamMmr = loserTeamMmr + loserTeamMmrChange;

    // Compute new team rating

    int32 loserTeamRatingChange = -1;
    if (loserTeamRating - 128 > newLoserTeamMmr)
        loserTeamRatingChange = -96;
    else if (loserTeamRating > newLoserTeamMmr)
        loserTeamRatingChange = std::lround((newLoserTeamMmr - loserTeamRating) * 0.75f);

    // Modify team stats accordingly
    FinishGame(loserTeamRatingChange);

    // Used to display rating change on results screen
    RatingChangeData ret;

    ret.teamRating = loserTeamRatingChange;
    ret.matchmakerRating = loserTeamMmrChange;

    bool needPersonalNormalization[ARENA_TEAM_5v5];
    bool *shouldNormalizeItr = needPersonalNormalization;
    int32 activeNormalizations = 0;
    int32 sumNormalizedMmr = 0;

    for (auto i = members_.cbegin(); i != members_.cend(); ++i) {
        if (!bg.hasScoreDataFor(i->Guid))
            continue;

        int32 const normalizedPersonalMmr = i->MatchMakerRating + std::lround((loserTeamMmr - i->MatchMakerRating) * 0.05f);

        if (normalizedPersonalMmr > newLoserTeamMmr) {
            *shouldNormalizeItr++ = true;
            ++activeNormalizations;
            sumNormalizedMmr += normalizedPersonalMmr;
        } else {
            *shouldNormalizeItr++ = false;
        }
    }

    shouldNormalizeItr = needPersonalNormalization;

    int32 const pointsToDistribute = GetType() * loserTeamMmrChange;
    float const mmrNormalizationScaling = (pointsToDistribute != 0 && activeNormalizations != 0)
            ? static_cast<float>(pointsToDistribute) / (newLoserTeamMmr * activeNormalizations - sumNormalizedMmr)
            : 0;

    for (auto i = members_.begin(); i != members_.end(); ++i) {
        auto const bsc = static_cast<Trinity::ArenaScore *>(bg.getScoreDataFor(i->Guid));
        if (!bsc)
            continue;

        int32 const normalizedPersonalMmr = i->MatchMakerRating + std::lround((loserTeamMmr - i->MatchMakerRating) * 0.05f);

        int32 newPersonalMmr = normalizedPersonalMmr;
        if (*shouldNormalizeItr++)
            newPersonalMmr += std::lround(mmrNormalizationScaling * (newLoserTeamMmr - normalizedPersonalMmr));

        if (i->PersonalRating - 128 > newLoserTeamMmr)
            bsc->personalChange = -96;
        else if (i->PersonalRating >= newLoserTeamMmr)
            bsc->personalChange = std::lround((newLoserTeamMmr - i->PersonalRating) * 0.75f);
        else
            bsc->personalChange = -1;

        bsc->matchmakingChange = newPersonalMmr - i->MatchMakerRating;

        MemberLost(*i, bsc->matchmakingChange, bsc->personalChange);
    }

    return ret;
}

void ArenaTeam::MemberLost(ArenaTeamMember &member, int32 mmrChange, int32 personalChange)
{
    Player * const player = ObjectAccessor::FindPlayer(member.Guid);

    member.ModifyPersonalRating(player, personalChange, GetType());
    member.ModifyMatchmakerRating(mmrChange, GetSlot());

    // Update personal played stats
    ++member.WeekGames;
    ++member.SeasonGames;

    if (player) {
        // update the unit fields
        player->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_GAMES_WEEK,  member.WeekGames);
        player->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_GAMES_SEASON,  member.SeasonGames);

        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_COMPLETE_BATTLEGROUND, 1);

        // Arena lost => reset the win_rated_arena having the "no_lose" condition
        player->ResetAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_WIN_RATED_ARENA, ACHIEVEMENT_CRITERIA_CONDITION_NO_LOSE);

        if (sWorld->getBoolConfig(CONFIG_PVP_REALM_FEATURES_ENABLE))
        {
            if (sWorld->getIntConfig(CONFIG_WARSONG_ARENA_HONOR_LOSE))
                player->ModifyCurrency(CURRENCY_TYPE_HONOR_POINTS, sWorld->getIntConfig(CONFIG_WARSONG_ARENA_HONOR_LOSE));
        }
    }
}

void ArenaTeam::MemberWon(ArenaTeamMember &member, int32 mmrChange, int32 personalChange)
{
    Player * const player = ObjectAccessor::FindPlayer(member.Guid);

    if (player) {
        // update achievement BEFORE personal rating update
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_WIN_RATED_ARENA, member.PersonalRating);
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_WIN_ARENA, 1);
        player->ModifyCurrency(CURRENCY_TYPE_CONQUEST_META_ARENA, sWorld->getIntConfig(CONFIG_CURRENCY_CONQUEST_POINTS_ARENA_REWARD));
        if (sWorld->getBoolConfig(CONFIG_PVP_REALM_FEATURES_ENABLE))
        {
            if (sWorld->getIntConfig(CONFIG_WARSONG_ARENA_HONOR_WIN))
                player->ModifyCurrency(CURRENCY_TYPE_HONOR_POINTS, sWorld->getIntConfig(CONFIG_WARSONG_ARENA_HONOR_WIN));
        }
        player->UpdateMaxPersonalRating(member.PersonalRating);
    }

    member.ModifyPersonalRating(player, personalChange, GetType());
    member.ModifyMatchmakerRating(mmrChange, GetSlot());

    ++member.WeekGames;
    ++member.SeasonGames;
    ++member.SeasonWins;
    ++member.WeekWins;

    if (player) {
        // update unit fields
        player->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_GAMES_WEEK, member.WeekGames);
        player->SetArenaTeamInfoField(GetSlot(), ARENA_TEAM_GAMES_SEASON, member.SeasonGames);

        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_COMPLETE_BATTLEGROUND, 1);
    }
}

void ArenaTeam::SaveToDB()
{
    // Save team and member stats to db
    // Called after a match has ended or when calculating arena_points

    SQLTransaction trans = CharacterDatabase.BeginTransaction();

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_ARENA_TEAM_STATS);
    stmt->setUInt16(0, GetRating());
    stmt->setUInt16(1, stats_.WeekGames);
    stmt->setUInt16(2, stats_.WeekWins);
    stmt->setUInt16(3, stats_.SeasonGames);
    stmt->setUInt16(4, stats_.SeasonWins);
    stmt->setUInt32(5, stats_.Rank);
    stmt->setUInt32(6, GetId());
    trans->Append(stmt);

    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
    {
        stmt = CharacterDatabase.GetPreparedStatement(CHAR_UPD_ARENA_TEAM_MEMBER);
        stmt->setUInt16(0, itr->PersonalRating);
        stmt->setUInt16(1, itr->WeekGames);
        stmt->setUInt16(2, itr->WeekWins);
        stmt->setUInt16(3, itr->SeasonGames);
        stmt->setUInt16(4, itr->SeasonWins);
        stmt->setUInt32(5, GetId());
        stmt->setUInt32(6, itr->Guid.GetCounter());
        trans->Append(stmt);

        stmt = CharacterDatabase.GetPreparedStatement(CHAR_REP_CHARACTER_ARENA_STATS);
        stmt->setUInt32(0, itr->Guid.GetCounter());
        stmt->setUInt8(1, GetSlot());
        stmt->setUInt16(2, itr->MatchMakerRating);
        trans->Append(stmt);
    }

    CharacterDatabase.CommitTransaction(trans);
}

void ArenaTeam::FinishWeek()
{
    // Reset team stats
    stats_.WeekGames = 0;
    stats_.WeekWins = 0;

    // Reset member stats
    for (MemberList::iterator itr = members_.begin(); itr != members_.end(); ++itr)
    {
        itr->WeekGames = 0;
        itr->WeekWins = 0;
    }
}

bool ArenaTeam::IsFighting() const
{
    for (MemberList::const_iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (Player* player = ObjectAccessor::FindPlayer(itr->Guid))
            if (player->GetMap()->IsBattleArena())
                return true;

    return false;
}

ArenaTeamMember* ArenaTeam::GetMember(const std::string& name)
{
    for (MemberList::iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (itr->Name == name)
            return &(*itr);

    return NULL;
}

ArenaTeamMember* ArenaTeam::GetMember(ObjectGuid guid)
{
    for (MemberList::iterator itr = members_.begin(); itr != members_.end(); ++itr)
        if (itr->Guid == guid)
            return &(*itr);

    return NULL;
}
