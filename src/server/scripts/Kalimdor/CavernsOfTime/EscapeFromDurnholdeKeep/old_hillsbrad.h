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

#ifndef DEF_OLD_HILLSBRAD_H
#define DEF_OLD_HILLSBRAD_H

#define DataHeader "OH"
#define EncounterCount 3

enum DataTypes
{
    TYPE_BARREL_DIVERSION           = 1,
    TYPE_THRALL_EVENT               = 2,
    TYPE_THRALL_PART1               = 3,
    TYPE_THRALL_PART2               = 4,
    TYPE_THRALL_PART3               = 5,
    TYPE_THRALL_PART4               = 6,

    DATA_THRALL                     = 7,
    DATA_TARETHA                    = 8,
    DATA_EPOCH                      = 9,
    DATA_PLAYER                     = 10,

    TYPE_THRALL_DEATH_COUNTER       = 11,

    BOSS_DRAKE                      = 0,
    BOSS_SKARLOC                    = 1,
    BOSS_EPOCH_HUNTER               = 2
};

enum WorldStateIds
{
    WORLD_STATE_OH                  = 2436
};

Position const posCheckpoints[4]
{
    { 2231.88f, 119.956f, 82.2978f, 4.216f },
    { 2055.40f, 242.900f, 63.3418f, 2.157f },
    { 2486.91f, 626.356f, 58.0761f, 1.645f },
    { 2660.57f, 659.173f, 61.9370f, 5.781f }
};

#endif

