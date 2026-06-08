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

#ifndef _GUILDMGR_H
#define _GUILDMGR_H

#include "Guild.h"
#include "GuidSequence.h"

class GuildMgr
{
    GuildMgr();
    ~GuildMgr();

public:
    static GuildMgr * instance()
    {
        static GuildMgr mgr;
        return &mgr;
    }

    Guild* GetGuildByLeader(ObjectGuid guid) const;
    Guild* GetGuildById(uint32 guildId) const;
    Guild* GetGuildByGuid(ObjectGuid guid) const;
    Guild* GetGuildByName(std::string const& guildName) const;
    std::string GetGuildNameById(uint32 guildId) const;

    void LoadGuildXpForLevel();
    void LoadGuildRewards();
    void LoadGuildProfessionSpells();

    void LoadGuilds();
    void AddGuild(Guild* guild);
    void RemoveGuild(uint32 guildId);

    void SaveGuilds();

    void ResetReputationCaps();

    uint32 GenerateGuildId();
    void InitializeGuildId();

    uint32 GetXPForGuildLevel(uint8 level) const;

    void ResetTimes(bool week);
    GuildReward const* GetGuildRewardByItemId(uint32 itemId) const;
    WorldPacket const* GetGuildRewardPacket() const;
    GuildProfessionSpell const* GetGuildProfessionSpell(uint32 spellId) const;

private:
    typedef std::vector<GuildReward> GuildRewardsContainer;

    typedef std::unordered_map<uint32, Guild*> GuildContainer;
    typedef std::unordered_map<uint32, GuildProfessionSpell> GuildProfessionSpellContainer;

    Trinity::GuidSequence<uint32, 0xFFFFFFFE> NextGuildId;

    GuildContainer GuildStore;
    std::vector<uint64> GuildXPperLevel;
    GuildRewardsContainer guildRewardStore;
    GuildProfessionSpellContainer guildProfessionSpellStore;
    WorldPacket guildRewardPacket;
};

#define sGuildMgr GuildMgr::instance()

#endif
