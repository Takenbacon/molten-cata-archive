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

#include "WorldSession.h"
#include "WorldPacket.h"
#include "Object.h"
#include "SharedDefines.h"
#include "GuildFinderMgr.h"
#include "GuildMgr.h"

void WorldSession::HandleGuildFinderAddRecruit(WorldPacket& recvPacket)
{
    if (sGuildFinderMgr->GetAllMembershipRequestsForPlayer(GetPlayer()->GetGUID().GetCounter()).size() == 10)
        return;

    uint32 classRoles = 0;
    uint32 availability = 0;
    uint32 guildInterests = 0;

    recvPacket >> classRoles >> guildInterests >> availability;

    ObjectGuid guid;
    guid.bit(3, recvPacket.ReadBit());
    guid.bit(0, recvPacket.ReadBit());
    guid.bit(6, recvPacket.ReadBit());
    guid.bit(1, recvPacket.ReadBit());
    uint16 commentLength = recvPacket.ReadBits(11);
    guid.bit(5, recvPacket.ReadBit());
    guid.bit(4, recvPacket.ReadBit());
    guid.bit(7, recvPacket.ReadBit());
    uint8 nameLength = recvPacket.ReadBits(7);
    guid.bit(2, recvPacket.ReadBit());

    recvPacket.ReadByteSeq(guid.bit(4));
    recvPacket.ReadByteSeq(guid.bit(5));
    std::string comment = recvPacket.ReadString(commentLength);
    std::string playerName = recvPacket.ReadString(nameLength);
    recvPacket.ReadByteSeq(guid.bit(7));
    recvPacket.ReadByteSeq(guid.bit(2));
    recvPacket.ReadByteSeq(guid.bit(0));
    recvPacket.ReadByteSeq(guid.bit(6));
    recvPacket.ReadByteSeq(guid.bit(1));
    recvPacket.ReadByteSeq(guid.bit(3));

    uint32 guildLowGuid = guid.GetCounter();

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_ADD_RECRUIT %s, Availability: %u, Roles: %u, Interests: %u, Name: %s, Comment: %s, GuildId: %u",
        GetPlayerInfo().c_str(), availability, classRoles, guildInterests, playerName.c_str(), comment.c_str(), guildLowGuid);

    if (!guid.IsGuild())
        return;
    if (!(classRoles & GUILDFINDER_ALL_ROLES) || classRoles > GUILDFINDER_ALL_ROLES)
        return;
    if (!(availability & AVAILABILITY_ALWAYS) || availability > AVAILABILITY_ALWAYS)
        return;
    if (!(guildInterests & ALL_INTERESTS) || guildInterests > ALL_INTERESTS)
        return;

    MembershipRequest request = MembershipRequest(GetPlayer()->GetGUID().GetCounter(), guildLowGuid, availability, classRoles, guildInterests, comment, time(NULL));
    sGuildFinderMgr->AddMembershipRequest(guildLowGuid, request);
}

void WorldSession::HandleGuildFinderBrowse(WorldPacket& recvPacket)
{
    uint32 classRoles = 0;
    uint32 availability = 0;
    uint32 guildInterests = 0;
    uint32 playerLevel = 0; // Raw player level (1-85), do they use MAX_FINDER_LEVEL when on level 85 ?

    recvPacket >> classRoles >> availability >> guildInterests >> playerLevel;

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_BROWSE %s Level: %u, Availability: %u, Roles: %u, Interests: %u",
        GetPlayerInfo().c_str(), playerLevel, availability, classRoles, guildInterests);

    Player* player = GetPlayer();
    LFGuildStore guildList;

    if (classRoles && classRoles <= GUILDFINDER_ALL_ROLES
        && availability && availability <= AVAILABILITY_ALWAYS
        && guildInterests && guildInterests <= ALL_INTERESTS)
    {
        playerLevel = player->getLevel() < sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL)? ANY_FINDER_LEVEL : ALL_GUILDFINDER_LEVELS;

        LFGuildPlayer settings(player->GetGUID().GetCounter(), classRoles, availability, guildInterests, playerLevel);
        guildList = sGuildFinderMgr->GetGuildsMatchingSetting(settings, player->GetTeamId());
    }

    uint32 guildCount = guildList.size();

    TC_LOG_DEBUG("guild", "SMSG_LF_GUILD_BROWSE_UPDATED %s Guilds: %u", GetPlayerInfo().c_str(), guildCount);
    WorldPacket data(SMSG_LF_GUILD_BROWSE_UPDATED, 3 + guildCount * 65);
    data.WriteBits(guildCount, 19);
    if (guildCount)
    {
        ByteBuffer bufferData(65 * guildCount);
        for (LFGuildStore::const_iterator itr = guildList.begin(); itr != guildList.end(); ++itr)
        {
            LFGuildSettings guildSettings = itr->second;
            Guild* guild = sGuildMgr->GetGuildById(itr->first);

            ObjectGuid guildGUID = ObjectGuid(guild->GetGUID());

            data.WriteBit(guildGUID.bit(7));
            data.WriteBit(guildGUID.bit(5));
            data.WriteBits(guild->GetName().size(), 8);
            data.WriteBit(guildGUID.bit(0));
            data.WriteBits(guildSettings.GetComment().size(), 11);
            data.WriteBit(guildGUID.bit(4));
            data.WriteBit(guildGUID.bit(1));
            data.WriteBit(guildGUID.bit(2));
            data.WriteBit(guildGUID.bit(6));
            data.WriteBit(guildGUID.bit(3));

            bufferData << uint32(guild->GetEmblemInfo().GetColor());
            bufferData << uint32(guild->GetEmblemInfo().GetBorderStyle()); // Guessed
            bufferData << uint32(guild->GetEmblemInfo().GetStyle());

            bufferData.WriteString(guildSettings.GetComment());

            bufferData << uint8(0); // Unk

            bufferData.WriteByteSeq(guildGUID.bit(5));

            bufferData << uint32(guildSettings.GetInterests());

            bufferData.WriteByteSeq(guildGUID.bit(6));
            bufferData.WriteByteSeq(guildGUID.bit(4));

            bufferData << uint32(guild->GetLevel());

            bufferData.WriteString(guild->GetName());

            bufferData << uint32(guild->GetAchievementMgr().GetAchievementPoints());

            bufferData.WriteByteSeq(guildGUID.bit(7));

            bufferData << uint8(sGuildFinderMgr->HasRequest(player->GetGUID().GetCounter(), guild->GetGUID())); // Request pending

            bufferData.WriteByteSeq(guildGUID.bit(2));
            bufferData.WriteByteSeq(guildGUID.bit(0));

            bufferData << uint32(guildSettings.GetAvailability());

            bufferData.WriteByteSeq(guildGUID.bit(1));

            bufferData << uint32(guild->GetEmblemInfo().GetBackgroundColor());
            bufferData << uint32(0); // Unk Int 2 (+ 128) // Always 0 or 1
            bufferData << uint32(guild->GetEmblemInfo().GetBorderColor());
            bufferData << uint32(guildSettings.GetClassRoles());

            bufferData.WriteByteSeq(guildGUID.bit(3));
            bufferData << uint32(guild->GetMembersCount());
        }

        data.FlushBits();
        data.append(bufferData);
    }
    else
        data.FlushBits();

    player->SendDirectMessage(&data);
}

void WorldSession::HandleGuildFinderDeclineRecruit(WorldPacket& recvPacket)
{
    ObjectGuid playerGuid;

    playerGuid.bit(1, recvPacket.ReadBit());
    playerGuid.bit(4, recvPacket.ReadBit());
    playerGuid.bit(5, recvPacket.ReadBit());
    playerGuid.bit(2, recvPacket.ReadBit());
    playerGuid.bit(6, recvPacket.ReadBit());
    playerGuid.bit(7, recvPacket.ReadBit());
    playerGuid.bit(0, recvPacket.ReadBit());
    playerGuid.bit(3, recvPacket.ReadBit());

    recvPacket.ReadByteSeq(playerGuid.bit(5));
    recvPacket.ReadByteSeq(playerGuid.bit(7));
    recvPacket.ReadByteSeq(playerGuid.bit(2));
    recvPacket.ReadByteSeq(playerGuid.bit(3));
    recvPacket.ReadByteSeq(playerGuid.bit(4));
    recvPacket.ReadByteSeq(playerGuid.bit(1));
    recvPacket.ReadByteSeq(playerGuid.bit(0));
    recvPacket.ReadByteSeq(playerGuid.bit(6));

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_DECLINE_RECRUIT %s Recruit: %u", GetPlayerInfo().c_str(), playerGuid.GetCounter());

    if (!playerGuid.IsPlayer())
        return;

    sGuildFinderMgr->RemoveMembershipRequest(playerGuid.GetCounter(), GetPlayer()->GetGuildId());
}

void WorldSession::HandleGuildFinderGetApplications(WorldPacket& /*recvPacket*/)
{
    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_GET_APPLICATIONS %s", GetPlayerInfo().c_str());

    MembershipRequestStore const &applicatedGuilds = sGuildFinderMgr->GetAllMembershipRequestsForPlayer(GetPlayer()->GetGUID().GetCounter());
    uint32 applicationsCount = applicatedGuilds.size();

    TC_LOG_DEBUG("guild", "SMSG_LF_GUILD_MEMBERSHIP_LIST_UPDATED %s Applications: %u", GetPlayerInfo().c_str(), applicationsCount);
    WorldPacket data(SMSG_LF_GUILD_MEMBERSHIP_LIST_UPDATED, 7 + 54 * applicationsCount);
    data.WriteBits(applicationsCount, 20);

    if (applicationsCount > 0)
    {
        ByteBuffer bufferData(54 * applicationsCount);
        for (MembershipRequestStore::const_iterator itr = applicatedGuilds.begin(); itr != applicatedGuilds.end(); ++itr)
        {
            Guild* guild = sGuildMgr->GetGuildById(itr->GetGuildId());
            LFGuildSettings guildSettings = sGuildFinderMgr->GetGuildSettings(itr->GetGuildId());
            MembershipRequest const &request = *itr;

            ObjectGuid guildGuid = ObjectGuid(guild->GetGUID());

            data.WriteBit(guildGuid.bit(1));
            data.WriteBit(guildGuid.bit(0));
            data.WriteBit(guildGuid.bit(5));
            data.WriteBits(request.GetComment().size(), 11);
            data.WriteBit(guildGuid.bit(3));
            data.WriteBit(guildGuid.bit(7));
            data.WriteBit(guildGuid.bit(4));
            data.WriteBit(guildGuid.bit(6));
            data.WriteBit(guildGuid.bit(2));
            data.WriteBits(guild->GetName().size(), 8);

            bufferData.WriteByteSeq(guildGuid.bit(2));
            bufferData.WriteString(request.GetComment());
            bufferData.WriteByteSeq(guildGuid.bit(5));
            bufferData.WriteString(guild->GetName());

            bufferData << uint32(guildSettings.GetAvailability());
            bufferData << uint32(request.GetExpiryTime() - time(NULL)); // Time left to application expiry (seconds)

            bufferData.WriteByteSeq(guildGuid.bit(0));
            bufferData.WriteByteSeq(guildGuid.bit(6));
            bufferData.WriteByteSeq(guildGuid.bit(3));
            bufferData.WriteByteSeq(guildGuid.bit(7));

            bufferData << uint32(guildSettings.GetClassRoles());

            bufferData.WriteByteSeq(guildGuid.bit(4));
            bufferData.WriteByteSeq(guildGuid.bit(1));

            bufferData << uint32(time(NULL) - request.GetSubmitTime()); // Time since application (seconds)
            bufferData << uint32(guildSettings.GetInterests());
        }

        data.FlushBits();
        data.append(bufferData);
    }
    data << uint32(10 - sGuildFinderMgr->CountRequestsFromPlayer(GetPlayer()->GetGUID().GetCounter())); // Applications count left

    GetPlayer()->SendDirectMessage(&data);
}

// Lists all recruits for a guild - Misses times
void WorldSession::HandleGuildFinderGetRecruits(WorldPacket& recvPacket)
{
    uint32 unkTime = 0;
    recvPacket >> unkTime;

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_GET_RECRUITS %s Time: %u", GetPlayerInfo().c_str(), unkTime);

    Player* player = GetPlayer();
    if (!player->GetGuildId())
        return;

    MembershipRequestStore const &recruitsList = sGuildFinderMgr->GetAllMembershipRequestsForGuild(player->GetGuildId());
    uint32 recruitCount = recruitsList.size();

    WorldPacket data(SMSG_LF_GUILD_RECRUIT_LIST_UPDATED, 7 + 26 * recruitCount + 53 * recruitCount);
    TC_LOG_DEBUG("guild", "SMSG_LF_GUILD_RECRUIT_LIST_UPDATED %s recruitCount: %u", GetPlayerInfo().c_str(), recruitCount);

    size_t bitPos = data.bitwpos();
    data.WriteBits(recruitCount, 20);

    if (recruitCount)
    {
        ByteBuffer dataBuffer(53 * recruitCount);

        for (MembershipRequestStore::const_iterator itr = recruitsList.begin(); itr != recruitsList.end(); ++itr)
        {
            MembershipRequest const &request = *itr;

            ObjectGuid playerGuid(HighGuid::Player, request.GetPlayerGUID());

            std::string playerName;
            uint8 playerClass;
            uint8 playerLevel;

            if (Player const * const player = ObjectAccessor::FindPlayer(playerGuid))
            {
                playerName = player->GetName();
                playerClass = player->getClass();
                playerLevel = player->getLevel();
            }
            else
            {
                PreparedStatement *stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_CHARACTER_NAME_DATA);
                stmt->setUInt32(0, request.GetPlayerGUID());

                PreparedQueryResult result = CharacterDatabase.Query(stmt);
                if (!result)
                    continue;

                Field const * fields = result->Fetch();

                playerName = fields[0].GetString();
                playerClass = fields[1].GetUInt8();
                playerLevel = fields[2].GetUInt8();
            }

            ++recruitCount;

            data.WriteBits(request.GetComment().size(), 11);
            data.WriteBit(playerGuid.bit(2));
            data.WriteBit(playerGuid.bit(4));
            data.WriteBit(playerGuid.bit(3));
            data.WriteBit(playerGuid.bit(7));
            data.WriteBit(playerGuid.bit(0));
            data.WriteBits(playerName.size(), 7);
            data.WriteBit(playerGuid.bit(5));
            data.WriteBit(playerGuid.bit(1));
            data.WriteBit(playerGuid.bit(6));

            dataBuffer.WriteByteSeq(playerGuid.bit(4));

            dataBuffer << int32(time(NULL) <= request.GetExpiryTime());

            dataBuffer.WriteByteSeq(playerGuid.bit(3));
            dataBuffer.WriteByteSeq(playerGuid.bit(0));
            dataBuffer.WriteByteSeq(playerGuid.bit(1));

            dataBuffer << int32(playerLevel);

            dataBuffer.WriteByteSeq(playerGuid.bit(6));
            dataBuffer.WriteByteSeq(playerGuid.bit(7));
            dataBuffer.WriteByteSeq(playerGuid.bit(2));

            dataBuffer << int32(time(NULL) - request.GetSubmitTime()); // Time in seconds since application submitted.
            dataBuffer << int32(request.GetAvailability());
            dataBuffer << int32(request.GetClassRoles());
            dataBuffer << int32(request.GetInterests());
            dataBuffer << int32(request.GetExpiryTime() - time(NULL)); // Time in seconds until application expires.

            dataBuffer.WriteString(playerName);
            dataBuffer.WriteString(request.GetComment());

            dataBuffer << int32(playerClass);

            dataBuffer.WriteByteSeq(playerGuid.bit(5));
        }

        dataBuffer.PutBits(bitPos, recruitCount, 20);

        data.FlushBits();
        data.append(dataBuffer);
    }

    data << uint32(time(NULL)); // Unk time

    player->SendDirectMessage(&data);
}

void WorldSession::HandleGuildFinderPostRequest(WorldPacket& /*recvPacket*/)
{
    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_POST_REQUEST %s", GetPlayerInfo().c_str());

    Player* player = GetPlayer();

    if (!player->GetGuildId()) // Player must be in guild
        return;

    bool isGuildMaster = true;
    if (Guild* guild = player->GetGuild())
        if (guild->GetLeaderGUID() != player->GetGUID())
            isGuildMaster = false;

    LFGuildSettings settings = sGuildFinderMgr->GetGuildSettings(player->GetGuildId());

    TC_LOG_DEBUG("guild", "SMSG_LF_GUILD_POST_UPDATED %s Listed: %u, Level: %u, Availability: %u, Roles: %u, Interests: %u, Comment: %s",
        GetPlayerInfo().c_str(), settings.IsListed(), settings.GetLevel(), settings.GetAvailability(), settings.GetClassRoles(),
        settings.GetInterests(), settings.GetComment().c_str());

    WorldPacket data(SMSG_LF_GUILD_POST_UPDATED, 35);
    data.WriteBit(isGuildMaster); // Guessed

    if (isGuildMaster)
    {
        data.WriteBits(settings.GetComment().size(), 11);
        data.WriteBit(settings.IsListed());
        data << uint32(settings.GetLevel());
        data.WriteString(settings.GetComment());
        data << uint32(0); // Unk Int32
        data << uint32(settings.GetAvailability());
        data << uint32(settings.GetClassRoles());
        data << uint32(settings.GetInterests());
    }
    else
        data.FlushBits();
    player->SendDirectMessage(&data);
}

void WorldSession::HandleGuildFinderRemoveRecruit(WorldPacket& recvPacket)
{
    ObjectGuid guildGuid;

    guildGuid.bit(0, recvPacket.ReadBit());
    guildGuid.bit(4, recvPacket.ReadBit());
    guildGuid.bit(3, recvPacket.ReadBit());
    guildGuid.bit(5, recvPacket.ReadBit());
    guildGuid.bit(7, recvPacket.ReadBit());
    guildGuid.bit(6, recvPacket.ReadBit());
    guildGuid.bit(2, recvPacket.ReadBit());
    guildGuid.bit(1, recvPacket.ReadBit());

    recvPacket.ReadByteSeq(guildGuid.bit(4));
    recvPacket.ReadByteSeq(guildGuid.bit(0));
    recvPacket.ReadByteSeq(guildGuid.bit(3));
    recvPacket.ReadByteSeq(guildGuid.bit(6));
    recvPacket.ReadByteSeq(guildGuid.bit(5));
    recvPacket.ReadByteSeq(guildGuid.bit(1));
    recvPacket.ReadByteSeq(guildGuid.bit(2));
    recvPacket.ReadByteSeq(guildGuid.bit(7));

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_REMOVE_RECRUIT %s Member: %u", GetPlayerInfo().c_str(), guildGuid.GetCounter());

    if (!guildGuid.IsGuild())
        return;

    sGuildFinderMgr->RemoveMembershipRequest(GetPlayer()->GetGUID().GetCounter(), guildGuid.GetCounter());
}

// Sent any time a guild master sets an option in the interface and when listing / unlisting his guild
void WorldSession::HandleGuildFinderSetGuildPost(WorldPacket& recvPacket)
{
    uint32 classRoles = 0;
    uint32 availability = 0;
    uint32 guildInterests =  0;
    uint32 level = 0;

    recvPacket >> level >> availability >> guildInterests >> classRoles;
    // Level sent is zero if untouched, force to any (from interface). Idk why
    if (!level)
        level = ANY_FINDER_LEVEL;

    uint16 length = recvPacket.ReadBits(11);
    bool listed = recvPacket.ReadBit();
    std::string comment = recvPacket.ReadString(length);

    TC_LOG_DEBUG("guild", "CMSG_LF_GUILD_SET_GUILD_POST %s Listed: %u, Level: %u, Availability: %u, Roles: %u, Interests: %u, Comment: %s",
        GetPlayerInfo().c_str(), listed, level, availability, classRoles, guildInterests, comment.c_str());

    if (!(classRoles & GUILDFINDER_ALL_ROLES) || classRoles > GUILDFINDER_ALL_ROLES)
        return;
    if (!(availability & AVAILABILITY_ALWAYS) || availability > AVAILABILITY_ALWAYS)
        return;
    if (!(guildInterests & ALL_INTERESTS) || guildInterests > ALL_INTERESTS)
        return;
    if (!(level & ALL_GUILDFINDER_LEVELS) || level > ALL_GUILDFINDER_LEVELS)
        return;

    Player* player = GetPlayer();

    if (!player->GetGuildId()) // Player must be in guild
        return;

    if (Guild* guild = player->GetGuild()) // Player must be guild master
        if (guild->GetLeaderGUID() != player->GetGUID())
            return;

    LFGuildSettings settings(listed, player->GetTeamId(), player->GetGuildId(), classRoles, availability, guildInterests, level, comment);
    sGuildFinderMgr->SetGuildSettings(player->GetGuildId(), settings);
}
