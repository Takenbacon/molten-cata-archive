/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#ifndef __BattlegroundBG_H
#define __BattlegroundBG_H

#include "Battleground.h"

// UPDATE `achievement_criteria_template` SET `timeEvent` = 9159 WHERE `id` = 14944;

enum GilneasNodeIds
{
    LIGHTHOUSE_BANNER       = 208779,
    WATERWORKS_BANNER       = 208785,
    MINE_BANNER             = 208782,

    OBJECTID_BANNER_A       = 208673,
    OBJECTID_BANNER_CONT_A  = 208760,
    OBJECTID_BANNER_H       = 208766,
    OBJECTID_BANNER_CONT_H  = 208769,

    OBJECTID_AURA_A         = 180100,
    OBJECTID_AURA_H         = 180101,
    OBJECTID_AURA_C         = 180102,

    OBJECTID_GATE_A_1       = 207177,
    OBJECTID_GATE_A_2       = 205496,
    OBJECTID_GATE_H_1       = 207178,
    OBJECTID_GATE_H_2       = 205495,

// FIXME: These are different from BattlegroundBuffObjects, so buffs are not
// random (see Battleground::HandleTriggerBuff), using enum values for now

#if 0
    OBJECTID_BUFF_SPEED     = 180146,
    OBJECTID_BUFF_REGEN     = 180145,
    OBJECTID_BUFF_BERSERK   = 180148,
#else
    OBJECTID_BUFF_SPEED     = BG_OBJECTID_SPEEDBUFF_ENTRY,
    OBJECTID_BUFF_REGEN     = BG_OBJECTID_REGENBUFF_ENTRY,
    OBJECTID_BUFF_BERSERK   = BG_OBJECTID_BERSERKERBUFF_ENTRY,
#endif
};

enum GilneasObjectType
{
    // Lighthouse
    OBJECT_LIGHTHOUSE_BANNER_NEUTRAL    = 0,
    OBJECT_LIGHTHOUSE_BANNER_ALLY,
    OBJECT_LIGHTHOUSE_BANNER_HORDE,
    OBJECT_LIGHTHOUSE_BANNER_CONT_A,
    OBJECT_LIGHTHOUSE_BANNER_CONT_H,
    OBJECT_LIGHTHOUSE_AURA_ALLY,
    OBJECT_LIGHTHOUSE_AURA_HORDE,
    OBJECT_LIGHTHOUSE_AURA_CONTESTED,

    // Waterworks
    OBJECT_WATERWORKS_BANNER_NEUTRAL    = 8,
    OBJECT_WATERWORKS_BANNER_ALLY,
    OBJECT_WATERWORKS_BANNER_HORDE,
    OBJECT_WATERWORKS_BANNER_CONT_A,
    OBJECT_WATERWORKS_BANNER_CONT_H,
    OBJECT_WATERWORKS_AURA_ALLY,
    OBJECT_WATERWORKS_AURA_HORDE,
    OBJECT_WATERWORKS_AURA_CONTESTED,

    // Mine
    OBJECT_MINE_BANNER_NEUTRAL          = 16,
    OBJECT_MINE_BANNER_ALLY,
    OBJECT_MINE_BANNER_HORDE,
    OBJECT_MINE_BANNER_CONT_A,
    OBJECT_MINE_BANNER_CONT_H,
    OBJECT_MINE_AURA_ALLY,
    OBJECT_MINE_AURA_HORDE,
    OBJECT_MINE_AURA_CONTESTED,

    // Gates
    OBJECT_GATE_A_1                     = 24,
    OBJECT_GATE_A_2                     = 25,
    OBJECT_GATE_H_1                     = 26,
    OBJECT_GATE_H_2                     = 27,

    // Buffs
    OBJECT_LIGHTHOUSE_SPEEDBUFF         = 28,
    OBJECT_LIGHTHOUSE_REGENBUFF         = 29,
    OBJECT_LIGHTHOUSE_BERSERKBUFF       = 30,
    OBJECT_WATERWORKS_SPEEDBUFF         = 31,
    OBJECT_WATERWORKS_REGENBUFF         = 32,
    OBJECT_WATERWORKS_BERSERKBUFF       = 33,
    OBJECT_MINE_SPEEDBUFF               = 34,
    OBJECT_MINE_REGENBUFF               = 35,
    OBJECT_MINE_BERSERKBUFF             = 36,
    OBJECT_ALLIANCE_SPEEDBUFF           = 37,
    OBJECT_HORDE_SPEEDBUFF              = 38,
    GILNEAS_OBJECT_MAX                  = 39,
};

//BG_BG_OBJECTID_GATE_A               = 205496,
//BG_BG_OBJECTID_GATE_H               = 207178

enum GilneasMisc
{
    FLAG_CAPTURING_TIMER    = 60000,

    RESOURCES_WARN          = 1800,
    MAX_GILNEAS_TEAM_SCORE  = 2000,

    OBJECTIVE_ASSAULT_BASE  = 370,
    OBJECTIVE_DEFEND_BASE   = 371,

    GILNEAS_START_BATTLE    = 9158,
    BG_BG_MIN_DISTANCE_TO_FLAG = 100 * 100,
    BG_BG_SPELL_CAPTURING = 98322
};

enum GilneasBattlegroundNodes
{
    NODE_LIGHTHOUSE         = 0,
    NODE_WATERWORKS         = 1,
    NODE_MINE               = 2,

    GILNEAS_SPIRIT_ALIANCE  = 3,
    GILNEAS_SPIRIT_HORDE    = 4,

    NODES_COUNT             = 3,
    ALL_NODES_COUNT         = 5,
};

enum GilneasSounds
{
    SOUND_NODE_CLAIMED            = 8192,
    SOUND_NODE_CAPTURED_ALLIANCE  = 8173,
    SOUND_NODE_CAPTURED_HORDE     = 8213,
    SOUND_NODE_ASSAULTED_ALLIANCE = 8212,
    SOUND_NODE_ASSAULTED_HORDE    = 8174,
    SOUND_NEAR_VICTORY            = 8456
};

struct NodeInfo
{
    uint8 currBannerState;
    uint8 prevBannerState;
    uint32 timer;
    uint32 team;

    void setBannerState(uint8 state)
    {
        prevBannerState = currBannerState;
        currBannerState = state;
    }
};

struct GilneasStartingObjects
{
    uint32 type;
    uint32 entry;
    float x, y, z, o;
    float rotation0, rotation1, rotation2, rotation3;
    uint32 respawnTime;
};

enum GilneasWorldStates
{
    WORLDSTATE_ALLIANCE_SCORE   = 1776,
    WORLDSTATE_HORDE_SCORE      = 1777,
    WORLDSTATE_HORDE_BASES      = 1778,
    WORLDSTATE_ALLIANCE_BASES   = 1779,
    WORLDSTATE_MAX_SCORE        = 1780,
    WORLDSTATE_RESOURCES_WARN   = 1955,
};

struct BattlegroundBFGScore final : public BattlegroundScore
{
    BattlegroundBFGScore(uint32 bgTeam, uint32 talentTree)
        : BattlegroundScore(bgTeam, talentTree)
        , BasesAssaulted(0), BasesDefended(0)
    { }

    uint32 BasesAssaulted;
    uint32 BasesDefended;
};

class BattlegroundBFG : public Battleground
{
    friend class BattlegroundMgr;

    public:
        BattlegroundBFG();
        ~BattlegroundBFG();

        void PostUpdateImpl(uint32 diff);
        void Reset();

        void AddPlayer(Player* player);
        void StartingEventCloseDoors();
        void StartingEventOpenDoors();

        WorldSafeLocsEntry const* GetClosestGraveYard(Player* player);

        bool SetupBattleground();
        void EndBattleground(uint32 winner);

        void UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor = true);
        void FillInitialWorldStates(WorldPacket& data);

        void EventPlayerClickedOnFlag(Player* player, GameObject* /*gameobject*/);

        void SendNodeUpdate(uint8 node);
        void CreateBanner(uint8 node, uint8 type, uint32 team, bool delay);
        void DeleteBanner(uint8 type);

        void NodeOccupied(uint8 node, uint32 team);
        void NodeDeOccupied(uint8 node);

        int32 GetNodeNameId(uint8 node) const;
        int8 GetNodeFromObjectType(uint8 objectType) const;
        uint8 GetBasesAmount(uint32 team) const;
        uint32 GetSecondTeam(uint32 team) const;

        bool IsAllNodesControlledByTeam(uint32 team) const;

    private:
        bool BuffCanChange(int32 index) const override;

        uint32 m_nodeTimers[NODES_COUNT];

        uint32 m_lastTick[BG_TEAMS_COUNT];
        uint32 m_honorScoreTicks[BG_TEAMS_COUNT];

        bool m_isInformedNearVictory;
        uint32 m_honorTicks;
        uint32 m_reputationTicks;

        NodeInfo m_nodeInfo[NODES_COUNT];
};

#endif
