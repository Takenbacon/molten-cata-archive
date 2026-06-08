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

#ifndef DEF_CULLING_OF_STRATHOLME_H
#define DEF_CULLING_OF_STRATHOLME_H

#define DataHeader "CS"
#define CoSScriptName "instance_culling_of_stratholme"
uint32 const EncounterCount = 5;

enum DataTypes
{
    DATA_MEATHOOK               = 0,
    DATA_SALRAMM,
    DATA_EPOCH,
    DATA_MAL_GANIS,
    DATA_INFINITE,
    DATA_ARTHAS,
    DATA_SHKAF_GATE,
    DATA_MAL_GANIS_GATE_1,
    DATA_MAL_GANIS_GATE_2,
    DATA_EXIT_GATE,
    DATA_MAL_GANIS_CHEST,

    DATA_INTRO                  = 0,
    DATA_PURGE,
    DATA_TOWN_HALL,
    DATA_GAUNTLET,
    DATA_CRUSADERS_SQUARE,
    DATA_CRATE_COUNT,
    DATA_INFINITE_COUNTER,
    MAX_DATA
};

enum CreatureIds
{
    NPC_MEATHOOK                        = 26529,
    NPC_SALRAMM                         = 26530,
    NPC_EPOCH                           = 26532,
    NPC_MAL_GANIS                       = 26533,
    NPC_INFINITE                        = 32273,
    NPC_ARTHAS                          = 26499,
    NPC_JAINA                           = 26497,
    NPC_UTHER                           = 26528,
    NPC_KNIGHT                          = 28612,
    NPC_CHROMIE                         = 26527,
    NPC_CHROMIE_2                       = 27915,
    NPC_CHROMIE_3                       = 30997,
    NPC_HOURGLASS                       = 28656,
    NPC_GENERIC_BUNNY                   = 28960,

    NPC_TIME_RIFT                       = 28409,
    NPC_GUARDIAN_OF_TIME                = 32281,

    NPC_INFINITE_ADVERSARY              = 27742,
    NPC_INFINITE_HUNTER                 = 27743,
    NPC_INFINITE_AGENT                  = 27744,
    NPC_ZOMBIE                          = 27737,
    NPC_GHOUL                           = 28249,
    NPC_NECROMANCER                     = 28200,
    NPC_STALKER                         = 28199,
    NPC_FIEND                           = 27734,
    NPC_GOLEM                           = 28201,
    NPC_EGHOUL                          = 27729,
    NPC_CONSTRUCT                       = 27736,

    NPC_INVIS_TARGET                    = 20562,

    NPC_KNIGHT_ESCORT                   = 27745,
    NPC_PRIEST_ESCORT                   = 27747,
    NPC_STRATHOLME_CITIZEN              = 28167,
    NPC_STRATHOLME_RESIDENT             = 28169,
    NPC_AGITATED_STRATH_CITIZEN         = 31126,
    NPC_AGITATED_STRATH_RESIDENT        = 31127,

    NPC_LORDAERON_CRIER                 = 27913
};

enum EncounterData
{
    ENCOUNTER_WAVES_NUMBER              = 10,
    ENCOUNTER_WAVES_MAX_SPAWNS          = 5,
    ENCOUNTER_RIFT_NUMBER               = 4,
    ENCOUNTER_RIFT_MAX_SPAWNS           = 6
};

enum GameObjectIds
{
    GO_SHKAF_GATE                       = 188686,
    GO_MALGANIS_GATE_1                  = 187711,
    GO_MALGANIS_GATE_2                  = 187723,
    GO_EXIT_GATE                        = 191788,
    GO_MALGANIS_CHEST_N                 = 190663,
    GO_MALGANIS_CHEST_H                 = 193597,
    GO_SUSPICIOUS_CRATE                 = 190094,
    GO_PLAGUED_CRATE                    = 190095
};

enum WorldStatesCoT
{
    WORLDSTATE_SHOW_CRATES              = 3479,
    WORLDSTATE_CRATES_REVEALED          = 3480,
    WORLDSTATE_WAVE_COUNT               = 3504,
    WORLDSTATE_TIME_GUARDIAN            = 3931,
    WORLDSTATE_TIME_GUARDIAN_SHOW       = 3932
};

enum CrateSpells
{
    SPELL_CRATES_CREDIT     = 58109
};

enum Texts
{
    SAY_CRATES_COMPLETED    = 0,
    // Chromie
    SAY_INFINITE_START      = 0, // On Infinite Corruptor event start
    SAY_INFINITE            = 1, // On Infinite Corruptor event at 5 minutes
    SAY_INFINITE_FAIL       = 2, // On Infinite Corruptor event fail
    // Infinite Corruptor
    SAY_FAIL_EVENT          = 2  // On Infinite Corruptor event fail
};

enum InstanceEvents
{
    EVENT_INFINITE_TIMER                = 1,
    EVENT_SPAWN_WAVE,
    EVENT_RESPAWN_ARTHAS,

    ACTION_START_INTRO                  = -1,
    ACTION_SKIP_INTRO                   = -2,
    ACTION_TURN_ZOMBIES                 = -3,
    ACTION_START_INFINITE_COUNTER       = -4,
    ACTION_START_WAVES                  = -5,
    ACTION_START_TOWN_HALL              = -6,
    ACTION_NEXT_RIFT                    = -7,
    ACTION_SPAWN_MALGANIS               = -8,
    ACTION_REVEAL_CRATE                 = -9,
    ACTION_RESPAWN_ARTHAS               = -10,
    ACTION_ARTHAS_START_OUTRO           = -11
};

#endif
