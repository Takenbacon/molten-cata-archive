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

#include "LFGMgr.h"
#include "LFGScripts.h"
#include "DisableMgr.h"
#include "RBAC.h"
#include "GameEventMgr.h"
#include "GroupMgr.h"
#include "ObjectMgr.h"
#include "WorldSession.h"
#include "LFGPlayerData.h"
#include "WorldPacket.h"

// Temporal FIXME
#include "LFGCoreMgr.h"


namespace lfg
{

LFGMgr::LFGMgr(): LFGBaseMgr("mgr")
{
    new LFGPlayerScript();
    new LFGGroupScript();
}

LFGMgr::~LFGMgr()
{
    for (LfgRewardContainer::iterator itr = RewardMapStore.begin(); itr != RewardMapStore.end(); ++itr)
        delete itr->second;
}

void LFGMgr::InitializeLockedDungeons(Player* player, uint8 level /* = 0 */)
{
    ObjectGuid guid = player->GetGUID();
    if (!level)
        level = player->getLevel();
    uint8 expansion = player->GetSession()->Expansion();
    uint16 ilevel = uint16(player->GetEquipGearScore(true, true));
    SetAvgILvl(guid, ilevel);

    LfgDungeonSet const& dungeons = GetDungeonsByRandom(0);
    LfgLockMap lock;
    bool denyJoin = !player->GetSession()->HasPermission(rbac::RBAC_PERM_JOIN_DUNGEON_FINDER);

    for (LfgDungeonSet::const_iterator it = dungeons.begin(); it != dungeons.end(); ++it)
    {
        LFGDungeonData const* dungeon = GetLFGDungeon(*it);
        if (!dungeon) // should never happen - We provide a list from sLFGDungeonStore
            continue;

        uint64 lockData = 0;
        if (denyJoin)
            lockData = LFG_LOCKSTATUS_ATTUNEMENT_TOO_HIGH_LEVEL;
        else if (dungeon->expansion > expansion)
            lockData = LFG_LOCKSTATUS_INSUFFICIENT_EXPANSION;
        else if (DisableMgr::IsDisabledFor(DISABLE_TYPE_MAP, dungeon->map, player, Difficulty(dungeon->difficulty)))
            lockData = LFG_LOCKSTATUS_RAID_LOCKED;
        else if (dungeon->minlevel > level)
            lockData = LFG_LOCKSTATUS_TOO_LOW_LEVEL;
        else if (dungeon->maxlevel < level)
            lockData = LFG_LOCKSTATUS_TOO_HIGH_LEVEL;
        else if (dungeon->seasonal && !IsSeasonActive(dungeon->id))
            lockData = LFG_LOCKSTATUS_NOT_IN_SEASON;
        else if (dungeon->itemlevel > ilevel)
            lockData = uint64(LFG_LOCKSTATUS_TOO_LOW_GEAR_SCORE) + (uint64(dungeon->itemlevel) << 48) + (uint64(ilevel) << 32);
        else if (AccessRequirement const* ar = sObjectMgr->GetAccessRequirement(dungeon->map, Difficulty(dungeon->difficulty)))
        {
            if (ar->achievement && !player->HasAchieved(ar->achievement))
                lockData = LFG_LOCKSTATUS_MISSING_ACHIEVEMENT;
            else if (player->GetTeam() == ALLIANCE && ar->quest_A && !player->GetQuestRewardStatus(ar->quest_A))
                lockData = LFG_LOCKSTATUS_QUEST_NOT_COMPLETED;
            else if (player->GetTeam() == HORDE && ar->quest_H && !player->GetQuestRewardStatus(ar->quest_H))
                lockData = LFG_LOCKSTATUS_QUEST_NOT_COMPLETED;
        }

        if (lockData)
            lock[dungeon->Entry()] = lockData;
    }
    SetLockedDungeons(guid, lock);
}

LfgReward const* LFGMgr::GetRandomDungeonReward(uint32 dungeon, uint8 level)
{
    LfgReward const* rew = NULL;
    LfgRewardContainerBounds bounds = RewardMapStore.equal_range(dungeon & 0x00FFFFFF);
    for (LfgRewardContainer::const_iterator itr = bounds.first; itr != bounds.second; ++itr)
    {
        rew = itr->second;
        // ordered properly at loading
        if (itr->second->maxLevel >= level)
            break;
    }

    return rew;
}

LfgDungeonSet LFGMgr::GetRandomAndSeasonalDungeons(uint8 level, uint8 expansion)
{
    LfgDungeonSet randomDungeons;
    for (LFGDungeonContainer::const_iterator itr = LfgDungeonStore.begin(); itr != LfgDungeonStore.end(); ++itr)
    {
        LFGDungeonData const& dungeon = itr->second;
        if ((dungeon.type == LFG_TYPE_RANDOM || (dungeon.seasonal && IsSeasonActive(dungeon.id)))
            && dungeon.expansion <= expansion && dungeon.minlevel <= level && level <= dungeon.maxlevel)
            randomDungeons.insert(dungeon.Entry());
    }
    return randomDungeons;
}

bool LFGMgr::IsSeasonActive(uint32 dungeonId)
{
    switch (dungeonId)
    {
        case 285: // The Headless Horseman
            return IsHolidayActive(HOLIDAY_HALLOWS_END);
        case 286: // The Frost Lord Ahune
            return IsHolidayActive(HOLIDAY_FIRE_FESTIVAL);
        case 287: // Coren Direbrew
            return IsHolidayActive(HOLIDAY_BREWFEST);
        case 288: // The Crown Chemical Co.
            return IsHolidayActive(HOLIDAY_LOVE_IS_IN_THE_AIR);
    }
    return false;
}

/// Load rewards for completing dungeons
void LFGMgr::LoadRewards()
{
    uint32 oldMSTime = getMSTime();

    for (LfgRewardContainer::iterator itr = RewardMapStore.begin(); itr != RewardMapStore.end(); ++itr)
        delete itr->second;
    RewardMapStore.clear();

    // ORDER BY is very important for GetRandomDungeonReward!
    QueryResult result = WorldDatabase.Query("SELECT dungeonId, maxLevel, firstQuestId, otherQuestId FROM lfg_dungeon_rewards ORDER BY dungeonId, maxLevel ASC");

    if (!result)
    {
        TC_LOG_ERROR("server.loading", ">> Loaded 0 lfg dungeon rewards. DB table `lfg_dungeon_rewards` is empty!");
        return;
    }

    uint32 count = 0;

    Field* fields = NULL;
    do
    {
        fields = result->Fetch();
        uint32 dungeonId = fields[0].GetUInt32();
        uint32 maxLevel = fields[1].GetUInt8();
        uint32 firstQuestId = fields[2].GetUInt32();
        uint32 otherQuestId = fields[3].GetUInt32();

        if (!GetLFGDungeonEntry(dungeonId))
        {
            TC_LOG_ERROR("sql.sql", "Dungeon %u specified in table `lfg_dungeon_rewards` does not exist!", dungeonId);
            continue;
        }

        if (!maxLevel || maxLevel > sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL))
        {
            TC_LOG_ERROR("sql.sql", "Level %u specified for dungeon %u in table `lfg_dungeon_rewards` can never be reached!", maxLevel, dungeonId);
            maxLevel = sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL);
        }

        if (!firstQuestId || !sObjectMgr->GetQuestTemplate(firstQuestId))
        {
            TC_LOG_ERROR("sql.sql", "First quest %u specified for dungeon %u in table `lfg_dungeon_rewards` does not exist!", firstQuestId, dungeonId);
            continue;
        }

        if (otherQuestId && !sObjectMgr->GetQuestTemplate(otherQuestId))
        {
            TC_LOG_ERROR("sql.sql", "Other quest %u specified for dungeon %u in table `lfg_dungeon_rewards` does not exist!", otherQuestId, dungeonId);
            otherQuestId = 0;
        }

        RewardMapStore.insert(LfgRewardContainer::value_type(dungeonId, new LfgReward(maxLevel, firstQuestId, otherQuestId)));
        ++count;
    }
    while (result->NextRow());

    TC_LOG_INFO("server.loading", ">> Loaded %u lfg dungeon rewards in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void LFGMgr::LoadLFGDungeons(bool reload /* = false */)
{
    LFGBaseMgr::LoadLFGDungeons(reload);
    sLFGCoreMgr->LoadLFGDungeons(reload); // FIXME - Temporal
    if (reload)
    {
        // Recalculate locked dungeons
        for (LfgPlayerDataContainer::const_iterator it = PlayersStore.begin(); it != PlayersStore.end(); ++it)
            if (Player* player = ObjectAccessor::FindPlayer(it->first))
                InitializeLockedDungeons(player);
    }
}

void LFGMgr::_LoadFromDB(Field* fields, ObjectGuid guid)
{
    if (!fields)
        return;

    if (!guid.IsGroup())
        return;

    SetLeader(guid, ObjectGuid(HighGuid::Player, fields[0].GetUInt32()));

    uint32 dungeon = fields[17].GetUInt32();
    uint8 state = fields[18].GetUInt8();

    if (!dungeon || !state)
        return;

    SetDungeon(guid, dungeon);

    switch (state)
    {
        case LFG_STATE_DUNGEON:
        case LFG_STATE_FINISHED_DUNGEON:
            SetState(guid, (LfgState)state);
            break;
        default:
            break;
    }
}

void LFGMgr::_SaveToDB(ObjectGuid guid, uint32 db_guid)
{
    if (!guid.IsGroup())
        return;

    PreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_LFG_DATA);
    stmt->setUInt32(0, db_guid);

    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    trans->Append(stmt);

    stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_LFG_DATA);
    stmt->setUInt32(0, db_guid);
    stmt->setUInt32(1, GetDungeon(guid));
    stmt->setUInt32(2, GetState(guid));
    trans->Append(stmt);

    CharacterDatabase.CommitTransaction(trans);
}

void LFGMgr::SetupGroupMember(ObjectGuid guid, ObjectGuid gguid)
{
    LfgDungeonSet dungeons;
    dungeons.insert(GetDungeon(gguid));
    SetSelectedDungeons(guid, dungeons);
    SetState(guid, GetState(gguid));
    SetGroup(guid, gguid);
    AddPlayerToGroup(gguid, guid);
}

void LFGMgr::TeleportPlayer(Player* player, bool /*out*/, bool fromOpcode /*= false*/)
{
    LFGDungeonData const* dungeon = NULL;
    Group* group = player->GetGroup();

    if (group && group->isLFGGroup())
        dungeon = GetLFGDungeon(GetDungeon(group->GetGUID()));

    if (!dungeon)
    {
        TC_LOG_DEBUG("lfg", "TeleportPlayer: Player %s not in group/lfggroup or dungeon not found!",
            player->GetName().c_str());
        player->GetSession()->SendLfgTeleportError(uint8(LFG_TELEPORTERROR_INVALID_LOCATION));
        return;
    }

    if (player->GetMapId() == uint32(dungeon->map))
    {
        // FIXME! should check for out, but LFG client thinks he still has to be teleported in :S
        TC_LOG_DEBUG("lfg", "TeleportPlayer: Player %s is being teleported out. Map %u",
            player->GetName().c_str(), uint32(dungeon->map));
        player->TeleportToBGEntryPoint();
        return;
    }

    LfgTeleportError error = LFG_TELEPORTERROR_OK;

    if (!player->IsAlive())
        error = LFG_TELEPORTERROR_PLAYER_DEAD;
    else if (player->IsInCombat())
        error = LFG_TELEPORTERROR_IN_COMBAT;
    else if (player->IsFalling() || player->HasUnitState(UNIT_STATE_JUMPING))
        error = LFG_TELEPORTERROR_FALLING;
    else if (player->IsMirrorTimerActive(FATIGUE_TIMER))
        error = LFG_TELEPORTERROR_FATIGUE;
    else if (player->GetVehicle())
        error = LFG_TELEPORTERROR_IN_VEHICLE;
    else if (player->GetCharmGUID())
        error = LFG_TELEPORTERROR_CHARMING;
    else if (player->GetMapId() != uint32(dungeon->map))  // Do not teleport players in dungeon to the entrance
    {
        uint32 mapid = dungeon->map;
        float x = dungeon->x;
        float y = dungeon->y;
        float z = dungeon->z;
        float orientation = dungeon->o;

        if (!fromOpcode)
        {
            // Select a player inside to be teleported to
            for (GroupReference* itr = group->GetFirstMember(); itr != NULL && !mapid; itr = itr->next())
            {
                Player* plrg = itr->GetSource();
                if (plrg && plrg != player && plrg->GetMapId() == uint32(dungeon->map))
                {
                    mapid = plrg->GetMapId();
                    x = plrg->GetPositionX();
                    y = plrg->GetPositionY();
                    z = plrg->GetPositionZ();
                    orientation = plrg->GetOrientation();
                    break;
                }
            }
        }

        if (!player->GetMap()->IsDungeon())
            player->SetBattlegroundEntryPoint();

        if (player->IsInFlight())
        {
            player->GetMotionMaster()->MovementExpired();
            player->CleanupAfterTaxiFlight();
        }

        if (!player->TeleportTo(mapid, x, y, z, orientation))
            error = LFG_TELEPORTERROR_INVALID_LOCATION;
    }
    else
        error = LFG_TELEPORTERROR_INVALID_LOCATION;

    if (error != LFG_TELEPORTERROR_OK)
        player->GetSession()->SendLfgTeleportError(uint8(error));

    TC_LOG_DEBUG("lfg", "TeleportPlayer: Player %s is being teleported in to map %u "
        "(x: %f, y: %f, z: %f) Result: %u", player->GetName().c_str(), dungeon->map,
        dungeon->x, dungeon->y, dungeon->z, error);
}

// ------------------------- Functions used by LFGCoreMgr -------------------------

void LFGMgr::MakeNewGroup(LfgProposal const& proposal, Difficulty difficulty)
{
    GuidList players;
    GuidList playersToTeleport;

    for (LfgProposalPlayerContainer::const_iterator it = proposal.players.begin(); it != proposal.players.end(); ++it)
    {
        ObjectGuid guid = it->first;
        if (guid == proposal.leader)
            players.push_front(guid);
        else
            players.push_back(guid);
    }

    Group* grp = proposal.group ? sGroupMgr->GetGroupByGUID(proposal.group.GetCounter()) : NULL;
    for (GuidList::const_iterator it = players.begin(); it != players.end(); ++it)
    {
        ObjectGuid pguid = (*it);
        LfgProposalPlayer const& playerData = proposal.players.find(pguid)->second;
        Player* player = ObjectAccessor::FindPlayer(pguid);
        if (!player)
            continue;

        if (proposal.isNew || playerData.group != proposal.group)
            playersToTeleport.push_back(pguid);

        Group* group = player->GetGroup();
        if (group && group != grp)
                group->RemoveMember(player->GetGUID());

        if (!grp)
        {
            grp = new Group();
            grp->ConvertToLFG();
            grp->Create(player);
            ObjectGuid gguid = grp->GetGUID();
            SetState(gguid, LFG_STATE_PROPOSAL);
        }
        else if (group != grp)
            grp->AddMember(player);

        grp->SetLfgRoles(pguid, playerData.role);

        // Add the cooldown spell if queued for a random dungeon
        if (playerData.accept)
            player->CastSpell(player, LFG_SPELL_DUNGEON_COOLDOWN, false);
    }

    grp->SetDungeonDifficulty(difficulty);
    ObjectGuid gguid = grp->GetGUID();
    SetDungeon(gguid, proposal.dungeonId);
    SetState(gguid, LFG_STATE_DUNGEON);

    _SaveToDB(gguid, grp->GetLowGUID());

    // Teleport Player
    for (GuidList::const_iterator it = playersToTeleport.begin(); it != playersToTeleport.end(); ++it)
        if (Player* player = ObjectAccessor::FindPlayer(*it))
            TeleportPlayer(player, false);

    // Update group info
    grp->SendUpdate();
}

void LFGMgr::FinishDungeon(ObjectGuid gguid, uint32 dungeonId)
{
    WorldPacket data(CS2S_LFG_FINISH_DUNGEON, 8 + 4);
    data << uint64(gguid)
         << uint32(dungeonId);

    SendLfgPacket(data);
}

void LFGMgr::InitBoot(ObjectGuid gguid, ObjectGuid kguid, ObjectGuid vguid, std::string const& reason)
{
    WorldPacket data(CS2S_LFG_INIT_BOOT, 8 + 8 + 8 + reason.size());
    data << uint64(gguid)
         << uint64(kguid)
         << uint64(vguid)
         << reason;

    SendLfgPacket(data);
}

void LFGMgr::UpdateBoot(ObjectGuid guid, bool accept)
{
    WorldPacket data(CS2S_LFG_UPDATE_BOOT, 8 + 1);
    data << uint64(guid)
         << uint8(accept);

    SendLfgPacket(data);
}

void LFGMgr::UpdateProposal(uint32 proposalId, ObjectGuid guid, bool accept)
{
    WorldPacket data(CS2S_LFG_UPDATE_PROPOSAL, 4 + 8 + 1);
    data << uint32(proposalId)
         << uint64(guid)
         << uint8(accept);

    SendLfgPacket(data);
}

void LFGMgr::UpdateRoleCheck(ObjectGuid gguid, ObjectGuid guid /*= ObjectGuid::Empty*/, uint8 roles /*= PLAYER_ROLE_NONE*/)
{
    WorldPacket data(CS2S_LFG_UPDATE_ROLECHECK, 8 + 8 + 1);
    data << uint64(gguid)
         << uint64(guid)
         << uint8(roles);

    SendLfgPacket(data);
}

void LFGMgr::JoinLfg(ObjectGuid guid, uint8 roles, ObjectGuid gguid, LfgDungeonSet& dungeons, GuidSet const& players, bool isContinue, std::string const& comment)
{
    uint8 dsize = dungeons.size();
    uint8 psize = players.size();
    WorldPacket data(CS2S_LFG_JOIN_LFG, 8 + 1 + 8 + 1 + 4 * dsize + 1 + 8 * psize + 1 + comment.size());
    data << uint64(guid)
         << uint8(roles)
         << uint64(gguid)
         << uint8(dsize);

    if (dsize)
    {
        for (LfgDungeonSet::const_iterator itr = dungeons.begin(); itr != dungeons.end(); ++itr)
            data << uint32(*itr);
    }

    data << uint8(psize);
    if (psize)
    {
        for (GuidSet::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            data << uint64(*itr);
    }

    data << uint8(isContinue)
         << comment;

    SendLfgPacket(data);
}

void LFGMgr::LeaveLfg(ObjectGuid guid)
{
    WorldPacket data(CS2S_LFG_LEAVE_LFG, 8);
    data << uint64(guid);

    SendLfgPacket(data);
}

void LFGMgr::HandleLfgStatus(ObjectGuid guid)
{
    WorldPacket data(CS2S_LFG_HANDLE_STATUS, 8);
    data << uint64(guid);

    SendLfgPacket(data);
}

void LFGMgr::VoteKickPassed(ObjectGuid guid)
{
    if (ObjectGuid gguid = GetGroup(guid))
        if (Group* group = sGroupMgr->GetGroupByGUID(gguid.GetCounter()))
            group->RemoveMember(guid, GROUP_REMOVEMETHOD_KICK_LFG);
}

void LFGMgr::FinishDungeonForPlayer(ObjectGuid guid, uint32 dungeonId, uint32 rDungeonId)
{
    LFGDungeonData const* dungeon = GetLFGDungeon(dungeonId);

    Player* player = ObjectAccessor::FindPlayer(guid);
    if (!player || !player->IsInWorld())
    {
        TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] not found in world", guid);
        return;
    }

    if (player->GetMapId() != dungeon->map)
    {
        TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] is in map %u and should be in %u to get reward", guid, player->GetMapId(), dungeon->map);
        return;
    }

    // Update achievements
    if (dungeon->difficulty == DUNGEON_DIFFICULTY_HEROIC)
        player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_USE_LFD_TO_GROUP_WITH_PLAYERS, 1);

    LfgReward const* reward = GetRandomDungeonReward(rDungeonId, player->getLevel());
    if (!reward)
        return;

    bool done = false;
    Quest const* quest = sObjectMgr->GetQuestTemplate(reward->firstQuest);
    if (!quest)
        return;

    // if we can take the quest, means that we haven't done this kind of "run", IE: First Heroic Random of Day.
    if (player->CanRewardQuest(quest, false))
        player->RewardQuest(quest, 0, NULL, false);
    else
    {
        done = true;
        quest = sObjectMgr->GetQuestTemplate(reward->otherQuest);
        if (!quest)
            return;
        // we give reward without informing client (retail does this)
        player->RewardQuest(quest, 0, NULL, false);
    }

    LFGDungeonData const* rDungeon = GetLFGDungeon(rDungeonId);

    // Give rewards
    TC_LOG_DEBUG("lfg", "LFGCoreMgr::FinishDungeon: [%" PRIu64 "] done dungeon %u, %s previously done.", player->GetGUID(), rDungeonId, done? " " : " not");
    LfgPlayerRewardData data = LfgPlayerRewardData(rDungeon->Entry(), dungeon->Entry(), done, quest);
    player->GetSession()->SendLfgPlayerReward(data);
}

// ------------------------- Functions To call to LFGCoreMgr -------------------------

void LFGMgr::Update(uint32 diff)
{
    sLFGCoreMgr->Update(diff);
}

void LFGMgr::SendLfgPacket(WorldPacket& data)
{
    sLFGCoreMgr->HandleLfgPacket(data);
}

void LFGMgr::HandleLfgPacket(WorldPacket& recvData)
{
    switch (LfgOpcodes(recvData.GetOpcode()))
    {
        case SS2S_LFG_SET_DATA:
        {
            HandleLfgSetData(recvData);
            break;
        }
        case SS2S_FORWARD_OPCODE:
        {
            ObjectGuid guid;
            uint32 opcode;

            recvData >> guid >> opcode;

            if (Player* player = ObjectAccessor::FindPlayer(guid))
            {
                const uint8* copy = recvData.contents();
                WorldPacket data(opcode);
                data.append(copy + 12, recvData.size() - 12);
                player->SendDirectMessage(&data);
            }
            break;
        }
        case SS2S_LFG_MAKE_NEW_GROUP:
        {
            LfgProposal proposal;
            uint32 difficulty;
            uint8 size;

            recvData >> proposal.dungeonId
                     >> difficulty
                     >> proposal.isNew
                     >> proposal.group
                     >> proposal.leader
                     >> size;

            if (size)
            {
                for (uint8 i = 0; i < size; ++i)
                {
                    ObjectGuid guid;
                    bool isRandom;

                    recvData >> guid;
                    LfgProposalPlayer& player = proposal.players[guid];

                    recvData >> player.role
                             >> player.group
                             >> isRandom;
                    player.accept = LfgAnswer(isRandom);
                }
            }

            MakeNewGroup(proposal, Difficulty(difficulty));
            break;
        }
        case SS2S_LFG_BOOT_PASSED:
        {
            ObjectGuid guid;

            recvData >> guid;
            VoteKickPassed(guid);
            break;
        }
        case SS2S_LFG_DUNGEON_FINISHED:
        {
            ObjectGuid guid;
            uint32 dungeonId, rDungeonId;

            recvData >> guid >> dungeonId >> rDungeonId;
            FinishDungeonForPlayer(guid, dungeonId, rDungeonId);
            break;
        }
        default:
            TC_LOG_ERROR("lfg", "HandleLfgPacket: Unknown Opcode received %u", uint32(recvData.GetOpcode()));
            break;
    }
}

} // namespace lfg
