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

#include "LFGMgr.h"
#include "ObjectMgr.h"
#include "Group.h"
#include "Player.h"
#include "Opcodes.h"
#include "WorldPacket.h"
#include "WorldSession.h"

void BuildPlayerLockDungeonBlock(WorldPacket& data, lfg::LfgLockMap const& lock)
{
    data << uint32(lock.size());                           // Size of lock dungeons
    for (lfg::LfgLockMap::const_iterator it = lock.begin(); it != lock.end(); ++it)
    {
        data << uint32(it->first);                         // Dungeon entry (id + type)
        data << uint32(it->second & 0x00000000FFFFFFFF);   // Lock status
        data << uint32((it->second & 0xFFFF000000000000) >> 48); // Dungeon needed Item Level
        data << uint32((it->second & 0x0000FFFF00000000) >> 32); // Player Item Level
    }
}

void WorldSession::HandleLfgJoinOpcode(WorldPacket& recvData)
{
    if (!sLFGMgr->isOptionEnabled(lfg::LFG_OPTION_ENABLE_DUNGEON_FINDER | lfg::LFG_OPTION_ENABLE_RAID_FINDER) ||
        (GetPlayer()->GetGroup() && GetPlayer()->GetGroup()->GetLeaderGUID() != GetPlayer()->GetGUID() &&
        (GetPlayer()->GetGroup()->GetMembersCount() == MAXGROUPSIZE || !GetPlayer()->GetGroup()->isLFGGroup())))
    {
        recvData.rfinish();
        return;
    }

    uint8 numDungeons;
    uint32 roles, length;

    recvData >> roles;
    recvData >> length >> length >> length; // always 0
    length = recvData.ReadBits(9);
    numDungeons = recvData.ReadBits(24);

    if (!numDungeons)
    {
        TC_LOG_DEBUG("lfg", "CMSG_LFG_JOIN %s no dungeons selected", GetPlayerInfo().c_str());
        recvData.rfinish();
        return;
    }

    std::string comment = recvData.ReadString(length);

    lfg::LfgDungeonSet dungeons;
    for (int8 i = 0; i < numDungeons; ++i)
    {
        uint32 dungeon;
        recvData >> dungeon;
        dungeons.insert((dungeon & 0x00FFFFFF));        // remove the type from the dungeon entry
    }

    TC_LOG_DEBUG("lfg", "CMSG_LFG_JOIN %s roles: %u, Dungeons: %u, Comment: %s",
        GetPlayerInfo().c_str(), roles, uint8(dungeons.size()), comment.c_str());

    Player* player = GetPlayer();
    Group* grp = player->GetGroup();
    ObjectGuid guid = player->GetGUID();
    ObjectGuid gguid;
    lfg::LfgJoinResultData joinData;
    GuidSet players;
    bool isContinue = false;

    if (grp)
    {
        gguid = grp->GetGUID();
        isContinue = grp->isLFGGroup();
    }

    // Check player or group member restrictions
    if (player->InBattleground() || player->InArena() || player->InBattlegroundQueue())
        joinData.result = lfg::LFG_JOIN_USING_BG_SYSTEM;
    else if (player->HasAura(lfg::LFG_SPELL_DUNGEON_DESERTER))
        joinData.result = lfg::LFG_JOIN_DESERTER;
    else if (player->HasAura(lfg::LFG_SPELL_DUNGEON_COOLDOWN))
        joinData.result = lfg::LFG_JOIN_RANDOM_COOLDOWN;
    else if (dungeons.empty())
        joinData.result = lfg::LFG_JOIN_NOT_MEET_REQS;
    else if (grp)
    {
        if (grp->GetMembersCount() > MAXGROUPSIZE)
            joinData.result = lfg::LFG_JOIN_TOO_MUCH_MEMBERS;
        else
        {
            uint8 memberCount = 0;
            for (GroupReference* itr = grp->GetFirstMember(); itr != NULL && joinData.result == lfg::LFG_JOIN_OK; itr = itr->next())
            {
                if (Player* plrg = itr->GetSource())
                {
                    if (plrg->HasAura(lfg::LFG_SPELL_DUNGEON_DESERTER))
                        joinData.result = lfg::LFG_JOIN_PARTY_DESERTER;
                    else if (plrg->HasAura(lfg::LFG_SPELL_DUNGEON_COOLDOWN))
                        joinData.result = lfg::LFG_JOIN_PARTY_RANDOM_COOLDOWN;
                    else if (plrg->InBattleground() || plrg->InArena() || plrg->InBattlegroundQueue())
                        joinData.result = lfg::LFG_JOIN_USING_BG_SYSTEM;
                    ++memberCount;
                    players.insert(plrg->GetGUID());
                }
            }

            if (joinData.result == lfg::LFG_JOIN_OK && memberCount != grp->GetMembersCount())
                joinData.result = lfg::LFG_JOIN_DISCONNECTED;
        }
    }
    else
        players.insert(guid);

    // Can't join. Send result
    if (joinData.result != lfg::LFG_JOIN_OK)
    {
        TC_LOG_DEBUG("lfg", "LFGMgr::Join: [%" PRIu64 "] joining with %u members. result: %u", guid, grp ? grp->GetMembersCount() : 1, joinData.result);
        if (!dungeons.empty())                             // Only should show lockmap when have no dungeons available
            joinData.lockmap.clear();

        lfg::LfgUpdateData updateData = lfg::LfgUpdateData(lfg::LFG_UPDATETYPE_PLAYER_NOT_MEET_REQUIREMENTS);
        updateData.dungeons = dungeons;
        updateData.comment = comment;

        WorldSession* session = player->GetSession();

        WorldPacket join(SMSG_LFG_JOIN_RESULT);
        sLFGMgr->BuildLfgJoinResultPacket(player->GetGUID(), joinData, &join);
        session->SendPacket(&join);

        WorldPacket update(SMSG_LFG_UPDATE_STATUS);
        sLFGMgr->BuildLfgUpdateStatus(player->GetGUID(), updateData, &update);
        session->SendPacket(&update);
        return;
    }

    sLFGMgr->JoinLfg(guid, roles, gguid, dungeons, players, isContinue, comment);
}

void WorldSession::HandleLfgLeaveOpcode(WorldPacket& recvData)
{
    uint32 roles, time, unk, queueId;
    recvData >> roles >> time >> unk >> queueId;

    ObjectGuid receivedGuid;
    receivedGuid.bit(4, recvData.ReadBit());
    receivedGuid.bit(5, recvData.ReadBit());
    receivedGuid.bit(0, recvData.ReadBit());
    receivedGuid.bit(6, recvData.ReadBit());
    receivedGuid.bit(2, recvData.ReadBit());
    receivedGuid.bit(7, recvData.ReadBit());
    receivedGuid.bit(1, recvData.ReadBit());
    receivedGuid.bit(3, recvData.ReadBit());

    recvData.ReadByteSeq(receivedGuid.bit(7));
    recvData.ReadByteSeq(receivedGuid.bit(4));
    recvData.ReadByteSeq(receivedGuid.bit(3));
    recvData.ReadByteSeq(receivedGuid.bit(2));
    recvData.ReadByteSeq(receivedGuid.bit(6));
    recvData.ReadByteSeq(receivedGuid.bit(0));
    recvData.ReadByteSeq(receivedGuid.bit(1));
    recvData.ReadByteSeq(receivedGuid.bit(5));
    ObjectGuid guid = receivedGuid;

    if (!guid)
    {
        if (Group* group = GetPlayer()->GetGroup())
        {
            TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE %s with guid: 0, Roles: %u, Time: %u, Queue Id: %u. Player in group, using group guid",
                GetPlayerInfo().c_str(), roles, time, queueId);
            sLFGMgr->LeaveLfg(group->GetGUID());
        }
        else
        {
            TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE %s with guid: 0, Roles: %u, Time: %u, Queue Id: %u. Player in group, using group guid",
                GetPlayerInfo().c_str(), roles, time, queueId);
            sLFGMgr->LeaveLfg(GetPlayer()->GetGUID());
        }
        return;
    }

    if (guid.IsPlayer())
    {
        if (guid == GetPlayer()->GetGUID())
        {
            TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE %s as player, Roles: %u, Time: %u, Queue Id: %u.",
                GetPlayerInfo().c_str(), roles, time, queueId);
            sLFGMgr->LeaveLfg(guid);
        }
        else
        {
            TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE %s as player with wrong Guid: %u, Roles: %u, Time: %u, Queue Id: %u.",
                GetPlayerInfo().c_str(), guid.GetCounter(), roles, time, queueId);
        }

        return;
    }

    // guid = Group Guid
    Group* group = GetPlayer()->GetGroup();
    if (!group)
    {
        TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE %s as group, Roles: %u, Time: %u, Queue Id: %u. Player Not in a group!... ignoring",
            GetPlayerInfo().c_str(), roles, time, queueId);
        return;
    }

    ObjectGuid gguid = group->GetGUID();

    if (gguid != guid)
    {
        TC_LOG_ERROR("lfg", "CMSG_LFG_LEAVE from %s group GUID missmatch (player: %u, received %u)... ignoring",
            GetPlayerInfo().c_str(), gguid.GetCounter(), guid.GetCounter());
        return;
    }

    ObjectGuid leader = group->GetLeaderGUID();
    if (leader != GetPlayer()->GetGUID())
    {
        TC_LOG_DEBUG("lfg", "CMSG_LFG_LEAVE from %s but is not leader of group (%u)... ignoring",
            GetPlayerInfo().c_str(), leader.GetCounter());
        return;
    }

    sLFGMgr->LeaveLfg(guid);
}

void WorldSession::HandleLfgProposalResultOpcode(WorldPacket& recvData)
{
    uint32 lfgGroupID, time, roles, unk1;
    bool accept;                                           // Accept to join?
    recvData >> lfgGroupID >> time >> roles >> unk1;

    ObjectGuid playerGuid;
    playerGuid.bit(4, recvData.ReadBit());
    playerGuid.bit(5, recvData.ReadBit());
    playerGuid.bit(0, recvData.ReadBit());
    playerGuid.bit(6, recvData.ReadBit());
    playerGuid.bit(2, recvData.ReadBit());
    playerGuid.bit(7, recvData.ReadBit());
    playerGuid.bit(1, recvData.ReadBit());
    playerGuid.bit(3, recvData.ReadBit());

    recvData.ReadByteSeq(playerGuid.bit(7));
    recvData.ReadByteSeq(playerGuid.bit(4));
    recvData.ReadByteSeq(playerGuid.bit(3));
    recvData.ReadByteSeq(playerGuid.bit(2));
    recvData.ReadByteSeq(playerGuid.bit(6));
    recvData.ReadByteSeq(playerGuid.bit(0));
    recvData.ReadByteSeq(playerGuid.bit(1));
    recvData.ReadByteSeq(playerGuid.bit(5));

    ObjectGuid instanceGuid;
    instanceGuid.bit(7, recvData.ReadBit());
    accept = recvData.ReadBit();
    instanceGuid.bit(1, recvData.ReadBit());
    instanceGuid.bit(3, recvData.ReadBit());
    instanceGuid.bit(0, recvData.ReadBit());
    instanceGuid.bit(5, recvData.ReadBit());
    instanceGuid.bit(4, recvData.ReadBit());
    instanceGuid.bit(6, recvData.ReadBit());
    instanceGuid.bit(2, recvData.ReadBit());

    recvData.ReadByteSeq(instanceGuid.bit(7));
    recvData.ReadByteSeq(instanceGuid.bit(1));
    recvData.ReadByteSeq(instanceGuid.bit(5));
    recvData.ReadByteSeq(instanceGuid.bit(6));
    recvData.ReadByteSeq(instanceGuid.bit(3));
    recvData.ReadByteSeq(instanceGuid.bit(4));
    recvData.ReadByteSeq(instanceGuid.bit(0));
    recvData.ReadByteSeq(instanceGuid.bit(2));

    TC_LOG_DEBUG("lfg", "CMSG_LFG_PROPOSAL_RESULT %s proposal: %u accept: %u, player: %" PRIu64
        " Instance: %" PRIu64, GetPlayerInfo().c_str(), lfgGroupID, accept ? 1 : 0,
        uint64(playerGuid), uint64(instanceGuid));
    sLFGMgr->UpdateProposal(lfgGroupID, GetPlayer()->GetGUID(), accept);
}

void WorldSession::HandleLfgSetRolesOpcode(WorldPacket& recvData)
{
    uint32 roles;
    recvData >> roles;                                     // Player Group Roles
    ObjectGuid guid = GetPlayer()->GetGUID();
    Group* group = GetPlayer()->GetGroup();
    if (!group)
    {
        TC_LOG_DEBUG("lfg", "CMSG_LFG_SET_ROLES %s Not in group",
            GetPlayerInfo().c_str());
        return;
    }
    ObjectGuid gguid = group->GetGUID();
    TC_LOG_DEBUG("lfg", "CMSG_LFG_SET_ROLES: Group %u, Player %s, Roles: %u",
        gguid.GetCounter(), GetPlayerInfo().c_str(), roles);
    sLFGMgr->UpdateRoleCheck(gguid, guid, roles);
}

void WorldSession::HandleLfgSetCommentOpcode(WorldPacket&  recvData)
{
    uint32 length = recvData.ReadBits(9);
    std::string comment = recvData.ReadString(length);

    TC_LOG_DEBUG("lfg", "CMSG_LFG_SET_COMMENT %s comment: %s",
        GetPlayerInfo().c_str(), comment.c_str());

    sLFGMgr->SetComment(GetPlayer()->GetGUID(), comment);
}

void WorldSession::HandleLfgSetBootVoteOpcode(WorldPacket& recvData)
{
    bool agree = recvData.ReadBit();

    ObjectGuid guid = GetPlayer()->GetGUID();
    TC_LOG_DEBUG("lfg", "CMSG_LFG_SET_BOOT_VOTE %s agree: %u",
        GetPlayerInfo().c_str(), agree ? 1 : 0);
    sLFGMgr->UpdateBoot(guid, agree);
}

void WorldSession::HandleLfgTeleportOpcode(WorldPacket& recvData)
{
    bool out;
    recvData >> out;

    TC_LOG_DEBUG("lfg", "CMSG_LFG_TELEPORT %s out: %u",
        GetPlayerInfo().c_str(), out ? 1 : 0);
    sLFGMgr->TeleportPlayer(GetPlayer(), out, true);
}

void WorldSession::HandleLfrJoinOpcode(WorldPacket& recvData)
{
    uint32 entry;                                          // Raid id to search
    recvData >> entry;
    TC_LOG_DEBUG("lfg", "CMSG_LFG_LFR_JOIN %s dungeon entry: %u",
        GetPlayerInfo().c_str(), entry);
    //SendLfrUpdateListOpcode(entry);
}

void WorldSession::HandleLfrLeaveOpcode(WorldPacket& recvData)
{
    uint32 dungeonId;                                      // Raid id queue to leave
    recvData >> dungeonId;
    TC_LOG_DEBUG("lfg", "CMSG_LFG_LFR_LEAVE %s dungeonId: %u",
        GetPlayerInfo().c_str(), dungeonId);
    //sLFGMgr->LeaveLfr(GetPlayer(), dungeonId);
}

void WorldSession::HandleLfgGetStatus(WorldPacket& /*recvData*/)
{
    TC_LOG_DEBUG("lfg", "CMSG_LFG_GET_STATUS %s", GetPlayerInfo().c_str());
    sLFGMgr->HandleLfgStatus(GetPlayer()->GetGUID());
}

void WorldSession::HandleLfgGetPlayerInfo(WorldPacket& recvData)
{
    bool party;
    recvData >> party;
    TC_LOG_DEBUG("lfg", "CMSG_DUNGEON_FINDER_GET_SYSTEM_INFO %s - Party: %u", GetPlayerInfo().c_str(), party);

    if (!party)
        SendPlayerInfo();
    else if (GetPlayer()->GetGroup())
        SendPartyInfo();
}

void WorldSession::SendPlayerInfo()
{
    // Get Random dungeons that can be done at a certain level and expansion
    ObjectGuid guid = GetPlayer()->GetGUID();
    uint8 level = GetPlayer()->getLevel();
    lfg::LfgDungeonSet const& randomDungeons =
        sLFGMgr->GetRandomAndSeasonalDungeons(level, GetPlayer()->GetSession()->Expansion());

    // Get player locked Dungeons
    lfg::LfgLockMap const& lock = sLFGMgr->GetLockedDungeons(guid);
    uint32 rsize = uint32(randomDungeons.size());
    uint32 lsize = uint32(lock.size());

    TC_LOG_DEBUG("lfg", "SMSG_LFG_PLAYER_INFO %s", GetPlayerInfo().c_str());
    WorldPacket data(SMSG_LFG_PLAYER_INFO, 1 + rsize * (4 + 1 + 4 + 4 + 4 + 4 + 1 + 4 + 4 + 4) + 4 + lsize * (1 + 4 + 4 + 4 + 4 + 1 + 4 + 4 + 4));

    data << uint8(randomDungeons.size());                  // Random Dungeon count
    for (lfg::LfgDungeonSet::const_iterator it = randomDungeons.begin(); it != randomDungeons.end(); ++it)
    {
        data << uint32(*it);                               // Dungeon Entry (id + type)
        lfg::LfgReward const* reward = sLFGMgr->GetRandomDungeonReward(*it, level);
        Quest const* quest = NULL;
        bool done = false;
        if (reward)
        {
            quest = sObjectMgr->GetQuestTemplate(reward->firstQuest);
            if (quest)
            {
                done = !GetPlayer()->CanRewardQuest(quest, false);
                if (done)
                    quest = sObjectMgr->GetQuestTemplate(reward->otherQuest);
            }
        }

        if (quest)
        {
            data << uint8(done);
            for (uint8 i = 0; i < 13; ++i)
                data << uint32(0);
            data << uint8(0);
            for (uint8 i = 0; i < 3; ++i)
                data << uint32(0);

            data << uint32(quest->GetRewOrReqMoney());
            data << uint32(quest->XPValue(GetPlayer()));
            data << uint8(quest->GetRewItemsCount() + quest->GetRewCurrencyCount());
            if (quest->GetRewItemsCount())
            {
                for (uint8 i = 0; i < QUEST_REWARDS_COUNT; ++i)
                    if (uint32 itemId = quest->RewardItemId[i])
                    {
                        ItemTemplate const* item = sObjectMgr->GetItemTemplate(itemId);
                        data << uint32(itemId);
                        data << uint32(item ? item->DisplayInfoID : 0);
                        data << uint32(quest->RewardItemIdCount[i]);
                        data << uint8(0); // Item
                    }
            }

            if (quest->GetRewCurrencyCount())
            {
                for (uint8 i = 0; i < QUEST_REWARD_CURRENCY_COUNT; ++i)
                    if (uint32 currId = quest->RewardCurrencyId[i])
                    {
                        data << uint32(currId);
                        data << uint32(0);
                        data << uint32(quest->RewardCurrencyCount[i] * 100);
                        data << uint8(1);
                    }
            }
        }
        else
        {
            for (uint8 i = 0; i < 3; ++i)
                data << uint8(0);
            for (uint8 i = 0; i < 18; ++i)
                data << uint32(0);
        }
    }
    BuildPlayerLockDungeonBlock(data, lock);
    SendPacket(&data);
}

void WorldSession::SendPartyInfo()
{
    ObjectGuid guid = GetPlayer()->GetGUID();
    Group* group = GetPlayer()->GetGroup();
    if (!group)
        return;

    // Get the locked dungeons of the other party members
    lfg::LfgLockPartyMap lockMap;
    for (GroupReference* itr = group->GetFirstMember(); itr != NULL; itr = itr->next())
    {
        Player* plrg = itr->GetSource();
        if (!plrg)
            continue;

        ObjectGuid pguid = plrg->GetGUID();
        if (pguid == guid)
            continue;

        lockMap[pguid] = sLFGMgr->GetLockedDungeons(pguid);
    }

    uint32 size = 0;
    for (lfg::LfgLockPartyMap::const_iterator it = lockMap.begin(); it != lockMap.end(); ++it)
        size += 8 + 4 + uint32(it->second.size()) * (4 + 4 + 4 + 4);

    TC_LOG_DEBUG("lfg", "SMSG_LFG_PARTY_INFO %s", GetPlayerInfo().c_str());
    WorldPacket data(SMSG_LFG_PARTY_INFO, 1 + size);
    data << uint8(lockMap.size());
    for (lfg::LfgLockPartyMap::const_iterator it = lockMap.begin(); it != lockMap.end(); ++it)
    {
        data << uint64(it->first);                         // Player guid
        BuildPlayerLockDungeonBlock(data, it->second);
    }
    SendPacket(&data);
}

void WorldSession::SendLfgPlayerReward(lfg::LfgPlayerRewardData const& rewardData)
{
    if (!rewardData.rdungeonEntry || !rewardData.sdungeonEntry || !rewardData.quest)
        return;

    TC_LOG_DEBUG("lfg", "SMSG_LFG_PLAYER_REWARD %s rdungeonEntry: %u, sdungeonEntry: %u, done: %u",
        GetPlayerInfo().c_str(), rewardData.rdungeonEntry, rewardData.sdungeonEntry, rewardData.done);

    uint8 itemNum = rewardData.quest->GetRewItemsCount() + rewardData.quest->GetRewCurrencyCount();

    WorldPacket data(SMSG_LFG_PLAYER_REWARD, 4 + 4 + 4 + 4 + 1 + itemNum * (4 + 4 + 4 + 1));
    data << uint32(rewardData.rdungeonEntry);              // Random Dungeon Finished
    data << uint32(rewardData.sdungeonEntry);              // Dungeon Finished
    data << uint32(rewardData.quest->GetRewOrReqMoney());
    data << uint32(rewardData.quest->XPValue(GetPlayer()));
    data << uint8(itemNum);
    if (rewardData.quest->GetRewItemsCount())
    {
        for (uint8 i = 0; i < QUEST_REWARDS_COUNT; ++i)
            if (uint32 itemId = rewardData.quest->RewardItemId[i])
            {
                ItemTemplate const* item = sObjectMgr->GetItemTemplate(itemId);
                data << uint32(itemId);
                data << uint32(item ? item->DisplayInfoID : 0);
                data << uint32(rewardData.quest->RewardItemIdCount[i]);
                data << uint8(0); // Item
            }
    }

    if (rewardData.quest->GetRewCurrencyCount())
    {
        for (uint8 i = 0; i < QUEST_REWARD_CURRENCY_COUNT; ++i)
            if (uint32 currId = rewardData.quest->RewardCurrencyId[i])
            {
                data << uint32(currId);
                data << uint32(0);
                data << uint32(rewardData.quest->RewardCurrencyCount[i] * 100);
                data << uint8(1);
            }
    }

    SendPacket(&data);
}

void WorldSession::SendLfgLfrList(bool update)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_LFR_LIST %s update: %u",
        GetPlayerInfo().c_str(), update ? 1 : 0);
    WorldPacket data(SMSG_LFG_UPDATE_SEARCH, 1);
    data << uint8(update);                                 // In Lfg Queue?
    SendPacket(&data);
}

void WorldSession::SendLfgDisabled()
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_DISABLED %s", GetPlayerInfo().c_str());
    WorldPacket data(SMSG_LFG_DISABLED, 0);
    SendPacket(&data);
}

void WorldSession::SendLfgOfferContinue(uint32 dungeonEntry)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_OFFER_CONTINUE %s dungeon entry: %u",
        GetPlayerInfo().c_str(), dungeonEntry);
    WorldPacket data(SMSG_LFG_OFFER_CONTINUE, 4);
    data << uint32(dungeonEntry);
    SendPacket(&data);
}

void WorldSession::SendLfgTeleportError(uint8 err)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_TELEPORT_DENIED %s reason: %u",
        GetPlayerInfo().c_str(), err);
    WorldPacket data(SMSG_LFG_TELEPORT_DENIED, 4);
    data << uint32(err);                                   // Error
    SendPacket(&data);
}

/*
void WorldSession::SendLfrUpdateListOpcode(uint32 dungeonEntry)
{
    TC_LOG_DEBUG("network", "SMSG_LFG_UPDATE_LIST %s dungeon entry: %u",
        GetPlayerInfo().c_str(), dungeonEntry);
    WorldPacket data(SMSG_LFG_UPDATE_LIST);
    SendPacket(&data);
}
*/
