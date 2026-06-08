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

#ifndef DEF_TOC_H
#define DEF_TOC_H

#define DataHeader "TC"
#define MAX_ENCOUNTER  3

enum Data
{
    BOSS_GRAND_CHAMPIONS,
    BOSS_ARGENT_CHALLENGE,
    BOSS_BLACK_KNIGHT,

    DATA_MOVEMENT_DONE,
    DATA_LESSER_CHAMPIONS_DEFEATED,
    DATA_START,
    DATA_IN_POSITION,
    DATA_ARGENT_SOLDIER_DEFEATED
};

enum Actions
{
    ACTION_START_NEXT_ENCOUNTER_SKIP_INTRO  = -1,
    ACTION_START_NEXT_ENCOUNTER             = 0,

    ACTION_SUMMON_FIRST_GRAND_CHAMPION      = 1,
    ACTION_SUMMON_SECOND_GRAND_CHAMPION,
    ACTION_SUMMON_THIRD_GRAND_CHAMPION,

    ACTION_CHAMPIONS_ON_POSITIONS           = 4,

    ACTION_CHAMPION_GROUP_1_ATTACK          = 5,
    ACTION_CHAMPION_GROUP_2_ATTACK,
    ACTION_CHAMPION_GROUP_3_ATTACK,

    ACTION_CHAMPION_DEFEATED                = 8,

    ACTION_ARGENT_SOLDIERS_START            = 9,
    ACTION_ARGENT_SOLDIER_DEFEATED,

    ACTION_SUMMON_BLACK_KNIGHT              = 11,

    ACTION_OPEN_GATE                        = 12,
    ACTION_CLOSE_GATE                       = 13
};

enum Data64
{
    DATA_ANNOUNCER,
    DATA_MAIN_GATE,

    DATA_GRAND_CHAMPION_VEHICLE_1,
    DATA_GRAND_CHAMPION_VEHICLE_2,
    DATA_GRAND_CHAMPION_VEHICLE_3,

    DATA_GRAND_CHAMPION_1,
    DATA_GRAND_CHAMPION_2,
    DATA_GRAND_CHAMPION_3
};

enum CreatureIds
{
    // Horde Champions
    NPC_ORGRIMMAR_CHAMPION      = 35314,
    NPC_SILVERMOON_CHAMPION     = 35326,
    NPC_THUNDER_BLUFF_CHAMPION  = 35325,
    NPC_SENJIN_CHAMPION         = 35323,
    NPC_UNDERCITY_CHAMPION      = 35327,

    NPC_MOKRA                   = 35572,
    NPC_ERESSEA                 = 35569,
    NPC_RUNOK                   = 35571,
    NPC_ZULTORE                 = 35570,
    NPC_VISCERI                 = 35617,

    // Alliance Champions
    NPC_STORMWIND_CHAMPION      = 35328,
    NPC_GOMEREGAN_CHAMPION      = 35331,
    NPC_EXODAR_CHAMPION         = 35330,
    NPC_DARNASSUS_CHAMPION      = 35332,
    NPC_IRONFORGE_CHAMPION      = 35329,

    NPC_JACOB                   = 34705,
    NPC_AMBROSE                 = 34702,
    NPC_COLOSOS                 = 34701,
    NPC_JAELYNE                 = 34657,
    NPC_LANA                    = 34703,

    NPC_EADRIC                  = 35119,
    NPC_PALETRESS               = 34928,

    NPC_ARGENT_LIGHWIELDER      = 35309,
    NPC_ARGENT_MONK             = 35305,
    NPC_PRIESTESS               = 35307,

    NPC_BLACK_KNIGHT            = 35451,

    NPC_RISEN_JAEREN            = 35545,
    NPC_RISEN_ARELAS            = 35564,

    NPC_JAEREN                  = 35004,
    NPC_ARELAS                  = 35005,

    NPC_TIRION_FORDRING         = 34996
};

enum GameObjects
{
    GO_MAIN_GATE                = 195647,

    GO_CHAMPIONS_LOOT           = 195709,
    GO_CHAMPIONS_LOOT_H         = 195710,

    GO_EADRIC_LOOT              = 195374,
    GO_EADRIC_LOOT_H            = 195375,

    GO_PALETRESS_LOOT           = 195323,
    GO_PALETRESS_LOOT_H         = 195324
};

enum Vehicles
{
    // Grand Champions Alliance Vehicles
    VEHICLE_MARSHAL_JACOB_ALERIUS_MOUNT             = 35637,
    VEHICLE_AMBROSE_BOLTSPARK_MOUNT                 = 35633,
    VEHICLE_COLOSOS_MOUNT                           = 35768,
    VEHICLE_EVENSONG_MOUNT                          = 34658,
    VEHICLE_LANA_STOUTHAMMER_MOUNT                  = 35636,

    // Grand Champions Horde Vehicles
    VEHICLE_MOKRA_SKILLCRUSHER_MOUNT                = 35638,
    VEHICLE_ERESSEA_DAWNSINGER_MOUNT                = 35635,
    VEHICLE_RUNOK_WILDMANE_MOUNT                    = 35640,
    VEHICLE_ZUL_TORE_MOUNT                          = 35641,
    VEHICLE_DEATHSTALKER_VESCERI_MOUNT              = 35634,

    VEHICLE_ARGENT_WARHORSE                         = 35644,
    VEHICLE_ARGENT_BATTLEWORG                       = 36558,

    VEHICLE_BLACK_KNIGHT                            = 35491
};

enum Introductions
{
    SAY_INTRODUCE_EADRIC,
    SAY_INTRODUCE_PALETRESS,
    SAY_INTRODUCE_FACTION,
    SAY_INTRODUCE_MAGE,
    SAY_INTRODUCE_HUNTER,
    SAY_INTRODUCE_WARRIOR,
    SAY_INTRODUCE_ROGUE,
    SAY_INTRODUCE_SHAMAN,
    SAY_INTRODUCE_BLACK_KNIGHT
};

enum TirionTalks
{
    SAY_TIRION_WELCOME                  = 50,
    SAY_TIRION_GRAND_CHAMPIONS,
    SAY_TIRION_BEGIN_1,
    SAY_TIRION_ARGENT_CHAMPIONS,
    SAY_TIRION_BEGIN_2,
    SAY_TIRION_WELL_DONE,
    SAY_TIRION_WHAT,
    SAY_TIRION_CONGRATS,
    SAY_TIRION_GO_NOW
};

enum Spectators
{
    SPECTATOR_FX_HORDE                  = 34883,
    SPECTATOR_FX_ALLIANCE               = 34887,
    SPECTATOR_FX_HUMAN                  = 34900,
    SPECTATOR_FX_ORC,
    SPECTATOR_FX_TROLL,
    SPECTATOR_FX_TAUREN,
    SPECTATOR_FX_BLOOD_ELF,
    SPECTATOR_FX_UNDEAD,
    SPECTATOR_FX_DWARF,
    SPECTATOR_FX_DRAENEI,
    SPECTATOR_FX_NIGHT_ELF,
    SPECTATOR_FX_GNOME
};

#endif
