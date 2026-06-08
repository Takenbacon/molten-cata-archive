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

#ifndef _LFGMGR_H
#define _LFGMGR_H

#include "LFG.h"

class Player;

namespace lfg
{

/// Teleport errors
enum LfgTeleportError
{
    // 5 = No client reaction
    LFG_TELEPORTERROR_OK                         = 0,      // Internal use
    LFG_TELEPORTERROR_PLAYER_DEAD                = 1,
    LFG_TELEPORTERROR_FALLING                    = 2,
    LFG_TELEPORTERROR_IN_VEHICLE                 = 3,
    LFG_TELEPORTERROR_FATIGUE                    = 4,
    LFG_TELEPORTERROR_INVALID_LOCATION           = 6,
    LFG_TELEPORTERROR_IN_COMBAT                  = 7,      // FIXME - Using 7 as combat but have no proof "You can't do that right now"
    LFG_TELEPORTERROR_CHARMING                   = 8       // FIXME - It can be 7 or 8 (Need proper data)
};

typedef std::multimap<uint32, LfgReward const*> LfgRewardContainer;
typedef std::pair<LfgRewardContainer::const_iterator, LfgRewardContainer::const_iterator> LfgRewardContainerBounds;

class LFGMgr: public LFGBaseMgr
{
    LFGMgr();
    ~LFGMgr();

    public:
        static LFGMgr * instance()
        {
            static LFGMgr mgr;
            return &mgr;
        }

        void Update(uint32 diff);

        void FinishDungeon(ObjectGuid gguid, uint32 dungeonId);
        void InitBoot(ObjectGuid gguid, ObjectGuid kguid, ObjectGuid vguid, std::string const& reason);
        void UpdateBoot(ObjectGuid guid, bool accept);
        void UpdateProposal(uint32 proposalId, ObjectGuid guid, bool accept);
        void UpdateRoleCheck(ObjectGuid gguid, ObjectGuid guid = ObjectGuid::Empty, uint8 roles = PLAYER_ROLE_NONE);
        void JoinLfg(ObjectGuid guid, uint8 roles, ObjectGuid gguid, LfgDungeonSet& dungeons, GuidSet const& players, bool isContinue, std::string const& comment);
        void LeaveLfg(ObjectGuid guid);
        void HandleLfgStatus(ObjectGuid guid);
        void SendLfgPacket(WorldPacket& data);

        void InitializeLockedDungeons(Player* player, uint8 level = 0);
        LfgReward const* GetRandomDungeonReward(uint32 dungeon, uint8 level);
        LfgDungeonSet GetRandomAndSeasonalDungeons(uint8 level, uint8 expansion);
        bool IsSeasonActive(uint32 dungeonId);
        void LoadRewards();
        void LoadLFGDungeons(bool reload = false);
        void _LoadFromDB(Field* fields, ObjectGuid guid);
        void _SaveToDB(ObjectGuid guid, uint32 db_guid);
        void SetupGroupMember(ObjectGuid guid, ObjectGuid gguid);
        void TeleportPlayer(Player* player, bool out, bool fromOpcode = false);

        void MakeNewGroup(LfgProposal const& proposal, Difficulty difficulty);
        void VoteKickPassed(ObjectGuid guid);
        void FinishDungeonForPlayer(ObjectGuid guid, uint32 dungeonId, uint32 rDungeonId);

        void HandleLfgPacket(WorldPacket& data);
    private:
        LfgRewardContainer RewardMapStore;                 ///< Stores rewards for random dungeons
};

} // namespace lfg

#define sLFGMgr lfg::LFGMgr::instance()

#endif
