/*
* Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

enum NPCs
{
    NPC_ZEVRIM_THORNHOOF        = 11490,
    NPC_OLD_IRONBARK            = 11491,
    NPC_ALZZIN_THE_WILDSHAPER   = 11492,
    NPC_PRINCE_TORTHELDRIN      = 11486,
    NPC_IMMOLTHAR               = 11496,
    NPC_MANA_REMNANT            = 11483,
    NPC_ARCANE_ABERRATION       = 11480,
    NPC_HIGHBORNE_SUMMONER      = 11466
};

enum GameObjects
{
    GO_CRUMBLE_WALL             = 177220,
    GO_CRYSTAL_VINE             = 179502,
    GO_FELVINE_SHARD            = 179559,
    GO_FORCEFIELD               = 179503
};

enum Data
{
    DATA_FORCEFIELD             = 1
};

Position const FelvineShardPos[3] =
{
    { 271.3410f, -432.1393f, -119.9618f, 0.2555f },
    { 269.5560f, -433.4536f, -119.9618f, 0.2163f },
    { 271.1923f, -434.4335f, -119.9618f, 2.3353f }
};