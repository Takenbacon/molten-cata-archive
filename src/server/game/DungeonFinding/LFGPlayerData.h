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

#ifndef _LFGPLAYERDATA_H
#define _LFGPLAYERDATA_H

#include "LFG.h"

namespace lfg
{

/**
    Stores all lfg data needed about the player.
*/
class LfgPlayerData
{
    public:
        LfgPlayerData();
        ~LfgPlayerData();

        // General
        void SetState(LfgState state);
        void RestoreState();
        void SetLockedDungeons(LfgLockMap const& lock);
        void SetTeam(uint8 team);
        void SetGroup(ObjectGuid group);
        void SetILevel(uint16 ilevel);
        void SetJoinTime(time_t time);
        void SetQueueId(uint32 queueId);

        // Queue
        void SetRoles(uint8 roles);
        void SetComment(std::string const& comment);
        void SetSelectedDungeons(const LfgDungeonSet& dungeons);

        // General
        LfgState GetState() const;
        LfgState GetOldState() const;
        LfgLockMap const& GetLockedDungeons() const;
        uint8 GetTeam() const;
        ObjectGuid GetGroup() const;
        uint16 GetILevel() const;
        uint32 GetQueueId() const;
        time_t GetJoinTime() const;
        // Queue
        uint8 GetRoles() const;
        std::string const& GetComment() const;
        LfgDungeonSet const& GetSelectedDungeons() const;

    private:
        // General
        LfgState m_State;                                  ///< State if group in LFG
        LfgState m_OldState;                               ///< Old State - Used to restore state after failed Rolecheck/Proposal
        // Player
        LfgLockMap m_LockedDungeons;                       ///< Dungeons player can't do and reason
        uint8 m_Team;                                      ///< Player team - determines the queue to join
        ObjectGuid m_Group;                                    ///< Original group of player when joined LFG
        uint16 m_ILevel;                                   ///< Average Item level of player when joined server
        // Queue
        uint8 m_Roles;                                     ///< Roles the player selected when joined LFG
        std::string m_Comment;                             ///< Player comment used when joined LFG
        LfgDungeonSet m_SelectedDungeons;                  ///< Selected Dungeons when joined LFG
        uint32 m_QueueId;                                  ///< Queue Id
        time_t m_JoinTime;                                 ///< Queue Join Time
};

} // namespace lfg

#endif
