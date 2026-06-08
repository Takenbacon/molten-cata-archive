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

#include "LFGCoreMgr.h"
#include "LFGQueue.h"
#include "Log.h"
#include "Object.h"
#include "LFGPlayerData.h"
#include "WorldPacket.h"

//FIXME
#include "LFGMgr.h"

namespace lfg
{

LFGCoreMgr::LFGCoreMgr(): LFGBaseMgr("core"),
    m_QueueTimer(0), m_lfgProposalId(1), m_options_max_diff(LFG_MAX_ILEVEL_DIFF)
{
}

LFGCoreMgr::~LFGCoreMgr()
{
}

void LFGCoreMgr::Update(uint32 diff)
{
    if (!isOptionEnabled(LFG_OPTION_ENABLE_DUNGEON_FINDER | LFG_OPTION_ENABLE_RAID_FINDER))
        return;

    time_t currTime = time(NULL);

    // Remove obsolete role checks
    for (LfgRoleCheckContainer::iterator it = RoleChecksStore.begin(); it != RoleChecksStore.end();)
    {
        LfgRoleCheckContainer::iterator itRoleCheck = it++;
        LfgRoleCheck& roleCheck = itRoleCheck->second;
        if (currTime < roleCheck.cancelTime)
            continue;
        roleCheck.state = LFG_ROLECHECK_MISSING_ROLE;

        for (LfgRolesMap::const_iterator itRoles = roleCheck.roles.begin(); itRoles != roleCheck.roles.end(); ++itRoles)
        {
            ObjectGuid guid = itRoles->first;
            RestoreState(guid, "Remove Obsolete RoleCheck");
            SendLfgRoleCheckUpdate(guid, roleCheck);
        }

        RestoreState(itRoleCheck->first, "Remove Obsolete RoleCheck");
        RoleChecksStore.erase(itRoleCheck);
    }

    // Remove obsolete proposals
    for (LfgProposalContainer::iterator it = ProposalsStore.begin(); it != ProposalsStore.end();)
    {
        LfgProposalContainer::iterator itRemove = it++;
        if (itRemove->second.cancelTime < currTime)
            RemoveProposal(itRemove, true);
    }

    // Remove obsolete kicks
    for (LfgPlayerBootContainer::iterator it = BootsStore.begin(); it != BootsStore.end();)
    {
        LfgPlayerBootContainer::iterator itBoot = it++;
        LfgPlayerBoot& boot = itBoot->second;
        if (boot.cancelTime < currTime)
        {
            boot.inProgress = false;

            for (LfgAnswerContainer::iterator itVotes = boot.votes.begin(); itVotes != boot.votes.end(); ++itVotes)
                if (itVotes->second == LFG_ANSWER_PENDING)
                    itVotes->second = LFG_ANSWER_DENY;

            for (LfgAnswerContainer::iterator itVotes = boot.votes.begin(); itVotes != boot.votes.end(); ++itVotes)
            {
                if (itVotes->first != boot.victim)
                    SendLfgBootProposalUpdate(itVotes->first, boot);
                SetState(itVotes->first, LFG_STATE_DUNGEON);
            }
            SetState(itBoot->first, LFG_STATE_DUNGEON);
            BootsStore.erase(itBoot);
        }
    }

    uint32 lastProposalId = m_lfgProposalId;
    // Check if a proposal can be formed with the new groups being added
    for (LfgQueueContainer::iterator it = QueuesStore.begin(); it != QueuesStore.end(); ++it)
        if (uint8 newProposals = it->second.FindGroups())
            TC_LOG_DEBUG("lfg", "LFGCoreMgr::Update: Found %u new groups in queue %u", newProposals, it->first);

    if (lastProposalId != m_lfgProposalId)
    {
        // FIXME lastProposalId ? lastProposalId +1 ?
        for (LfgProposalContainer::const_iterator itProposal = ProposalsStore.find(m_lfgProposalId); itProposal != ProposalsStore.end(); ++itProposal)
        {
            uint32 proposalId = itProposal->first;
            LfgProposal& proposal = ProposalsStore[proposalId];

            ObjectGuid guid = ObjectGuid::Empty;
            for (LfgProposalPlayerContainer::const_iterator itPlayers = proposal.players.begin(); itPlayers != proposal.players.end(); ++itPlayers)
            {
                guid = itPlayers->first;
                SetState(guid, LFG_STATE_PROPOSAL);
                if (ObjectGuid gguid = GetGroup(guid))
                    SetState(gguid, LFG_STATE_PROPOSAL);

                LfgUpdateData updateData = LfgUpdateData(LFG_UPDATETYPE_LEAVE_QUEUE_TENTATIVE);
                updateData.joinTime = GetJoinTime(guid);
                updateData.queueId = GetQueueId(guid);
                updateData.dungeons = GetSelectedDungeons(guid);
                updateData.comment = GetComment(guid);
                proposal.joinTime = updateData.joinTime;
                proposal.queueId = updateData.queueId;

                SendLfgUpdateStatus(guid, updateData);
                SendLfgUpdateProposal(guid, proposal);
            }

            if (proposal.state == LFG_PROPOSAL_SUCCESS)
                UpdateProposal(proposalId, guid, true);
        }
    }

    // Update all players status queue info
    if (m_QueueTimer > LFG_QUEUEUPDATE_INTERVAL)
    {
        m_QueueTimer = 0;
        time_t currTime = time(NULL);
        for (LfgQueueContainer::iterator it = QueuesStore.begin(); it != QueuesStore.end(); ++it)
            it->second.UpdateQueueTimers(currTime);
    }
    else
        m_QueueTimer += diff;
}

void LFGCoreMgr::JoinLfg(ObjectGuid guid, uint8 roles, ObjectGuid gguid, LfgDungeonSet& dungeons, GuidSet const& players, bool isContinue, std::string const& comment)
{
    if (isContinue)
        isContinue = GetState(gguid) != LFG_STATE_FINISHED_DUNGEON;

    uint32 rDungeonId = 0;
    LfgJoinResultData joinData;

    // Do not allow to change dungeon in the middle of a current dungeon
    if (isContinue)
    {
        dungeons.clear();
        dungeons.insert(GetDungeon(gguid));
    }

    // Already in queue?
    LfgState state = GetState(gguid);
    if (state == LFG_STATE_QUEUED)
    {
        LFGQueue& queue = GetQueue(gguid);
        queue.RemoveFromQueue(gguid);
    }

    // Check if all dungeons are valid
    bool isRaid = false;
    bool isDungeon = false;
    for (LfgDungeonSet::const_iterator it = dungeons.begin(); it != dungeons.end() && joinData.result == LFG_JOIN_OK; ++it)
    {
        LfgType type = GetDungeonType(*it);
        switch (type)
        {
            case LFG_TYPE_RANDOM:
                if (dungeons.size() > 1)               // Only allow 1 random dungeon
                    joinData.result = LFG_JOIN_DUNGEON_INVALID;
                else
                    rDungeonId = (*dungeons.begin());
                // No break on purpose (Random can only be dungeon or heroic dungeon)
            case LFG_TYPE_DUNGEON:
                if (isRaid)
                    joinData.result = LFG_JOIN_MIXED_RAID_DUNGEON;
                isDungeon = true;
                break;
            case LFG_TYPE_RAID:
                if (isDungeon)
                    joinData.result = LFG_JOIN_MIXED_RAID_DUNGEON;
                isRaid = true;
                break;
            default:
                TC_LOG_ERROR("lfg", "Wrong dungeon type %u for dungeon %u", type, *it);
                joinData.result = LFG_JOIN_DUNGEON_INVALID;
                break;
        }
    }

    if (joinData.result == LFG_JOIN_OK)
    {
        if (isRaid)
        {
            TC_LOG_DEBUG("lfg", "LFGMgr::Join: [%" PRIu64 "] trying to join raid browser and it's disabled.", guid);
            joinData.result = LFG_JOIN_NOT_MEET_REQS;
        }
        else
        {
            // Expand random dungeons and check restrictions
            if (rDungeonId)
                dungeons = GetDungeonsByRandom(rDungeonId);

            // if we have lockmap then there are no compatible dungeons
            GetCompatibleDungeons(dungeons, players, joinData.lockmap);
            if (dungeons.empty())
                joinData.result = LFG_JOIN_NOT_MEET_REQS;
        }
    }

    if (joinData.result == LFG_JOIN_OK)
    {
        SetComment(guid, comment);

        if (gguid) // Begin rolecheck
        {
            // Create new rolecheck
            LfgRoleCheck& roleCheck = RoleChecksStore[gguid];
            roleCheck.cancelTime = time_t(time(NULL)) + LFG_TIME_ROLECHECK;
            roleCheck.state = LFG_ROLECHECK_INITIALITING;
            roleCheck.leader = guid;
            roleCheck.dungeons = dungeons;
            roleCheck.rDungeonId = rDungeonId;

            if (rDungeonId)
            {
                dungeons.clear();
                dungeons.insert(rDungeonId);
            }

            SetState(gguid, LFG_STATE_ROLECHECK);
            for (GuidSet::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            {
                SetState(*itr, LFG_STATE_ROLECHECK);
                if (!isContinue)
                    SetSelectedDungeons(*itr, dungeons);
                roleCheck.roles[*itr] = 0;
            }

            // Update leader role
            UpdateRoleCheck(gguid, guid, roles);
        }
        else // Add player to queue
        {
            LfgILvl IL;
            IL.Level = GetAvgILvl(guid);
            IL.maxLevel = IL.Level;
            IL.minLevel = IL.Level;
            SetILvl(guid, IL);

            LfgRolesMap rolesMap;
            rolesMap[guid] = roles;

            LFGQueue& queue = GetQueue(guid);
            joinData.joinTime = time(NULL);
            joinData.queueId = queue.AddQueueData(guid, joinData.joinTime, dungeons, rolesMap);

            if (!isContinue)
            {
                if (rDungeonId)
                {
                    dungeons.clear();
                    dungeons.insert(rDungeonId);
                }
                SetSelectedDungeons(guid, dungeons);
            }

            SetState(guid, LFG_STATE_QUEUED);
            SetRoles(guid, roles);
            SetJoinTime(guid, joinData.joinTime);
            SetQueueId(guid, joinData.queueId);
        }
    }
    else if (!dungeons.empty()) // Only should show lockmap when have no dungeons available
        joinData.lockmap.clear();

    if (joinData.result == LFG_JOIN_OK)
    {
        LfgUpdateData updateData = LfgUpdateData(LFG_UPDATETYPE_JOIN_QUEUE_TENTATIVE);
        updateData.dungeons = dungeons;
        updateData.comment = comment;
        updateData.joinTime = joinData.joinTime;
        updateData.queueId = joinData.queueId;

        SendLfgUpdateStatus(guid, updateData);
        updateData.SetUpdateData(LFG_UPDATETYPE_ADDED_TO_QUEUE, true, true, true, false);
        SendLfgUpdateStatus(guid, updateData);
        SendLfgJoinResult(guid, joinData);
        SendLfgUpdateStatus(guid, updateData);
    }
    else
    {
        LfgUpdateData updateData = LfgUpdateData(LFG_UPDATETYPE_PLAYER_NOT_MEET_REQUIREMENTS);
        updateData.dungeons = dungeons;
        updateData.comment = comment;

        SendLfgJoinResult(guid, joinData);
        SendLfgUpdateStatus(guid, updateData);
    }
}

void LFGCoreMgr::LeaveLfg(ObjectGuid guid)
{
    TC_LOG_DEBUG("lfg", "LFGCoreMgr::LeaveLfg: [%" PRIu64 "]", guid);

    ObjectGuid gguid = guid.IsGroup() ? guid : GetGroup(guid);
    LfgState state = GetState(guid);
    switch (state)
    {
        case LFG_STATE_QUEUED:
        {
            bool group = false;
            ObjectGuid temp = guid;
            GuidSet players;

            if (gguid)
            {
                players = GetPlayers(gguid);
                temp = gguid;
                group = true;
            }
            else
                players.insert(guid);

            LfgUpdateData updateData(LFG_UPDATETYPE_LEAVE_QUEUE_TENTATIVE);

            LFGQueue& queue = GetQueue(temp);
            queue.RemoveFromQueue(temp);
            updateData.joinTime = GetJoinTime(temp);
            updateData.queueId = GetQueueId(temp);
            updateData.dungeons = GetSelectedDungeons(temp);

            SetState(temp, LFG_STATE_NONE);
            for (GuidSet::const_iterator it = players.begin(); it != players.end(); ++it)
            {
                ObjectGuid pguid = *it;
                SetState(pguid, LFG_STATE_NONE);

                updateData.comment = GetComment(pguid);
                updateData.SetUpdateData(LFG_UPDATETYPE_LEAVE_QUEUE_TENTATIVE, false, true, true, group);
                SendLfgUpdateStatus(pguid, updateData);
                updateData.SetUpdateData(LFG_UPDATETYPE_REMOVED_FROM_QUEUE, false, false, false, group);
                SendLfgUpdateStatus(pguid, updateData);
            }
            break;
        }
        case LFG_STATE_ROLECHECK:
            if (gguid)
                UpdateRoleCheck(gguid);                    // No player to update role = LFG_ROLECHECK_ABORTED
            break;
        case LFG_STATE_PROPOSAL:
        {
            // Remove from Proposals
            LfgProposalContainer::iterator it = ProposalsStore.begin();
            ObjectGuid pguid = gguid == guid ? GetLeader(gguid) : guid;
            while (it != ProposalsStore.end())
            {
                LfgProposalPlayerContainer::iterator itPlayer = it->second.players.find(pguid);
                if (itPlayer != it->second.players.end())
                {
                    // Mark the player/leader of group who left as didn't accept the proposal
                    itPlayer->second.accept = LFG_ANSWER_DENY;
                    break;
                }
                ++it;
            }

            // Remove from queue - if proposal is found, RemoveProposal will call RemoveFromQueue
            if (it != ProposalsStore.end())
                RemoveProposal(it, false);
            break;
        }
        case LFG_STATE_NONE:
        case LFG_STATE_RAIDBROWSER:
            break;
        case LFG_STATE_DUNGEON:
        case LFG_STATE_FINISHED_DUNGEON:
        case LFG_STATE_BOOT:
            if (guid != gguid) // Player
                SetState(guid, LFG_STATE_NONE);
            break;
    }
}

void LFGCoreMgr::UpdateRoleCheck(ObjectGuid gguid, ObjectGuid guid /* = ObjectGuid::Empty */, uint8 roles /* = PLAYER_ROLE_NONE */)
{
    if (!gguid)
        return;

    LfgRolesMap check_roles;
    LfgRoleCheckContainer::iterator itRoleCheck = RoleChecksStore.find(gguid);
    if (itRoleCheck == RoleChecksStore.end())
        return;

    LfgRoleCheck& roleCheck = itRoleCheck->second;
    bool sendRoleChosen = roleCheck.state != LFG_ROLECHECK_DEFAULT && guid;

    if (!guid)
        roleCheck.state = LFG_ROLECHECK_ABORTED;
    else if (roles < PLAYER_ROLE_TANK)                            // Player selected no role.
        roleCheck.state = LFG_ROLECHECK_NO_ROLE;
    else
    {
        roleCheck.roles[guid] = roles;

        // Check if all players have selected a role
        LfgRolesMap::const_iterator itRoles = roleCheck.roles.begin();
        while (itRoles != roleCheck.roles.end() && itRoles->second != PLAYER_ROLE_NONE)
            ++itRoles;

        if (itRoles == roleCheck.roles.end())
        {
            // use temporal var to check roles, CheckGroupRoles modifies the roles
            check_roles = roleCheck.roles;
            roleCheck.state = CheckGroupRoles(check_roles) ? LFG_ROLECHECK_FINISHED : LFG_ROLECHECK_WRONG_ROLES;
        }
    }

    LfgDungeonSet dungeons;
    if (roleCheck.rDungeonId)
        dungeons.insert(roleCheck.rDungeonId);
    else
        dungeons = roleCheck.dungeons;

    LfgUpdateData updateData = LfgUpdateData(LFG_UPDATETYPE_JOIN_QUEUE_TENTATIVE);
    updateData.dungeons = dungeons;

    LfgJoinResultData joinData = LfgJoinResultData(LFG_JOIN_FAILED, roleCheck.state);
    if (roleCheck.state == LFG_ROLECHECK_FINISHED)
    {
        LFGQueue& queue = GetQueue(guid);

        updateData.joinTime = time(NULL);
        updateData.guid = gguid;
        updateData.group = true;
        updateData.queueId = queue.AddQueueData(gguid, updateData.joinTime, roleCheck.dungeons, roleCheck.roles);
        joinData.queueId = updateData.queueId;
        joinData.result = LFG_JOIN_OK;
    }

    for (LfgRolesMap::const_iterator it = roleCheck.roles.begin(); it != roleCheck.roles.end(); ++it)
    {
        ObjectGuid pguid = it->first;

        if (sendRoleChosen)
            SendLfgRoleChosen(pguid, guid, roles);

        SendLfgRoleCheckUpdate(pguid, roleCheck);
        switch (roleCheck.state)
        {
            case LFG_ROLECHECK_INITIALITING:
                continue;
            case LFG_ROLECHECK_FINISHED:
                SetState(pguid, LFG_STATE_QUEUED);
                SetRoles(pguid, it->second);
                SetJoinTime(pguid, updateData.joinTime);
                SetQueueId(pguid, updateData.queueId);

                updateData.comment = GetComment(pguid);
                updateData.dungeons = GetSelectedDungeons(pguid);
                SendLfgUpdateStatus(pguid, updateData);
                updateData.SetUpdateData(LFG_UPDATETYPE_ADDED_TO_QUEUE, true, true, true, true);
                SendLfgUpdateStatus(pguid, updateData);
                if (roleCheck.leader == pguid)
                    SendLfgJoinResult(pguid, joinData);
                SendLfgUpdateStatus(pguid, updateData);
                break;
            default:
                if (roleCheck.leader == pguid)
                    SendLfgJoinResult(pguid, joinData);
                RestoreState(pguid, "Rolecheck Failed");
                break;
        }
    }

    if (roleCheck.state == LFG_ROLECHECK_FINISHED)
    {
        LfgILvl IL;
        IL.minLevel = 1000;
        for (LfgRolesMap::const_iterator it = roleCheck.roles.begin(); it != roleCheck.roles.end(); ++it)
        {
            uint32 avgIL = GetAvgILvl(it->first);
            if (avgIL < IL.minLevel)
                IL.minLevel = avgIL;
            if (avgIL > IL.maxLevel)
                IL.maxLevel = avgIL;
            IL.Level += avgIL;
        }

        IL.Level = uint32(IL.Level / roleCheck.roles.size());
        SetILvl(gguid, IL);
        SetState(gguid, LFG_STATE_QUEUED);
        RoleChecksStore.erase(itRoleCheck);
    }
    else if (roleCheck.state != LFG_ROLECHECK_INITIALITING)
    {
        RestoreState(gguid, "Rolecheck Failed");
        RoleChecksStore.erase(itRoleCheck);
    }
}

void LFGCoreMgr::GetCompatibleDungeons(LfgDungeonSet& dungeons, GuidSet const& players, LfgLockPartyMap& lockMap)
{
    lockMap.clear();
    for (GuidSet::const_iterator it = players.begin(); it != players.end() && !dungeons.empty(); ++it)
    {
        ObjectGuid guid = (*it);
        LfgLockMap const& cachedLockMap = GetLockedDungeons(guid);
        for (LfgLockMap::const_iterator it2 = cachedLockMap.begin(); it2 != cachedLockMap.end() && !dungeons.empty(); ++it2)
        {
            uint32 dungeonId = (it2->first & 0x00FFFFFF); // Compare dungeon ids
            LfgDungeonSet::iterator itDungeon = dungeons.find(dungeonId);
            if (itDungeon != dungeons.end())
            {
                dungeons.erase(itDungeon);
                lockMap[guid][dungeonId] = it2->second;
            }
        }
    }
    if (!dungeons.empty())
        lockMap.clear();
}

uint32 LFGCoreMgr::AddProposal(LfgProposal& proposal)
{
    proposal.id = ++m_lfgProposalId;
    ProposalsStore[m_lfgProposalId] = proposal;
    return m_lfgProposalId;
}

void LFGCoreMgr::UpdateProposal(uint32 proposalId, ObjectGuid guid, bool accept)
{
    // Check if the proposal exists
    LfgProposalContainer::iterator itProposal = ProposalsStore.find(proposalId);
    if (itProposal == ProposalsStore.end())
        return;

    LfgProposal& proposal = itProposal->second;

    // Check if proposal have the current player
    LfgProposalPlayerContainer::iterator itProposalPlayer = proposal.players.find(guid);
    if (itProposalPlayer == proposal.players.end())
        return;

    LfgProposalPlayer& player = itProposalPlayer->second;
    player.accept = LfgAnswer(accept);

    TC_LOG_DEBUG("lfg", "LFGCoreMgr::UpdateProposal: Player [%" PRIu64 "] of proposal %u selected: %u", guid, proposalId, accept);
    if (!accept)
    {
        RemoveProposal(itProposal, false);
        return;
    }

    // check if all have answered and reorder players (leader first)
    bool allAnswered = true;
    for (LfgProposalPlayerContainer::const_iterator itPlayers = proposal.players.begin(); itPlayers != proposal.players.end(); ++itPlayers)
        if (itPlayers->second.accept != LFG_ANSWER_AGREE)   // No answer (-1) or not accepted (0)
            allAnswered = false;

    if (!allAnswered)
    {
        for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
            SendLfgUpdateProposal(it->first, proposal);

        return;
    }

    bool sendUpdate = proposal.state != LFG_PROPOSAL_SUCCESS;
    proposal.state = LFG_PROPOSAL_SUCCESS;
    time_t joinTime = time(NULL);

    LFGQueue& queue = GetQueue(guid);
    LfgUpdateData updateData = LfgUpdateData(LFG_UPDATETYPE_GROUP_FOUND);
    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        ObjectGuid pguid = it->first;
        updateData.joinTime = GetJoinTime(pguid);
        updateData.queueId = GetQueueId(pguid);
        updateData.dungeons = GetSelectedDungeons(pguid);

        uint32 dungeonId = (*updateData.dungeons.begin());
        if (updateData.dungeons.size() > 1)
            dungeonId = proposal.dungeonId;

        int32 waitTime = -1;

        if (sendUpdate)
           SendLfgUpdateProposal(pguid, proposal);

        waitTime = int32((joinTime - updateData.joinTime) / IN_MILLISECONDS);
        SendLfgUpdateStatus(pguid, updateData);

        // Update timers
        uint8 role = GetRoles(pguid);
        role &= ~PLAYER_ROLE_LEADER;
        switch (role)
        {
            case PLAYER_ROLE_DAMAGE:
                queue.UpdateWaitTimeDps(waitTime, dungeonId);
                break;
            case PLAYER_ROLE_HEALER:
                queue.UpdateWaitTimeHealer(waitTime, dungeonId);
                break;
            case PLAYER_ROLE_TANK:
                queue.UpdateWaitTimeTank(waitTime, dungeonId);
                break;
            default:
                queue.UpdateWaitTimeAvg(waitTime, dungeonId);
                break;
        }

        SetState(pguid, LFG_STATE_DUNGEON);
    }

    // Remove players/groups from Queue
    for (GuidList::const_iterator it = proposal.queues.begin(); it != proposal.queues.end(); ++it)
        queue.RemoveFromQueue(*it);

    MakeNewGroup(proposal);
    ProposalsStore.erase(itProposal);
}

void LFGCoreMgr::RemoveProposal(LfgProposalContainer::iterator itProposal, bool expired)
{
    LfgProposal& proposal = itProposal->second;
    proposal.state = LFG_PROPOSAL_FAILED;

    TC_LOG_DEBUG("lfg", "LFGCoreMgr::RemoveProposal: Proposal %u, state FAILED, expired %u", itProposal->first, expired);
    // Mark all people that didn't answered as no accept
    if (expired)
        for (LfgProposalPlayerContainer::iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
            if (it->second.accept == LFG_ANSWER_PENDING)
                it->second.accept = LFG_ANSWER_DENY;

    // Mark players/groups to be removed
    GuidSet toRemove;
    for (LfgProposalPlayerContainer::iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        if (it->second.accept == LFG_ANSWER_AGREE)
            continue;

        ObjectGuid guid = it->second.group ? it->second.group : it->first;
        // Player didn't accept or still pending when no secs left
        if (it->second.accept == LFG_ANSWER_DENY || expired)
        {
            it->second.accept = LFG_ANSWER_DENY;
            toRemove.insert(guid);
        }
    }

    // Notify players
    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        ObjectGuid guid = it->first;
        ObjectGuid gguid = it->second.group ? it->second.group : guid;

        SendLfgUpdateProposal(guid, proposal);
        LfgUpdateType type = LFG_UPDATETYPE_PROPOSAL_FAILED;

        if (toRemove.find(gguid) != toRemove.end())         // Didn't accept or in same group that someone that didn't accept
        {
            if (it->second.accept == LFG_ANSWER_DENY)
                TC_LOG_DEBUG("lfg", "LFGCoreMgr::RemoveProposal: [%" PRIu64 "] didn't accept. Removing from queue and compatible cache", guid);
            else
                TC_LOG_DEBUG("lfg", "LFGCoreMgr::RemoveProposal: [%" PRIu64 "] in same group that someone that didn't accept. Removing from queue and compatible cache", guid);

            RestoreState(guid, "Proposal Fail (didn't accepted or in group with someone that didn't accept");
            if (gguid != guid)
                RestoreState(it->second.group, "Proposal Fail (someone in group didn't accepted)");
        }
        else
        {
            TC_LOG_DEBUG("lfg", "LFGCoreMgr::RemoveProposal: Readding [%" PRIu64 "] to queue.", guid);
            SetState(guid, LFG_STATE_QUEUED);
            if (gguid != guid)
                SetState(gguid, LFG_STATE_QUEUED);

            type = LFG_UPDATETYPE_ADDED_TO_QUEUE;
        }

        LfgUpdateData updateData(type);
        updateData.dungeons = GetSelectedDungeons(guid);
        updateData.comment = GetComment(guid);
        SendLfgUpdateStatus(guid, updateData);
    }

    LFGQueue& queue = GetQueue(proposal.players.begin()->first);
    // Remove players/groups from queue
    for (GuidSet::const_iterator it = toRemove.begin(); it != toRemove.end(); ++it)
    {
        ObjectGuid guid = *it;
        queue.RemoveFromQueue(guid);
        proposal.queues.remove(guid);
    }

    // Readd to queue
    for (GuidList::const_iterator it = proposal.queues.begin(); it != proposal.queues.end(); ++it)
    {
        ObjectGuid guid = *it;
        queue.AddToQueue(guid);
    }

    ProposalsStore.erase(itProposal);
}

void LFGCoreMgr::InitBoot(ObjectGuid gguid, ObjectGuid kicker, ObjectGuid victim, std::string const& reason)
{
    SetState(gguid, LFG_STATE_BOOT);

    LfgPlayerBoot& boot = BootsStore[gguid];
    boot.reason = reason;
    boot.victim = victim;

    GuidSet const& players = GetPlayers(gguid);

    // Set votes
    for (GuidSet::const_iterator itr = players.begin(); itr != players.end(); ++itr)
    {
        ObjectGuid guid = (*itr);
        SetState(guid, LFG_STATE_BOOT);
        boot.votes[guid] = LFG_ANSWER_PENDING;
    }

    boot.votes[victim] = LFG_ANSWER_DENY;                  // Victim auto vote NO
    boot.votes[kicker] = LFG_ANSWER_AGREE;                 // Kicker auto vote YES

    // Notify players
    for (GuidSet::const_iterator it = players.begin(); it != players.end(); ++it)
        if (*it != boot.victim)
            SendLfgBootProposalUpdate(*it, boot);
}

void LFGCoreMgr::UpdateBoot(ObjectGuid guid, bool accept)
{
    ObjectGuid gguid = GetGroup(guid);
    if (!gguid)
        return;

    LfgPlayerBootContainer::iterator itBoot = BootsStore.find(gguid);
    if (itBoot == BootsStore.end())
        return;

    LfgPlayerBoot& boot = itBoot->second;

    if (boot.votes[guid] != LFG_ANSWER_PENDING)    // Cheat check: Player can't vote twice
        return;

    boot.votes[guid] = LfgAnswer(accept);

    uint8 votesNum = 0;
    uint8 agreeNum = 0;
    for (LfgAnswerContainer::const_iterator itVotes = boot.votes.begin(); itVotes != boot.votes.end(); ++itVotes)
    {
        if (itVotes->second != LFG_ANSWER_PENDING)
        {
            ++votesNum;
            if (itVotes->second == LFG_ANSWER_AGREE)
                ++agreeNum;
        }
    }

    // if we don't have enough votes (agree or deny) do nothing
    if (agreeNum < LFG_GROUP_KICK_VOTES_NEEDED && (votesNum - agreeNum) < LFG_GROUP_KICK_VOTES_NEEDED)
        return;

    // Send update info to all players
    boot.inProgress = false;
    for (LfgAnswerContainer::const_iterator itVotes = boot.votes.begin(); itVotes != boot.votes.end(); ++itVotes)
    {
        ObjectGuid pguid = itVotes->first;
        if (pguid != boot.victim)
        {
            SetState(pguid, LFG_STATE_DUNGEON);
            SendLfgBootProposalUpdate(pguid, boot);
        }
    }

    SetState(gguid, LFG_STATE_DUNGEON);
    if (agreeNum == LFG_GROUP_KICK_VOTES_NEEDED)           // Vote passed - Kick player
    {
        SendLfgVoteKickPassed(boot.victim);
        DecreaseKicksLeft(gguid);
    }
    BootsStore.erase(itBoot);
}

void LFGCoreMgr::FinishDungeon(ObjectGuid gguid, const uint32 dungeonId)
{
    uint32 gDungeonId = GetDungeon(gguid);
    if (gDungeonId != dungeonId)
    {
        TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] Finished dungeon %u but group queued for %u. Ignoring", gguid, dungeonId, gDungeonId);
        return;
    }

    if (GetState(gguid) == LFG_STATE_FINISHED_DUNGEON) // Shouldn't happen. Do not reward multiple times
    {
        TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] Already rewarded group. Ignoring", gguid);
        return;
    }

    SetState(gguid, LFG_STATE_FINISHED_DUNGEON);

    GuidSet const& players = GetPlayers(gguid);
    for (GuidSet::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        ObjectGuid guid = (*it);
        if (GetState(guid) == LFG_STATE_FINISHED_DUNGEON)
        {
            TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] Already rewarded player. Ignoring", guid);
            continue;
        }

        uint32 rDungeonId = 0;
        const LfgDungeonSet& dungeons = GetSelectedDungeons(guid);
        if (!dungeons.empty())
            rDungeonId = (*dungeons.begin());

        SetState(guid, LFG_STATE_FINISHED_DUNGEON);

        // Give rewards only if its a random dungeon
        LFGDungeonData const* dungeon = GetLFGDungeon(rDungeonId);

        if (!dungeon || (dungeon->type != LFG_TYPE_RANDOM && !dungeon->seasonal))
        {
            TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] dungeon %u is not random or seasonal", guid, rDungeonId);
            continue;
        }

        SendLfgDungeonFinished(guid, dungeonId, rDungeonId);
    }
}

bool LFGCoreMgr::HasIgnore(ObjectGuid /*guid1*/, ObjectGuid /*guid2*/)
{
    /* FIXME
    Player* plr1 = ObjectAccessor::FindPlayer(guid1);
    Player* plr2 = ObjectAccessor::FindPlayer(guid2);
    uint32 low1 = GUID_LOPART(guid1);
    uint32 low2 = GUID_LOPART(guid2);
    return plr1 && plr2 && (plr1->GetSocial()->HasIgnore(low2) || plr2->GetSocial()->HasIgnore(low1));
    */
    return false;
}

LFGQueue& LFGCoreMgr::GetQueue(ObjectGuid guid)
{
    uint8 queueId = 0;
    if (guid.IsGroup())
    {
        GuidSet const& players = GetPlayers(guid);
        ObjectGuid pguid = players.empty() ? ObjectGuid::Empty : (*players.begin());
        if (pguid)
            queueId = GetTeam(pguid);
    }
    else
        queueId = GetTeam(guid);
    return QueuesStore[queueId];
}

uint32 LFGCoreMgr::GetMaxILvlDiff()
{
    return isOptionEnabled(LFG_OPTION_ENABLE_ILEVEL_DIFF) ? m_options_max_diff : 0;
}

void LFGCoreMgr::SetMaxILvlDiff(uint32 diff)
{
    m_options_max_diff = diff;
}

void LFGCoreMgr::HandleLfgStatus(ObjectGuid guid)
{
    LfgPlayerData& data = PlayersStore[guid];
    LfgState state = data.GetState();
    LfgUpdateData updateData;
    updateData.joinTime = data.GetJoinTime();
    updateData.queueId = data.GetQueueId();
    updateData.comment = data.GetComment();
    updateData.dungeons = data.GetSelectedDungeons();

    switch (state)
    {
        case LFG_STATE_PROPOSAL:
            updateData.SetUpdateData(LFG_UPDATETYPE_UPDATE_STATUS, false, true, true, data.GetOldState() != LFG_STATE_NONE);
            break;
        case LFG_STATE_QUEUED:
            updateData.SetUpdateData(LFG_UPDATETYPE_UPDATE_STATUS, true, true, true, data.GetOldState() != LFG_STATE_NONE);
            break;
        case LFG_STATE_BOOT:
        case LFG_STATE_DUNGEON:
        case LFG_STATE_FINISHED_DUNGEON:
            updateData.SetUpdateData(LFG_UPDATETYPE_UPDATE_STATUS, false, false, false, true);
            break;
        default:
            return;
    }
    SendLfgUpdateStatus(guid, updateData);
}

// ------------------------- Connection To LFGMgr -------------------------

void LFGCoreMgr::MakeNewGroup(LfgProposal& proposal)
{
    LFGDungeonData const* dungeon = GetLFGDungeon(proposal.dungeonId);
    proposal.dungeonId = dungeon->Entry();

    WorldPacket data(SS2S_LFG_MAKE_NEW_GROUP);
    data << uint32(dungeon->Entry())
         << uint32(dungeon->difficulty)
         << uint8(proposal.isNew)
         << uint64(proposal.group)
         << uint64(proposal.leader)
         << uint8(proposal.players.size());
    for (LfgProposalPlayerContainer::const_iterator itr = proposal.players.begin(); itr != proposal.players.end(); ++itr)
    {
        data << uint64(itr->first)
             << uint8(itr->second.role)
             << uint64(itr->second.group)
             << uint8(selectedRandomLfgDungeon(itr->first));
    }

    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgVoteKickPassed(ObjectGuid guid)
{
    WorldPacket data(SS2S_LFG_BOOT_PASSED, 8);
    data << uint64(guid);

    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgDungeonFinished(ObjectGuid guid, uint32 dungeonId, uint32 rDungeonId)
{
    WorldPacket data(SS2S_LFG_DUNGEON_FINISHED, 8 + 4 + 4);
    data << uint64(guid)
         << uint32(dungeonId)
         << uint32(rDungeonId);

    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgRoleChosen(ObjectGuid guid, ObjectGuid pguid, uint8 roles)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_ROLE_CHOSEN %u guid: %u roles: %u",
        guid.GetCounter(), pguid.GetCounter(), roles);

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_ROLE_CHOSEN);
    data << uint64(pguid);                                 // Guid
    data << uint8(roles > 0);                              // Ready
    data << uint32(roles);                                 // Roles
    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgRoleCheckUpdate(ObjectGuid guid, LfgRoleCheck const& roleCheck)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_ROLE_CHECK_UPDATE %u", guid.GetCounter());

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_ROLE_CHECK_UPDATE);

    LfgDungeonSet dungeons;
    if (roleCheck.rDungeonId)
        dungeons.insert(roleCheck.rDungeonId);
    else
        dungeons = roleCheck.dungeons;

    data << uint32(roleCheck.state);                       // Check result
    data << uint8(roleCheck.state == LFG_ROLECHECK_INITIALITING);
    data << uint8(dungeons.size());                        // Number of dungeons
    if (!dungeons.empty())
        for (LfgDungeonSet::iterator it = dungeons.begin(); it != dungeons.end(); ++it)
            data << uint32(GetLFGDungeonEntry(*it));       // Dungeon

    data << uint8(roleCheck.roles.size());                 // Players in group
    if (!roleCheck.roles.empty())
    {
        // Leader info MUST be sent 1st :S
        ObjectGuid guid = roleCheck.leader;
        uint8 roles = roleCheck.roles.find(guid)->second;
        data << uint64(guid);                              // Guid
        data << uint8(roles > 0);                          // Ready
        data << uint32(roles);                             // Roles
        data << uint8(0);                                  // Level FIXME!!!

        for (LfgRolesMap::const_iterator it = roleCheck.roles.begin(); it != roleCheck.roles.end(); ++it)
        {
            if (it->first == roleCheck.leader)
                continue;

            guid = it->first;
            roles = it->second;
            data << uint64(guid);                          // Guid
            data << uint8(roles > 0);                      // Ready
            data << uint32(roles);                         // Roles
            data << uint8(0);                              // Level FIXME!!!
        }
    }

    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgUpdateStatus(ObjectGuid guid, LfgUpdateData const& updateData)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_UPDATE_STATUS %u updatetype: %u, joined: %u, Lfg Joined: %u"
                 ", queued: %u, group: %u GUID: %" PRIu64, guid.GetCounter(), updateData.updateType,
                 updateData.joined, updateData.lfgJoined, updateData.queued, updateData.group, guid);

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_UPDATE_STATUS);
    BuildLfgUpdateStatus(guid, updateData, &data);
    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgJoinResult(ObjectGuid guid, LfgJoinResultData const& joinData)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_JOIN_RESULT %u checkResult: %u checkValue: %u",
        guid.GetCounter(), joinData.result, joinData.state);

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_JOIN_RESULT);
    BuildLfgJoinResultPacket(guid, joinData, &data);
    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgBootProposalUpdate(ObjectGuid guid, LfgPlayerBoot const& boot)
{
    LfgAnswer playerVote = LFG_ANSWER_PENDING;
    uint8 votesNum = 0;
    uint8 agreeNum = 0;
    uint32 secsleft = boot.cancelTime - time(NULL);
    for (LfgAnswerContainer::const_iterator it = boot.votes.begin(); it != boot.votes.end(); ++it)
    {
        if (it->first == guid)
            playerVote = it->second;

        if (it->second != LFG_ANSWER_PENDING)
        {
            ++votesNum;
            if (it->second == LFG_ANSWER_AGREE)
                ++agreeNum;
        }
    }
    TC_LOG_DEBUG("lfg", "SMSG_LFG_BOOT_PROPOSAL_UPDATE %u inProgress: %u - "
        "didVote: %u - agree: %u - victim: %u votes: %u - agrees: %u - left: %u - "
        "needed: %u - reason %s",
        guid.GetCounter(), uint8(boot.inProgress), uint8(playerVote != LFG_ANSWER_PENDING),
        uint8(playerVote == LFG_ANSWER_AGREE), boot.victim.GetCounter(), votesNum, agreeNum,
        secsleft, boot.votesNeeded, boot.reason.c_str());

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_BOOT_PROPOSAL_UPDATE);
    data << uint8(boot.inProgress);                        // Vote in progress
    data << uint8(agreeNum >= boot.votesNeeded);           // Vote Passed
    data << uint8(playerVote == LFG_ANSWER_AGREE);         // Agree
    data << uint8(playerVote != LFG_ANSWER_PENDING);       // Did Vote
    data << uint64(boot.victim);                           // Victim GUID
    data << uint32(votesNum);                              // Total Votes
    data << uint32(agreeNum);                              // Agree Count
    data << uint32(secsleft);                              // Time Left
    data << uint32(boot.votesNeeded);                      // Needed Votes
    data << boot.reason;                                   // Kick reason
    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgUpdateProposal(ObjectGuid guid, LfgProposal const& proposal)
{
    TC_LOG_DEBUG("lfg", "SMSG_LFG_PROPOSAL_UPDATE %u state: %u",
        guid.GetCounter(), proposal.state);
    uint64 gguid = proposal.players.find(guid)->second.group;
    bool silent = !proposal.isNew && gguid == proposal.group;
    uint32 dungeonEntry = proposal.dungeonId;

    // show random dungeon if player selected random dungeon and it's not lfg group
    if (!silent)
    {
        LfgDungeonSet const& playerDungeons = GetSelectedDungeons(guid);
        if (playerDungeons.find(proposal.dungeonId) == playerDungeons.end())
            dungeonEntry = (*playerDungeons.begin());
    }

    dungeonEntry = GetLFGDungeonEntry(dungeonEntry);

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(guid);
    data << uint32(SMSG_LFG_PROPOSAL_UPDATE);
    data << uint32(proposal.joinTime);                     // Proposal date
    data << uint32(proposal.encounters);                   // Encounters done
    data << uint32(proposal.queueId);                      // Queue Id
    data << uint32(3);
    data << uint32(dungeonEntry);                          // Dungeon
    data << uint32(proposal.id);                           // Proposal ID
    data << uint8(proposal.state);                         // Proposal state

    ObjectGuid guid1 = guid;
    ObjectGuid guid2(proposal.instance); // 2252081288785144674
    data.WriteBit(guid2.bit(4));
    data.WriteBit(guid1.bit(3));
    data.WriteBit(guid1.bit(7));
    data.WriteBit(guid1.bit(0));
    data.WriteBit(guid2.bit(1));
    data.WriteBit(silent);
    data.WriteBit(guid1.bit(4));
    data.WriteBit(guid1.bit(5));
    data.WriteBit(guid2.bit(3));
    data.WriteBits(proposal.players.size(), 23);
    data.WriteBit(guid2.bit(7));

    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        LfgProposalPlayer const& player = it->second;
        if (!player.group)                                 // Player not it a group
        {
            data.WriteBit(0);                              // Not in dungeon
            data.WriteBit(0);                              // Not same group
        }
        else
        {
            data.WriteBit(player.group == proposal.group); // In dungeon (silent)
            data.WriteBit(player.group == gguid);          // Same Group than player
        }
        data.WriteBit(player.accept == LFG_ANSWER_AGREE);  // Accepted
        data.WriteBit(player.accept != LFG_ANSWER_PENDING);// Answered
        data.WriteBit(it->first == guid);                  // Self player
    }

    data.WriteBit(guid2.bit(5));
    data.WriteBit(guid1.bit(6));
    data.WriteBit(guid2.bit(2));
    data.WriteBit(guid2.bit(6));
    data.WriteBit(guid1.bit(2));
    data.WriteBit(guid1.bit(1));
    data.WriteBit(guid2.bit(0));

    data.WriteByteSeq(guid1.bit(5));
    data.WriteByteSeq(guid2.bit(3));
    data.WriteByteSeq(guid2.bit(6));
    data.WriteByteSeq(guid1.bit(6));
    data.WriteByteSeq(guid1.bit(0));
    data.WriteByteSeq(guid2.bit(5));
    data.WriteByteSeq(guid1.bit(1));

    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
        data << uint32(it->second.role);                   // Role

    data.WriteByteSeq(guid2.bit(7));
    data.WriteByteSeq(guid1.bit(4));
    data.WriteByteSeq(guid2.bit(0));
    data.WriteByteSeq(guid2.bit(1));
    data.WriteByteSeq(guid1.bit(2));
    data.WriteByteSeq(guid1.bit(7));
    data.WriteByteSeq(guid2.bit(2));
    data.WriteByteSeq(guid1.bit(3));
    data.WriteByteSeq(guid2.bit(4));

    SendLfgPacket(data);
}

void LFGCoreMgr::SendLfgQueueStatus(ObjectGuid pguid, LfgQueueStatusData const& queueData)
{
    ObjectGuid guid = pguid;

    TC_LOG_DEBUG("lfg", "SMSG_LFG_QUEUE_STATUS %u dungeon: %u, waitTime: %d, "
        "avgWaitTime: %d, waitTimeTanks: %d, waitTimeHealer: %d, waitTimeDps: %d, "
        "queuedTime: %u, tanks: %u, healers: %u, dps: %u, JoinTime: %u, QueueId: %u",
        pguid.GetCounter(), queueData.dungeonId, queueData.waitTime, queueData.waitTimeAvg,
        queueData.waitTimeTank, queueData.waitTimeHealer, queueData.waitTimeDps,
        queueData.queuedTime, queueData.tanks, queueData.healers, queueData.dps,
        queueData.joinTime, queueData.queueId);

    WorldPacket data(SS2S_FORWARD_OPCODE);
    data << uint64(pguid);
    data << uint32(SMSG_LFG_QUEUE_STATUS);

    data << uint8(255);
    data << uint8(guid.bit(0) ^ 1); //data.WriteByteSeq(guid.bit(0));
    data << uint8(queueData.tanks);                        // Tanks needed
    data << int32(queueData.waitTimeTank);                 // Wait Tanks
    data << uint8(queueData.healers);                      // Healers needed
    data << int32(queueData.waitTimeHealer);               // Wait Healers
    data << uint8(queueData.dps);                          // Dps needed
    data << int32(queueData.waitTimeDps);                  // Wait Dps
    data << uint8(guid.bit(4) ^ 1); //data.WriteByteSeq(guid.bit(4));
    data << uint8(guid.bit(6) ^ 1); //data.WriteByteSeq(guid.bit(6));
    data << int32(queueData.waitTimeAvg);                  // Average Wait time
    data << int32(queueData.joinTime);                     // Player join time
    data << uint32(queueData.dungeonId);                   // Dungeon Entry
    data << uint32(queueData.queuedTime);                  // Player wait time in queue
    data << uint8(guid.bit(5) ^ 1); //data.WriteByteSeq(guid.bit(5));
    data << uint8(guid.bit(7) ^ 1); //data.WriteByteSeq(guid.bit(7));
    data << uint8(guid.bit(3) ^ 1); //data.WriteByteSeq(guid.bit(3));
    data << uint32(queueData.queueId);                     // Queue Id
    data << uint8(guid.bit(1) ^ 1); //data.WriteByteSeq(guid.bit(1));
    data << uint8(guid.bit(2) ^ 1); //data.WriteByteSeq(guid.bit(2));
    data << int32(queueData.waitTime);                     // Wait Time
    data << uint32(3);
}

void LFGCoreMgr::SendLfgPacket(WorldPacket& data)
{
    sLFGMgr->HandleLfgPacket(data);
}

void LFGCoreMgr::HandleLfgPacket(WorldPacket& recvData)
{
    switch (LfgOpcodes(recvData.GetOpcode()))
    {
        case SS2S_LFG_SET_DATA:
        {
            HandleLfgSetData(recvData);
            break;
        }
        case CS2S_LFG_FINISH_DUNGEON:
        {
            ObjectGuid gguid;
            uint32 dungeonId;

            recvData >> gguid >> dungeonId;
            FinishDungeon(gguid, dungeonId);
            break;
        }
        case CS2S_LFG_INIT_BOOT:
        {
            ObjectGuid gguid, kguid, vguid;
            std::string reason;

            recvData >> gguid >> kguid >> vguid >> reason;
            InitBoot(gguid, kguid, vguid, reason);
            break;
        }
        case CS2S_LFG_UPDATE_BOOT:
        {
            ObjectGuid guid;
            bool accept;

            recvData >> guid >> accept;
            UpdateBoot(guid, accept);
            break;
        }

        case CS2S_LFG_UPDATE_PROPOSAL:
        {
            uint32 proposalId;
            ObjectGuid guid;
            bool accept;

            recvData >> proposalId >> guid >> accept;
            UpdateProposal(proposalId, guid, accept);
            break;
        }
        case CS2S_LFG_UPDATE_ROLECHECK:
        {
            ObjectGuid gguid, guid;
            uint8 roles;

            recvData >> gguid >> guid >> roles;
            UpdateRoleCheck(gguid, guid, roles);
            break;
        }
        case CS2S_LFG_JOIN_LFG:
        {
            ObjectGuid guid, gguid;
            uint8 roles, size;
            LfgDungeonSet dungeons;
            GuidSet players;
            bool isContinue;
            std::string comment;

            recvData >> guid >> roles >> gguid >> size;
            if (size)
            {
                for (uint8 i = 0; i < size; ++i)
                {
                    uint32 dungeon;
                    recvData >> dungeon;
                    dungeons.insert(dungeon);
                }
            }

            recvData >> size;
            if (size)
            {
                for (uint8 i = 0; i < size; ++i)
                {
                    ObjectGuid player;
                    recvData >> player;
                    players.insert(player);
                }
            }

            recvData >> isContinue >> comment;
            JoinLfg(guid, roles, gguid, dungeons, players, isContinue, comment);
            break;
        }
        case CS2S_LFG_LEAVE_LFG:
        {
            ObjectGuid guid;

            recvData >> guid;
            LeaveLfg(guid);
            break;
        }
        case CS2S_LFG_HANDLE_STATUS:
        {
            ObjectGuid guid;

            recvData >> guid;
            HandleLfgStatus(guid);
            break;
        }
        default:
            TC_LOG_ERROR("lfg", "HandleLfgPacket: Unknown Opcode received %u", uint32(recvData.GetOpcode()));
            break;
    }
}

} // namespace lfg
