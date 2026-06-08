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

#include "BattlegroundBFG.h"
#include "Creature.h"
#include "GameObject.h"
#include "Language.h"
#include "Object.h"
#include "ObjectMgr.h"
#include "BattlegroundMgr.h"
#include "Player.h"
#include "World.h"
#include "WorldPacket.h"

uint32 const GilneasBuffsEntries[3] = { OBJECTID_BUFF_SPEED, OBJECTID_BUFF_REGEN, OBJECTID_BUFF_BERSERK };

float const GilneasNodes[NODES_COUNT][4] =
{
    { 1057.790f, 1278.285f, 3.1500f, 1.945662f }, // Lighthouse
    { 980.0446f, 948.7411f, 12.650f, 5.904071f }, // Waterworks
    { 1251.010f, 958.2685f, 5.6000f, 5.892280f }, // Mine
};

// x, y, z, o, rot0, rot1, rot2, rot3
float const GilneasDoors[4][8] =
{
    { 918.160f, 1336.75f, 27.6299f, 2.87927f, 0.0f, 0.0f, 0.983231f, 0.182367f },
    { 918.160f, 1336.75f, 26.6299f, 2.87927f, 0.0f, 0.0f, 0.983231f, 0.182367f },
    { 1396.15f, 977.014f, 7.43169f, 6.27043f, 0.0f, 0.0f, 0.006378f, -0.99998f },
    { 1396.15f, 977.014f, 0.33169f, 6.27043f, 0.0f, 0.0f, 0.006378f, -0.99998f },
};

float const GilneasSpiritGuides[ALL_NODES_COUNT][4] =
{
    { 1034.82f, 1335.58f, 12.0095f, 5.15f }, // Lighthouse
    { 887.578f, 937.337f, 23.7737f, 0.45f }, // Waterworks
    { 1252.23f, 836.547f, 27.7895f, 1.60f }, // Mine
    { 908.274f, 1338.6f, 27.6449f, 5.95f  }, // Alliance
    { 1401.38f, 977.125f, 7.44215f, 3.04f }, // Horde
};

float const GilneasBuffs[ALL_NODES_COUNT][4] =
{
    { 1063.564f, 1308.979f,  4.9117f, 4.03171f }, // Lighthouse
    {  990.297f,  983.373f, 12.9826f, 4.55531f }, // Waterworks
    { 1195.730f, 1020.300f,  7.9787f, 5.77704f }, // Mine
    {  966.458f, 1043.570f, 13.1467f, 0.90757f }, // Alliance Speed Buff
    { 1111.430f,  921.616f, 30.1085f, 5.56760f }, // Horde Speed Buff
};

GilneasStartingObjects const gilneasStartingObjects[GILNEAS_OBJECT_MAX] =
{
    // Lighthouse
    { OBJECT_LIGHTHOUSE_BANNER_NEUTRAL, LIGHTHOUSE_BANNER, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_BANNER_CONT_A, OBJECTID_BANNER_CONT_A, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_BANNER_CONT_H, OBJECTID_BANNER_CONT_H, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_BANNER_ALLY, OBJECTID_BANNER_A, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_BANNER_HORDE, OBJECTID_BANNER_H, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_AURA_ALLY, OBJECTID_AURA_A, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_AURA_HORDE, OBJECTID_AURA_H, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_AURA_CONTESTED, OBJECTID_AURA_C, GilneasNodes[0][0], GilneasNodes[0][1], GilneasNodes[0][2], GilneasNodes[0][3], 0, 0, std::sin(GilneasNodes[0][3] / 2.0f), std::cos(GilneasNodes[0][3] / 2.0f), RESPAWN_ONE_DAY },

    // Waterworks
    { OBJECT_WATERWORKS_BANNER_NEUTRAL, WATERWORKS_BANNER, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_BANNER_CONT_A, OBJECTID_BANNER_CONT_A, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_BANNER_CONT_H, OBJECTID_BANNER_CONT_H, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_BANNER_ALLY, OBJECTID_BANNER_A, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_BANNER_HORDE, OBJECTID_BANNER_H, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_AURA_ALLY, OBJECTID_AURA_A, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_AURA_HORDE, OBJECTID_AURA_H, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_AURA_CONTESTED, OBJECTID_AURA_C, GilneasNodes[1][0], GilneasNodes[1][1], GilneasNodes[1][2], GilneasNodes[1][3], 0, 0, std::sin(GilneasNodes[1][3] / 2.0f), std::cos(GilneasNodes[1][3] / 2.0f), RESPAWN_ONE_DAY },

    // Mine
    { OBJECT_MINE_BANNER_NEUTRAL, MINE_BANNER, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_BANNER_CONT_A, OBJECTID_BANNER_CONT_A, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_BANNER_CONT_H, OBJECTID_BANNER_CONT_H, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_BANNER_ALLY, OBJECTID_BANNER_A, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_BANNER_HORDE, OBJECTID_BANNER_H, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_AURA_ALLY, OBJECTID_AURA_A, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_AURA_HORDE, OBJECTID_AURA_H, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_AURA_CONTESTED, OBJECTID_AURA_C, GilneasNodes[2][0], GilneasNodes[2][1], GilneasNodes[2][2], GilneasNodes[2][3], 0, 0, std::sin(GilneasNodes[2][3] / 2.0f), std::cos(GilneasNodes[2][3] / 2.0f), RESPAWN_ONE_DAY },

    // Gates
    { OBJECT_GATE_A_1, OBJECTID_GATE_A_1, GilneasDoors[0][0], GilneasDoors[0][1], GilneasDoors[0][2], GilneasDoors[0][3], GilneasDoors[0][4], GilneasDoors[0][5], GilneasDoors[0][6], GilneasDoors[0][7], RESPAWN_IMMEDIATELY },
    { OBJECT_GATE_A_2, OBJECTID_GATE_A_2, GilneasDoors[1][0], GilneasDoors[1][1], GilneasDoors[1][2], GilneasDoors[1][3], GilneasDoors[1][4], GilneasDoors[1][5], GilneasDoors[1][6], GilneasDoors[1][7], RESPAWN_IMMEDIATELY },
    { OBJECT_GATE_H_1, OBJECTID_GATE_H_1, GilneasDoors[2][0], GilneasDoors[2][1], GilneasDoors[2][2], GilneasDoors[2][3], GilneasDoors[2][4], GilneasDoors[2][5], GilneasDoors[2][6], GilneasDoors[2][7], RESPAWN_IMMEDIATELY },
    { OBJECT_GATE_H_2, OBJECTID_GATE_H_2, GilneasDoors[3][0], GilneasDoors[3][1], GilneasDoors[3][2], GilneasDoors[3][3], GilneasDoors[3][4], GilneasDoors[3][5], GilneasDoors[3][6], GilneasDoors[3][7], RESPAWN_IMMEDIATELY },
    // Buffs
    { OBJECT_LIGHTHOUSE_SPEEDBUFF, GilneasBuffsEntries[0], GilneasBuffs[0][0], GilneasBuffs[0][1], GilneasBuffs[0][2], GilneasBuffs[0][3], 0, 0, std::sin(GilneasBuffs[0][3] / 2.0f), std::cos(GilneasBuffs[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_REGENBUFF, GilneasBuffsEntries[1], GilneasBuffs[0][0], GilneasBuffs[0][1], GilneasBuffs[0][2], GilneasBuffs[0][3], 0, 0, std::sin(GilneasBuffs[0][3] / 2.0f), std::cos(GilneasBuffs[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_LIGHTHOUSE_BERSERKBUFF, GilneasBuffsEntries[2], GilneasBuffs[0][0], GilneasBuffs[0][1], GilneasBuffs[0][2], GilneasBuffs[0][3], 0, 0, std::sin(GilneasBuffs[0][3] / 2.0f), std::cos(GilneasBuffs[0][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_SPEEDBUFF, GilneasBuffsEntries[0], GilneasBuffs[1][0], GilneasBuffs[1][1], GilneasBuffs[1][2], GilneasBuffs[1][3], 0, 0, std::sin(GilneasBuffs[1][3] / 2.0f), std::cos(GilneasBuffs[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_REGENBUFF, GilneasBuffsEntries[1], GilneasBuffs[1][0], GilneasBuffs[1][1], GilneasBuffs[1][2], GilneasBuffs[1][3], 0, 0, std::sin(GilneasBuffs[1][3] / 2.0f), std::cos(GilneasBuffs[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_WATERWORKS_BERSERKBUFF, GilneasBuffsEntries[2], GilneasBuffs[1][0], GilneasBuffs[1][1], GilneasBuffs[1][2], GilneasBuffs[1][3], 0, 0, std::sin(GilneasBuffs[1][3] / 2.0f), std::cos(GilneasBuffs[1][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_SPEEDBUFF, GilneasBuffsEntries[0], GilneasBuffs[2][0], GilneasBuffs[2][1], GilneasBuffs[2][2], GilneasBuffs[2][3], 0, 0, std::sin(GilneasBuffs[2][3] / 2.0f), std::cos(GilneasBuffs[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_REGENBUFF, GilneasBuffsEntries[1], GilneasBuffs[2][0], GilneasBuffs[2][1], GilneasBuffs[2][2], GilneasBuffs[2][3], 0, 0, std::sin(GilneasBuffs[2][3] / 2.0f), std::cos(GilneasBuffs[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_MINE_BERSERKBUFF, GilneasBuffsEntries[2], GilneasBuffs[2][0], GilneasBuffs[2][1], GilneasBuffs[2][2], GilneasBuffs[2][3], 0, 0, std::sin(GilneasBuffs[2][3] / 2.0f), std::cos(GilneasBuffs[2][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_ALLIANCE_SPEEDBUFF, GilneasBuffsEntries[0], GilneasBuffs[3][0], GilneasBuffs[3][1], GilneasBuffs[3][2], GilneasBuffs[3][3], 0, 0, std::sin(GilneasBuffs[3][3] / 2.0f), std::cos(GilneasBuffs[3][3] / 2.0f), RESPAWN_ONE_DAY },
    { OBJECT_HORDE_SPEEDBUFF, GilneasBuffsEntries[0], GilneasBuffs[4][0], GilneasBuffs[4][1], GilneasBuffs[4][2], GilneasBuffs[4][3], 0, 0, std::sin(GilneasBuffs[4][3] / 2.0f), std::cos(GilneasBuffs[4][3] / 2.0f), RESPAWN_ONE_DAY },
};

uint32 const GilneasNodestates[3] = { 1767, 1782, 1772 };
uint32 const GilneasNodeicons[3] = { 1842, 1846, 1845 };

uint32 const GilneasTickIntervals[4] = { 0, 9000, 3000, 1000 };
uint32 const GilneasTickPoints[4] = { 0, 10, 10, 30 };

uint32 const GilneasGraveyardIds[ALL_NODES_COUNT] = { 1736, 1738, 1735, 1740, 1739 };

uint32 const GilneasHonor[BG_HONOR_MODE_NUM] =
{
    330, // Normal honor
    200, // Holiday
};

BattlegroundBFG::BattlegroundBFG()
{
    BgObjects.resize(GILNEAS_OBJECT_MAX);
    BgCreatures.resize(ALL_NODES_COUNT + 3); // +3 for aura triggers

    StartMessageIds[BG_STARTING_EVENT_FIRST]  = LANG_BG_BG_START_TWO_MINUTES;
    StartMessageIds[BG_STARTING_EVENT_SECOND] = LANG_BG_BG_START_ONE_MINUTE;
    StartMessageIds[BG_STARTING_EVENT_THIRD]  = LANG_BG_BG_START_HALF_MINUTE;
    StartMessageIds[BG_STARTING_EVENT_FOURTH] = LANG_BG_BG_HAS_BEGUN;
}

BattlegroundBFG::~BattlegroundBFG()
{
}

void BattlegroundBFG::PostUpdateImpl(uint32 diff)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    uint8 teamPoints[BG_TEAMS_COUNT] = { 0, 0 };

    for (uint8 node = 0; node < NODES_COUNT; ++node)
    {
        // 3sec delay to spawn a new banner
        if (m_nodeInfo[node].timer)
        {
            if (m_nodeInfo[node].timer > diff)
                m_nodeInfo[node].timer -= diff;
            else
            {
                m_nodeInfo[node].timer = 0;
                CreateBanner(node, m_nodeInfo[node].currBannerState, m_nodeInfo[node].team, false);
            }
        }
        // 1 minute cap timer on each node from a contested state.
        if (m_nodeTimers[node])
        {
            if (m_nodeTimers[node] > diff)
                m_nodeTimers[node] -= diff;
            else
            {
                m_nodeTimers[node] = 0;

                // Change from contested to occupied
                uint8 const team = m_nodeInfo[node].team;
                uint8 const contestedBanner = node * 8 + team + 3;
                uint8 const occupiedBanner = node * 8 + team + 1;

                // Burn current contested banner
                DeleteBanner(contestedBanner);

                // Create new occupied banner
                CreateBanner(node, occupiedBanner, team, true);
                SendNodeUpdate(node);
                NodeOccupied(node, team == TEAM_ALLIANCE ? ALLIANCE : HORDE);

                // Message to chatlog
                if (team == TEAM_ALLIANCE)
                {
                    SendMessage2ToAll(LANG_BG_BG_NODE_TAKEN, CHAT_MSG_BG_SYSTEM_ALLIANCE, NULL, LANG_BG_BG_ALLY, GetNodeNameId(node));
                    PlaySoundToAll(SOUND_NODE_CAPTURED_ALLIANCE);
                }
                else
                {
                    SendMessage2ToAll(LANG_BG_BG_NODE_TAKEN, CHAT_MSG_BG_SYSTEM_HORDE, NULL, LANG_BG_BG_HORDE, GetNodeNameId(node));
                    PlaySoundToAll(SOUND_NODE_CAPTURED_HORDE);
                }
            }
        }

        for (uint8 n = 0; n < BG_TEAMS_COUNT; ++n)
            teamPoints[n] = GetBasesAmount(n);
    }

    // Accumulate points
    for (uint8 n = 0; n < BG_TEAMS_COUNT; ++n)
    {
        uint8 points = teamPoints[n];
        if (!points)
            continue;

        m_lastTick[n] += diff;
        uint32 const tickPoints = GilneasTickPoints[points];

        if (m_lastTick[n] >= GilneasTickIntervals[points])
        {
            m_lastTick[n] -= GilneasTickIntervals[points];
            m_TeamScores[n] += tickPoints;
            m_honorScoreTicks[n] += tickPoints;

            if (m_honorScoreTicks[n] >= m_honorTicks)
            {
                RewardHonorToTeam(GetBonusHonorFromKill(1), n == TEAM_ALLIANCE ? ALLIANCE : HORDE);
                m_honorScoreTicks[n] -= m_honorTicks;
            }

            // Resource warning (1800 resources)
            if (!m_isInformedNearVictory && m_TeamScores[n] > RESOURCES_WARN)
            {
                if (n == TEAM_ALLIANCE)
                    SendMessageToAll(LANG_BG_AB_A_NEAR_VICTORY, CHAT_MSG_BG_SYSTEM_NEUTRAL);
                else
                    SendMessageToAll(LANG_BG_AB_H_NEAR_VICTORY, CHAT_MSG_BG_SYSTEM_NEUTRAL);

                PlaySoundToAll(SOUND_NEAR_VICTORY);
                m_isInformedNearVictory = true;
            }

            if (m_TeamScores[n] > MAX_GILNEAS_TEAM_SCORE)
                m_TeamScores[n] = MAX_GILNEAS_TEAM_SCORE;

            // Update worldstate
            if (n == TEAM_ALLIANCE)
                UpdateWorldState(WORLDSTATE_ALLIANCE_SCORE, m_TeamScores[n]);
            else
                UpdateWorldState(WORLDSTATE_HORDE_SCORE, m_TeamScores[n]);

            // Don't Get Cocky Kid
            uint8 otherTeam = GetSecondTeam(n);
            if (m_TeamScores[n] > m_TeamScores[otherTeam] + 500)
                m_TeamScoresDisadvantage[otherTeam] = true;
        }
    }

    // Test win condition
    if (m_TeamScores[TEAM_ALLIANCE] >= MAX_GILNEAS_TEAM_SCORE)
        EndBattleground(ALLIANCE);

    if (m_TeamScores[TEAM_HORDE] >= MAX_GILNEAS_TEAM_SCORE)
        EndBattleground(HORDE);
}

void BattlegroundBFG::StartingEventCloseDoors()
{
    // Remove banners, auras and buffs
    for (uint8 n = 0; n < GILNEAS_OBJECT_MAX; ++n)
    {
        switch (n)
        {
            case OBJECT_GATE_A_1:
            case OBJECT_GATE_A_2:
            case OBJECT_GATE_H_1:
            case OBJECT_GATE_H_2:
                DoorClose(n);
                SpawnBGObject(n, RESPAWN_IMMEDIATELY);
                continue;
        }
        SpawnBGObject(n, RESPAWN_ONE_DAY);
    }

    // Starting base spirit guides
    NodeOccupied(GILNEAS_SPIRIT_ALIANCE, ALLIANCE);
    NodeOccupied(GILNEAS_SPIRIT_HORDE, HORDE);
}

void BattlegroundBFG::StartingEventOpenDoors()
{
    for (uint8 n = OBJECT_GATE_A_1; n <= OBJECT_GATE_H_2; ++n)
        DoorOpen(n);

    for (uint8 n = 0; n < GILNEAS_OBJECT_MAX; ++n)
        SpawnBGObject(n, RESPAWN_ONE_DAY);

    for (uint8 n = 0; n < NODES_COUNT; ++n)
    {
        uint8 const buff = urand(0, 2);
        SpawnBGObject(OBJECT_LIGHTHOUSE_SPEEDBUFF + n * 3 + buff, RESPAWN_IMMEDIATELY);
    }

    for (uint8 n = 0; n < ALL_NODES_COUNT - NODES_COUNT; ++n)
        SpawnBGObject(OBJECT_ALLIANCE_SPEEDBUFF + n, RESPAWN_IMMEDIATELY);

    for (uint8 n = OBJECT_LIGHTHOUSE_BANNER_NEUTRAL; n <= OBJECT_MINE_BANNER_NEUTRAL; n += 8)
        SpawnBGObject(n, RESPAWN_IMMEDIATELY);

    StartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, GILNEAS_START_BATTLE);
}

void BattlegroundBFG::AddPlayer(Player* player)
{
    Battleground::AddPlayer(player);
    m_playerScores[player->GetGUID()] =
        new BattlegroundBFGScore(player->GetBGTeam(), player->GetActiveTalentTree());
}

void BattlegroundBFG::CreateBanner(uint8 node, uint8 type, uint32 team, bool delay)
{
    // Just put it into the queue
    if (delay)
    {
        m_nodeInfo[node].timer = 2000;
        m_nodeInfo[node].setBannerState(type);
        m_nodeInfo[node].team = team;
        return;
    }

    SpawnBGObject(type, RESPAWN_IMMEDIATELY);
}

void BattlegroundBFG::DeleteBanner(uint8 type)
{
    if (GameObject* const gameobject = GetBGObject(type))
        gameobject->SendObjectDeSpawnAnim(gameobject->GetGUID());
    SpawnBGObject(type, RESPAWN_ONE_DAY);
}

int32 BattlegroundBFG::GetNodeNameId(uint8 node) const
{
    switch (node)
    {
        case NODE_LIGHTHOUSE:
            return LANG_BG_BG_NODE_LIGHTHOUSE;
        case NODE_WATERWORKS:
            return LANG_BG_BG_NODE_WATERWORKS;
        case NODE_MINE:
            return LANG_BG_BG_NODE_MINE;
    }

    return 0;
}

void BattlegroundBFG::FillInitialWorldStates(WorldPacket& data)
{
    // Node icons
    for (uint8 n = 0; n < NODES_COUNT; ++n)
        data << uint32(GilneasNodeicons[n]) << uint32(m_nodeInfo[n].currBannerState == (n * 8) ? 1 : 0);

    // Node occupied states
    for (uint8 n = 0; n < NODES_COUNT; ++n)
        for (uint8 i = 0; i < 4; ++i)
            data << uint32(GilneasNodestates[n] + i) << uint32(m_nodeInfo[n].currBannerState == (n * 8 + i + 1) ? 1 : 0);

    data << uint32(WORLDSTATE_ALLIANCE_BASES) << uint32(GetBasesAmount(TEAM_ALLIANCE));
    data << uint32(WORLDSTATE_HORDE_BASES) << uint32(GetBasesAmount(TEAM_HORDE));

    // Team scores
    data << uint32(WORLDSTATE_MAX_SCORE) << uint32(MAX_GILNEAS_TEAM_SCORE);
    data << uint32(WORLDSTATE_RESOURCES_WARN) << uint32(RESOURCES_WARN);
    data << uint32(WORLDSTATE_ALLIANCE_SCORE) << uint32(m_TeamScores[TEAM_ALLIANCE]);
    data << uint32(WORLDSTATE_HORDE_SCORE) << uint32(m_TeamScores[TEAM_HORDE]);

    // other unknown
    data << uint32(1787) << uint32(0);
    data << uint32(1788) << uint32(0);
    data << uint32(1789) << uint32(0);
    data << uint32(1790) << uint32(0);
    data << uint32(1792) << uint32(0);
    data << uint32(1793) << uint32(0);
    data << uint32(1794) << uint32(0);
    data << uint32(1795) << uint32(0);
    data << uint32(1843) << uint32(1);
    data << uint32(1844) << uint32(1);
    data << uint32(1861) << uint32(2);
}

uint8 BattlegroundBFG::GetBasesAmount(uint32 team) const
{
    uint8 teamIndex = 0;
    for (uint8 n = 0; n < NODES_COUNT; ++n)
    {
        uint8 const occupiedBanner = n * 8 + team + 1;
        if (m_nodeInfo[n].currBannerState == occupiedBanner && m_nodeInfo[n].team == team)
            ++teamIndex;
    }

    return teamIndex;
}

void BattlegroundBFG::SendNodeUpdate(uint8 node)
{
    // Node icons
    UpdateWorldState(GilneasNodeicons[node], m_nodeInfo[node].currBannerState == (node * 8) ? 1 : 0);

    // Node occupied states
    for (uint8 n = 0; n < 4; ++n)
        UpdateWorldState(GilneasNodestates[node] + n, m_nodeInfo[node].currBannerState == (node * 8 + n + 1) ? 1 : 0);

    UpdateWorldState(WORLDSTATE_ALLIANCE_BASES, GetBasesAmount(TEAM_ALLIANCE));
    UpdateWorldState(WORLDSTATE_HORDE_BASES, GetBasesAmount(TEAM_HORDE));
}

void BattlegroundBFG::NodeOccupied(uint8 node, uint32 team)
{
    if (!AddSpiritGuide(node, GilneasSpiritGuides[node][0], GilneasSpiritGuides[node][1], GilneasSpiritGuides[node][2], GilneasSpiritGuides[node][3], team))
        return;

    if (node >= NODES_COUNT)
        return;

    uint8 const triggerType = node + ALL_NODES_COUNT;

    Creature* trigger = GetBgMap()->GetCreature(BgCreatures[triggerType]);

    if (!trigger)
       trigger = AddCreature(WORLD_TRIGGER, triggerType, team, GilneasNodes[node][0], GilneasNodes[node][1], GilneasNodes[node][2], GilneasNodes[node][3]);

    if (trigger)
    {
        trigger->setFaction(team == ALLIANCE ? 84 : 83);
        trigger->CastSpell(trigger, SPELL_HONORABLE_DEFENDER_25Y, false);
    }
}

void BattlegroundBFG::NodeDeOccupied(uint8 node)
{
    if (node >= NODES_COUNT)
        return;

    ObjectGuid guid = BgCreatures[node];
    if (!guid)
    {
        TC_LOG_ERROR("bg.battleground", "No creature found in node %u", node);
        return;
    }

    // Remove bonus honor aura trigger bunny when node is lost
    DelCreature(node + ALL_NODES_COUNT);

    // Players waiting to resurrect at this node are sent to closest owned graveyard
    GuidVector ghostList = m_ReviveQueue[guid];
    if (!ghostList.empty())
    {
        WorldSafeLocsEntry const* closestGrave = NULL;
        for (GuidVector::const_iterator itr = ghostList.begin(); itr != ghostList.end(); ++itr)
        {
            Player* const player = ObjectAccessor::FindPlayer(*itr);
            if (!player)
                continue;

            if (!closestGrave)
                closestGrave = GetClosestGraveYard(player);

            if (closestGrave)
                player->TeleportTo(GetMapId(), closestGrave->x, closestGrave->y, closestGrave->z, player->GetOrientation());
        }
    }

    DelCreature(node);
}

void BattlegroundBFG::EventPlayerClickedOnFlag(Player* player, GameObject* gameobject)
{
    if (GetStatus() != STATUS_IN_PROGRESS)
        return;

    int8 node = -1;
    for (uint8 i = OBJECT_LIGHTHOUSE_BANNER_NEUTRAL; i < OBJECT_MINE_AURA_ALLY; ++i)
    {
        if (BgObjects[i] == gameobject->GetGUID())
        {
            node = GetNodeFromObjectType(i);
            break;
        }
    }

    if (node == -1)
        return;

    uint32 const team = player->GetTeamId();

    player->RemoveAurasWithInterruptFlags(AURA_INTERRUPT_FLAG_ENTER_PVP_COMBAT);
    player->RemoveAurasByType(SPELL_AURA_MOUNTED); // Calls Dismount()

    uint32 sound = 0;

    uint8 const neutral = node * 8;
    uint8 const occupiedByOurTeam = neutral + team + 1;
    uint8 const occupiedByOtherTeam = neutral + GetSecondTeam(team) + 1;
    uint8 const claimedByOurTeam = occupiedByOurTeam + 2;
    //uint8 const claimedByOtherTeam = occupiedByOtherTeam + 2;

    NodeInfo& nodeInfo = m_nodeInfo[node];

    uint8 newBannerState = 0;

    if (nodeInfo.currBannerState == occupiedByOurTeam || nodeInfo.currBannerState == claimedByOurTeam)
        return;

    if (nodeInfo.currBannerState == neutral)
    {
        UpdatePlayerScore(player, SCORE_BASES_ASSAULTED, 1);

        newBannerState = claimedByOurTeam;
        m_nodeTimers[node] = FLAG_CAPTURING_TIMER;

        if (team == TEAM_ALLIANCE)
            SendMessage2ToAll(LANG_BG_BG_NODE_CLAIMED, CHAT_MSG_BG_SYSTEM_ALLIANCE, player, GetNodeNameId(node), LANG_BG_BG_ALLY);
        else
            SendMessage2ToAll(LANG_BG_BG_NODE_CLAIMED, CHAT_MSG_BG_SYSTEM_HORDE, player, GetNodeNameId(node), LANG_BG_BG_HORDE);

        sound = SOUND_NODE_CLAIMED;
    }
    else if (nodeInfo.currBannerState == occupiedByOtherTeam || nodeInfo.prevBannerState != occupiedByOurTeam)
    {
        UpdatePlayerScore(player, SCORE_BASES_ASSAULTED, 1);

        newBannerState = claimedByOurTeam;
        m_nodeTimers[node] = FLAG_CAPTURING_TIMER;

        if (team == TEAM_ALLIANCE)
            SendMessage2ToAll(LANG_BG_BG_NODE_ASSAULTED, CHAT_MSG_BG_SYSTEM_ALLIANCE, player, GetNodeNameId(node));
        else
            SendMessage2ToAll(LANG_BG_BG_NODE_ASSAULTED, CHAT_MSG_BG_SYSTEM_HORDE, player, GetNodeNameId(node));

        sound = (team == TEAM_ALLIANCE) ? SOUND_NODE_ASSAULTED_ALLIANCE : SOUND_NODE_ASSAULTED_HORDE;
    }
    else // if (nodeInfo.currBannerState == claimedByOtherTeam && nodeInfo.prevBannerState != occupiedByOurTeam)
    {
        UpdatePlayerScore(player, SCORE_BASES_DEFENDED, 1);

        newBannerState = occupiedByOurTeam;
        m_nodeTimers[node] = 0;

        NodeOccupied(node, team == TEAM_ALLIANCE ? ALLIANCE : HORDE);

        if (team == TEAM_ALLIANCE)
            SendMessage2ToAll(LANG_BG_BG_NODE_DEFENDED, CHAT_MSG_BG_SYSTEM_ALLIANCE, player, GetNodeNameId(node));
        else
            SendMessage2ToAll(LANG_BG_BG_NODE_DEFENDED, CHAT_MSG_BG_SYSTEM_HORDE, player, GetNodeNameId(node));
    }

    // Burn current banner
    DeleteBanner(nodeInfo.currBannerState);

    // Create new banner
    CreateBanner(node, newBannerState, team, true);
    SendNodeUpdate(node);

    if (sound)
        PlaySoundToAll(sound);

    if (nodeInfo.currBannerState == claimedByOurTeam && nodeInfo.prevBannerState == occupiedByOtherTeam)
        NodeDeOccupied(node);
}

uint32 BattlegroundBFG::GetSecondTeam(uint32 team) const
{
    if (team == TEAM_ALLIANCE)
        return TEAM_HORDE;
    else
        return TEAM_ALLIANCE;
}

bool BattlegroundBFG::SetupBattleground()
{
    for (uint8 n = 0; n < GILNEAS_OBJECT_MAX; ++n)
    {
        if (!AddObject(gilneasStartingObjects[n].type,
            gilneasStartingObjects[n].entry,
            gilneasStartingObjects[n].x,
            gilneasStartingObjects[n].y,
            gilneasStartingObjects[n].z,
            gilneasStartingObjects[n].o,
            gilneasStartingObjects[n].rotation0,
            gilneasStartingObjects[n].rotation1,
            gilneasStartingObjects[n].rotation2,
            gilneasStartingObjects[n].rotation3,
            gilneasStartingObjects[n].respawnTime))
        {
            TC_LOG_ERROR("bg.battleground", "Battle of Gilneas: Failed to spawn some objects! Battleground was not created!");
            return false;
        }
    }

    return true;
}

void BattlegroundBFG::Reset()
{
    Battleground::Reset();

    for (uint8 n = 0; n < BG_TEAMS_COUNT; ++n)
    {
        m_TeamScores[n]             = 0;
        m_lastTick[n]               = 0;
        m_honorScoreTicks[n]        = 0;
        m_TeamScoresDisadvantage[n] = false;
    }

    for (uint8 n = 0; n < NODES_COUNT; ++n)
    {
        m_nodeTimers[n]  = 0;
        m_nodeInfo[n].timer = 0;
        m_nodeInfo[n].currBannerState = n * 8;
        m_nodeInfo[n].prevBannerState = n * 8;
        m_nodeInfo[n].team = 2;
    }

    for (uint8 n = 0; n < ALL_NODES_COUNT + 3; ++n) // +3 for aura triggers
        DelCreature(n);

    m_isInformedNearVictory = false;
    bool isBGWeekend        = sBattlegroundMgr->IsBGWeekend(GetTypeID());
    m_honorTicks            = isBGWeekend ? GilneasHonor[BG_HOLIDAY] : GilneasHonor[BG_NORMAL];
}

int8 BattlegroundBFG::GetNodeFromObjectType(uint8 objectType) const
{
    int8 node = -1;
    if (objectType <= OBJECT_LIGHTHOUSE_AURA_CONTESTED)
        node = NODE_LIGHTHOUSE;
    else if (objectType >= OBJECT_WATERWORKS_BANNER_NEUTRAL && objectType <= OBJECT_WATERWORKS_AURA_CONTESTED)
        node = NODE_WATERWORKS;
    else if (objectType >= OBJECT_MINE_BANNER_NEUTRAL && objectType <= OBJECT_MINE_AURA_CONTESTED)
        node = NODE_MINE;

    return node;
}

void BattlegroundBFG::UpdatePlayerScore(Player* player, uint32 type, uint32 value, bool doAddHonor)
{
    BattlegroundScore * const score = getScoreDataFor(player->GetGUID());
    if (!score)
        return;

    switch (type)
    {
        case SCORE_BASES_ASSAULTED:
            ((BattlegroundBFGScore*)score)->BasesAssaulted += value;
            player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BG_OBJECTIVE_CAPTURE, OBJECTIVE_ASSAULT_BASE);
            break;
        case SCORE_BASES_DEFENDED:
            ((BattlegroundBFGScore*)score)->BasesDefended += value;
            player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_BG_OBJECTIVE_CAPTURE, OBJECTIVE_DEFEND_BASE);
            break;
        default:
            Battleground::UpdatePlayerScore(player, type, value, doAddHonor);
            break;
    }
}

void BattlegroundBFG::EndBattleground(uint32 winner)
{
    // Win reward
    if (winner == ALLIANCE)
        RewardHonorToTeam(GetBonusHonorFromKill(1), ALLIANCE);

    if (winner == HORDE)
        RewardHonorToTeam(GetBonusHonorFromKill(1), HORDE);

    // Complete rewards
    RewardHonorToTeam(GetBonusHonorFromKill(1), HORDE);
    RewardHonorToTeam(GetBonusHonorFromKill(1), ALLIANCE);

    Battleground::EndBattleground(winner);
}

WorldSafeLocsEntry const* BattlegroundBFG::GetClosestGraveYard(Player* player)
{
    uint32 const team = player->GetTeamId();
    std::list<uint32> graveyards;

    for (int i = 0; i < NODES_COUNT; ++i)
    {
        // Node owned by us (current state also "owned by us") and distance is more than 100yards
        if (m_nodeInfo[i].team == team
            && m_nodeInfo[i].currBannerState == (i * 8 + team + 1)
            && player->GetExactDistSq(GilneasNodes[i][0], GilneasNodes[i][1], GilneasNodes[i][2]) >= BG_BG_MIN_DISTANCE_TO_FLAG)
        {
            graveyards.push_back(GilneasGraveyardIds[i]);
        }
    }

    WorldSafeLocsEntry const* graveyard = NULL;
    size_t size = graveyards.size();

    switch (size)
    {
        case 0: // There is no node controled by us (not contested) or we are closer than 100yards to the one controled. Spawn at base
            return sWorldSafeLocsStore.LookupEntry(GilneasGraveyardIds[team + NODES_COUNT]);
        case 1:
            return sWorldSafeLocsStore.LookupEntry(*graveyards.begin());
        default:
        {
            float dist = 1000000000.0f;
            for (std::list<uint32>::const_iterator itr = graveyards.begin(); itr != graveyards.end(); ++itr)
            {
                if (WorldSafeLocsEntry const* const curr_grave = sWorldSafeLocsStore.LookupEntry(*itr))
                {
                    float curr_dist = player->GetExactDistSq(curr_grave->x, curr_grave->y, curr_grave->z);

                    if (dist > curr_dist)
                    {
                        dist = curr_dist;
                        graveyard = curr_grave;
                    }
                }
            }
            break;
        }
    }

    return graveyard;
}

bool BattlegroundBFG::IsAllNodesControlledByTeam(uint32 team) const
{
    uint32 count = 0;
    for (uint8 n = 0; n < NODES_COUNT; ++n)
        if (m_nodeInfo[n].currBannerState == (n * 8 + team + 1))
            ++count;

    return count == NODES_COUNT;
}

bool BattlegroundBFG::BuffCanChange(int32 index) const
{
    switch (index) {
        case OBJECT_ALLIANCE_SPEEDBUFF:
        case OBJECT_HORDE_SPEEDBUFF:
            return false;
        default:
            return true;
    }
}
