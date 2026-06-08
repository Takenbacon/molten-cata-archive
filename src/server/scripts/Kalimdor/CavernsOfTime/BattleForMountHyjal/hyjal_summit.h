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

#ifndef DEF_HYJAL_H
#define DEF_HYJAL_H

#define DataHeader "HY"

uint32 const EncounterCount                 = 5;

enum
{
    BOSS_RAGE_WINTERCHILL                   = 0,
    BOSS_ANETHERON                          = 1,
    BOSS_KAZROGAL                           = 2,
    BOSS_AZGALOR                            = 3,
    BOSS_ARCHIMONDE                         = 4,

    TYPE_RAGE_WINTERCHILL_EVENT             = 100,
    TYPE_ANETHERON_EVENT                    = 101,
    TYPE_KAZROGAL_EVENT                     = 102,
    TYPE_AZGALOR_EVENT                      = 103,
    TYPE_ALLIANCE_RETREAT                   = 104,
    TYPE_HORDE_RETREAT                      = 105,

    TYPE_IVADERS_PATH_ID                    = 106,

    DATA_IVADERS_PATH_ALLIANCE_DEFAULT      = 1,
    DATA_IVADERS_PATH_HORDE_DEFAULT         = 2,
    DATA_IVADERS_PATH_HORDE_GARGOYLE        = 3,
    DATA_IVADERS_PATH_HORDE_FROST_WYRM      = 4,
    DATA_IVADERS_PATH_TWO_HORDE_GARGOYLE    = 5,
    DATA_IVADERS_PATH_ALLIANCE_REATREAT     = 6,
    DATA_IVADERS_PATH_HORDE_REATREAT        = 7,

    TYPE_IVADERS_ATTACK_POINT               = 107,

    ACTION_INVADER_DIED                     = -100,
    ACTION_INFORM_INVADERS_INCOME           = -101,
    ACTION_INFORM_EVENT_DONE                = -102,
    ACTION_DEFENDERS_LEADER_DIED            = -103,
    ACTION_RESPAWN_DEFENDERS                = -104,
    ACTION_START_INTRO                      = -105,

    DATA_ANETHERON                          = 1,
    DATA_ARCHIMONDE                         = 3,
    DATA_AZGALOR                            = 5,
    DATA_JAINAPROUDMOORE                    = 7,
    DATA_KAZROGAL                           = 8,
    DATA_RAGEWINTERCHILL                    = 10,
    DATA_THRALL                             = 12,
    DATA_TYRANDEWHISPERWIND                 = 13,
};

enum WorldStateIds
{
    WORLD_STATE_WAVES                       = 2842,
    WORLD_STATE_ENEMY                       = 2453,
    WORLD_STATE_ENEMYCOUNT                  = 2454
};

enum CreaturesIds
{
    // Trash Mobs summoned in waves
    NECROMANCER                             = 17899,
    ABOMINATION                             = 17898,
    GHOUL                                   = 17895,
    BANSHEE                                 = 17905,
    CRYPT_FIEND                             = 17897,
    GARGOYLE                                = 17906,
    FROST_WYRM                              = 17907,
    GIANT_INFERNAL                          = 17908,
    FEL_STALKER                             = 17916,

    JAINA                                   = 17772,
    THRALL                                  = 17852,
    TYRANDE                                 = 17948,

    // Bosses summoned after every 8 waves
    RAGE_WINTERCHILL                        = 17767,
    ANETHERON                               = 17808,
    KAZROGAL                                = 17888,
    AZGALOR                                 = 17842,
    ARCHIMONDE                              = 17968,
    NPC_WORLD_TRIGGER_TINY                  = 21987,
    NPC_CHANNEL_TARGET                      = 22418
};

enum GameobjectIds
{
    GO_HORDE_ENCAMPMENT_PORTAL              = 182060,
    GO_NIGHT_ELF_VILLAGE_PORTAL             = 182061,
    GO_ANCIENT_GEM                          = 185557,
    GO_ROARING_FLAME                        = 182592
};

#define MINRAIDDAMAGE 700000 // minimal damage before trash can drop loot and reputation, resets if faction leader dies

#endif
