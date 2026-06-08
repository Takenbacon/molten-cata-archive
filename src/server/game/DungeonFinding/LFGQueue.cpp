/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "LFGQueue.h"
#include "LFGCoreMgr.h"
#include "ObjectDefines.h"
#include "Containers.h"
#include "Log.h"
#include "Group.h"

namespace {

std::string debugRolesStringBuilder(lfg::LfgRolesMap const &map)
{
    std::ostringstream o;
    for (lfg::LfgRolesMap::const_iterator i = map.begin(); i != map.end(); ++i)
        o << ", " << i->first << ": " << lfg::GetRolesString(i->second);
    return o.str();
}

} // namespace

namespace lfg
{

/**
   Given a list of guids returns the concatenation using | as delimiter

   @param[in]     check list of guids
   @returns Concatenated string
*/
std::string ConcatenateGuids(GuidList const& check)
{
    if (check.empty())
        return "";

    // need the guids in order to avoid duplicates
    GuidSet guids(check.begin(), check.end());

    std::ostringstream o;

    GuidSet::const_iterator it = guids.begin();
    o << it->GetRawValue();
    for (++it; it != guids.end(); ++it)
        o << '|' << it->GetRawValue();

    return o.str();
}

char const* GetCompatibleString(LfgCompatibility compatibles)
{
    switch (compatibles)
    {
        case LFG_COMPATIBILITY_PENDING:
            return "Pending";
        case LFG_COMPATIBLES_BAD_ITEM_LEVEL:
            return "Compatibles (Bad Item Level)";
        case LFG_COMPATIBLES_BAD_STATES:
            return "Compatibles (Bad States)";
        case LFG_COMPATIBLES_MATCH:
            return "Match";
        case LFG_COMPATIBLES_WITH_LESS_PLAYERS:
            return "Compatibles (Not enough players)";
        case LFG_INCOMPATIBLES_HAS_IGNORES:
            return "Has ignores";
        case LFG_INCOMPATIBLES_MULTIPLE_LFG_GROUPS:
            return "Multiple Lfg Groups";
        case LFG_INCOMPATIBLES_NO_DUNGEONS:
            return "Incompatible dungeons";
        case LFG_INCOMPATIBLES_NO_ROLES:
            return "Incompatible roles";
        case LFG_INCOMPATIBLES_TOO_MUCH_PLAYERS:
            return "Too much players";
        case LFG_INCOMPATIBLES_WRONG_GROUP_SIZE:
            return "Wrong group size";
        default:
            return "Unknown";
    }
}

LFGQueue::LFGQueue(): _queueId(1) { }

void LFGQueue::AddToQueue(ObjectGuid guid)
{
    LfgQueueDataContainer::iterator itQueue = QueueDataStore.find(guid);
    if (itQueue == QueueDataStore.end())
    {
        TC_LOG_ERROR("lfg", "LFGQueue::AddToQueue: Queue data not found for [%u]", guid.GetCounter());
        return;
    }

    AddToNewQueue(guid);
}

void LFGQueue::RemoveFromQueue(ObjectGuid guid)
{
    RemoveFromNewQueue(guid);
    RemoveFromCurrentQueue(guid);
    RemoveFromCompatibles(guid);
    RemoveFromCandidate(guid);
    std::ostringstream o;
    o << guid.GetRawValue();
    std::string sguid = o.str();

    LfgQueueDataContainer::iterator itDelete = QueueDataStore.end();
    for (LfgQueueDataContainer::iterator itr = QueueDataStore.begin(); itr != QueueDataStore.end(); ++itr)
        if (itr->first != guid)
        {
            if (std::string::npos != itr->second.bestCompatible.find(sguid))
            {
                itr->second.bestCompatible.clear();
                FindBestCompatibleInQueue(itr);
            }
        }
        else
            itDelete = itr;

    if (itDelete != QueueDataStore.end())
        QueueDataStore.erase(itDelete);
}

void LFGQueue::AddToNewQueue(ObjectGuid guid)
{
    newToQueueStore.push_back(guid);
}

void LFGQueue::RemoveFromNewQueue(ObjectGuid guid)
{
    newToQueueStore.remove(guid);
}

void LFGQueue::AddToCurrentQueue(ObjectGuid guid)
{
    currentQueueStore.push_back(guid);
}

void LFGQueue::RemoveFromCurrentQueue(ObjectGuid guid)
{
    currentQueueStore.remove(guid);
}

uint32 LFGQueue::AddQueueData(ObjectGuid guid, time_t joinTime, LfgDungeonSet const& dungeons, LfgRolesMap const& rolesMap)
{
    QueueDataStore[guid] = LfgQueueData(++_queueId, joinTime, dungeons, rolesMap);
    AddToQueue(guid);
    return _queueId;
}

void LFGQueue::RemoveQueueData(ObjectGuid guid)
{
    LfgQueueDataContainer::iterator it = QueueDataStore.find(guid);
    if (it != QueueDataStore.end())
        QueueDataStore.erase(it);
}

void LFGQueue::UpdateWaitTimeAvg(int32 waitTime, uint32 dungeonId)
{
    LfgWaitTime &wt = waitTimesAvgStore[dungeonId];
    uint32 old_number = wt.number++;
    wt.time = int32((wt.time * old_number + waitTime) / wt.number);
}

void LFGQueue::UpdateWaitTimeTank(int32 waitTime, uint32 dungeonId)
{
    LfgWaitTime &wt = waitTimesTankStore[dungeonId];
    uint32 old_number = wt.number++;
    wt.time = int32((wt.time * old_number + waitTime) / wt.number);
}

void LFGQueue::UpdateWaitTimeHealer(int32 waitTime, uint32 dungeonId)
{
    LfgWaitTime &wt = waitTimesHealerStore[dungeonId];
    uint32 old_number = wt.number++;
    wt.time = int32((wt.time * old_number + waitTime) / wt.number);
}

void LFGQueue::UpdateWaitTimeDps(int32 waitTime, uint32 dungeonId)
{
    LfgWaitTime &wt = waitTimesDpsStore[dungeonId];
    uint32 old_number = wt.number++;
    wt.time = int32((wt.time * old_number + waitTime) / wt.number);
}

/**
   Remove from cached compatible dungeons any entry that contains the given guid

   @param[in]     guid Guid to remove from compatible cache
*/
void LFGQueue::RemoveFromCompatibles(ObjectGuid guid)
{
    std::stringstream out;
    out << guid.GetRawValue();
    std::string strGuid = out.str();

    TC_LOG_DEBUG("lfg", "LFGQueue::RemoveFromCompatibles: Removing %s", guid.ToString().c_str());
    for (LfgCompatibleContainer::iterator itNext = CompatibleMapStore.begin(); itNext != CompatibleMapStore.end();)
    {
        LfgCompatibleContainer::iterator it = itNext++;
        if (std::string::npos != it->first.find(strGuid))
            CompatibleMapStore.erase(it);
    }
}

/**
   Remove from cached candidates any entry that contains the given guid

   @param[in]     guid Guid to remove from candidates cache
*/
void LFGQueue::RemoveFromCandidate(ObjectGuid guid)
{
    std::stringstream out;
    out << guid.GetRawValue();
    std::string strGuid = out.str();

    TC_LOG_DEBUG("lfg", "LFGQueue::RemoveFromCompatibles: Removing %s", guid.ToString().c_str());
    for (LfgCandidateContainer::iterator itNext = CandidateStore.begin(); itNext != CandidateStore.end();)
    {
        LfgCandidateContainer::iterator it = itNext++;
        if (std::string::npos != it->first.find(strGuid))  // Found, remove it
            CandidateStore.erase(it);
    }
}

/**
   Remove from cached candidates

   @param[in]     key key to remove from candidates
*/
void LFGQueue::RemoveCandidate(const std::string &key)
{
    LfgCandidateContainer::iterator it = CandidateStore.find(key);
    if (it != CandidateStore.end())
        CandidateStore.erase(it);
}

/**
   Stores the compatibility of a list of guids

   @param[in]     key String concatenation of guids (| used as separator)
   @param[in]     compatibles type of compatibility
*/
void LFGQueue::SetCompatibles(std::string const& key, LfgCompatibility compatibles)
{
    LfgCompatibilityData& data = CompatibleMapStore[key];
    data.compatibility = compatibles;
}

/**
   Stores a candidate to proposal composed from a list of guids

   @param[in]     key String concatenation of guids (| used as separator)
   @param[in]     candidate proposal
*/
void LFGQueue::SetCandidate(const std::string &key, const LfgCandidate &candidate)
{
    CandidateStore[key] = candidate;
}

void LFGQueue::SetCompatibilityData(std::string const& key, LfgCompatibilityData const& data)
{
    CompatibleMapStore[key] = data;
}

/**
   Get the compatibility of a group of guids

   @param[in]     key String concatenation of guids (| used as separator)
   @return LfgCompatibility type of compatibility
*/
LfgCompatibility LFGQueue::GetCompatibles(std::string const& key)
{
    LfgCompatibleContainer::iterator itr = CompatibleMapStore.find(key);
    if (itr != CompatibleMapStore.end())
        return itr->second.compatibility;

    return LFG_COMPATIBILITY_PENDING;
}

LfgCompatibilityData* LFGQueue::GetCompatibilityData(std::string const& key)
{
    LfgCompatibleContainer::iterator itr = CompatibleMapStore.find(key);
    if (itr != CompatibleMapStore.end())
        return &(itr->second);

    return NULL;
}

/**
   Get the compatibility of a group of guids

   @param[in]     key String concatenation of guids (| used as separator)
   @return Candidate type of compatibility
*/
LfgCandidate LFGQueue::GetCandidate(const std::string &key)
{
    return CandidateStore[key];
}

uint8 LFGQueue::FindGroups()
{
    uint8 proposals = 0;
    GuidList firstNew;

    bool duplicates = false; // @Workaround: if we find duplicates more than one time in the queue, quit (should never happen even with workaround, but want to make sure it doesn't go infinite loop)
    while (!newToQueueStore.empty())
    {
        ObjectGuid frontguid = newToQueueStore.front();
        TC_LOG_DEBUG("lfg", "LFGQueue::FindGroups: checking %s newToQueue(%u), currentQueue(%u)", frontguid.ToString().c_str(), uint32(newToQueueStore.size()), uint32(currentQueueStore.size()));
        firstNew.clear();
        firstNew.push_back(frontguid);

        std::string strGuids;
        GuidList temporalList = currentQueueStore;
        LfgCompatibility compatibles = FindNewGroups(firstNew, temporalList);

        switch (compatibles)
        {
            case LFG_COMPATIBLES_MATCH:
                strGuids = ConcatenateGuids(firstNew);
                break;
            case LFG_COMPATIBLES_BAD_ITEM_LEVEL:
                strGuids = FindBestCandidate(frontguid);
                break;
            case LFG_INCOMPATIBLES_DUPLICATE_PLAYER:
            {
                // Duplicate has been found and removed from queue
                if (!duplicates)
                    duplicates = true; // First duplicate found... re-test
                else
                    RemoveFromNewQueue(frontguid); // We found another duplicate in queue (should never happen)... Remove from new queue to avoid infinite loop

                continue;
            }
            default:
                break;
        }

        RemoveFromNewQueue(frontguid);

        if (!strGuids.empty())
        {
            ConvertCandidateToProposal(strGuids);
            RemoveFromCandidate(frontguid);
            ++proposals;
        }
        else
            AddToCurrentQueue(frontguid);                  // Lfg group not found, add this group to the queue.
    }
    return proposals;
}

/**
   Checks que main queue to try to form a Lfg group. Returns first match found (if any)

   @param[in]     check List of guids trying to match with other groups
   @param[in]     all List of all other guids in main queue to match against
   @return LfgCompatibility type of compatibility between groups
*/
LfgCompatibility LFGQueue::FindNewGroups(GuidList& check, GuidList& all)
{
    std::string strGuids = ConcatenateGuids(check);
    LfgCompatibility compatibles = GetCompatibles(strGuids);

    TC_LOG_DEBUG("lfg", "LFGQueue::FindNewGroup: (%s): %s - all(%s)", strGuids.c_str(), GetCompatibleString(compatibles), ConcatenateGuids(all).c_str());
    if (compatibles == LFG_COMPATIBILITY_PENDING) // Not previously cached, calculate
        compatibles = CheckCompatibility(check);

    switch (compatibles)
    {
        // Group is compatible but someone had proposal, check if proposal finished
        case LFG_COMPATIBLES_BAD_STATES:
            if (sLFGCoreMgr->AllQueued(check))
            {
                TC_LOG_DEBUG("lfg", "LFGQueue::FindNewGroup: (%s) compatibles (cached) changed from bad states to match", strGuids.c_str());
                SetCompatibles(strGuids, LFG_COMPATIBLES_MATCH);
                return LFG_COMPATIBLES_MATCH;
            }
            break;
        // Still need more players, keep checking all queued groups
        case LFG_COMPATIBLES_WITH_LESS_PLAYERS:
            while (!all.empty())
            {
                check.push_back(all.front());
                all.pop_front();
                LfgCompatibility subcompatibility = FindNewGroups(check, all);
                switch (subcompatibility)
                {
                    case LFG_COMPATIBLES_MATCH:
                    case LFG_INCOMPATIBLES_DUPLICATE_PLAYER:
                        return subcompatibility;
                    case LFG_COMPATIBLES_BAD_ITEM_LEVEL:
                        // Found a group but out of item level range... keep checking for a better group
                        compatibles = LFG_COMPATIBLES_BAD_ITEM_LEVEL;
                        break;
                    default:
                        break;
                }

                check.pop_back();
            }
            break;
        default:
            break;
    }

    return compatibles;
}

/**
   Check compatibilities between groups. If group is Matched proposal will be created

   @param[in]     check List of guids to check compatibilities
   @return LfgCompatibility type of compatibility
*/
LfgCompatibility LFGQueue::CheckCompatibility(GuidList check)
{
    std::string strGuids = ConcatenateGuids(check);
    LfgCandidate candidate;

    // Check for correct size
    if (check.size() > MAXGROUPSIZE || check.empty())
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s): Size wrong - Not compatibles", strGuids.c_str());
        return LFG_INCOMPATIBLES_WRONG_GROUP_SIZE;
    }

    // Check all-but-new compatiblitity
    if (check.size() > 2)
    {
        ObjectGuid frontGuid = check.front();
        check.pop_front();

        // Check all-but-new compatibilities (New, A, B, C, D) --> check(A, B, C, D)
        LfgCompatibility child_compatibles = CheckCompatibility(check);
        if (child_compatibles < LFG_COMPATIBLES_WITH_LESS_PLAYERS) // Group not compatible
        {
            TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) child %s not compatibles", strGuids.c_str(), ConcatenateGuids(check).c_str());
            SetCompatibles(strGuids, child_compatibles);
            return child_compatibles;
        }
        check.push_front(frontGuid);
    }

    // Check if more than one LFG group and number of players joining
    uint8 numPlayers = 0;
    uint8 numLfgGroups = 0;
    for (GuidList::const_iterator it = check.begin(); it != check.end() && numLfgGroups < 2 && numPlayers <= MAXGROUPSIZE; ++it)
    {
        ObjectGuid guid = *it;
        LfgQueueDataContainer::iterator itQueue = QueueDataStore.find(guid);
        if (itQueue == QueueDataStore.end())
        {
            TC_LOG_ERROR("lfg", "LFGQueue::CheckCompatibility: %s is not queued but listed as queued!", guid.ToString().c_str());
            RemoveFromQueue(guid);
            return LFG_COMPATIBILITY_PENDING;
        }

        // Store group so we don't need to call Mgr to get it later (if it's player group will be 0 otherwise would have joined as group)
        for (LfgRolesMap::const_iterator it2 = itQueue->second.roles.begin(); it2 != itQueue->second.roles.end(); ++it2)
            candidate.groups[it2->first] = itQueue->first.IsGroup() ? itQueue->first : ObjectGuid::Empty;

        numPlayers += itQueue->second.roles.size();

        if (sLFGCoreMgr->IsLfgGroup(guid))
        {
            if (!numLfgGroups)
                candidate.group = guid;
            ++numLfgGroups;
        }
    }

    // Group with less that MAXGROUPSIZE members always compatible
    if (check.size() == 1 && numPlayers != MAXGROUPSIZE)
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) sigle group. Compatibles", strGuids.c_str());
        LfgQueueDataContainer::iterator itQueue = QueueDataStore.find(check.front());

        LfgCompatibilityData data(LFG_COMPATIBLES_WITH_LESS_PLAYERS);
        data.roles = itQueue->second.roles;
        LFGCoreMgr::CheckGroupRoles(data.roles);

        UpdateBestCompatibleInQueue(itQueue, strGuids, data.roles);
        SetCompatibilityData(strGuids, data);
        return LFG_COMPATIBLES_WITH_LESS_PLAYERS;
    }

    if (numLfgGroups > 1)
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) More than one Lfggroup (%u)", strGuids.c_str(), numLfgGroups);
        SetCompatibles(strGuids, LFG_INCOMPATIBLES_MULTIPLE_LFG_GROUPS);
        return LFG_INCOMPATIBLES_MULTIPLE_LFG_GROUPS;
    }

    if (numPlayers > MAXGROUPSIZE)
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) Too much players (%u)", strGuids.c_str(), numPlayers);
        SetCompatibles(strGuids, LFG_INCOMPATIBLES_TOO_MUCH_PLAYERS);
        return LFG_INCOMPATIBLES_TOO_MUCH_PLAYERS;
    }

    // If it's single group no need to check for duplicate players, ignores, bad roles or bad dungeons as it's been checked before joining
    if (check.size() > 1)
    {
        for (GuidList::const_iterator it = check.begin(); it != check.end(); ++it)
        {
            LfgRolesMap const& roles = QueueDataStore[(*it)].roles;
            for (LfgRolesMap::const_iterator itRoles = roles.begin(); itRoles != roles.end(); ++itRoles)
            {
                LfgRolesMap::const_iterator itPlayer;
                for (itPlayer = candidate.roles.begin(); itPlayer != candidate.roles.end(); ++itPlayer)
                {
                    if (itRoles->first == itPlayer->first)
                    {
                        // @Workaround: Log duplicate player, remove from queue.
                        TC_LOG_ERROR("lfg", "LFGQueue::CheckCompatibility: ERROR! Player multiple times in queue! - Player: %s - Queued: %s - New: %s",
                            GetQueueInfoFor(itRoles->first, false).c_str(), GetQueueInfoFor(*it).c_str(), GetQueueInfoFor(*check.begin()).c_str());

                        return LFG_INCOMPATIBLES_DUPLICATE_PLAYER;
                    }

                    if (sLFGCoreMgr->HasIgnore(itRoles->first, itPlayer->first))
                        break;
                }

                if (itPlayer == candidate.roles.end())
                    candidate.roles[itRoles->first] = itRoles->second;
            }
        }

        if (uint8 playersize = numPlayers - candidate.roles.size())
        {
            TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) not compatible, %u players are ignoring each other", strGuids.c_str(), playersize);
            SetCompatibles(strGuids, LFG_INCOMPATIBLES_HAS_IGNORES);
            return LFG_INCOMPATIBLES_HAS_IGNORES;
        }

        LfgRolesMap debugRoles = candidate.roles;
        if (!LFGCoreMgr::CheckGroupRoles(candidate.roles))
        {
            TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) Roles not compatible%s",
                         strGuids.c_str(), debugRolesStringBuilder(debugRoles).c_str());
            SetCompatibles(strGuids, LFG_INCOMPATIBLES_NO_ROLES);
            return LFG_INCOMPATIBLES_NO_ROLES;
        }

        GuidList::iterator itguid = check.begin();
        candidate.dungeons = QueueDataStore[*itguid].dungeons;
        std::ostringstream o;
        o << ", " << itguid->GetRawValue() << ": (" << ConcatenateDungeons(candidate.dungeons) << ")";
        for (++itguid; itguid != check.end(); ++itguid)
        {
            LfgDungeonSet temporal;
            LfgDungeonSet &dungeons = QueueDataStore[*itguid].dungeons;
            o << ", " << itguid->GetRawValue() << ": (" << ConcatenateDungeons(dungeons) << ")";
            std::set_intersection(candidate.dungeons.begin(), candidate.dungeons.end(), dungeons.begin(), dungeons.end(), std::inserter(temporal, temporal.begin()));
            candidate.dungeons = temporal;
        }

        if (candidate.dungeons.empty())
        {
            TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) No compatible dungeons%s", strGuids.c_str(), o.str().c_str());
            SetCompatibles(strGuids, LFG_INCOMPATIBLES_NO_DUNGEONS);
            return LFG_INCOMPATIBLES_NO_DUNGEONS;
        }
    }
    else
    {
        ObjectGuid gguid = *check.begin();
        const LfgQueueData &queue = QueueDataStore[gguid];
        candidate.dungeons = queue.dungeons;
        candidate.roles = queue.roles;
        LFGCoreMgr::CheckGroupRoles(candidate.roles);          // assing new roles
    }

    // Enough players?
    if (numPlayers != MAXGROUPSIZE)
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) Compatibles but not enough players(%u)", strGuids.c_str(), numPlayers);
        LfgCompatibilityData data(LFG_COMPATIBLES_WITH_LESS_PLAYERS);
        data.roles = candidate.roles;

        for (GuidList::const_iterator itr = check.begin(); itr != check.end(); ++itr)
            UpdateBestCompatibleInQueue(QueueDataStore.find(*itr), strGuids, data.roles);

        SetCompatibilityData(strGuids, data);
        return LFG_COMPATIBLES_WITH_LESS_PLAYERS;
    }

    candidate.queues = check;
    candidate.isNew = numLfgGroups != 1 || sLFGCoreMgr->GetOldState(candidate.group) != LFG_STATE_DUNGEON;
    if (check.size() == 1)
    {
        candidate.avgILvl = sLFGCoreMgr->GetAvgILvl(*check.begin());
        SetCandidate(strGuids, candidate);
    }
    else
    {
        // Calculate average item level and difference between min and max
        uint16 minAvgLevel = 10000;
        uint16 maxAvgLevel = 0;
        uint16 minLevel = 10000;
        uint16 maxLevel = 0;
        uint16 avgLevel = 0;

        for (GuidList::const_iterator it = candidate.queues.begin(); it != candidate.queues.end(); ++it)
        {
            const LfgILvl &IL = sLFGCoreMgr->GetILvl(*it);
            if (IL.minLevel < minLevel)
                minLevel = IL.minLevel;

            if (IL.maxLevel > maxLevel)
                maxLevel = IL.maxLevel;

            if (IL.Level < minAvgLevel)
                minAvgLevel = IL.Level;

            if (IL.Level > maxAvgLevel)
                maxAvgLevel = IL.Level;

            avgLevel += uint16(IL.Level * QueueDataStore[*it].roles.size());
        }
        candidate.diffILvl = maxLevel - minLevel;
        candidate.avgILvl = uint16(avgLevel/candidate.roles.size());
        SetCandidate(strGuids, candidate);

        // Check group avg level
        uint16 maxdiff = sLFGCoreMgr->GetMaxILvlDiff();
        if (maxdiff && maxAvgLevel - minAvgLevel > maxdiff)
        {
            TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) ILevels too wide. min: %u, max: %u", strGuids.c_str(), minAvgLevel, maxAvgLevel);
            SetCompatibles(strGuids, LFG_COMPATIBLES_BAD_ITEM_LEVEL);
            return LFG_COMPATIBLES_BAD_ITEM_LEVEL;
        }
    }

    if (!sLFGCoreMgr->AllQueued(check))
    {
        TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) Group MATCH but can't create proposal!", strGuids.c_str());
        SetCompatibles(strGuids, LFG_COMPATIBLES_BAD_STATES);
        return LFG_COMPATIBLES_BAD_STATES;
    }

    TC_LOG_DEBUG("lfg", "LFGQueue::CheckCompatibility: (%s) MATCH! Group formed", strGuids.c_str());
    SetCompatibles(strGuids, LFG_COMPATIBLES_MATCH);
    return LFG_COMPATIBLES_MATCH;
}

void LFGQueue::UpdateQueueTimers(time_t currTime)
{
    TC_LOG_TRACE("lfg", "Updating queue timers...");
    for (LfgQueueDataContainer::iterator itQueue = QueueDataStore.begin(); itQueue != QueueDataStore.end(); ++itQueue)
    {
        LfgQueueData& queueinfo = itQueue->second;
        uint32 dungeonId = sLFGCoreMgr->GetLFGDungeonEntry(*sLFGCoreMgr->GetSelectedDungeons(itQueue->first).begin());
        uint32 queuedTime = uint32(currTime - queueinfo.joinTime);
        uint8 role = PLAYER_ROLE_NONE;
        int32 waitTime = -1;
        int32 wtTank = waitTimesTankStore[dungeonId].time;
        int32 wtHealer = waitTimesHealerStore[dungeonId].time;
        int32 wtDps = waitTimesDpsStore[dungeonId].time;
        int32 wtAvg = waitTimesAvgStore[dungeonId].time;

        for (LfgRolesMap::const_iterator itPlayer = queueinfo.roles.begin(); itPlayer != queueinfo.roles.end(); ++itPlayer)
            role |= itPlayer->second;
        role &= ~PLAYER_ROLE_LEADER;

        switch (role)
        {
            case PLAYER_ROLE_NONE:                                // Should not happen - just in case
                waitTime = -1;
                break;
            case PLAYER_ROLE_TANK:
                waitTime = wtTank;
                break;
            case PLAYER_ROLE_HEALER:
                waitTime = wtHealer;
                break;
            case PLAYER_ROLE_DAMAGE:
                waitTime = wtDps;
                break;
            default:
                waitTime = wtAvg;
                break;
        }

        if (queueinfo.bestCompatible.empty())
            FindBestCompatibleInQueue(itQueue);

        LfgQueueStatusData queueData(dungeonId, queueinfo.joinTime, queueinfo.queueId, waitTime, wtAvg,
            wtTank, wtHealer, wtDps, queuedTime, queueinfo.tanks, queueinfo.healers, queueinfo.dps);

        for (LfgRolesMap::const_iterator itPlayer = queueinfo.roles.begin(); itPlayer != queueinfo.roles.end(); ++itPlayer)
        {
            ObjectGuid pguid = itPlayer->first;
            sLFGCoreMgr->SendLfgQueueStatus(pguid, queueData);
        }
    }
}

time_t LFGQueue::GetJoinTime(ObjectGuid guid)
{
    return QueueDataStore[guid].joinTime;
}

std::string LFGQueue::FindBestCandidate(ObjectGuid guid)
{
    std::stringstream out;
    out << guid;
    std::string strGuid = out.str();

    TC_LOG_DEBUG("lfg", "LFGQueue::FindBestCandidate: Finding [%u]", guid.GetCounter());
    int32 diff = 10000;

    LfgCandidateContainer::const_iterator best = CandidateStore.end();
    for (LfgCandidateContainer::const_iterator it = CandidateStore.begin(); it != CandidateStore.end(); ++it)
        if (it->second.diffILvl < diff && it->first.find(strGuid) != std::string::npos)
        {
            diff = it->second.diffILvl;
            best = it;
        }

    return best == CandidateStore.end() ? "" : ConcatenateGuids(best->second.queues);
}

void LFGQueue::ConvertCandidateToProposal(std::string const& key)
{
    LfgCandidate const& candidate = GetCandidate(key);
    if (candidate.diffILvl == -1)
    {
        TC_LOG_ERROR("lfg", "LFGQueue::GetCandidates: No candidate found for (%s).", key.c_str());
        return;
    }

    if (candidate.dungeons.empty())
    {
        TC_LOG_ERROR("lfg", "LFGQueue::GetCandidates: Candidate (%s) with empty dungeons!", key.c_str());
        return;
    }

    // Create a new proposal
    LfgProposal proposal;
    proposal.cancelTime = time(NULL) + LFG_TIME_PROPOSAL;
    proposal.state = LFG_PROPOSAL_INITIATING;
    proposal.queues = candidate.queues;
    proposal.group = candidate.group;
    proposal.leader.Clear();
    proposal.isNew = candidate.isNew;
    proposal.dungeonId = Trinity::Containers::SelectRandomContainerElement(candidate.dungeons);

    bool leader = false;
    for (LfgRolesMap::const_iterator itRoles = candidate.roles.begin(); itRoles != candidate.roles.end(); ++itRoles)
    {
        // Assing new leader
        if (itRoles->second & PLAYER_ROLE_LEADER)
        {
            if (!leader || !proposal.leader || urand(0, 1))
                proposal.leader = itRoles->first;
            leader = true;
        }
        else if (!leader && (!proposal.leader || urand(0, 1)))
            proposal.leader = itRoles->first;

        // Assing player data and roles
        LfgProposalPlayer& data = proposal.players[itRoles->first];
        data.role = itRoles->second;
        data.group = candidate.groups.find(itRoles->first)->second;
        // FIXME - SPP Fill dungeons, comment, joinTime and queueId
        if (!candidate.isNew && data.group && data.group == candidate.group) // Player from existing group, autoaccept
            data.accept = LFG_ANSWER_AGREE;
    }

    // Mark proposal members as not queued, remove this candidate (but not remove queue data)
    for (GuidList::const_iterator itQueue = proposal.queues.begin(); itQueue != proposal.queues.end(); ++itQueue)
    {
        ObjectGuid guid = (*itQueue);
        RemoveFromNewQueue(guid);
        RemoveFromCurrentQueue(guid);
        RemoveCandidate(key);
    }

    // Update show order (tank - healer - dps)
    ObjectGuid tank;
    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        ObjectGuid guid = it->first;
        if (it->second.role & PLAYER_ROLE_DAMAGE)
            proposal.showorder.push_back(guid);
        else if (it->second.role & PLAYER_ROLE_HEALER)
            proposal.showorder.push_front(guid);
        else
            tank = guid;
    }
    proposal.showorder.push_front(tank);

    sLFGCoreMgr->AddProposal(proposal);
}

std::string LFGQueue::DumpQueueInfo() const
{
    uint32 players = 0;
    uint32 groups = 0;
    uint32 playersInGroup = 0;

    for (uint8 i = 0; i < 2; ++i)
    {
        GuidList const& queue = i ? newToQueueStore : currentQueueStore;
        for (GuidList::const_iterator it = queue.begin(); it != queue.end(); ++it)
        {
            ObjectGuid guid = *it;
            if (guid.IsGroup())
            {
                groups++;
                playersInGroup += sLFGCoreMgr->GetPlayerCount(guid);
            }
            else
                players++;
        }
    }
    std::ostringstream o;
    o << "Queued Players: " << players << " (in group: " << playersInGroup << ") Groups: " << groups << "\n";
    return o.str();
}

std::string LFGQueue::DumpCompatibleInfo(bool full /* = false */) const
{
    std::ostringstream o;
    o << "Compatible Map size: " << CompatibleMapStore.size() << "\n";
    if (full)
        for (LfgCompatibleContainer::const_iterator itr = CompatibleMapStore.begin(); itr != CompatibleMapStore.end(); ++itr)
            o << "(" << itr->first << "): " << GetCompatibleString(itr->second.compatibility) << "\n";

    return o.str();
}

void LFGQueue::FindBestCompatibleInQueue(LfgQueueDataContainer::iterator itrQueue)
{
    TC_LOG_DEBUG("lfg", "LFGQueue::FindBestCompatibleInQueue: %" PRIu64, itrQueue->first);
    std::ostringstream o;
    o << itrQueue->first.GetRawValue();
    std::string sguid = o.str();

    for (LfgCompatibleContainer::const_iterator itr = CompatibleMapStore.begin(); itr != CompatibleMapStore.end(); ++itr)
        if (itr->second.compatibility == LFG_COMPATIBLES_WITH_LESS_PLAYERS &&
            std::string::npos != itr->first.find(sguid))
        {
            UpdateBestCompatibleInQueue(itrQueue, itr->first, itr->second.roles);
        }
}

void LFGQueue::UpdateBestCompatibleInQueue(LfgQueueDataContainer::iterator itrQueue, std::string const& key, LfgRolesMap const& roles)
{
    LfgQueueData& queueData = itrQueue->second;

    uint8 storedSize = queueData.bestCompatible.empty() ? 0 :
        std::count(queueData.bestCompatible.begin(), queueData.bestCompatible.end(), '|') + 1;

    uint8 size = std::count(key.begin(), key.end(), '|') + 1;

    if (size <= storedSize)
        return;

    TC_LOG_DEBUG("lfg", "LFGQueue::UpdateBestCompatibleInQueue: Changed (%s) to (%s) as best compatible group for %" PRIu64,
        queueData.bestCompatible.c_str(), key.c_str(), itrQueue->first);

    queueData.bestCompatible = key;
    queueData.tanks = LFG_TANKS_NEEDED;
    queueData.healers = LFG_HEALERS_NEEDED;
    queueData.dps = LFG_DPS_NEEDED;
    for (LfgRolesMap::const_iterator it = roles.begin(); it != roles.end(); ++it)
    {
        uint8 role = it->second;
        if (role & PLAYER_ROLE_TANK)
            --queueData.tanks;
        else if (role & PLAYER_ROLE_HEALER)
            --queueData.healers;
        else
            --queueData.dps;
    }
}

std::string LFGQueue::GetQueueInfoFor(ObjectGuid guid, bool addQueueInfo)
{
    std::ostringstream o;
    o << "Type: ";

    if (guid.IsPlayer())
        o << "Player" << " (Group: " << sLFGCoreMgr->GetGroup(guid) << ")";
    else
    {
        o << "Group " << " Players: (";

        GuidSet const& players = sLFGCoreMgr->GetPlayers(guid);
        if (!players.empty())
        {
            GuidSet::const_iterator it = players.begin();
            o << (*it);
            for (++it; it != players.end(); ++it)
                o << ", " << (*it);
        }
        o << ")";
    }

    o << " State: " << sLFGCoreMgr->GetState(guid)
      << " Old State:" << sLFGCoreMgr->GetOldState(guid);

    if (addQueueInfo)
    {
        o << "Queued Players: (";

        LfgQueueDataContainer::const_iterator it = QueueDataStore.find(guid);
        if (it != QueueDataStore.end())
        {
            LfgRolesMap const& roles = it->second.roles;

            if (!roles.empty())
            {
                LfgRolesMap::const_iterator it = roles.begin();
                o << it->first.GetCounter();
                for (++it; it != roles.end(); ++it)
                    o << it->first.GetCounter();
            }
        }

        o << ")";
    }

    return o.str().c_str();
}

} // namespace lfg
