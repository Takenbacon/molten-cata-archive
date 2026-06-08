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

#ifndef DEF_ULDUAR_H
#define DEF_ULDUAR_H

#define UlduarScriptName "instance_ulduar"
#define DataHeader "UU"

extern Position const ObservationRingKeepersPos[4];
extern Position const YSKeepersPos[4];
extern Position const AlgalonLandPos;

enum UlduarBosses
{
    BOSS_LEVIATHAN                                  = 0,
    BOSS_IGNIS                                      = 1,
    BOSS_RAZORSCALE                                 = 2,
    BOSS_XT002                                      = 3,
    BOSS_ASSEMBLY_OF_IRON                           = 4,
    BOSS_KOLOGARN                                   = 5,
    BOSS_AURIAYA                                    = 6,
    BOSS_HODIR                                      = 7,
    BOSS_THORIM                                     = 8,
    BOSS_FREYA                                      = 9,
    BOSS_MIMIRON                                    = 10,
    BOSS_VEZAX                                      = 11,
    BOSS_YOGG_SARON                                 = 12,
    BOSS_ALGALON                                    = 13,
    BOSS_BRIGHTLEAF                                 = 14,
    BOSS_IRONBRANCH                                 = 15,
    BOSS_STONEBARK                                  = 16,
    MAX_ENCOUNTER                                   = 17,
};

enum UlduarData
{
    // General, Iron Concourse
    DATA_DELLORAH_BASE_CAMP                         = 100,
    DATA_RHYDIAN_BASE_CAMP                          = 101,
    DATA_LOREKEEPER_BASE_CAMP                       = 102,
    DATA_LOREKEEPER_PROJECTION_UNIT                 = 103,
    DATA_BRANN_BASE_CAMP                            = 104,
    DATA_PENTARUS_BASE_CAMP                         = 105,
    DATA_BRANN_RADIO                                = 106,
    DATA_ARCHIVUM_SYSTEM                            = 107,
    DATA_ARCHIVUM_BRANN                             = 108,
    DATA_ARCHIVUM_PROSPECTOR                        = 109,
    DATA_ARCHIVUM_CONSOLE                           = 110,

    // Colossus (Leviathan)
    DATA_COLOSSUS_DIED                              = 200,

    // Razorscale
    DATA_EXPEDITION_COMMANDER                       = 300,
    DATA_RAZORSCALE_CONTROL                         = 301,

    // XT-002
    DATA_TOY_PILE_0                                 = 400,
    DATA_TOY_PILE_1                                 = 401,
    DATA_TOY_PILE_2                                 = 402,
    DATA_TOY_PILE_3                                 = 403,

    // Assembly of Iron
    DATA_STEELBREAKER                               = 500,
    DATA_MOLGEIM                                    = 501,
    DATA_BRUNDIR                                    = 502,

    // Hodir
    DATA_HODIR_RARE_CACHE                           = 600,

    // Mimiron
    DATA_LEVIATHAN_MK_II                            = 700,
    DATA_VX_001                                     = 701,
    DATA_AERIAL_COMMAND_UNIT                        = 702,
    DATA_COMPUTER                                   = 703,
    DATA_MIMIRON_WORLD_TRIGGER                      = 704,
    DATA_MIMIRON_DB_TARGET                          = 705,
    DATA_MIMIRON_ELEVATOR                           = 706,
    DATA_MIMIRON_TRAM                               = 707,
    DATA_MIMIRON_BUTTON                             = 708,
    DATA_MIMIRON_TRAIN_ACTIVATED                    = 709,

    // Yogg-Saron
    DATA_VOICE_OF_YOGG_SARON                        = 800,
    DATA_BRAIN_OF_YOGG_SARON                        = 801,
    DATA_SARA                                       = 802,
    DATA_FREYA_YS                                   = 803,
    DATA_HODIR_YS                                   = 804,
    DATA_THORIM_YS                                  = 805,
    DATA_MIMIRON_YS                                 = 806,
    DATA_ILLUSION                                   = 807,
    DATA_DRIVE_ME_CRAZY                             = 808,
    DATA_KEEPERS_COUNT                              = 809,

    // Algalon the Observer
    DATA_ALGALON_SUMMON_STATE                       = 900,
    DATA_SIGILDOOR_01                               = 901,
    DATA_SIGILDOOR_02                               = 902,
    DATA_SIGILDOOR_03                               = 903,
    DATA_UNIVERSE_FLOOR_01                          = 904,
    DATA_UNIVERSE_FLOOR_02                          = 905,
    DATA_UNIVERSE_GLOBE                             = 906,
    DATA_ALGALON_TRAPDOOR                           = 907,
    DATA_BRANN_BRONZEBEARD_ALG                      = 908,

    TYPE_STEELFORGED_DEFENDER                       = 1000,
    TYPE_STEELFORGED_DEFENDER_COUNT                 = 1001,
    DATA_SUMMONED                                   = 1,
    DATA_DIED                                       = 2,

    TYPE_FACELESS_PATROL_PATH_ID                    = 2000,

    TYPE_ULDUAR_GENERAL_EVENT                       = 2000,
    DATA_GENERAL_EVENT_MASK_NOT_STARTED             = 0x0000,
    DATA_GENERAL_EVENTS_INTRO                       = 0x0001,
    DATA_GENERAL_EVENTS_TOWER_ACTIVATED             = 0x0002,
    DATA_GENERAL_EVENTS_MACHINES_ACTIVATED          = 0x0004,
    DATA_GENERAL_EVENTS_REMOVE_SHIELD               = 0x0008,
    DATA_GENERAL_EVENTS_RADIO_INTRO                 = 0x0010,
    DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DISCOVERED  = 0x0020,
    DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DISCOVERED    = 0x0040,
    DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DISCOVERED  = 0x0080,
    DATA_GENERAL_EVENTS_TOWER_OF_FROST_DISCOVERED   = 0x0100,
    DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED   = 0x0200,
    DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED     = 0x0400,
    DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED   = 0x0800,
    DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED    = 0x1000,
    DATA_GENERAL_EVENTS_REPAIR_O_MATIC_DISCOVERED   = 0x2000,
    DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED           = 0x4000,
};

enum EventIds
{
    EVENT_ACTIVATE_SANITY_WELL                      = 21432,
    EVENT_HODIRS_PROTECTIVE_GAZE_PROC               = 21437,
};

enum Actions
{
    ACTION_START_ENCOUNTER                          = -100,
    ACTION_START_ENCOUNTER_SPECIAL                  = -101,
    ACTION_PROCESS_ENCOUNTER_SPECIAL                = -102,
    ACTION_DONE_ENCOUNTER                           = -103,
    ACTION_RELOAD                                   = -104,

    ACTION_SANITY_WELLS                             = -200,
    ACTION_FLASH_FREEZE                             = -201,

    ACTION_HARPOON_SHOT                             = -300,

    ACTION_SCRAP_REPAIR                             = -400,

    ACTION_HODIR_FLASH_FREEZE                       = -500,

    ACTION_DESPAWN_ALGALON                          = -600,
    ACTION_INIT_ALGALON                             = -601,

    ACTION_ACTIVATE_TRAM                            = -700,
};

enum UlduarAchievementCriteriaIds
{
    CRITERIA_CON_SPEED_ATORY                        = 21597,
    CRITERIA_LUMBERJACKED                           = 21686,
    CRITERIA_DISARMED                               = 21687,
    CRITERIA_WAITS_DREAMING_STORMWIND_25            = 10321,
    CRITERIA_WAITS_DREAMING_CHAMBER_25              = 10322,
    CRITERIA_WAITS_DREAMING_ICECROWN_25             = 10323,
    CRITERIA_WAITS_DREAMING_STORMWIND_10            = 10324,
    CRITERIA_WAITS_DREAMING_CHAMBER_10              = 10325,
    CRITERIA_WAITS_DREAMING_ICECROWN_10             = 10326,
    CRITERIA_DRIVE_ME_CRAZY_10                      = 10185,
    CRITERIA_DRIVE_ME_CRAZY_25                      = 10296,
    CRITERIA_THREE_LIGHTS_IN_THE_DARKNESS_10        = 10410,
    CRITERIA_THREE_LIGHTS_IN_THE_DARKNESS_25        = 10414,
    CRITERIA_TWO_LIGHTS_IN_THE_DARKNESS_10          = 10388,
    CRITERIA_TWO_LIGHTS_IN_THE_DARKNESS_25          = 10415,
    CRITERIA_ONE_LIGHT_IN_THE_DARKNESS_10           = 10409,
    CRITERIA_ONE_LIGHT_IN_THE_DARKNESS_25           = 10416,
    CRITERIA_ALONE_IN_THE_DARKNESS_10               = 10412,
    CRITERIA_ALONE_IN_THE_DARKNESS_25               = 10417,
    CRITERIA_HERALD_OF_TITANS                       = 10678,
    CRITERIA_DEATHS_DEMISE                          = 10279,

    // Champion of Ulduar
    CRITERIA_C_O_U_LEVIATHAN_10                     = 10042,
    CRITERIA_C_O_U_IGNIS_10                         = 10342,
    CRITERIA_C_O_U_RAZORSCALE_10                    = 10340,
    CRITERIA_C_O_U_XT002_10                         = 10341,
    CRITERIA_C_O_U_IRON_COUNCIL_10                  = 10598,
    CRITERIA_C_O_U_KOLOGARN_10                      = 10348,
    CRITERIA_C_O_U_AURIAYA_10                       = 10351,
    CRITERIA_C_O_U_HODIR_10                         = 10439,
    CRITERIA_C_O_U_THORIM_10                        = 10403,
    CRITERIA_C_O_U_FREYA_10                         = 10582,
    CRITERIA_C_O_U_MIMIRON_10                       = 10347,
    CRITERIA_C_O_U_VEZAX_10                         = 10349,
    CRITERIA_C_O_U_YOGG_SARON_10                    = 10350,
    // Conqueror of Ulduar
    CRITERIA_C_O_U_LEVIATHAN_25                     = 10352,
    CRITERIA_C_O_U_IGNIS_25                         = 10355,
    CRITERIA_C_O_U_RAZORSCALE_25                    = 10353,
    CRITERIA_C_O_U_XT002_25                         = 10354,
    CRITERIA_C_O_U_IRON_COUNCIL_25                  = 10599,
    CRITERIA_C_O_U_KOLOGARN_25                      = 10357,
    CRITERIA_C_O_U_AURIAYA_25                       = 10363,
    CRITERIA_C_O_U_HODIR_25                         = 10719,
    CRITERIA_C_O_U_THORIM_25                        = 10404,
    CRITERIA_C_O_U_FREYA_25                         = 10583,
    CRITERIA_C_O_U_MIMIRON_25                       = 10361,
    CRITERIA_C_O_U_VEZAX_25                         = 10362,
    CRITERIA_C_O_U_YOGG_SARON_25                    = 10364
};

enum UlduarWorldStates
{
    WORLD_STATE_ALGALON_DESPAWN_TIMER               = 4131,
    WORLD_STATE_ALGALON_TIMER_ENABLED               = 4132,
};

enum UlduarAchievementData
{
    // FL Achievement boolean
    DATA_UNBROKEN                                   = 29052906, // 2905, 2906 are achievement IDs,
    MAX_HERALD_ARMOR_ITEMLEVEL                      = 226,
    MAX_HERALD_WEAPON_ITEMLEVEL                     = 232,
    SPELL_LUMBERJACKED_CREDIT                       = 65296
};

enum YoggSaronIllusions
{
    CHAMBER_ILLUSION                                = 0,
    ICECROWN_ILLUSION                               = 1,
    STORMWIND_ILLUSION                              = 2,
};

enum UlduarNPCs
{
    // General
    NPC_LOREKEEPER_BASE_CAMP                        = 33686,
    NPC_LORE_KEEPER_PROJECTION_UNIT                 = 33721,
    NPC_BRANN_BRONZBEARD_BASE_CAMP                  = 33579,
    NPC_BRANN_BRONZBEARD_LEVIATHAN_OUTRO            = 34119,
    NPC_BRANN_BRONZBEARD_MACHINE                    = 34120,
    NPC_DELORAH_BASE_CAMP                           = 33701,
    NPC_ARCHMAGE_RHYDIAN_BASE_CAMP                  = 33696,
    NPC_ARCHMAGE_PENTARUS_BASE_CAMP                 = 33624,
    NPC_ARCHIVUM_SYSTEM                             = 33874,
    NPC_ARCHIVUM_BRANN                              = 33235,
    NPC_ARCHIVUM_PROSPECTOR_DOREN                   = 33956,
    NPC_ARCHIVUM_PROSPECTOR_LOREN                   = 33957,

    NPC_SALVAGED_DEMOLISHER                         = 33109,
    NPC_SALVAGED_DEMOLISHER_SEAT                    = 33167,
    NPC_SALVAGED_SIEGE_ENGINE                       = 33060,
    NPC_SALVAGED_SIEGE_ENGINE_TURRET                = 33067,
    NPC_SALVAGED_CHOPPER                            = 33062,
    NPC_PYRITE                                      = 33189,

    NPC_LEVIATHAN                                   = 33113,

    NPC_IGNIS                                       = 33118,

    NPC_RAZORSCALE                                  = 33186,
    NPC_RAZORSCALE_CONTROLLER                       = 33233,
    NPC_STEELFORGED_DEFFENDER                       = 33236,
    NPC_EXPEDITION_COMMANDER                        = 33210,

    NPC_XT002                                       = 33293,
    NPC_XT_TOY_PILE                                 = 33337,

    NPC_STEELBREAKER                                = 32867,
    NPC_MOLGEIM                                     = 32927,
    NPC_BRUNDIR                                     = 32857,
    NPC_KOLOGARN                                    = 32930,
    NPC_HODIR                                       = 32845,
    NPC_THORIM                                      = 32865,
    NPC_FREYA                                       = 32906,
    NPC_VEZAX                                       = 33271,
    NPC_YOGG_SARON                                  = 33288,
    NPC_ALGALON                                     = 32871,

    // Mimiron
    NPC_MIMIRON                                     = 33350,
    NPC_LEVIATHAN_MKII                              = 33432,
    NPC_VX_001                                      = 33651,
    NPC_AERIAL_COMMAND_UNIT                         = 33670,
    NPC_ASSAULT_BOT                                 = 34057,
    NPC_BOMB_BOT                                    = 33836,
    NPC_JUNK_BOT                                    = 33855,
    NPC_EMERGENCY_FIRE_BOT                          = 34147,
    NPC_FROST_BOMB                                  = 34149,
    NPC_BURST_TARGET                                = 34211,
    NPC_FLAME                                       = 34363,
    NPC_FLAME_SPREAD                                = 34121,
    NPC_DB_TARGET                                   = 33576,
    NPC_ROCKET_MIMIRON_VISUAL                       = 34050,
    NPC_WORLD_TRIGGER_MIMIRON                       = 21252,
    NPC_COMPUTER                                    = 34143,

    // Auriaya
    NPC_AURIAYA                                     = 33515,
    NPC_SANCTUM_SENTRY                              = 34014,

    // Freya's Keepers
    NPC_IRONBRANCH                                  = 32913,
    NPC_BRIGHTLEAF                                  = 32915,
    NPC_STONEBARK                                   = 32914,

    // Freya's trash NPCs
    NPC_CORRUPTED_SERVITOR                          = 33354,
    NPC_MISGUIDED_NYMPH                             = 33355,
    NPC_GUARDIAN_LASHER                             = 33430,
    NPC_FOREST_SWARMER                              = 33431,
    NPC_MANGROVE_ENT                                = 33525,
    NPC_IRONROOT_LASHER                             = 33526,
    NPC_NATURES_BLADE                               = 33527,
    NPC_GUARDIAN_OF_LIFE                            = 33528,

    // Freya Achievement Trigger
    NPC_FREYA_ACHIEVE_TRIGGER                       = 33406,

    // Yogg-Saron
    NPC_SARA                                        = 33134,
    NPC_GUARDIAN_OF_YOGG_SARON                      = 33136,
    NPC_HODIR_OBSERVATION_RING                      = 33213,
    NPC_FREYA_OBSERVATION_RING                      = 33241,
    NPC_THORIM_OBSERVATION_RING                     = 33242,
    NPC_MIMIRON_OBSERVATION_RING                    = 33244,
    NPC_VOICE_OF_YOGG_SARON                         = 33280,
    NPC_OMINOUS_CLOUD                               = 33292,
    NPC_FREYA_YS                                    = 33410,
    NPC_HODIR_YS                                    = 33411,
    NPC_MIMIRON_YS                                  = 33412,
    NPC_THORIM_YS                                   = 33413,
    NPC_SUIT_OF_ARMOR                               = 33433,
    NPC_KING_LLANE                                  = 33437,
    NPC_THE_LICH_KING                               = 33441,
    NPC_IMMOLATED_CHAMPION                          = 33442,
    NPC_YSERA                                       = 33495,
    NPC_NELTHARION                                  = 33523,
    NPC_MALYGOS                                     = 33535,
    NPC_DEATH_RAY                                   = 33881,
    NPC_DEATH_ORB                                   = 33882,
    NPC_BRAIN_OF_YOGG_SARON                         = 33890,
    NPC_INFLUENCE_TENTACLE                          = 33943,
    NPC_TURNED_CHAMPION                             = 33962,
    NPC_CRUSHER_TENTACLE                            = 33966,
    NPC_CONSTRICTOR_TENTACLE                        = 33983,
    NPC_CORRUPTOR_TENTACLE                          = 33985,
    NPC_IMMORTAL_GUARDIAN                           = 33988,
    NPC_SANITY_WELL                                 = 33991,
    NPC_DESCEND_INTO_MADNESS                        = 34072,
    NPC_MARKED_IMMORTAL_GUARDIAN                    = 36064,

    // Algalon the Observer
    NPC_BRANN_BRONZBEARD_ALG                        = 34064,
    NPC_AZEROTH                                     = 34246,
    NPC_LIVING_CONSTELLATION                        = 33052,
    NPC_ALGALON_STALKER                             = 33086,
    NPC_COLLAPSING_STAR                             = 32955,
    NPC_BLACK_HOLE                                  = 32953,
    NPC_WORM_HOLE                                   = 34099,
    NPC_ALGALON_VOID_ZONE_VISUAL_STALKER            = 34100,
    NPC_ALGALON_STALKER_ASTEROID_TARGET_01          = 33104,
    NPC_ALGALON_STALKER_ASTEROID_TARGET_02          = 33105,
    NPC_UNLEASHED_DARK_MATTER                       = 34097,
};

enum UlduarGameObjects
{
    // Leviathan
    GO_LEVIATHAN_DOOR                               = 194905,
    GO_LEVIATHAN_GATE                               = 194630,
    GO_MIMIRONS_STORM_GENERATOR                     = 194664,
    GO_FREYAS_STORM_GENERATOR                       = 194663,
    GO_THORIMS_STORM_GENERATOR                      = 194666,
    GO_HODIRS_STORM_GENERATOR                       = 194665,
    GO_MIMIRONS_TARGETTING_CRYSTAL                  = 194705,
    GO_FREYAS_TARGETTING_CRYSTAL                    = 194704,
    GO_THORIMS_TARGETTING_CRYSTAL                   = 194706,
    GO_HODIRS_TARGETTING_CRYSTAL                    = 194707,

    GO_ULDUAR_SHIELD                                = 194484,
    GO_ARCHIVUM_CONSOLE                             = 194555,

    // Razorscale
    GO_MOLE_MACHINE                                 = 194316,

    // XT-002
    GO_XT_002_DOOR                                  = 194631,

    // Assembly of Iron
    GO_IRON_COUNCIL_DOOR                            = 194554,
    GO_ARCHIVUM_DOOR                                = 194556,

    // Kologarn
    GO_KOLOGARN_CHEST_HERO                          = 195047,
    GO_KOLOGARN_CHEST                               = 195046,
    GO_KOLOGARN_BRIDGE                              = 194232,
    GO_KOLOGARN_DOOR                                = 194553,

    // Thorim
    GO_THORIM_DOOR                                  = 194559,

    // Hodir
    GO_HODIR_ENTRANCE                               = 194442,
    GO_HODIR_DOOR                                   = 194634,
    GO_HODIR_ICE_DOOR                               = 194441,
    GO_HODIR_RARE_CACHE_OF_WINTER                   = 194200,
    GO_HODIR_RARE_CACHE_OF_WINTER_HERO              = 194201,
    GO_HODIR_CHEST_HERO                             = 194308,
    GO_HODIR_CHEST                                  = 194307,

    // Mimiron
    GO_MIMIRON_TRAM                                 = 194675,
    GO_MIMIRON_CALL_TRAM_1                          = 194914,
    GO_MIMIRON_CALL_TRAM_2                          = 194912,
    GO_MIMIRON_ACTIVATE_TRAM                        = 194437,
    GO_MIMIRON_TRAM_TURNAROUND1                     = 194915,
    GO_MIMIRON_TRAM_TURNAROUND2                     = 194913,
    GO_MIMIRON_ELEVATOR                             = 194749,
    GO_MIMIRON_BUTTON                               = 194739,
    GO_MIMIRON_DOOR_1                               = 194774,
    GO_MIMIRON_DOOR_2                               = 194775,
    GO_MIMIRON_DOOR_3                               = 194776,
    GO_CACHE_OF_INNOVATION                          = 194789,
    GO_CACHE_OF_INNOVATION_FIREFIGHTER              = 194957,
    GO_CACHE_OF_INNOVATION_HERO                     = 194956,
    GO_CACHE_OF_INNOVATION_FIREFIGHTER_HERO         = 194958,

    // Vezax
    GO_ANCIENT_GATE_OF_THE_KEEPERS                  = 194255,
    GO_VEZAX_DOOR                                   = 194750,

    // Yogg-Saron
    GO_YOGG_SARON_DOOR                              = 194773,
    GO_BRAIN_ROOM_DOOR_1                            = 194635,
    GO_BRAIN_ROOM_DOOR_2                            = 194636,
    GO_BRAIN_ROOM_DOOR_3                            = 194637,

    // Algalon the Observer
    GO_CELESTIAL_PLANETARIUM_ACCESS_10              = 194628,
    GO_CELESTIAL_PLANETARIUM_ACCESS_25              = 194752,
    GO_DOODAD_UL_SIGILDOOR_01                       = 194767,
    GO_DOODAD_UL_SIGILDOOR_02                       = 194911,
    GO_DOODAD_UL_SIGILDOOR_03                       = 194910,
    GO_DOODAD_UL_UNIVERSEFLOOR_01                   = 194715,
    GO_DOODAD_UL_UNIVERSEFLOOR_02                   = 194716,
    GO_DOODAD_UL_UNIVERSEGLOBE01                    = 194148,
    GO_DOODAD_UL_ULDUAR_TRAPDOOR_03                 = 194253,
    GO_GIFT_OF_THE_OBSERVER_10                      = 194821,
    GO_GIFT_OF_THE_OBSERVER_25                      = 194822,
};

template<class AI, class T, typename... Arguments>
AI* GetUlduarAI(T* obj, Arguments&... args)
{
    if (InstanceMap* instance = obj->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(UlduarScriptName))
                return new AI(obj, args...);
    return NULL;
}

#endif
