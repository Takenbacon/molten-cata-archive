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

#ifndef _LFG_COREMGR_H
#define _LFG_COREMGR_H

#include "LFG.h"
#include "LFGQueue.h"

class WorldPacket;

namespace lfg
{

typedef std::map<uint8, LFGQueue> LfgQueueContainer;
typedef std::map<ObjectGuid, LfgRoleCheck> LfgRoleCheckContainer;
typedef std::map<uint32, LfgProposal> LfgProposalContainer;
typedef std::map<ObjectGuid, LfgPlayerBoot> LfgPlayerBootContainer;

class LFGCoreMgr: public LFGBaseMgr
{
    LFGCoreMgr();
    ~LFGCoreMgr();

    public:
        static LFGCoreMgr * instance()
        {
            static LFGCoreMgr mgr;
            return &mgr;
        }

        void Update(uint32 diff);

        void SetMaxILvlDiff(uint32);
        uint32 GetMaxILvlDiff();
        void FinishDungeon(ObjectGuid gguid, uint32 dungeonId);
        void InitBoot(ObjectGuid gguid, ObjectGuid kguid, ObjectGuid vguid, std::string const& reason);
        void UpdateBoot(ObjectGuid guid, bool accept);
        void UpdateProposal(uint32 proposalId, ObjectGuid guid, bool accept);
        void UpdateRoleCheck(ObjectGuid gguid, ObjectGuid guid = ObjectGuid::Empty, uint8 roles = PLAYER_ROLE_NONE);
        void JoinLfg(ObjectGuid guid, uint8 roles, ObjectGuid gguid, LfgDungeonSet& dungeons, GuidSet const& players, bool isContinue, std::string const& comment);
        void LeaveLfg(ObjectGuid guid);
        void HandleLfgStatus(ObjectGuid guid);
        void SendLfgVoteKickPassed(ObjectGuid guid);
        void SendLfgDungeonFinished(ObjectGuid guid, uint32 dungeonId, uint32 rdungeonId);
        void SendLfgRoleChosen(ObjectGuid guid, ObjectGuid pguid, uint8 roles);
        void SendLfgRoleCheckUpdate(ObjectGuid guid, LfgRoleCheck const& roleCheck);
        void SendLfgUpdateStatus(ObjectGuid guid, LfgUpdateData const& data);
        void SendLfgJoinResult(ObjectGuid guid, LfgJoinResultData const& data);
        void SendLfgBootProposalUpdate(ObjectGuid guid, LfgPlayerBoot const& boot);
        void SendLfgUpdateProposal(ObjectGuid guid, LfgProposal const& proposal);
        void SendLfgQueueStatus(ObjectGuid guid, LfgQueueStatusData const& data);

        bool HasIgnore(ObjectGuid guid1, ObjectGuid guid2);
        uint32 AddProposal(LfgProposal& proposal);

        void HandleLfgPacket(WorldPacket& data);
    private:
        void GetCompatibleDungeons(LfgDungeonSet& dungeons, GuidSet const& players, LfgLockPartyMap& lockMap);
        void RemoveProposal(LfgProposalContainer::iterator itProposal, bool expired);
        LFGQueue& GetQueue(ObjectGuid guid);
        void MakeNewGroup(LfgProposal& proposal);
        void SendLfgPacket(WorldPacket& data);

        uint32 m_QueueTimer;                               ///< used to check interval of update
        uint32 m_lfgProposalId;                            ///< used as internal counter for proposals
        uint32 m_options_max_diff;                         ///< Max avg ilevel diff

        LfgQueueContainer QueuesStore;                     ///< Queues
        LfgRoleCheckContainer RoleChecksStore;             ///< Current Role checks
        LfgProposalContainer ProposalsStore;               ///< Current Proposals
        LfgPlayerBootContainer BootsStore;                 ///< Current player kicks
};

} // namespace lfg

#define sLFGCoreMgr lfg::LFGCoreMgr::instance()

#endif
