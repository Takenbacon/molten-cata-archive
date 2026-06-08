/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

#ifndef DEF_THEBLACKMORASS_H
#define DEF_THEBLACKMORASS_H

#define DataHeader "TBM"

uint32 const EncounterCount             = 3;    // 3 Bosses
uint32 const DataCount                  = 3;    // 3 Data containerrs

enum DataTypes
{
    DATA_ENCOUNTER                      = 0,
    DATA_RIFT                           = 1,
    DATA_SHIELD                         = 2,
    
    DATA_MEDIVH                         = 3,

    BOSS_CHRONO_LORD_DEJA               = 0,
    BOSS_TEMPORUS                       = 1,
    BOSS_AEONUS                         = 2,

    SPELL_RIFT_CHANNEL                  = 31387
};

enum WorldStateIds
{
    WORLD_STATE_BM                      = 2541,
    WORLD_STATE_BM_SHIELD               = 2540,
    WORLD_STATE_BM_RIFT                 = 2784
};

enum QuestIds
{
    QUEST_OPENING_PORTAL                = 10297,
    QUEST_MASTER_TOUCH                  = 9836
};

enum CreatureIds
{
    NPC_MEDIVH                          = 15608,
    NPC_TIME_RIFT                       = 17838,
    NPC_TIME_KEEPER                     = 17918,
    NPC_RIFT_KEEPER                     = 21104,
    NPC_RIFT_LORD                       = 17839,
    NPC_CHRONO_LORD_DEJA                = 17879,
    NPC_INFINITE_CHRONO_LORD            = 21697,
    NPC_TEMPORUS                        = 17880,
    NPC_INFINITE_TIMEREAVER             = 21698,
    NPC_AEONUS                          = 17881,
    NPC_INFINITE_ASSASIN                = 17835,
    NPC_INFINITE_WHELP                  = 21818,
    NPC_INFINITE_CHRONOMANCER           = 17892,
    NPC_INFINITE_EXECUTIONER            = 18994,
    NPC_INFINITE_VANQUISHER             = 18995
};

Position const RiftLocations[4] =
{
    { -2041.06f, 7042.08f, 29.99f, 1.30f },
    { -1968.18f, 7042.11f, 21.93f, 2.12f },
    { -1885.82f, 7107.36f, 22.32f, 3.07f },
    { -1928.11f, 7175.95f, 22.11f, 3.44f }
};

#endif
