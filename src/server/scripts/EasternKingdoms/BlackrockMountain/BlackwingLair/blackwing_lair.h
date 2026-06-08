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

#ifndef DEF_BLACKWING_LAIR_H
#define DEF_BLACKWING_LAIR_H

#define BRLScriptName "instance_blackwing_lair"

#define DataHeader    "BWL"

enum
{
    BOSS_RAZORGORE              = 0,
    BOSS_VAELASTRAZ             = 1,
    BOSS_BROODLORD              = 2,
    BOSS_FIREMAW                = 3,
    BOSS_EBONROC                = 4,
    BOSS_FLAMEGOR               = 5,
    BOSS_CHROMAGGUS             = 6,
    BOSS_NEFARIAN               = 7,
    BOSS_GRINCH                 = 8,
    MAX_BOSSES                  = 9,

    TYPE_CHROMAGGUS_BREATH1     = 0,
    TYPE_CHROMAGGUS_BREATH2     = 1,
    TYPE_CHROMAGGUS_LEVER       = 2,
};

enum
{
    NPC_RAZORGORE               = 12435,
    NPC_ORB_TRIGGER             = 14449,
    NPC_GRETHOK_THE_CONTROLLER  = 12557,
    NPC_BLACKWING_DRAGON        = 12422,
    NPC_BLACKWING_TASKMASTER    = 12458,
    NPC_BLACKWING_LEGIONAIRE    = 12416,
    NPC_BLACKWING_WARLOCK       = 12459,
    NPC_BLACKWING_MAGE          = 12420,

    NPC_VAELASTRAZ              = 13020,
    NPC_BROODLORD               = 12017,
    NPC_FIRENAW                 = 11983,
    NPC_EBONROC                 = 14601,
    NPC_FLAMEGOR                = 11981,
    NPC_CHROMAGGUS              = 14020,
    NPC_VICTOR_NEFARIUS         = 10162,
    NPC_NEFARIAN                = 11583,

    GO_SUPPRESSION_DEVICE       = 179784,
};

enum
{
    DATA_RAZORGORE_THE_UNTAMED  = 1,
    DATA_VAELASTRAZ_THE_CORRUPT = 2,
    DATA_BROODLORD_LASHLAYER    = 3,
    DATA_FIRENAW                = 4,
    DATA_EBONROC                = 5,
    DATA_FLAMEGOR               = 6,
    DATA_CHROMAGGUS             = 7,
    DATA_LORD_VICTOR_NEFARIUS   = 8,
    DATA_NEFARIAN               = 9,
    MAX_DATA
};

enum BWLMisc
{
    DATA_RAZORGORE_EVENT        = 100,
    DATA_RAZORGORE_ORB          = 101,

    ACTION_EGGS_DESTROYED       = -101,
};

#endif