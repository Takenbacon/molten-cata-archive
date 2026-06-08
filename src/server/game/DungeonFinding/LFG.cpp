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

#include "LFG.h"
#include "Language.h"
#include "ObjectMgr.h"
#include "LFGGroupData.h"
#include "LFGPlayerData.h"
#include "World.h"

namespace lfg
{

std::string ConcatenateDungeons(LfgDungeonSet const& dungeons)
{
    std::string dungeonstr = "";
    if (!dungeons.empty())
    {
        std::ostringstream o;
        LfgDungeonSet::const_iterator it = dungeons.begin();
        o << (*it);
        for (++it; it != dungeons.end(); ++it)
            o << ", " << uint32(*it);
        dungeonstr = o.str();
    }
    return dungeonstr;
}

std::string GetRolesString(uint8 roles)
{
    std::string rolesstr = "";

    if (roles & PLAYER_ROLE_TANK)
        rolesstr.append(sObjectMgr->GetTrinityStringForDBCLocale(LANG_LFG_ROLE_TANK));

    if (roles & PLAYER_ROLE_HEALER)
    {
        if (!rolesstr.empty())
            rolesstr.append(", ");
        rolesstr.append(sObjectMgr->GetTrinityStringForDBCLocale(LANG_LFG_ROLE_HEALER));
    }

    if (roles & PLAYER_ROLE_DAMAGE)
    {
        if (!rolesstr.empty())
            rolesstr.append(", ");
        rolesstr.append(sObjectMgr->GetTrinityStringForDBCLocale(LANG_LFG_ROLE_DAMAGE));
    }

    if (roles & PLAYER_ROLE_LEADER)
    {
        if (!rolesstr.empty())
            rolesstr.append(", ");
        rolesstr.append(sObjectMgr->GetTrinityStringForDBCLocale(LANG_LFG_ROLE_LEADER));
    }

    if (rolesstr.empty())
        rolesstr.append(sObjectMgr->GetTrinityStringForDBCLocale(LANG_LFG_ROLE_NONE));

    return rolesstr;
}

std::string GetStateString(LfgState state)
{
    int32 entry = LANG_LFG_ERROR;
    switch (state)
    {
        case LFG_STATE_NONE:
            entry = LANG_LFG_STATE_NONE;
            break;
        case LFG_STATE_ROLECHECK:
            entry = LANG_LFG_STATE_ROLECHECK;
            break;
        case LFG_STATE_QUEUED:
            entry = LANG_LFG_STATE_QUEUED;
            break;
        case LFG_STATE_PROPOSAL:
            entry = LANG_LFG_STATE_PROPOSAL;
            break;
        case LFG_STATE_DUNGEON:
            entry = LANG_LFG_STATE_DUNGEON;
            break;
        case LFG_STATE_BOOT:
            entry = LANG_LFG_STATE_BOOT;
            break;
        case LFG_STATE_FINISHED_DUNGEON:
            entry = LANG_LFG_STATE_FINISHED_DUNGEON;
            break;
        case LFG_STATE_RAIDBROWSER:
            entry = LANG_LFG_STATE_RAIDBROWSER;
            break;
    }

    return std::string(sObjectMgr->GetTrinityStringForDBCLocale(entry));
}

LFGBaseMgr::LFGBaseMgr(std::string const& _name):
    m_options(sWorld->getIntConfig(CONFIG_LFG_OPTIONSMASK)), name(_name) { }

LFGBaseMgr::~LFGBaseMgr() { }

void LFGBaseMgr::LoadLFGDungeons(bool reload /* = false */)
{
    uint32 oldMSTime = getMSTime();

    if (reload)
    {
        CachedDungeonMapStore.clear();
        LfgDungeonStore.clear();
    }

    QueryResult result = WorldDatabase.Query("SELECT id, name, map, type, difficulty, expansion, min, max, grouptype, flags, itemlevel, x, y, z, o FROM lfg_dungeon_dbcs");

    if (!result)
    {
        TC_LOG_ERROR("server.loading", ">> Loaded 0 lfg entrance positions. DB table `lfg_dungeon_dbcs` is empty!");
        return;
    }

    uint32 count = 0;

    do
    {
        Field* fields = result->Fetch();

        uint32 dungeonId = fields[0].GetUInt32();
        LFGDungeonData& dungeon = LfgDungeonStore[dungeonId];
        dungeon.id = dungeonId;
        dungeon.name = fields[1].GetCString();
        dungeon.map = fields[2].GetUInt16();
        dungeon.type = fields[3].GetUInt8();
        dungeon.difficulty = Difficulty(fields[4].GetUInt8());
        dungeon.expansion = fields[5].GetUInt8();
        dungeon.minlevel = fields[6].GetUInt8();
        dungeon.maxlevel = fields[7].GetUInt8();
        dungeon.group = fields[8].GetUInt8();
        dungeon.seasonal = (fields[9].GetUInt16() & LFG_FLAG_SEASONAL) != 0;
        dungeon.itemlevel = fields[10].GetUInt16();
        dungeon.x = fields[11].GetFloat();
        dungeon.y = fields[12].GetFloat();
        dungeon.z = fields[13].GetFloat();
        dungeon.o = fields[14].GetFloat();

        // No teleport coords in database, load from areatriggers
        if (dungeon.type != LFG_TYPE_RANDOM && dungeon.x == 0.0f && dungeon.y == 0.0f && dungeon.z == 0.0f)
        {
            AreaTriggerStruct const* at = sObjectMgr->GetMapEntranceTrigger(dungeon.map);
            if (!at)
            {
                TC_LOG_ERROR(GetLogger("loading"), "LoadLFGDungeons: Failed to load dungeon %s, cant find areatrigger for map %u", dungeon.name.c_str(), dungeon.map);
                continue;
            }

            dungeon.map = at->target_mapId;
            dungeon.x = at->target_X;
            dungeon.y = at->target_Y;
            dungeon.z = at->target_Z;
            dungeon.o = at->target_Orientation;
        }

        ++count;
        if (dungeon.type != LFG_TYPE_RANDOM)
        {
            CachedDungeonMapStore[dungeon.group].insert(dungeon.id);
            // Hack for "Random Hour of Twilight Heroic" dungeons (Included in more than one group)
            if (dungeon.id == 435 || dungeon.id == 437 || dungeon.id == 439)
                CachedDungeonMapStore[33].insert(dungeon.id);
        }

        CachedDungeonMapStore[0].insert(dungeon.id);
    }
    while (result->NextRow());

    TC_LOG_INFO(GetLogger("loading"), ">> Loaded %u lfg dungeon in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}


bool LFGBaseMgr::selectedRandomLfgDungeon(ObjectGuid guid)
{
    if (GetState(guid) != LFG_STATE_NONE)
    {
        LfgDungeonSet const& dungeons = GetSelectedDungeons(guid);
        if (!dungeons.empty())
        {
             LFGDungeonData const* dungeon = GetLFGDungeon(*dungeons.begin());
             if (dungeon && (dungeon->type == LFG_TYPE_RANDOM || dungeon->seasonal))
                 return true;
        }
    }

    return false;
}

bool LFGBaseMgr::inLfgDungeonMap(ObjectGuid guid, uint32 map, Difficulty difficulty)
{
    if (!guid.IsGroup())
        guid = GetGroup(guid);

    if (uint32 dungeonId = GetDungeon(guid, true))
        if (LFGDungeonData const* dungeon = GetLFGDungeon(dungeonId))
            if (uint32(dungeon->map) == map && dungeon->difficulty == difficulty)
                return true;

    return false;
}

uint8 LFGBaseMgr::GetDungeonLevel(uint32 map, Difficulty difficulty)
{
    for (LFGDungeonContainer::const_iterator itr = LfgDungeonStore.begin(); itr != LfgDungeonStore.end(); ++itr)
        if (uint32(itr->second.map) == map && itr->second.difficulty == difficulty)
            return itr->second.minlevel;

    return 0;
}

uint32 LFGBaseMgr::GetLFGDungeonEntry(uint32 id)
{
    if (id)
        if (LFGDungeonData const* dungeon = GetLFGDungeon(id))
            return dungeon->Entry();

    return 0;
}

LFGDungeonData const* LFGBaseMgr::GetLFGDungeon(uint32 id)
{
    LFGDungeonContainer::const_iterator itr = LfgDungeonStore.find(id);
    if (itr != LfgDungeonStore.end())
        return &(itr->second);

    return NULL;
}

LfgDungeonSet const& LFGBaseMgr::GetDungeonsByRandom(uint32 randomdungeon)
{
    uint32 group = 0;

    if (randomdungeon)
    {
        if (LFGDungeonData const* dungeon = GetLFGDungeon(randomdungeon))
            group = dungeon->group;
    }

    return CachedDungeonMapStore[group];
}

LfgType LFGBaseMgr::GetDungeonType(uint32 dungeonId)
{
    LFGDungeonData const* dungeon = GetLFGDungeon(dungeonId);
    if (!dungeon)
        return LFG_TYPE_NONE;

    return LfgType(dungeon->type);
}

bool LFGBaseMgr::IsLfgGroup(ObjectGuid guid)
{
    return guid && guid.IsGroup() && GroupsStore[guid].IsLfgGroup();
}

bool LFGBaseMgr::AllQueued(GuidList const& check)
{
    if (check.empty())
        return false;

    for (GuidList::const_iterator it = check.begin(); it != check.end(); ++it)
        if (GetState(*it) != LFG_STATE_QUEUED)
            return false;
    return true;
}

bool LFGBaseMgr::CheckGroupRoles(LfgRolesMap& groles)
{
    if (groles.empty())
        return false;

    uint8 damage = 0;
    uint8 tank = 0;
    uint8 healer = 0;

    for (LfgRolesMap::iterator it = groles.begin(); it != groles.end(); ++it)
    {
        uint8 role = it->second & ~PLAYER_ROLE_LEADER;
        if (role == PLAYER_ROLE_NONE)
            return false;

        if (role & PLAYER_ROLE_DAMAGE)
        {
            if (role != PLAYER_ROLE_DAMAGE)
            {
                it->second -= PLAYER_ROLE_DAMAGE;
                if (CheckGroupRoles(groles))
                    return true;
                it->second += PLAYER_ROLE_DAMAGE;
            }
            else if (damage == LFG_DPS_NEEDED)
                return false;
            else
                damage++;
        }

        if (role & PLAYER_ROLE_HEALER)
        {
            if (role != PLAYER_ROLE_HEALER)
            {
                it->second -= PLAYER_ROLE_HEALER;
                if (CheckGroupRoles(groles))
                    return true;
                it->second += PLAYER_ROLE_HEALER;
            }
            else if (healer == LFG_HEALERS_NEEDED)
                return false;
            else
                healer++;
        }

        if (role & PLAYER_ROLE_TANK)
        {
            if (role != PLAYER_ROLE_TANK)
            {
                it->second -= PLAYER_ROLE_TANK;
                if (CheckGroupRoles(groles))
                    return true;
                it->second += PLAYER_ROLE_TANK;
            }
            else if (tank == LFG_TANKS_NEEDED)
                return false;
            else
                tank++;
        }
    }
    return (tank + healer + damage) == uint8(groles.size());
}

uint32 LFGBaseMgr::GetOptions()
{
    return m_options;
}

bool LFGBaseMgr::isOptionEnabled(uint32 option)
{
    return m_options & option;
}

LfgLockMap const& LFGBaseMgr::GetLockedDungeons(ObjectGuid guid)
{
    TC_LOG_TRACE(GetLogger("data.player"), "GetLockedDungeons: [%u]", guid.GetCounter());
    return PlayersStore[guid].GetLockedDungeons();
}

LfgDungeonSet const& LFGBaseMgr::GetSelectedDungeons(ObjectGuid guid)
{
    TC_LOG_TRACE(GetLogger("data.player"), "GetSelectedDungeons: [%u]", guid.GetCounter());
    return PlayersStore[guid].GetSelectedDungeons();
}

LfgState LFGBaseMgr::GetState(ObjectGuid guid)
{
    LfgState state;
    if (guid.IsGroup())
    {
        state = GroupsStore[guid].GetState();
        TC_LOG_TRACE(GetLogger("data.group"), "GetState: [%u] = %u", guid.GetCounter(), state);
    }
    else
    {
        state = PlayersStore[guid].GetState();
        TC_LOG_TRACE(GetLogger("data.player"), "GetState: [%u] = %u", guid.GetCounter(), state);
    }

    return state;
}

LfgState LFGBaseMgr::GetOldState(ObjectGuid guid)
{
    LfgState state;
    if (guid.IsGroup())
    {
        state = GroupsStore[guid].GetOldState();
        TC_LOG_TRACE(GetLogger("data.group"), "GetOldState: [%u] = %u", guid.GetCounter(), state);
    }
    else
    {
        state = PlayersStore[guid].GetOldState();
        TC_LOG_TRACE(GetLogger("data.player"), "GetOldState: [%u] = %u", guid.GetCounter(), state);
    }

    return state;
}

uint32 LFGBaseMgr::GetDungeon(ObjectGuid guid, bool asId /*= true */)
{
    uint32 dungeon = GroupsStore[guid].GetDungeon(asId);
    TC_LOG_TRACE(GetLogger("data.group"), "GetDungeon: [%u] asId: %u = %u", guid.GetCounter(), asId, dungeon);
    return dungeon;
}

uint32 LFGBaseMgr::GetDungeonMapId(ObjectGuid guid)
{
    uint32 dungeonId = GroupsStore[guid].GetDungeon(true);
    uint32 mapId = 0;
    if (dungeonId)
        if (LFGDungeonData const* dungeon = GetLFGDungeon(dungeonId))
            mapId = dungeon->map;

    TC_LOG_TRACE(GetLogger("data.group"), "GetDungeonMapId: [%u] = %u (DungeonId = %u)", guid.GetCounter(), mapId, dungeonId);
    return mapId;
}

uint8 LFGBaseMgr::GetRoles(ObjectGuid guid)
{
    uint8 roles = PlayersStore[guid].GetRoles();
    TC_LOG_TRACE(GetLogger("data.player"), "GetRoles: [%u] = %u", guid.GetCounter(), roles);
    return roles;
}

const std::string& LFGBaseMgr::GetComment(ObjectGuid guid)
{
    TC_LOG_TRACE(GetLogger("data.player"), "GetComment: [%u] = %s", guid.GetCounter(), PlayersStore[guid].GetComment().c_str());
    return PlayersStore[guid].GetComment();
}

uint8 LFGBaseMgr::GetKicksLeft(ObjectGuid guid)
{
    uint8 kicks = GroupsStore[guid].GetKicksLeft();
    TC_LOG_TRACE(GetLogger("data.group"), "GetKicksLeft: [%u] = %u", guid.GetCounter(), kicks);
    return kicks;
}

void LFGBaseMgr::RestoreState(ObjectGuid guid, char const* debugMsg)
{
    if (guid.IsGroup())
    {
        LfgGroupData& data = GroupsStore[guid];
        TC_LOG_TRACE(GetLogger("data.group"), "RestoreState: Group: [%u] (%s) State: %s, oldState: %s",
                     guid.GetCounter(), debugMsg, GetStateString(data.GetState()).c_str(),
                     GetStateString(data.GetOldState()).c_str());

        data.RestoreState();
    }
    else
    {
        LfgPlayerData& data = PlayersStore[guid];
        TC_LOG_TRACE(GetLogger("data.player"), "RestoreState: Player: [%u] (%s) State: %s, oldState: %s",
                     guid.GetCounter(), debugMsg, GetStateString(data.GetState()).c_str(),
                     GetStateString(data.GetOldState()).c_str());

        data.RestoreState();
    }
}

time_t LFGBaseMgr::GetJoinTime(ObjectGuid guid)
{
    time_t data = 0;
    if (guid.IsGroup())
    {
        data = GroupsStore[guid].GetJoinTime();
        TC_LOG_TRACE(GetLogger("data.group"), "GetJoinTime: [%u] time: %u", guid.GetCounter(), uint32(data));
    }
    else
    {
        data = PlayersStore[guid].GetJoinTime();
        TC_LOG_TRACE(GetLogger("data.player"), "GetJoinTime: [%u] time: %u", guid.GetCounter(), uint32(data));
    }

    return data;
}

uint32 LFGBaseMgr::GetQueueId(ObjectGuid guid)
{
    uint32 queueId = 0;
    if (guid.IsGroup())
    {
        queueId = GroupsStore[guid].GetQueueId();
        TC_LOG_TRACE(GetLogger("data.group"), "GetQueueId: [%u] queueId: %u", guid.GetCounter(), queueId);
    }
    else
    {
        queueId = PlayersStore[guid].GetQueueId();
        TC_LOG_TRACE(GetLogger("data.player"), "GetQueueId: [%u] queueId: %u", guid.GetCounter(), queueId);
    }

    return queueId;
}

uint8 LFGBaseMgr::GetTeam(ObjectGuid guid)
{
    uint8 team = PlayersStore[guid].GetTeam();
    TC_LOG_TRACE(GetLogger("data.player"), "GetTeam: [%u] team: %u", guid.GetCounter(), team);

    return team;
}

ObjectGuid LFGBaseMgr::GetGroup(ObjectGuid guid)
{
    ObjectGuid group = PlayersStore[guid].GetGroup();
    TC_LOG_TRACE(GetLogger("data.player"), "GetGroup: [%u] group: %u", guid.GetCounter(), group.GetCounter());

    return group;
}

uint16 LFGBaseMgr::GetAvgILvl(ObjectGuid guid)
{
    uint16 ilevel = PlayersStore[guid].GetILevel();
    TC_LOG_TRACE(GetLogger("data.player"), "GetAvgILvl: [%u] avg Level: %u", guid.GetCounter(), ilevel);

    return ilevel;
}

LfgILvl LFGBaseMgr::GetILvl(ObjectGuid guid)
{
    LfgILvl lvl = GroupsStore[guid].GetILvl();
    TC_LOG_TRACE(GetLogger("data.group"), "GetILvl: [%u], Level: %u, minLevel: %u, maxLevel: %u", guid.GetCounter(), lvl.Level, lvl.minLevel, lvl.maxLevel);

    return lvl;
}

GuidSet const& LFGBaseMgr::GetPlayers(ObjectGuid guid)
{
    TC_LOG_TRACE(GetLogger("data.group"), "GetPlayers: [%u]", guid.GetCounter());

    return GroupsStore[guid].GetPlayers();
}

uint8 LFGBaseMgr::GetPlayerCount(ObjectGuid guid)
{
    uint8 count = GroupsStore[guid].GetPlayerCount();
    TC_LOG_TRACE(GetLogger("data.group"), "GetPlayerCount: [%u] = %u", guid.GetCounter(), count);

    return count;
}

ObjectGuid LFGBaseMgr::GetLeader(ObjectGuid guid)
{
    ObjectGuid leader = GroupsStore[guid].GetLeader();
    TC_LOG_TRACE(GetLogger("data.group"), "GetLeader: [%u] = %u", guid.GetCounter(), leader.GetCounter());

    return leader;
}

void LFGBaseMgr::RemovePlayerData(ObjectGuid guid, bool update /* = true */)
{
    TC_LOG_TRACE(GetLogger("data.player"), "RemovePlayerData: [%u]", guid.GetCounter());
    LfgPlayerDataContainer::iterator it = PlayersStore.find(guid);
    if (it != PlayersStore.end())
        PlayersStore.erase(it);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_REMOVE_PLAYER);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::RemoveGroupData(ObjectGuid guid, bool update /* = true */)
{
    TC_LOG_TRACE(GetLogger("data.group"), "RemoveGroupData: [%u]", guid.GetCounter());
    LfgGroupDataContainer::iterator it = GroupsStore.find(guid);
    if (it == GroupsStore.end())
        return;

    GroupsStore.erase(it);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_REMOVE_GROUP);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetState(ObjectGuid guid, LfgState state, bool update /* = true */)
{
    ASSERT(guid);
    if (guid.IsGroup())
    {
        LfgGroupData& data = GroupsStore[guid];
        TC_LOG_TRACE(GetLogger("data.group"), "SetState: Group: [%u] newState: %s, previous: %s, oldState: %s",
                     guid.GetCounter(), GetStateString(state).c_str(),
                     GetStateString(data.GetState()).c_str(),
                     GetStateString(data.GetOldState()).c_str());

        data.SetState(state);
    }
    else
    {
        LfgPlayerData& data = PlayersStore[guid];
        TC_LOG_TRACE(GetLogger("data.player"), "SetState: Player: [%u] newState: %s, previous: %s, oldState: %s",
                     guid.GetCounter(), GetStateString(state).c_str(),
                     GetStateString(data.GetState()).c_str(),
                     GetStateString(data.GetOldState()).c_str());

        data.SetState(state);
    }

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_STATE)
             << uint8(state);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetLeader(ObjectGuid gguid, ObjectGuid leader, bool update /* = true */)
{
    ASSERT(gguid && leader);
    TC_LOG_TRACE(GetLogger("data.group"), "SetLeader: [%u] Leader: %u", gguid.GetCounter(), leader.GetCounter());
    GroupsStore[gguid].SetLeader(leader);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 17);
        data << uint64(gguid)
             << uint8(LFG_SETDATAFLAGS_LEADER)
             << uint64(leader);

        SendLfgPacket(data);
    }
}

uint8 LFGBaseMgr::RemovePlayerFromGroup(ObjectGuid gguid, ObjectGuid guid, bool update /* = true */)
{
    ASSERT(guid && gguid);
    TC_LOG_TRACE(GetLogger("data.group"), "RemovePlayerFromGroup: [%u] guid: %u", gguid.GetCounter(), guid.GetCounter());
    uint8 players = GroupsStore[gguid].RemovePlayer(guid);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 8);
        data << uint64(gguid)
             << uint8(LFG_SETDATAFLAGS_DEL_PLAYER)
             << uint64(guid);

        SendLfgPacket(data);
    }

    return players;
}

void LFGBaseMgr::AddPlayerToGroup(ObjectGuid gguid, ObjectGuid guid, bool update /* = true */)
{
    ASSERT(guid && gguid);
    TC_LOG_TRACE(GetLogger("data.group"), "AddPlayerToGroup: [%u] guid: %u", gguid.GetCounter(), guid.GetCounter());
    GroupsStore[gguid].AddPlayer(guid);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 8);
        data << uint64(gguid)
             << uint8(LFG_SETDATAFLAGS_ADD_PLAYER)
             << uint64(guid);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetAvgILvl(ObjectGuid guid, uint16 ilevel, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE(GetLogger("data.player"), "SetAvgILvl: [%u] iLevel: %u", guid.GetCounter(), ilevel);
    PlayersStore[guid].SetILevel(ilevel);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 2);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_AVG_ILVL)
             << uint16(ilevel);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetILvl(ObjectGuid guid, LfgILvl& IL, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetILvl: [%u] iLevel: %u", guid.GetCounter(), IL.Level);
    GroupsStore[guid].SetILvl(IL);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 2);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_SET_ILVL)
             << uint16(IL.Level);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetDungeon(ObjectGuid guid, uint32 dungeon, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetDungeon: [%u] dungeon %u", guid.GetCounter(), dungeon);
    GroupsStore[guid].SetDungeon(dungeon);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 4);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_DUNGEON)
             << uint32(dungeon);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::DecreaseKicksLeft(ObjectGuid guid, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::DecreaseKicksLeft: [%u]", guid.GetCounter());
    GroupsStore[guid].DecreaseKicksLeft();

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_KICKSLEFT);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetQueueId(ObjectGuid guid, uint32 queueId, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetQueueId: [%u] queueId: %u", guid.GetCounter(), queueId);
    if (guid.IsGroup())
        GroupsStore[guid].SetQueueId(queueId);
    else
        PlayersStore[guid].SetQueueId(queueId);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 4);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_QUEUE_ID)
             << uint32(queueId);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetJoinTime(ObjectGuid guid, time_t time, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetJoinTime: [%u] time: %u", guid.GetCounter(), uint32(time));
    if (guid.IsGroup())
        GroupsStore[guid].SetJoinTime(time);
    else
        PlayersStore[guid].SetJoinTime(time);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 4);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_JOIN_TIME)
             << uint32(time);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetTeam(ObjectGuid guid, uint8 team, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetTeam: [%u] team: %u", guid.GetCounter(), team);
    PlayersStore[guid].SetTeam(team);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_TEAM)
             << uint8(team);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetGroup(ObjectGuid guid, ObjectGuid group, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetGroup: [%u] group: %u", guid.GetCounter(), group.GetCounter());
    PlayersStore[guid].SetGroup(group);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 8);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_GROUP)
             << uint64(group);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetRoles(ObjectGuid guid, uint8 roles, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetRoles: [%u] roles: %u", guid.GetCounter(), roles);
    PlayersStore[guid].SetRoles(roles);

    if (update)
    {
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 1);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_ROLES)
             << uint8(roles);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetComment(ObjectGuid guid, std::string const& comment, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetComment: [%u] comment: %s", guid.GetCounter(), comment.c_str());
    PlayersStore[guid].SetComment(comment);

    if (update)
    {
        uint8 size = comment.size();
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + size);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_COMMENT);
        if (!size)
            data << uint8(0);
        else
            data << comment;

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetSelectedDungeons(ObjectGuid guid, LfgDungeonSet const& dungeons, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetSelectedDungeons: [%u] Dungeons: %s", guid.GetCounter(), ConcatenateDungeons(dungeons).c_str());
    PlayersStore[guid].SetSelectedDungeons(dungeons);

    if (update)
    {
        uint8 size = dungeons.size();
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 1 + size * 4);
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_SELECTED_DUNGEONS)
             << uint8(size);

        for (LfgDungeonSet::const_iterator itr = dungeons.begin(); itr != dungeons.end(); ++itr)
            data << uint32(*itr);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::SetLockedDungeons(ObjectGuid guid, LfgLockMap const& lock, bool update /* = true */)
{
    ASSERT(guid);
    TC_LOG_TRACE("lfg", "LFGBaseMgr::SetLockedDungeons: [%u]", guid.GetCounter());
    PlayersStore[guid].SetLockedDungeons(lock);

    if (update)
    {
        uint8 size = lock.size();
        WorldPacket data(SS2S_LFG_SET_DATA, 8 + 1 + 1 + size * (4 + 8));
        data << uint64(guid)
             << uint8(LFG_SETDATAFLAGS_LOCKED_DUNGEONS)
             << uint8(size);

        for (LfgLockMap::const_iterator itr = lock.begin(); itr != lock.end(); ++itr)
            data << uint32(itr->first) << uint64(itr->second);

        SendLfgPacket(data);
    }
}

void LFGBaseMgr::HandleLfgSetData(WorldPacket& recvData)
{
    ObjectGuid guid;
    uint8 flags;
    recvData >> guid >> flags;

    switch (LfgSetDataFlags(flags))
    {
        case LFG_SETDATAFLAGS_STATE:
        {
            uint8 state;
            recvData >> state;
            SetState(guid, LfgState(state), false);
            break;
        }
        case LFG_SETDATAFLAGS_LEADER:
        {
            ObjectGuid leader;
            recvData >> leader;
            SetLeader(guid, leader, false);
            break;
        }
        case LFG_SETDATAFLAGS_ADD_PLAYER:
        {
            ObjectGuid player;
            recvData >> player;
            AddPlayerToGroup(guid, player, false);
            break;
        }
        case LFG_SETDATAFLAGS_DEL_PLAYER:
        {
            ObjectGuid player;
            recvData >> player;
            RemovePlayerFromGroup(guid, player, false);
            break;
        }
        case LFG_SETDATAFLAGS_SET_PLAYERS:
        {
            uint8 size;
            recvData >> size;
            for (uint8 i = 0; i < size; ++i)
            {
                ObjectGuid player;
                recvData >> player;
                AddPlayerToGroup(guid, player, false);
            }
            break;
        }
        case LFG_SETDATAFLAGS_SET_ILVL:
        {
            uint16 level;
            recvData >> level;
            LfgILvl IL;
            IL.Level = level;
            IL.maxLevel = IL.Level;
            IL.minLevel = IL.Level;
            SetILvl(guid, IL, false);
            break;
        }
        case LFG_SETDATAFLAGS_AVG_ILVL:
        {
            uint16 level;
            recvData >> level;
            SetAvgILvl(guid, level, false);
            break;
        }
        case LFG_SETDATAFLAGS_DUNGEON:
        {
            uint32 dungeonId;
            recvData >> dungeonId;
            SetDungeon(guid, dungeonId, false);
            break;
        }
        case LFG_SETDATAFLAGS_KICKSLEFT:
            DecreaseKicksLeft(guid, false);
            break;
        case LFG_SETDATAFLAGS_QUEUE_ID:
        {
            uint32 queueId;
            recvData >> queueId;
            SetQueueId(guid, queueId, false);
            break;
        }
        case LFG_SETDATAFLAGS_JOIN_TIME:
        {
            uint32 joinTime;
            recvData >> joinTime;
            SetJoinTime(guid, joinTime, false);
            break;
        }
        case LFG_SETDATAFLAGS_TEAM:
        {
            uint8 team;
            recvData >> team;
            SetTeam(guid, team, false);
            break;
        }
        case LFG_SETDATAFLAGS_GROUP:
        {
            ObjectGuid group;
            recvData >> group;
            SetGroup(guid, group, false);
            break;
        }
        case LFG_SETDATAFLAGS_ROLES:
        {
            uint8 roles;
            recvData >> roles;
            SetRoles(guid, roles, false);
            break;
        }
        case LFG_SETDATAFLAGS_COMMENT:
        {
            std::string comment;
            recvData >> comment;
            SetComment(guid, comment, false);
            break;
        }
        case LFG_SETDATAFLAGS_SELECTED_DUNGEONS:
        {
            uint8 size;
            recvData >> size;
            LfgDungeonSet dungeons;
            for (uint8 i = 0; i < size; ++i)
            {
                uint32 dungeonId;
                recvData >> dungeonId;
                dungeons.insert(dungeonId);
            }
            SetSelectedDungeons(guid, dungeons, false);
            break;
        }
        case LFG_SETDATAFLAGS_LOCKED_DUNGEONS:
        {
            uint8 size;
            recvData >> size;
            LfgLockMap lockMap;
            for (uint8 i = 0; i < size; ++i)
            {
                uint32 dungeonId;
                uint64 lockReason;
                recvData >> dungeonId >> lockReason;
                lockMap[dungeonId] = lockReason;
            }
            SetLockedDungeons(guid, lockMap, false);
            break;
        }
        case LFG_SETDATAFLAGS_REMOVE_PLAYER:
            RemovePlayerData(guid, false);
            break;
        case LFG_SETDATAFLAGS_REMOVE_GROUP:
            RemoveGroupData(guid, false);
            break;
    }
}

void LFGBaseMgr::BuildLfgJoinResultPacket(ObjectGuid pguid, LfgJoinResultData const& joinData, ByteBuffer* data)
{
    uint32 size = 0;
    for (LfgLockPartyMap::const_iterator it = joinData.lockmap.begin(); it != joinData.lockmap.end(); ++it)
        size += 8 + 4 + uint32(it->second.size()) * (4 + 4 + 4 + 4);

    *data << uint32(joinData.result == LFG_JOIN_OK ? 3 : 0);
    *data << uint8(joinData.result);                        // Check Result
    *data << uint32(joinData.queueId);                      // Queue Id
    *data << uint8(joinData.state);                         // Check Value
    *data << uint32(joinData.joinTime);                     // Join Date

    ObjectGuid guid = pguid;
    data->WriteBit(guid.bit(2));
    data->WriteBit(guid.bit(7));
    data->WriteBit(guid.bit(3));
    data->WriteBit(guid.bit(0));
    data->WriteBits(joinData.lockmap.size(), 24);

    for (LfgLockPartyMap::const_iterator it = joinData.lockmap.begin(); it != joinData.lockmap.end(); ++it)
    {
        ObjectGuid guid = it->first;
        data->WriteBit(guid.bit(7));
        data->WriteBit(guid.bit(5));
        data->WriteBit(guid.bit(3));
        data->WriteBit(guid.bit(6));
        data->WriteBit(guid.bit(0));
        data->WriteBit(guid.bit(2));
        data->WriteBit(guid.bit(4));
        data->WriteBit(guid.bit(1));
        data->WriteBits(it->second.size(), 22);
    }

    data->WriteBit(guid.bit(4));
    data->WriteBit(guid.bit(5));
    data->WriteBit(guid.bit(1));
    data->WriteBit(guid.bit(6));

    for (LfgLockPartyMap::const_iterator it = joinData.lockmap.begin(); it != joinData.lockmap.end(); ++it)
    {
        for (LfgLockMap::const_iterator itr = it->second.begin(); itr != it->second.end(); ++itr)
        {
            *data << uint32(itr->first);                     // Dungeon entry (id + type)
            *data << uint32(itr->second);                    // Lock status
            *data << uint32((itr->second & 0xFFFF000000000000) >> 48); // Dungeon needed Item Level
            *data << uint32((itr->second & 0x0000FFFF00000000) >> 32); // Player Item Level
        }

        ObjectGuid guid = it->first;
        data->WriteByteSeq(guid.bit(2));
        data->WriteByteSeq(guid.bit(5));
        data->WriteByteSeq(guid.bit(1));
        data->WriteByteSeq(guid.bit(0));
        data->WriteByteSeq(guid.bit(4));
        data->WriteByteSeq(guid.bit(3));
        data->WriteByteSeq(guid.bit(6));
        data->WriteByteSeq(guid.bit(7));
    }

    data->WriteByteSeq(guid.bit(1));
    data->WriteByteSeq(guid.bit(4));
    data->WriteByteSeq(guid.bit(3));
    data->WriteByteSeq(guid.bit(5));
    data->WriteByteSeq(guid.bit(0));
    data->WriteByteSeq(guid.bit(7));
    data->WriteByteSeq(guid.bit(2));
    data->WriteByteSeq(guid.bit(6));
}

void LFGBaseMgr::BuildLfgUpdateStatus(ObjectGuid pguid, LfgUpdateData const& updateData, ByteBuffer* data)
{
    ObjectGuid guid = updateData.guid ? updateData.guid : pguid;
    data->WriteBit(guid.bit(1));
    data->WriteBit(updateData.group);
    data->WriteBits(updateData.dungeons.size(), 24);
    data->WriteBit(guid.bit(6));
    data->WriteBit(updateData.joined);
    data->WriteBits(updateData.comment.size(), 9);
    data->WriteBit(guid.bit(4));
    data->WriteBit(guid.bit(7));
    data->WriteBit(guid.bit(2));
    data->WriteBit(updateData.lfgJoined);
    data->WriteBit(guid.bit(0));
    data->WriteBit(guid.bit(3));
    data->WriteBit(guid.bit(5));
    data->WriteBit(updateData.queued);
    *data << uint8(updateData.updateType);
    data->WriteString(updateData.comment);
    *data << uint32(updateData.queueId);
    *data << uint32(updateData.joinTime);
    data->WriteByteSeq(guid.bit(6));

    for (uint8 i = 0; i < 3; ++i)
       *data << uint8(0);

    data->WriteByteSeq(guid.bit(1));
    data->WriteByteSeq(guid.bit(2));
    data->WriteByteSeq(guid.bit(4));
    data->WriteByteSeq(guid.bit(3));
    data->WriteByteSeq(guid.bit(5));
    data->WriteByteSeq(guid.bit(0));
    *data << uint32(3);
    data->WriteByteSeq(guid.bit(7));
    for (LfgDungeonSet::const_iterator it = updateData.dungeons.begin(); it != updateData.dungeons.end(); ++it)
        *data << uint32(GetLFGDungeonEntry(*it));
}

std::string LFGBaseMgr::GetLogger(std::string const& sufix)
{
    std::string logger("lfg.");
    logger.append(name);
    if (!sufix.empty())
    {
        logger.push_back('.');
        logger.append(sufix);
    }

    return logger;
}

} // namespace lfg
