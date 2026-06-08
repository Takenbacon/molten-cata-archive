#include "firelands.h"
#include "MoveSplineInit.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"

enum eEvents
{
    // Ragnaros
    EVENT_RAGNAROS_SPAWN_BASE_VISUAL                            = 1,
    EVENT_RAGNAROS_SPAWN_TALK                                   = 2,
    EVENT_RAGNAROS_SPAWN_DONE                                   = 3,
    EVENT_RAGNAROS_BEGIN_STAGE_ONE                              = 4,
    EVENT_RAGNAROS_BEGIN_STAGE_TWO                              = 5,
    EVENT_RAGNAROS_BEGIN_STAGE_THREE                            = 6,
    EVENT_RAGNAROS_BEGIN_STAGE_FOUR                             = 7,
    EVENT_RAGNAROS_SULFURAS_SMASH                               = 8,
    EVENT_RAGNAROS_MAGMA_TRAP                                   = 9,
    EVENT_RAGNAROS_HAND_OF_RAGNAROS                             = 10,
    EVENT_RAGNAROS_WRATH_OF_RAGNAROS                            = 11,
    EVENT_RAGNAROS_MAGMA_BLAST                                  = 12,
    EVENT_RAGNAROS_CLEAR_BASE_VISUAL                            = 13,
    EVENT_RAGNAROS_MOLTEN_SEED                                  = 14,
    EVENT_RAGNAROS_ENGULFING_FLAME                              = 15,
    EVENT_RAGNAROS_SUMMON_LAVA_SCION                            = 16,
    EVENT_RAGNAROS_INTERMISSION_TIME_OVER                       = 17,
    EVENT_RAGNAROS_LIVING_METEOR                                = 18,
    EVENT_RAGNAROS_TRY_RETREAT                                  = 19,
    EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_TALK                  = 20,
    EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_TALK                 = 21,
    EVENT_RAGNAROS_RETREAT_PHASE_HAMUUL_DRAW_OUT                = 22,
    EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_DRAW_OUT             = 23,
    EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_DRAW_OUT              = 24,
    EVENT_RAGNAROS_RETREAT_PHASE_TRANSFORM                      = 25,
    EVENT_RAGNAROS_RETREAT_PHASE_EMERGE                         = 26,
    EVENT_RAGNAROS_RETREAT_PHASE_REMOVE_DRAW_AURAS              = 27,
    EVENT_RAGNAROS_RETREAT_PHASE_FREE_FROM_MAGMA                = 28,
    EVENT_RAGNAROS_ENRAPPING_ROOTS                              = 29,
    EVENT_RAGNAROS_EMPOWER_SULFURAS                             = 30,
    EVENT_RAGNAROS_BREADTH_OF_FROST                             = 31,
    EVENT_RAGNAROS_CHECK_PLAYERS_AREA                           = 32,
    EVENT_RAGNAROS_RETURN_TO_FIGHT                              = 33,
    // Son of Flame
    EVENT_SON_MOVE_TO_SULFURAS                                  = 1,
    // Molten Elemental
    EVENT_MOLTEN_ELEMENTAL_REMOVE_PRE_VISUAL                    = 1,
    EVENT_MOLTEN_ELEMENTAL_MOLTEN_POWER                         = 2,
    EVENT_MOLTEN_ELEMENTAL_MOLTEN_INFERNO                       = 3,
    // Lava Scion
    EVENT_LAVA_SCION_BLAZING_HEAT                               = 1,
    // Living Meteor
    EVENT_LIVING_METEOR_COMBUSTIBLE                             = 1,
    EVENT_LIVING_METEOR_RESET_BOOM_STATE                        = 2,
    EVENT_LIVING_METEOR_CHASE_TARGET                            = 3,
    EVENT_LIVING_METEOR_SELECT_TARGET                           = 4,
    EVENT_LIVING_METEOR_RESET_DEFAULT_BOOM                      = 5,
    EVENT_LIVING_METEOR_RELOAD                                  = 6,
    // Hamuul
    EVENT_HAMUUL_MOVE_GROUND                                    = 1,
    EVENT_HAMUUL_TRANSFORM                                      = 2,
    EVENT_HAMUUL_TALK_RAGNAROS_DEFEAT                           = 3,
    // Malfurion
    EVENT_MALFURION_MOVE_GROUND                                 = 1,
    EVENT_MALFURION_TRANSFORM                                   = 2,
    EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_1                      = 3,
    EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_2                      = 4,
    // Cenarius
    EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_1                       = 1,
    EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_2                       = 2,
    EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_3                       = 3,
};

enum eSpells
{
    SPELL_RAGNAROS_SUBMERGE_N_10                                = 98982,
    SPELL_RAGNAROS_SUBMERGE_N_25                                = 100295,
    SPELL_RAGNAROS_SUBMERGE_H_10                                = 100296,
    SPELL_RAGNAROS_SUBMERGE_H_25                                = 100297,
    SPELL_RAGNAROS_SUBMERGE_MAIN                                = 100356,
    SPELL_RAGNAROS_LEGS_SUBMERGE                                = 100312,
    SPELL_RAGNAROS_SULFURAS_SMASH_SUMMON                        = 98706,
    SPELL_RAGNAROS_SULFURAS_SMASH_MISSILE                       = 98710,
    SPELL_RAGNAROS_SULFURAS_SMASH_MAIN                          = 98703,
    SPELL_RAGNAROS_SULFURAS                                     = 100456,
    SPELL_RAGNAROS_EMPOWER_SULFURAS                             = 100604,
    SPELL_RAGNAROS_LAVA_POOL                                    = 98712,
    SPELL_RAGNAROS_LAVA_WAVE                                    = 98873,
    SPELL_RAGNAROS_LAVA_WAVE_N                                  = 98874,
    SPELL_RAGNAROS_LAVA_WAVE_E                                  = 98875,
    SPELL_RAGNAROS_LAVA_WAVE_W                                  = 98876,
    SPELL_RAGNAROS_MAGMA_TRAP_VISUAL                            = 98179,
    SPELL_RAGNAROS_MAGMA_TRAP_PERIODIC                          = 98172,
    SPELL_RAGNAROS_MAGMA_TRAP_MAIN                              = 98164,
    SPELL_RAGNAROS_MAGMA_TRAP_SELECTOR                          = 98159,
    SPELL_RAGNAROS_MAGMA_TRAP_ERUPTION                          = 98175,
    SPELL_RAGNAROS_KNOCKBACK_PERIODIC                           = 99908,
    SPELL_RAGNAROS_MAGMA_GEYSER                                 = 100858,
    SPELL_RAGNAROS_ENRAPPING_ROOTS                              = 100645,
    SPELL_RAGNAROS_ENTRAPPING_ROOTS_MISSILE                     = 100646,
    SPELL_RAGNAROS_ENTRAPPING_ROOTS_RAGNAROS_STUN_10            = 100653,
    SPELL_RAGNAROS_ENTRAPPING_ROOTS_RAGNAROS_STUN_25            = 101237,
    SPELL_RAGNAROS_BREADTH_OF_FROST_MISSILE                     = 100479,
    SPELL_RAGNAROS_BREADTH_OF_FROST_TRIGGER                     = 100472,
    SPELL_RAGNAROS_BREADTH_OF_FROST_METEOR_STUN                 = 100567,
    SPELL_RAGNAROS_BURNING_WOUND                                = 99401,
    SPELL_RAGNAROS_SUPERHEATED                                  = 100593,
    SPELL_RAGNAROS_SUPERHEATED_DEBUFF                           = 100594,
    SPELL_RAGNAROS_SPLITTING_BLOW_STAGE_ONE                     = 98951,
    SPELL_RAGNAROS_SPLITTING_BLOW_STAGE_TWO                     = 98953,
    SPELL_RAGNAROS_LIVING_METEOR_MISSILE                        = 99268,
    SPELL_RAGNAROS_LIVING_METEOR_SELECTOR                       = 99267,
    SPELL_RAGNAROS_LIVING_METEOR_DAMAGE_REDUCTION               = 100904,
    SPELL_RAGNAROS_LIVING_METEOR_PERIODIC                       = 99269,
    SPELL_RAGNAROS_LIVING_METEOR_PERIODIC_SPEED                 = 100278,
    SPELL_RAGNAROS_AWARD_REPUTATION_BOSS_KILL                   = 101620,
    SPELL_RAGNAROS_ACHIEVEMENT                                  = 102237,
    SPELL_RAGNAROS_LEGS_HEAL                                    = 100346,
    SPELL_RAGNAROS_TRANSFORM                                    = 100420,
    SPELL_RAGNAROS_DRAW_OUT_FIRELORD_HAMUUL                     = 100344,
    SPELL_RAGNAROS_DRAW_OUT_FIRELORD_MALFURION                  = 100342,
    SPELL_RAGNAROS_DRAW_OUT_FIRELORD_CENARIS                    = 100345,
    SPELL_RAGNAROS_BASE_VISUAL                                  = 98860,
    SPELL_RAGNAROS_HAND_OF_RAGNAROS                             = 98237,
    SPELL_RAGNAROS_WRATH_OF_RAGNAROS                            = 98259,
    SPELL_RAGNAROS_MAGMA_BLAST                                  = 98313,
    SPELL_RAGNAROS_MOLTEN_SEED_MAIN                             = 98333,
    SPELL_RAGNAROS_MOLTEN_SEED_VISUAL                           = 100888,
    SPELL_RAGNAROS_MOLTEN_SEED_SELECTOR                         = 98497,
    SPELL_RAGNAROS_WORLD_IN_FLAMES                              = 100171,
    SPELL_RAGNAROS_ENGULFING_FLAMES_MAIN                        = 99171,
    SPELL_RAGNAROS_ENGULFING_FLAMES_FAR_VISUAL                  = 99218,
    SPELL_RAGNAROS_ENGULFING_FLAMES_FAR                         = 99236,
    SPELL_RAGNAROS_ENGULFING_FLAMES_MIDDLE_VISUAL               = 99217,
    SPELL_RAGNAROS_ENGULFING_FLAMES_MIDDLE                      = 99235,
    SPELL_RAGNAROS_ENGULFING_FLAMES_NEAR_VISUAL                 = 99216,
    SPELL_RAGNAROS_ENGULFING_FLAMES_NEAR                        = 99172,
    SPELL_RAGNAROS_HIT_ME                                       = 100446,
    SPELL_RAGNAROS_INVIS_PRE_VISUAL_SON                         = 98983,
    SPELL_RAGNAROS_INVIS_PRE_VISUAL_ELEMENTAL                   = 100153,
    SPELL_RAGNAROS_BURNING_SPEED_PERIODIC                       = 98473,
    SPELL_RAGNAROS_BURNING_SPEED_N_10                           = 99414,
    SPELL_RAGNAROS_BURNING_SPEED_N_25                           = 100306,
    SPELL_RAGNAROS_BURNING_SPEED_H_10                           = 100307,
    SPELL_RAGNAROS_BURNING_SPEED_H_25                           = 100308,
    SPELL_RAGNAROS_SUPERNOVA                                    = 99112,
    SPELL_RAGNAROS_MOLTEN_POWER                                 = 100157,
    SPELL_RAGNAROS_AGGRO_DEMON_CREATOR                          = 100142,
    SPELL_RAGNAROS_REDUCE_CRITICAL_STRIKE_CHANCE_100            = 64481,
    SPELL_RAGNAROS_MOLTEN_INFERNO                               = 98518,
    SPELL_RAGNAROS_BLAZING_HEAT_PERIODIC_AOE                    = 99128,
    SPELL_RAGNAROS_BLAZING_HEAT_N_10                            = 100460,
    SPELL_RAGNAROS_BLAZING_HEAT_N_25                            = 100981,
    SPELL_RAGNAROS_BLAZING_HEAT_H_10                            = 100982,
    SPELL_RAGNAROS_BLAZING_HEAT_H_25                            = 100983,
    SPELL_RAGNAROS_BLAZING_HEAT_SELECTOR                        = 100459,
    SPELL_RAGNAROS_BLAZING_HEAT_SUMMON                          = 99129,
    SPELL_RAGNAROS_FREEZE_ANIM                                  = 16245,
    SPELL_RAGNAROS_METEOR_IMPACT                                = 100300,
    SPELL_RAGNAROS_COMBUSTIBLE                                  = 99296,
    SPELL_RAGNAROS_FIXATE                                       = 99849,
    SPELL_RAGNAROS_TRANSFORM_HAMUUL                             = 100311,
    SPELL_RAGNAROS_TRANSFORM_MALFURION                          = 100310,
    SPELL_RAGNAROS_CLOUDBURST                                   = 100758,
    SPELL_RAGNAROS_DELUGE_AURA_CANCEL                           = 100771,
    SPELL_RAGNAROS_DELUGE                                       = 100757,
    SPELL_RAGNAROS_DREADFLAME_SUMMON_CONTROLLER                 = 100679,
    SPELL_RAGNAROS_DREADFLAME_DAMAGE                            = 100941,
    SPELL_RAGNAROS_DREADFLAME_VISUAL_FLAME                      = 100692,
    SPELL_RAGNAROS_DREADFLAME_MISSILE                           = 100675,
    SPELL_RAGNAROS_SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_BOSS  = 100691,
    SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_DELUGE               = 100696,
    SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_DAMAGE               = 100965,
    SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_WAVE                 = 100905,
    SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_GROWTH               = 100695,
    SPELL_RAGNAROS_SCORCHED_GROUND                              = 100119,
    SPELL_RAGNAROS_INVOKE_SONS                                  = 99050,
    SPELL_RAGNAROS_COMBUSTION                                   = 99303,
    SPELL_RAGNAROS_CLOUDBURST_SUMMON                            = 100751,
    SPELL_RAGNAROS_TRIGGERED_LIVING_METEOR_INFORM_PLAYER        = 100910,
    SPELL_RAGNAROS_LIVING_METEOR_INFORM_PLAYER                  = 100911,
    SPELL_RAGNAROS_CHEATER_BURNING                              = 98950,
    SPELL_RAGNAROS_BERSERK                                      = 64238,
};

enum eCreatures
{
    NPC_RAGNAROS_SULFURAS_SMASH_TRIGGER                         = 53266,
    NPC_RAGNAROS_SULFURAS_SMASH                                 = 53268,
    NPC_RAGNAROS_LAVA_WAVE                                      = 53363,
    NPC_RAGNAROS_MAGMA_TRAP                                     = 53086,
    NPC_RAGNAROS_SULFURAS                                       = 53420,
    NPC_RAGNAROS_SON_OF_FLAME                                   = 53140,
    NPC_RAGNAROS_BLAZING_HEAT                                   = 53473,
    NPC_RAGNAROS_HAMUUL                                         = 53876,
    NPC_RAGNAROS_MALFURION                                      = 53875,
    NPC_RAGNAROS_CENARIUS                                       = 53872,
    NPC_RAGNAROS_MAGMA_GEYSER                                   = 54184,
    NPC_RAGNAROS_BREADTH_OF_FROST                               = 53953,
    NPC_RAGNAROS_ENTRAPPING_ROOTS                               = 54074,
    NPC_RAGNAROS_DREADFLAME_SPAWN                               = 54203,
    NPC_RAGNAROS_DREADFLAME                                     = 54127,
    NPC_RAGNAROS_LAVA_SCION                                     = 53231,
    NPC_RAGNAROS_ENGULFING_FLAMES                               = 53485,
    NPC_RAGNAROS_MAGMA                                          = 53729,
    NPC_RAGNAROS_SPLITTING_BLOW                                 = 53393,
    NPC_RAGNAROS_PLATFORM_STALKER                               = 53952,
};

enum eTexts
{
    RAGNAROS_YELL_INTRODUCTION                                  = 1,
    RAGNAROS_YELL_AGGRO                                         = 2,
    RAGNAROS_YELL_RAGE_OF_RAGNAROS                              = 3,
    RAGNAROS_YELL_WRATH_OF_RAGNAROS                             = 4,
    RAGNAROS_YELL_INTERMISSION                                  = 5,
    RAGNAROS_EMOTE_EMERGE                                       = 6,
    RAGNAROS_YELL_STAGE_TWO                                     = 7,
    RAGNAROS_YELL_STAGE_THREE                                   = 8,
    RAGNAROS_YELL_KILL_PLAYER                                   = 9,
    RAGNAROS_YELL_DEFEAT_ON_NORMAL                              = 10,
    RAGNAROS_EMOTE_MAGMA_TRAP                                   = 11,
    RAGNAROS_EMOTE_SULFURAS_SMASH                               = 12,
    RAGNAROS_EMOTE_SPLITTING_BLOW                               = 13,
    RAGNAROS_EMOTE_WORLD_IN_FLAMES                              = 14,
    RAGNAROS_YELL_TRY_RETREAT                                   = 15,
    RAGNAROS_YELL_HEROIC_INTRO_1                                = 16,
    RAGNAROS_YELL_HEROIC_INTRO_2                                = 17,
    RAGNAROS_YELL_HEROIC_DEFEAT_ON_HEROIC                       = 18,
    RAGNAROS_EMOTE_DREADFLAME                                   = 19,
    RAGNAROS_EMOTE_EMPOWER_SULFURAS                             = 20,
    RAGNAROS_EMOTE_KILL_CHEATER                                 = 21,
    // Lava Scion
    SCION_EMOTE_BLAZING_HEAT                                    = 21,
    // Hamuul
    HAMUUL_YELL_RAGNAROS_DEFEAT                                 = 1,
    // Malfurion
    MALFURION_YELL_RAGNAROS_CANT_RETREAT                        = 1,
    MALFURION_YELL_RAGNAROS_DEFEAT_1                            = 2,
    MALFURION_YELL_RAGNAROS_DEFEAT_2                            = 3,
    // Cenarius
    CENARIUS_YELL_RAGNAROS_CANT_RETREAT                         = 1,
    CENARIUS_YELL_RAGNAROS_DEFEAT_1                             = 2,
    CENARIUS_YELL_RAGNAROS_DEFEAT_2                             = 3,
    CENARIUS_YELL_RAGNAROS_DEFEAT_3                             = 4,
};

enum eMisc
{
    ACTION_RAGNAROS_LAVA_WAVE_MOVE                              = 1,
    ACTION_RAGNAROS_SPAWN                                       = 2,
    ACTION_RAGNAROS_SON_INVOKE                                  = 3,
    ACTION_RAGNAROS_SON_DIED                                    = 4,
    ACTION_RAGNAROS_SON_BOOM                                    = 5,
    ACTION_RAGNAROS_MOLTEN_ELEMENTAL_MOLTEN_SEED                = 6,
    ACTION_RAGNAROS_RESET_PROCESS_EVENT                         = 7,
    ACTION_RAGNAROS_LIVING_METEOR_BOOM                          = 8,
    ACTION_RAGNAROS_LIVING_METEOR_COMBUSTION                    = 9,
    ACTION_RAGNAROS_DRUID_START_MOVING                          = 10,
    ACTION_RAGNAROS_DRUID_TALK_RETREAT                          = 11,
    ACTION_RAGNAROS_DREADFLAME_GROWTH                           = 12,
    ACTION_RAGNAROS_DREADFLAME_REMOVE                           = 13,
    ACTION_RAGNAROS_SCION_DESPAWN                               = 14,
    ACTION_RAGNAROS_DREADFLAME                                  = 15,
    ACTION_RAGNAROS_DEFEAT                                      = 16,
    ACTION_RAGNAROS_MAGMA_GEYSER_HIT                            = 17,
    ACTION_RAGNAROS_RESET_PASSIVE_STATE                         = 18,
    ACTION_RAGNAROS_BERSERK                                     = 19,
    ACTION_RAGNAROS_METEOR_REMOVED_STUN                         = 20,

    RAGNAROS_SON_OF_FLAME_SIDE_RIGHT                            = 0,
    RAGNAROS_SON_OF_FLAME_SIDE_LEFT                             = 1,
    RAGNAROS_SON_OF_FLAME_SIDE_CENTER                           = 2,

    RAGNAROS_ENGULFING_FLAMES_FAR                               = 1,
    RAGNAROS_ENGULFING_FLAMES_MIDDLE                            = 2,
    RAGNAROS_ENGULFING_FLAMES_NEAR                              = 3,

    TYPE_RAGNAROS_SPLITTING_BLOW_ID                             = 1,
    TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID                  = 2,
    TYPE_RAGNAROS_DREADFLAME_CAST_POSITION                      = 3,
    TYPE_RAGNAROS_DREADFLAME_GUID                               = 4,
    TYPE_RAGNAROS_LIVING_METEORS                                = 5,

    DATA_IGNITED_ADD                                            = 1,
    DATA_IGNITED_FAIL                                           = 2,

    RAGNAROS_DRUID_HAMUUL                                       = 0,
    RAGNAROS_DRUID_MALFURION                                    = 1,
    RAGNAROS_DRUID_CENARIUS                                     = 2,

    RAGNAROS_DREADFLAME_INDEX_NULL                              = -1,

    RAGNAROS_DREADFLAME_STATE_NULL                              = 0,
    RAGNAROS_DREADFLAME_STATE_PREPARED                          = 1,
    RAGNAROS_DREADFLAME_STATE_ACTIVE                            = 2,

    RAGNAROS_DREADFLAME_MAX_COUNT                               = 571,

    ANIM_KIT_RAGNAROS_SPAWN                                     = 1467,
    ANIM_KIT_RAGNAROS_EMERGE                                    = 1465,
    ANIM_KIT_RAGNAROS_SPAWN_TALK                                = 1468,
    ANIM_KIT_RAGNAROS_RETREAT_PHASE_EMERGE                      = 1522,
    ANIM_KIT_RAGNAROS_FREE_FROM_MAGMA                           = 1486,
    ANIM_KIT_MALFURION_TALK                                     = 1523,

    RAGNAROS_STAGE_ONE                                          = 1,
    RAGNAROS_STAGE_TWO                                          = 2,
    RAGNAROS_STAGE_THREE                                        = 3,
    RAGNAROS_STAGE_FOUR                                         = 4,

    RAGNAROS_STAGE_ONE_MASK                                     = 0x1,
    RAGNAROS_STAGE_TWO_MASK                                     = 0x2,
    RAGNAROS_STAGE_THREE_MASK                                   = 0x4,
    RAGNAROS_STAGE_FOUR_MASK                                    = 0x8,

    RAGNAROS_BASIC_EVENT_ID                                     = 1052409,
};

#define RAGNAROS_DREADFLAME_POSITION_Z                          55.5f

const Position SplittingBlowSP[3]=
{
    {1035.446f, -25.36458f, 55.49240f, 2.495821f},
    {1036.274f, -89.23959f, 55.50978f, 3.839724f},
    {1023.550f, -57.15799f, 55.42151f, 3.124139f},
};

const Position EngulfingFlamesFarSP[35]=
{
    { 1002.21f, -49.7049f, 55.4075f, 0.0f},
    { 1055.34f, 5.067710f, 55.4471f, 0.0f},
    { 1005.80f, -8.81771f, 55.4672f, 0.0f},
    { 1023.83f, 12.97740f, 55.4470f, 0.0f},
    { 1003.07f, -66.4913f, 55.4067f, 0.0f},
    { 1052.59f, -120.562f, 55.4563f, 0.0f},
    { 1049.74f, -118.396f, 55.5661f, 0.0f},
    { 1049.33f, 5.043400f, 55.4633f, 0.0f},
    { 1023.05f, -128.257f, 55.4471f, 0.0f},
    { 1009.56f, -108.161f, 55.4697f, 0.0f},
    { 980.927f, -58.2656f, 55.4542f, 0.0f},
    { 1012.70f, -4.83333f, 55.6050f, 0.0f},
    { 1019.60f, 7.769100f, 55.4470f, 0.0f},
    { 1018.29f, -117.833f, 55.4471f, 0.0f},
    { 1024.91f, -106.852f, 55.4471f, 0.0f},
    { 1024.45f, -8.13889f, 55.4470f, 0.0f},
    { 991.799f, -25.0955f, 55.4441f, 0.0f},
    { 991.738f, -87.1632f, 55.4445f, 0.0f},
    { 999.755f, -98.4792f, 55.4426f, 0.0f},
    { 1000.81f, -14.5069f, 55.4566f, 0.0f},
    { 1014.15f, -17.3281f, 55.4629f, 0.0f},
    { 1002.00f, -58.2396f, 55.4331f, 0.0f},
    { 1012.09f, -97.5122f, 55.4570f, 0.0f},
    { 1006.10f, -27.3681f, 55.4277f, 0.0f},
    { 1005.49f, -86.4566f, 55.4275f, 0.0f},
    { 986.608f, -37.7656f, 55.4411f, 0.0f},
    { 985.180f, -77.3785f, 55.4409f, 0.0f},
    { 1002.72f, -40.7431f, 55.4063f, 0.0f},
    { 1003.44f, -74.0243f, 55.4063f, 0.0f},
    { 988.208f, -50.3646f, 55.4291f, 0.0f},
    { 989.866f, -66.0868f, 55.4331f, 0.0f},
    { 1035.17f, -125.646f, 55.4471f, 0.0f},
    { 1035.91f, 0.909722f, 55.4470f, 0.0f},
    { 1035.56f, -114.156f, 55.4471f, 0.0f},
    { 1032.48f, 13.27080f, 55.4469f, 0.0f},
};

const Position EngulfingFlamesMiddleSP[18]=
{
    { 1016.99f, -57.5642f, 55.4133f, 0.0f},
    { 1018.29f, -70.1875f, 55.4231f, 0.0f},
    { 1018.47f, -43.7674f, 55.4218f, 0.0f},
    { 1021.49f, -79.6076f, 55.4261f, 0.0f},
    { 1021.84f, -33.7483f, 55.4239f, 0.0f},
    { 1025.29f, -86.2326f, 55.4071f, 0.0f},
    { 1025.34f, -25.8472f, 55.4069f, 0.0f},
    { 1030.22f, -92.8403f, 55.4344f, 0.0f},
    { 1036.90f, -14.6181f, 55.5715f, 0.0f},
    { 1038.53f, -100.254f, 55.6012f, 0.0f},
    { 1049.66f, -104.906f, 55.4556f, 0.0f},
    { 1049.98f, -7.22396f, 55.4537f, 0.0f},
    { 1057.03f, -4.10417f, 55.4258f, 0.0f},
    { 1062.13f, -109.005f, 55.4259f, 0.0f},
    { 1062.94f, -4.34201f, 55.5682f, 0.0f},
    { 1069.91f, -109.651f, 55.4277f, 0.0f},
    { 1069.66f, -4.53993f, 55.4308f, 0.0f},
    { 1075.01f, -111.233f, 55.8345f, 0.0f},
};

const Position EngulfingFlamesNearSP[18]=
{
    { 1086.55f, -18.0885f, 55.4228f, 0.0f},
    { 1086.42f, -96.7812f, 55.4226f, 0.0f},
    { 1086.23f, -96.1927f, 55.4226f, 0.0f},
    { 1087.91f, -18.6493f, 55.4237f, 0.0f},
    { 1034.76f, -63.9583f, 55.4397f, 0.0f},
    { 1079.15f, -15.5312f, 55.4230f, 0.0f},
    { 1065.44f, -17.7049f, 55.4250f, 0.0f},
    { 1051.80f, -24.0903f, 55.4258f, 0.0f},
    { 1042.34f, -32.1059f, 55.4254f, 0.0f},
    { 1036.82f, -44.3385f, 55.4425f, 0.0f},
    { 1078.01f, -97.7760f, 55.4227f, 0.0f},
    { 1063.59f, -97.0573f, 55.4934f, 0.0f},
    { 1049.27f, -90.6892f, 55.4259f, 0.0f},
    { 1041.26f, -81.4340f, 55.4240f, 0.0f},
    { 1033.93f, -57.0920f, 55.4225f, 0.0f},
    { 1036.34f, -69.8281f, 55.4425f, 0.0f},
    { 1092.52f, -92.3924f, 55.4241f, 0.0f},
    { 1091.83f, -21.9254f, 55.4241f, 0.0f},
};

const Position LavaScionSP[2]=
{
    {1027.306f, -121.7465f, 55.4471f, 1.361357f},
    {1026.861f, 5.895833f, 55.44697f, 4.904375f},
};

const Position MagmaSP[2]=
{
    {1078.429f, -57.52951f, 52.88182f, 0.0f},
    {1088.521f, -57.29861f, 52.88182f, 0.0f},
};

const Position PlatformStalker[5]=
{
    {1014.509f, -74.72743f, 55.41998f, 0.0f},
    {1014.660f, -38.87153f, 55.41859f, 0.0f},
    {1041.278f, -57.23958f, 55.44501f, 0.0f},
    {1060.047f, -76.69965f, 56.40898f, 0.0f},
    {1063.800f, -37.46007f, 56.13575f, 0.0f},
};

struct DruidEntry
{
    uint32 entry;
    Position SpawnPos;
};

const DruidEntry Druids[3]=
{
    {NPC_RAGNAROS_HAMUUL, {785.939f, -50.23181f, 97.1189f, 6.276024f}},
    {NPC_RAGNAROS_MALFURION, {782.439f, -69.30856f, 96.9132f, 6.276024f}},
    {NPC_RAGNAROS_CENARIUS, {793.304f, -60.18315f, 84.6678f, 0.020506f}},
};

#define CONTROL_Z_MAX           60.f
#define CONTROL_Z_MIN           50.f

class boss_fireland_ragnaros : public CreatureScript
{
    public:
        boss_fireland_ragnaros() : CreatureScript("boss_fireland_ragnaros") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_fireland_ragnarosAI (creature);
        }

        struct boss_fireland_ragnarosAI : public BossAI
        {
            boss_fireland_ragnarosAI(Creature* creature)
                : BossAI(creature, DATA_RAGNAROS)
                , sonsOfFlame(creature)
                , sulfurasGUID()
                , dreadflameGUID()
                , spawnEvent(false)
            { }

            EventMap intro_events;
            SummonList sonsOfFlame;
            GuidList scions;
            std::map<ObjectGuid, uint8> exploiters;
            ObjectGuid druidGUID[3];
            ObjectGuid sulfurasGUID;
            ObjectGuid dreadflameGUID;
            uint8 sonsCount;
            uint8 changeStageEvent;
            uint8 meteorCount;
            uint8 meteorIgnitedCount;
            bool spawnEvent;
            bool canProcessEvent;
            bool canTakeDamage;
            bool subPhase;

            void InitializeAI()
            {
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetVisible(false);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->SetDisableGravity(true);
                me->SetControlled(true, UNIT_STATE_ROOT);
                canProcessEvent = true;
                canTakeDamage = true;
                subPhase = false;
                sonsCount = 0;
                changeStageEvent = 0;
                meteorCount = 0;
                meteorIgnitedCount = 0;
                intro_events.Reset();
                exploiters.clear();

                if (spawnEvent)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->CastSpell(me, SPELL_RAGNAROS_BASE_VISUAL, false);
                    me->CastSpell(me, SPELL_RAGNAROS_BURNING_WOUND, false);
                    me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_DELUGE_AURA_CANCEL, false);
                    me->CancelMissile(SPELL_RAGNAROS_MAGMA_TRAP_MAIN);
                    me->CancelMissile(SPELL_RAGNAROS_LIVING_METEOR_MISSILE);
                    DespawnEventCreatures();
                    DespawnDruids();
                    me->m_Events.DeleteEventId(RAGNAROS_BASIC_EVENT_ID);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAGNAROS_SUPERHEATED_DEBUFF);

                    if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_RAGNAROS_PLATFORM)))
                        go->SetDestructibleState(GO_DESTRUCTIBLE_INTACT);
                }
            }

            void DespawnEventCreatures()
            {
                sonsOfFlame.DespawnAll();

                if (Creature* sulfuras = ObjectAccessor::GetCreature(*me, sulfurasGUID))
                {
                    sulfurasGUID.Clear();
                    sulfuras->DespawnOrUnsummon();
                }

                if (Creature* dreadflame = ObjectAccessor::GetCreature(*me, dreadflameGUID))
                {
                    dreadflameGUID.Clear();

                    if (dreadflame->IsAIEnabled())
                        dreadflame->AI()->DoAction(ACTION_RAGNAROS_DREADFLAME_REMOVE);
                }

                for (GuidList::const_iterator itr = scions.begin(); itr != scions.end(); ++itr)
                {
                    if (Creature* scion = ObjectAccessor::GetCreature(*me, *itr))
                        if (scion->IsAIEnabled())
                            scion->AI()->DoAction(ACTION_RAGNAROS_SCION_DESPAWN);
                }

                scions.clear();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_SPAWN:
                        {
                            if (!spawnEvent)
                            {
                                spawnEvent = true;
                                me->SetVisible(true);
                                me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_SPAWN);
                                intro_events.ScheduleEvent(EVENT_RAGNAROS_SPAWN_BASE_VISUAL, 2000);
                            }
                        }
                        break;
                    case ACTION_RAGNAROS_SON_DIED:
                        {
                            --sonsCount;

                            if (!sonsCount)
                                IntermissionDone();
                        }
                        break;
                    case ACTION_RAGNAROS_RESET_PROCESS_EVENT:
                        canProcessEvent = true;
                        break;
                    case ACTION_RAGNAROS_DREADFLAME:
                        Talk(RAGNAROS_EMOTE_DREADFLAME);
                        break;
                    case ACTION_RAGNAROS_RESET_PASSIVE_STATE:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case ACTION_RAGNAROS_BERSERK:
                        me->CastSpell(me, SPELL_RAGNAROS_BERSERK, false);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_RAGNAROS_LIVING_METEORS)
                {
                    switch (data)
                    {
                        case DATA_IGNITED_ADD:
                            ++meteorIgnitedCount;
                            break;
                        case DATA_IGNITED_FAIL:
                            --meteorIgnitedCount;
                            break;
                    }
                }
            }

            ObjectGuid GetGUID(int32 type) const
            {
                if (type == TYPE_RAGNAROS_DREADFLAME_GUID)
                    return dreadflameGUID;

                return ObjectGuid::Empty;
            }

            void DespawnDruids()
            {
                for (int i = RAGNAROS_DRUID_HAMUUL; i <= RAGNAROS_DRUID_CENARIUS; ++i)
                {
                    if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[i]))
                    {
                        druid->DespawnOrUnsummon();
                        druidGUID[i].Clear();
                    }
                }
            }

            void SummonSon(Position const *summonPos, int *indexes, uint8 indexesCount, uint8 count, uint8 selectSide)
            {
                std::random_shuffle(indexes, indexes + indexesCount);

                for (int i = 0;  i < count; ++i)
                    if (Creature* son = me->SummonCreature(NPC_RAGNAROS_SON_OF_FLAME, summonPos[indexes[i]], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000))
                        if (son->IsAIEnabled())
                            son->AI()->SetData(TYPE_RAGNAROS_SPLITTING_BLOW_ID, selectSide);
            }

            void SummonSonsOfFlame(uint8 count, uint8 side, uint8 selectSide)
            {
                static Position const sonOfFlameRight[10] =
                {
                    { 1074.85f, -12.3160f, 55.4241f, 3.70010f },
                    { 1061.34f, -16.7413f, 55.5682f, 3.76991f },
                    { 1051.76f, 0.128472f, 55.4472f, 4.03171f },
                    { 1055.56f, -8.87500f, 55.4335f, 3.87463f },
                    { 1065.26f, -6.94618f, 55.5682f, 3.83972f },
                    { 1067.69f, -13.4115f, 55.5365f, 3.70010f },
                    { 1059.38f, -0.83854f, 55.4256f, 3.94444f },
                    { 1043.06f, 0.352431f, 55.4470f, 4.11898f },
                    { 1034.17f, -15.9306f, 55.6083f, 4.04916f },
                    { 1025.85f, -16.1129f, 55.6273f, 4.04916f },
                };

                static Position const sonOfFlameLeft[10] =
                {
                    { 1055.33f, -105.014f, 55.4352f, 2.40855f },
                    { 1074.87f, -100.788f, 55.4241f, 2.60054f },
                    { 1051.50f, -113.729f, 55.4493f, 2.39110f },
                    { 1068.15f, -101.392f, 55.5683f, 2.56563f },
                    { 1060.95f, -98.1337f, 55.5683f, 2.51327f },
                    { 1060.28f, -113.455f, 55.4258f, 2.30383f },
                    { 1065.37f, -108.870f, 55.5683f, 2.37365f },
                    { 1042.03f, -114.913f, 55.4471f, 1.91986f },
                    { 1024.84f, -97.6788f, 55.5288f, 2.23402f },
                    { 1035.05f, -98.7587f, 55.5821f, 2.23402f },
                };

                static Position const sonOfFlameCenter[10] =
                {
                    { 1014.33f, -88.8021f, 55.5272f, 1.91986f },
                    { 999.533f, -45.7483f, 55.5623f, 5.00910f },
                    { 998.894f, -69.0764f, 55.5577f, 1.25664f },
                    { 1012.12f, -26.8906f, 55.5640f, 4.39823f },
                    { 1030.37f, -23.6371f, 55.4415f, 4.04916f },
                    { 1038.87f, -23.1632f, 55.4258f, 4.04916f },
                    { 1040.39f, -91.8194f, 55.4258f, 2.23402f },
                    { 1029.80f, -90.6910f, 55.5751f, 2.23402f },
                    { 1013.46f, -68.0851f, 55.4210f, 2.51327f },
                    { 1014.13f, -43.9445f, 55.4241f, 3.97935f },
                };

                switch (selectSide)
                {
                    case RAGNAROS_SON_OF_FLAME_SIDE_RIGHT:
                        {
                            switch (side)
                            {
                                case RAGNAROS_SON_OF_FLAME_SIDE_LEFT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                        SummonSon(sonOfFlameLeft, indexes, 10, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_RIGHT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
                                        SummonSon(sonOfFlameRight, indexes, 8, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_CENTER:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 6, 7, 8, 9 };
                                        SummonSon(sonOfFlameCenter, indexes, 8, count, selectSide);
                                    }
                                    break;
                            }
                        }
                        break;
                    case RAGNAROS_SON_OF_FLAME_SIDE_LEFT:
                        {
                            switch (side)
                            {
                                case RAGNAROS_SON_OF_FLAME_SIDE_RIGHT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                        SummonSon(sonOfFlameRight, indexes, 10, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_LEFT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
                                        SummonSon(sonOfFlameLeft, indexes, 8, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_CENTER:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 8, 9 };
                                        SummonSon(sonOfFlameCenter, indexes, 8, count, selectSide);
                                    }
                                    break;
                            }
                        }
                        break;
                    case RAGNAROS_SON_OF_FLAME_SIDE_CENTER:
                        {
                            switch (side)
                            {
                                case RAGNAROS_SON_OF_FLAME_SIDE_LEFT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 6, 7, 8, 9 };
                                        SummonSon(sonOfFlameLeft, indexes, 8, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_RIGHT:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 8, 9 };
                                        SummonSon(sonOfFlameRight, indexes, 8, count, selectSide);
                                    }
                                    break;
                                case RAGNAROS_SON_OF_FLAME_SIDE_CENTER:
                                    {
                                        int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
                                        SummonSon(sonOfFlameCenter, indexes, 8, count, selectSide);
                                    }
                                    break;
                            }
                        }
                        break;
                }
            }

            void IntermissionDone()
            {
                Talk(RAGNAROS_EMOTE_EMERGE);
                Talk(changeStageEvent == EVENT_RAGNAROS_BEGIN_STAGE_TWO ? RAGNAROS_YELL_STAGE_TWO : RAGNAROS_YELL_STAGE_THREE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->RemoveAura(RAID_MODE(SPELL_RAGNAROS_SUBMERGE_N_10,SPELL_RAGNAROS_SUBMERGE_N_25,SPELL_RAGNAROS_SUBMERGE_H_10,SPELL_RAGNAROS_SUBMERGE_H_25));
                me->CastSpell(me, SPELL_RAGNAROS_BASE_VISUAL, false);
                me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_EMERGE);
                sonsOfFlame.Clear();
                events.Reset();
                events.ScheduleEvent(EVENT_RAGNAROS_CHECK_PLAYERS_AREA, 1000);
                events.ScheduleEvent(EVENT_RAGNAROS_RETURN_TO_FIGHT, 5000);
                events.ScheduleEvent(changeStageEvent, 5000);

                if (Creature* sulfuras = ObjectAccessor::GetCreature(*me, sulfurasGUID))
                {
                    sulfurasGUID.Clear();
                    sulfuras->DespawnOrUnsummon();
                }
            }

            void IntermissionSplittingBlow(uint32 spellEntry)
            {
                Talk(RAGNAROS_EMOTE_SPLITTING_BLOW);
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                sonsCount = 8;
                uint8 selectSide = urand(RAGNAROS_SON_OF_FLAME_SIDE_RIGHT, RAGNAROS_SON_OF_FLAME_SIDE_CENTER);

                for (uint8 side = RAGNAROS_SON_OF_FLAME_SIDE_RIGHT; side <= RAGNAROS_SON_OF_FLAME_SIDE_CENTER; ++side)
                    SummonSonsOfFlame(side == selectSide ? 2 : 3, side, selectSide);

                me->SetFacingTo(me->GetAngle(&SplittingBlowSP[selectSide]));
                me->CastSpell(me, SPELL_RAGNAROS_SUBMERGE_MAIN, false);
                me->CastSpell(SplittingBlowSP[selectSide], spellEntry, false);
                events.Reset();
                events.ScheduleEvent(EVENT_RAGNAROS_CHECK_PLAYERS_AREA, 1000);
                events.ScheduleEvent(EVENT_RAGNAROS_CLEAR_BASE_VISUAL, 12000);
                events.ScheduleEvent(EVENT_RAGNAROS_INTERMISSION_TIME_OVER, 57000);
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                if (summon->GetEntry() == NPC_RAGNAROS_SON_OF_FLAME)
                    sonsOfFlame.Despawn(summon);
                else
                    summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_RAGNAROS_SULFURAS_SMASH_TRIGGER:
                        {
                            canProcessEvent = false;
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RAGNAROS_RESET_PROCESS_EVENT), me->m_Events.CalculateTime(10000), true, RAGNAROS_BASIC_EVENT_ID);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RAGNAROS_RESET_PASSIVE_STATE), me->m_Events.CalculateTime(7000), true, RAGNAROS_BASIC_EVENT_ID);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            float angle = me->GetAngle(summoned);
                            me->SetOrientation(angle);
                            me->SetFacingTo(angle);
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_SULFURAS_SMASH_SUMMON, false);
                        }
                        return;
                    case NPC_RAGNAROS_SULFURAS_SMASH:
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_LAVA_POOL, false);
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_LAVA_WAVE_N, false, NULL, NULL, me->GetGUID());
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_LAVA_WAVE_W, false, NULL, NULL, me->GetGUID());
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_LAVA_WAVE_E, false, NULL, NULL, me->GetGUID());
                        me->CastSpell(summoned, SPELL_RAGNAROS_SULFURAS_SMASH_MISSILE, false);
                        return;
                    case NPC_RAGNAROS_LAVA_WAVE:
                        summoned->SetCanFly(true);
                        summoned->SetDisableGravity(true);
                        summoned->SetInCombatWithZone();
                        return;
                    case NPC_RAGNAROS_MAGMA_TRAP:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_MAGMA_TRAP_VISUAL, false);
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_MAGMA_TRAP_PERIODIC, false);
                        break;
                    case NPC_RAGNAROS_SULFURAS:
                        sulfurasGUID = summoned->GetGUID();
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_SULFURAS, false);
                        summoned->SetInCombatWithZone();
                        return;
                    case NPC_RAGNAROS_SON_OF_FLAME:
                        sonsOfFlame.Summon(summoned);
                        summoned->SetInCombatWithZone();
                        return;
                    case NPC_RAGNAROS_BLAZING_HEAT:
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_BLAZING_HEAT_PERIODIC_AOE, false);
                        break;
                    case NPC_RAGNAROS_MAGMA:
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_KNOCKBACK_PERIODIC, false);
                        break;
                    case NPC_RAGNAROS_HAMUUL:
                    case NPC_RAGNAROS_MALFURION:
                    case NPC_RAGNAROS_CENARIUS:
                        return;
                    case NPC_RAGNAROS_MAGMA_GEYSER:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->SetInCombatWithZone();
                        summoned->CastSpell(summoned, SPELL_RAGNAROS_MAGMA_GEYSER, false);
                        return;
                    case NPC_RAGNAROS_BREADTH_OF_FROST:
                        {
                            if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_CENARIUS]))
                                druid->CastSpell(summoned, SPELL_RAGNAROS_BREADTH_OF_FROST_MISSILE, false);

                            summons.Summon(summoned);
                            summoned->SetInCombatWith(me);
                            me->SetInCombatWith(summoned);
                        }
                        return;
                    case NPC_RAGNAROS_ENTRAPPING_ROOTS:
                        {
                            if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_HAMUUL]))
                                druid->CastSpell(summoned, SPELL_RAGNAROS_ENTRAPPING_ROOTS_MISSILE, false);

                            summons.Summon(summoned);
                            summoned->SetInCombatWith(me);
                            me->SetInCombatWith(summoned);
                        }
                        return;
                    case NPC_RAGNAROS_PLATFORM_STALKER:
                    case NPC_RAGNAROS_DREADFLAME_SPAWN:
                        summons.Summon(summoned);
                        return;
                    case NPC_RAGNAROS_DREADFLAME:
                        dreadflameGUID = summoned->GetGUID();
                        summoned->SetInCombatWithZone();
                        return;
                    case NPC_RAGNAROS_LAVA_SCION:
                        scions.push_back(summoned->GetGUID());
                        summoned->SetInCombatWithZone();
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
                else
                {
                    summoned->DespawnOrUnsummon();
                    return;
                }

                summons.Summon(summoned);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if ((!IsHeroic() && me->GetHealthPct() <= 10.f) || !canTakeDamage)
                {
                    damage = 0;
                    return;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(RAGNAROS_YELL_AGGRO);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_RAGNAROS_BEGIN_STAGE_ONE, 250);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RAGNAROS_BERSERK), me->m_Events.CalculateTime(1080000), true, RAGNAROS_BASIC_EVENT_ID);

                for (int i = 0; i < 35; ++i)
                    if (Creature* flames = me->SummonCreature(NPC_RAGNAROS_ENGULFING_FLAMES, EngulfingFlamesFarSP[i]))
                        if (flames->IsAIEnabled())
                            flames->AI()->SetData(TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID, RAGNAROS_ENGULFING_FLAMES_FAR);

                for (int i = 0; i < 18; ++i)
                {
                    if (Creature* flames = me->SummonCreature(NPC_RAGNAROS_ENGULFING_FLAMES, EngulfingFlamesMiddleSP[i]))
                        if (flames->IsAIEnabled())
                            flames->AI()->SetData(TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID, RAGNAROS_ENGULFING_FLAMES_MIDDLE);

                    if (Creature* flames = me->SummonCreature(NPC_RAGNAROS_ENGULFING_FLAMES, EngulfingFlamesNearSP[i]))
                        if (flames->IsAIEnabled())
                            flames->AI()->SetData(TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID, RAGNAROS_ENGULFING_FLAMES_NEAR);
                }

                for (int i = 0; i < 2; ++i)
                    me->SummonCreature(NPC_RAGNAROS_MAGMA, MagmaSP[i]);

                for (int i = 0; i < 3; ++i)
                    me->SummonCreature(NPC_RAGNAROS_SPLITTING_BLOW, SplittingBlowSP[i]);

                for (int i = 0; i < 5; ++i)
                    me->SummonCreature(NPC_RAGNAROS_PLATFORM_STALKER, PlatformStalker[i]);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(RAGNAROS_YELL_KILL_PLAYER);
            }

            void BossDefeated()
            {
                if (IsHeroic())
                {
                    Talk(RAGNAROS_YELL_HEROIC_DEFEAT_ON_HEROIC);
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_RAGNAROS_SUPERHEATED_DEBUFF);

                    for (int i = RAGNAROS_DRUID_HAMUUL; i <= RAGNAROS_DRUID_CENARIUS; ++i)
                        if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[i]))
                            if (druid->IsAIEnabled())
                                druid->GetAI()->DoAction(ACTION_RAGNAROS_DEFEAT);
                }
                else
                    Talk(RAGNAROS_YELL_DEFEAT_ON_NORMAL);

                if (meteorIgnitedCount >= 3)
                    me->CastSpell((Unit*)NULL, 101091, false);

                _JustDied();
                exploiters.clear();
                intro_events.Reset();
                DespawnEventCreatures();
                me->CancelMissile(SPELL_RAGNAROS_MAGMA_TRAP_MAIN);
                me->CancelMissile(SPELL_RAGNAROS_LIVING_METEOR_MISSILE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustDied(Unit* /*killer*/)
            {
                BossDefeated();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                {
                    intro_events.Update(diff);

                    if (uint32 eventId = intro_events.ExecuteEvent())
                    {
                        switch (eventId)
                        {
                            case EVENT_RAGNAROS_SPAWN_BASE_VISUAL:
                                me->CastSpell(me, SPELL_RAGNAROS_BASE_VISUAL, false);
                                intro_events.ScheduleEvent(EVENT_RAGNAROS_SPAWN_TALK, 5000);
                                break;
                            case EVENT_RAGNAROS_SPAWN_TALK:
                                Talk(RAGNAROS_YELL_INTRODUCTION);
                                me->CastSpell(me, SPELL_RAGNAROS_BURNING_WOUND, false);
                                me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_SPAWN_TALK);
                                intro_events.ScheduleEvent(EVENT_RAGNAROS_SPAWN_DONE, 10000);
                                break;
                            case EVENT_RAGNAROS_SPAWN_DONE:
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                break;
                        }
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!subPhase && me->GetReactState() != REACT_PASSIVE)
                {
                    switch (events.GetPhaseMask())
                    {
                        case RAGNAROS_STAGE_ONE_MASK:
                            {
                                if (me->GetHealthPct() <= 70.0f)
                                {
                                    subPhase = true;
                                    changeStageEvent = EVENT_RAGNAROS_BEGIN_STAGE_TWO;
                                    IntermissionSplittingBlow(SPELL_RAGNAROS_SPLITTING_BLOW_STAGE_ONE);
                                    return;
                                }
                            }
                            break;
                        case RAGNAROS_STAGE_TWO_MASK:
                            {
                                if (me->GetHealthPct() <= 40.0f)
                                {
                                    subPhase = true;
                                    changeStageEvent = EVENT_RAGNAROS_BEGIN_STAGE_THREE;
                                    IntermissionSplittingBlow(SPELL_RAGNAROS_SPLITTING_BLOW_STAGE_TWO);
                                    events.ScheduleEvent(EVENT_RAGNAROS_SUMMON_LAVA_SCION, 10000);
                                    return;
                                }
                            }
                            break;
                        case RAGNAROS_STAGE_THREE_MASK:
                            {
                                if (me->GetHealthPct() <= 10.0f)
                                {
                                    if (IsHeroic())
                                    {
                                        for (int i = RAGNAROS_DRUID_HAMUUL; i <= RAGNAROS_DRUID_CENARIUS; ++i)
                                        {
                                            if (Creature* druid = me->SummonCreature(Druids[i].entry, Druids[i].SpawnPos))
                                            {
                                                druidGUID[i] = druid->GetGUID();
                                                druid->setActive(true);
                                                druid->SetInCombatWith(me);
                                                me->SetInCombatWith(druid);

                                                if (druid->IsAIEnabled())
                                                    druid->GetAI()->DoAction(ACTION_RAGNAROS_DRUID_START_MOVING);
                                            }
                                        }

                                        canTakeDamage = false;
                                        events.Reset();
                                        events.SetPhase(RAGNAROS_STAGE_FOUR);
                                        events.ScheduleEvent(EVENT_RAGNAROS_CHECK_PLAYERS_AREA, 1000);
                                        events.ScheduleEvent(EVENT_RAGNAROS_TRY_RETREAT, 10000);
                                    }
                                    else
                                    {
                                        if (Player* player = me->GetLootRecipient())
                                            player->RewardPlayerAndGroupAtKill(me, false);

                                        BossDefeated();
                                        instance->SetBossState(DATA_RAGNAROS, SPECIAL);
                                        me->SetReactState(REACT_PASSIVE);
                                        AttackStop();
                                        me->CastStop();
                                        me->RemoveAllAuras();
                                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                        me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_AWARD_REPUTATION_BOSS_KILL, false);
                                        me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ACHIEVEMENT, false);
                                        me->CastSpell(me, SPELL_RAGNAROS_LEGS_SUBMERGE, false);
                                        me->DespawnOrUnsummon(3000);
                                    }

                                    return;
                                }
                            }
                            break;
                    }
                }

                if (!canProcessEvent)
                {
                    DoMeleeAttackIfReady();
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RAGNAROS_BEGIN_STAGE_ONE:
                            events.SetPhase(RAGNAROS_STAGE_ONE);
                            events.ScheduleEvent(EVENT_RAGNAROS_CHECK_PLAYERS_AREA, 1000);
                            events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_BLAST, 3000);
                            events.ScheduleEvent(EVENT_RAGNAROS_WRATH_OF_RAGNAROS, 5000);
                            events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_TRAP, 15000);
                            events.ScheduleEvent(EVENT_RAGNAROS_HAND_OF_RAGNAROS, 25000);
                            events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, 30000);
                            break;
                        case EVENT_RAGNAROS_BEGIN_STAGE_TWO:
                            {
                                subPhase = false;
                                events.SetPhase(RAGNAROS_STAGE_TWO);
                                events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_BLAST, 3000);
                                events.ScheduleEvent(EVENT_RAGNAROS_ENGULFING_FLAME, 40000);

                                if (IsHeroic())
                                {
                                    events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, 5000);
                                    events.ScheduleEvent(EVENT_RAGNAROS_MOLTEN_SEED, 15000);
                                }
                                else
                                {
                                    events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, 10000);
                                    events.ScheduleEvent(EVENT_RAGNAROS_MOLTEN_SEED, 20000);
                                }
                            }
                            break;
                        case EVENT_RAGNAROS_BEGIN_STAGE_THREE:
                            subPhase = false;
                            events.SetPhase(RAGNAROS_STAGE_THREE);
                            events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_BLAST, 3000);
                            events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, urand(10000, 20000));
                            events.ScheduleEvent(EVENT_RAGNAROS_ENGULFING_FLAME, 30000);
                            events.ScheduleEvent(EVENT_RAGNAROS_LIVING_METEOR, 45000);
                            break;
                        case EVENT_RAGNAROS_BEGIN_STAGE_FOUR:
                            {
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->CastSpell(me, SPELL_RAGNAROS_SUPERHEATED, false);
                                me->CastSpell(me, SPELL_RAGNAROS_SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_BOSS, false);
                                me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_DREADFLAME_SUMMON_CONTROLLER, false);
                                events.ScheduleEvent(EVENT_RAGNAROS_BREADTH_OF_FROST, 250);
                                events.ScheduleEvent(EVENT_RAGNAROS_ENRAPPING_ROOTS, 35000);

                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_MALFURION]))
                                    druid->CastSpell((Unit*)NULL, SPELL_RAGNAROS_CLOUDBURST_SUMMON, false, NULL, NULL, me->GetGUID());
                            }
                            break;
                        case EVENT_RAGNAROS_INTERMISSION_TIME_OVER:
                            {
                                EntryCheckPredicate pred(NPC_RAGNAROS_SON_OF_FLAME);
                                sonsOfFlame.DoAction(ACTION_RAGNAROS_SON_BOOM, pred);
                                IntermissionDone();
                            }
                            break;
                        case EVENT_RAGNAROS_RETURN_TO_FIGHT:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_RAGNAROS_TRY_RETREAT:
                            Talk(RAGNAROS_YELL_TRY_RETREAT);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastStop();
                            me->RemoveAllAuras();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->CastSpell(me, SPELL_RAGNAROS_LEGS_SUBMERGE, false);
                            events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_TRANSFORM, 3000);
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_TRANSFORM:
                            me->CastSpell(me, SPELL_RAGNAROS_LEGS_HEAL, false);
                            me->CastSpell(me, SPELL_RAGNAROS_TRANSFORM, false);
                            me->NearTeleportTo(1072.38f, -57.4948f, 56.0f, 3.431034f);
                            events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_TALK, 1000);
                            events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_HAMUUL_DRAW_OUT, 2000);
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_TALK:
                            {
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_CENARIUS]))
                                    if (druid->IsAIEnabled())
                                        druid->GetAI()->DoAction(ACTION_RAGNAROS_DRUID_TALK_RETREAT);

                                events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_TALK, 3000);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_TALK:
                            {
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_MALFURION]))
                                    if (druid->IsAIEnabled())
                                        druid->GetAI()->DoAction(ACTION_RAGNAROS_DRUID_TALK_RETREAT);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_HAMUUL_DRAW_OUT:
                            {
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_HAMUUL]))
                                    druid->CastSpell(me, SPELL_RAGNAROS_DRAW_OUT_FIRELORD_HAMUUL, false);

                                events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_DRAW_OUT, 1000);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_MALFURION_DRAW_OUT:
                            {
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_MALFURION]))
                                    druid->CastSpell(me, SPELL_RAGNAROS_DRAW_OUT_FIRELORD_MALFURION, false);

                                events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_DRAW_OUT, 1000);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_CENARIUS_DRAW_OUT:
                            {
                                if (Creature* druid = ObjectAccessor::GetCreature(*me, druidGUID[RAGNAROS_DRUID_CENARIUS]))
                                    druid->CastSpell(me, SPELL_RAGNAROS_DRAW_OUT_FIRELORD_CENARIS, false);

                                events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_EMERGE, 7500);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_EMERGE:
                            {
                                me->RemoveAura(SPELL_RAGNAROS_LEGS_SUBMERGE);
                                me->SetControlled(false, UNIT_STATE_ROOT);
                                me->SendSetPlayHoverAnim(true);
                                me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_RETREAT_PHASE_EMERGE);
                                summons.DespawnEntry(NPC_RAGNAROS_MAGMA);
                                events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_REMOVE_DRAW_AURAS, 3000);

                                if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_RAGNAROS_PLATFORM)))
                                    go->SetDestructibleState(GO_DESTRUCTIBLE_DAMAGED);
                            }
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_REMOVE_DRAW_AURAS:
                            Talk(RAGNAROS_YELL_HEROIC_INTRO_1);
                            canTakeDamage = true;
                            me->RemoveAllAurasExceptType(SPELL_AURA_TRANSFORM);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_SPAWN_TALK);
                            events.ScheduleEvent(EVENT_RAGNAROS_RETREAT_PHASE_FREE_FROM_MAGMA, 7500);
                            break;
                        case EVENT_RAGNAROS_RETREAT_PHASE_FREE_FROM_MAGMA:
                            {
                                if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_RAGNAROS_PLATFORM)))
                                {
                                    go->SetDestructibleState(GO_DESTRUCTIBLE_DESTROYED);
                                    go->EnableCollision(true);
                                }

                                Talk(RAGNAROS_YELL_HEROIC_INTRO_2);
                                me->GetMotionMaster()->MoveFall();
                                me->SendMovementSetSplineAnim(Movement::ToGround);
                                me->SetDisableGravity(false);
                                me->SendSetPlayHoverAnim(false);
                                me->PlayOneShotAnimKit(ANIM_KIT_RAGNAROS_FREE_FROM_MAGMA);
                                events.ScheduleEvent(EVENT_RAGNAROS_BEGIN_STAGE_FOUR, 6500);
                            }
                            break;
                        case EVENT_RAGNAROS_CLEAR_BASE_VISUAL:
                            Talk(RAGNAROS_YELL_INTERMISSION);
                            me->RemoveAura(SPELL_RAGNAROS_BASE_VISUAL);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            break;
                        case EVENT_RAGNAROS_SULFURAS_SMASH:
                            {
                                Talk(RAGNAROS_EMOTE_SULFURAS_SMASH);
                                me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_SULFURAS_SMASH_MAIN, false, NULL, NULL, me->GetGUID());

                                if (events.GetPhaseMask() == RAGNAROS_STAGE_TWO_MASK)
                                    events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, 40000);
                                else
                                    events.ScheduleEvent(EVENT_RAGNAROS_SULFURAS_SMASH, 30000);
                            }
                            break;
                        case EVENT_RAGNAROS_MAGMA_TRAP:
                            Talk(RAGNAROS_EMOTE_MAGMA_TRAP);
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_MAGMA_TRAP_SELECTOR, false);
                            events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_TRAP, urand(25000, 30000));
                            break;
                        case EVENT_RAGNAROS_HAND_OF_RAGNAROS:
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_HAND_OF_RAGNAROS, false, NULL, NULL, me->GetGUID());
                            events.ScheduleEvent(EVENT_RAGNAROS_HAND_OF_RAGNAROS, urand(20000, 25000));
                            break;
                        case EVENT_RAGNAROS_WRATH_OF_RAGNAROS:
                            Talk(RAGNAROS_YELL_WRATH_OF_RAGNAROS);
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_WRATH_OF_RAGNAROS, false, NULL, NULL, me->GetGUID());
                            events.ScheduleEvent(EVENT_RAGNAROS_WRATH_OF_RAGNAROS, urand(20000, 25000));
                            break;
                        case EVENT_RAGNAROS_MAGMA_BLAST:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                    for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        {
                                            if (me->IsWithinMeleeRange(target))
                                            {
                                                me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                                me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_BLAST, 2000);
                                                return;
                                            }
                                        }
                                    }

                                    me->CastSpell(me->GetVictim(), SPELL_RAGNAROS_MAGMA_BLAST, false);
                                }

                                events.ScheduleEvent(EVENT_RAGNAROS_MAGMA_BLAST, 2000);
                            }
                            break;
                        case EVENT_RAGNAROS_MOLTEN_SEED:
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_MOLTEN_SEED_MAIN, false, NULL, NULL, me->GetGUID());
                            events.ScheduleEvent(EVENT_RAGNAROS_MOLTEN_SEED, 60000);
                            break;
                        case EVENT_RAGNAROS_ENGULFING_FLAME:
                            {
                                canProcessEvent = false;
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RAGNAROS_RESET_PROCESS_EVENT), me->m_Events.CalculateTime(IsHeroic() ? 15000 : 12000), true, RAGNAROS_BASIC_EVENT_ID);

                                if (IsHeroic())
                                {
                                    Talk(RAGNAROS_EMOTE_WORLD_IN_FLAMES);
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RAGNAROS_RESET_PASSIVE_STATE), me->m_Events.CalculateTime(10000), true, RAGNAROS_BASIC_EVENT_ID);
                                    me->CastSpell(me, SPELL_RAGNAROS_WORLD_IN_FLAMES, true);
                                }
                                else
                                    me->CastSpell(me, SPELL_RAGNAROS_ENGULFING_FLAMES_MAIN, false);

                                if (events.GetPhaseMask() == RAGNAROS_STAGE_TWO_MASK)
                                {
                                    if (IsHeroic())
                                        events.ScheduleEvent(EVENT_RAGNAROS_ENGULFING_FLAME, 60000);
                                    else
                                        events.ScheduleEvent(EVENT_RAGNAROS_ENGULFING_FLAME, 40000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_RAGNAROS_ENGULFING_FLAME, 30000);
                            }
                            break;
                        case EVENT_RAGNAROS_SUMMON_LAVA_SCION:
                            {
                                for (int i = 0; i < 2; ++i)
                                    me->SummonCreature(NPC_RAGNAROS_LAVA_SCION, LavaScionSP[i]);
                            }
                            break;
                        case EVENT_RAGNAROS_LIVING_METEOR:
                            {
                                me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_LIVING_METEOR_SELECTOR, false);

                                if (IsHeroic())
                                {
                                    if (meteorCount < 8)
                                        ++meteorCount;

                                    events.ScheduleEvent(EVENT_RAGNAROS_LIVING_METEOR, 45000 - meteorCount * 5000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_RAGNAROS_LIVING_METEOR, 45000);
                            }
                            break;
                        case EVENT_RAGNAROS_ENRAPPING_ROOTS:
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENRAPPING_ROOTS, false);
                            events.ScheduleEvent(EVENT_RAGNAROS_EMPOWER_SULFURAS, 15000);
                            break;
                        case EVENT_RAGNAROS_EMPOWER_SULFURAS:
                            Talk(RAGNAROS_EMOTE_EMPOWER_SULFURAS);
                            me->CastSpell(me, SPELL_RAGNAROS_EMPOWER_SULFURAS, false);
                            events.ScheduleEvent(EVENT_RAGNAROS_ENRAPPING_ROOTS, 40000);
                            break;
                        case EVENT_RAGNAROS_BREADTH_OF_FROST:
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_BREADTH_OF_FROST_TRIGGER, false);
                            events.ScheduleEvent(EVENT_RAGNAROS_BREADTH_OF_FROST, 45000);
                            break;
                        case EVENT_RAGNAROS_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Unit* target = ObjectAccessor::GetUnit(*me, itr->first))
                                    {
                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), CONTROL_Z_MAX);
                                        float dist = target->GetExactDist2dSq(1053.f, -58.f);

                                        if ((55.f - groundZ >= 5.f || dist > 6500.f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(RAGNAROS_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_RAGNAROS_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_RAGNAROS_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                ThreatContainer::StorageType const & threatlist = me->getThreatManager().getThreatList();

                                for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                {
                                    if (Player* target = ObjectAccessor::GetPlayer((*me), (*i)->getUnitGuid()))
                                    {
                                        float groundZ = map->GetHeight(target->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), CONTROL_Z_MAX);
                                        float dist = target->GetExactDist2dSq(1053.f, -58.f);

                                        if ((55.f - groundZ >= 5.f || dist > 6500.f) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                            if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                exploiters.insert(std::make_pair(target->GetGUID(), 3));
                                    }
                                }

                                events.ScheduleEvent(EVENT_RAGNAROS_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ragnaros_lava_wave : public CreatureScript
{
    public:
        npc_ragnaros_lava_wave() : CreatureScript("npc_ragnaros_lava_wave") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_lava_waveAI (creature);
        }

        struct npc_ragnaros_lava_waveAI : public ScriptedAI
        {
            npc_ragnaros_lava_waveAI(Creature* creature) : ScriptedAI(creature) { }

            void DoAction(int32 action)
            {
                if (action == ACTION_RAGNAROS_LAVA_WAVE_MOVE)
                {
                    me->CastSpell(me, SPELL_RAGNAROS_LAVA_WAVE, false);
                    float x, y, z = me->GetPositionZ();
                    me->GetNearPoint2D(x, y, 80.0f, me->GetOrientation());
                    me->GetMotionMaster()->MoveSplinePoint(x, y, z, 15.f, false, true);
                }
            }
        };
};

class npc_ragnaros_son_of_flame : public CreatureScript
{
    public:
        npc_ragnaros_son_of_flame() : CreatureScript("npc_ragnaros_son_of_flame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_son_of_flameAI (creature);
        }

        struct npc_ragnaros_son_of_flameAI : public ScriptedAI
        {
            npc_ragnaros_son_of_flameAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint32 blowId;
            bool died;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->CastCustomSpell(SPELL_RAGNAROS_BURNING_SPEED_N_10, SPELLVALUE_AURA_STACK, 10, me, false);
                me->CastSpell(me, SPELL_RAGNAROS_HIT_ME, false);
                me->CastSpell(me, SPELL_RAGNAROS_INVIS_PRE_VISUAL_SON, false);
                me->CastSpell(me, SPELL_RAGNAROS_BURNING_SPEED_PERIODIC, false);
                events.Reset();
                blowId = 0;
                died = false;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_RAGNAROS_SPLITTING_BLOW_ID)
                    blowId = data;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_SON_INVOKE:
                        me->RemoveAurasByType(SPELL_AURA_TRANSFORM);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        events.ScheduleEvent(EVENT_SON_MOVE_TO_SULFURAS, 1500);
                        break;
                    case ACTION_RAGNAROS_SON_BOOM:
                        died = true;
                        events.Reset();
                        me->StopMoving();
                        me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_SUPERNOVA, false);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->DespawnOrUnsummon(1000);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();

                if (me->IsSummon() && !died)
                {
                    died = true;

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_RAGNAROS_SON_DIED);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_STUNNED) || me->HasUnitState(UNIT_STATE_ROOT))
                    return;

                if (events.ExecuteEvent() == EVENT_SON_MOVE_TO_SULFURAS)
                {
                    if (me->GetExactDist2dSq(&SplittingBlowSP[blowId]) < 4.0f)
                    {
                        if (me->IsSummon() && !died)
                        {
                            died = true;

                            if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                if (summoner->IsAIEnabled())
                                    summoner->GetAI()->DoAction(ACTION_RAGNAROS_SON_DIED);
                        }

                        me->StopMoving();
                        me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_SUPERNOVA, false);
                        me->DespawnOrUnsummon(1000);
                        return;
                    }

                    float x, y, z, angle = me->GetAngle(&SplittingBlowSP[blowId]);
                    SplittingBlowSP[blowId].GetPosition(x, y, z);
                    Movement::MoveSplineInit init(me);
                    init.MoveTo(x, y, z, false);
                    init.SetFacing(angle);
                    init.Launch();
                    events.ScheduleEvent(EVENT_SON_MOVE_TO_SULFURAS, 500);
                }
            }
        };
};

class npc_ragnaros_molten_elemental : public CreatureScript
{
    public:
        npc_ragnaros_molten_elemental() : CreatureScript("npc_ragnaros_molten_elemental") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_molten_elementalAI (creature);
        }

        struct npc_ragnaros_molten_elementalAI : public ScriptedAI
        {
            npc_ragnaros_molten_elementalAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->CastSpell(me, SPELL_RAGNAROS_INVIS_PRE_VISUAL_ELEMENTAL, false);
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* ragnaros = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RAGNAROS)))
                        if (ragnaros->IsAIEnabled())
                            ragnaros->AI()->JustSummoned(me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RAGNAROS_MOLTEN_ELEMENTAL_MOLTEN_SEED)
                {
                    me->CastSpell(me, SPELL_RAGNAROS_MOLTEN_SEED_VISUAL, false);
                    events.ScheduleEvent(EVENT_MOLTEN_ELEMENTAL_REMOVE_PRE_VISUAL, 500);
                    events.ScheduleEvent(EVENT_MOLTEN_ELEMENTAL_MOLTEN_INFERNO, 10000);

                    if (IsHeroic())
                        events.ScheduleEvent(EVENT_MOLTEN_ELEMENTAL_MOLTEN_POWER, 8000);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_MOLTEN_SEED_SELECTOR, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOLTEN_ELEMENTAL_REMOVE_PRE_VISUAL:
                            me->RemoveAura(SPELL_RAGNAROS_INVIS_PRE_VISUAL_ELEMENTAL);
                            break;
                        case EVENT_MOLTEN_ELEMENTAL_MOLTEN_POWER:
                            me->CastSpell(me, SPELL_RAGNAROS_MOLTEN_POWER, false);
                            break;
                        case EVENT_MOLTEN_ELEMENTAL_MOLTEN_INFERNO:
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_AGGRO_DEMON_CREATOR, false);
                            me->CastSpell(me, SPELL_RAGNAROS_REDUCE_CRITICAL_STRIKE_CHANCE_100, false);
                            me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_MOLTEN_INFERNO, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ragnaros_engulfing_flames : public CreatureScript
{
    public:
        npc_ragnaros_engulfing_flames() : CreatureScript("npc_ragnaros_engulfing_flames") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_engulfing_flamesAI (creature);
        }

        struct npc_ragnaros_engulfing_flamesAI : public ScriptedAI
        {
            npc_ragnaros_engulfing_flamesAI(Creature* creature)
                : ScriptedAI(creature)
                , flamesId(0)
            { }

            uint32 flamesId;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID)
                    flamesId = data;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID)
                    return flamesId;

                return 0;
            }
        };
};

class npc_ragnaros_lava_scion : public CreatureScript
{
    public:
        npc_ragnaros_lava_scion() : CreatureScript("npc_ragnaros_lava_scion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_lava_scionAI (creature);
        }

        struct npc_ragnaros_lava_scionAI : public ScriptedAI
        {
            npc_ragnaros_lava_scionAI(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RAGNAROS_SCION_DESPAWN)
                {
                    instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                    me->DespawnOrUnsummon();
                }
            }

            void SpellHitTarget(Unit* victim, const SpellInfo* spell)
            {
                switch (spell->Id)
                {
                    case SPELL_RAGNAROS_BLAZING_HEAT_N_10:
                    case SPELL_RAGNAROS_BLAZING_HEAT_N_25:
                    case SPELL_RAGNAROS_BLAZING_HEAT_H_10:
                    case SPELL_RAGNAROS_BLAZING_HEAT_H_25:
                        Talk(SCION_EMOTE_BLAZING_HEAT, victim->GetGUID(), true);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                events.ScheduleEvent(EVENT_LAVA_SCION_BLAZING_HEAT, urand(10000, 20000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LAVA_SCION_BLAZING_HEAT)
                {
                    me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_BLAZING_HEAT_SELECTOR, false);
                    events.ScheduleEvent(EVENT_LAVA_SCION_BLAZING_HEAT, urand(15000, 30000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ragnaros_living_meteor : public CreatureScript
{
    class MeteorInitialFilter
    {
        public:
            explicit MeteorInitialFilter(Unit* caster) : _caster(caster) { }

            bool operator()(HostileReference* object)
            {
                if (Unit* target = ObjectAccessor::GetUnit((*_caster), object->getUnitGuid()))
                {
                    if (target->GetPositionZ() < CONTROL_Z_MIN)
                        return true;

                    return target->GetTypeId() != TYPEID_PLAYER;
                }

                return true;
            }

        private:
            Unit* _caster;
    };

    class MeteorFilter
    {
        public:
            explicit MeteorFilter(ObjectGuid targetGUID) : _targetGUID(targetGUID) { }

            bool operator()(HostileReference* object)
            {
                return object->getUnitGuid() == _targetGUID;
            }

        private:
            ObjectGuid _targetGUID;
    };

    public:
        npc_ragnaros_living_meteor() : CreatureScript("npc_ragnaros_living_meteor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_living_meteorAI (creature);
        }

        struct npc_ragnaros_living_meteorAI : public ScriptedAI
        {
            npc_ragnaros_living_meteorAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            ObjectGuid vitimGUID;
            bool defaultBoom;
            bool canBoom;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                Reset();
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_RAGNAROS_LIVING_METEOR_DAMAGE_REDUCTION, false);
                me->CastSpell(me, SPELL_RAGNAROS_FREEZE_ANIM, false);
                events.Reset();
                vitimGUID.Clear();
                defaultBoom = true;
                canBoom = false;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_LIVING_METEOR_BOOM:
                        {
                            if (canBoom)
                            {
                                canBoom = false;
                                vitimGUID.Clear();
                                me->CastSpell((Unit*)NULL, defaultBoom ? SPELL_RAGNAROS_TRIGGERED_LIVING_METEOR_INFORM_PLAYER : SPELL_RAGNAROS_LIVING_METEOR_INFORM_PLAYER, false);
                                me->CastSpell(me, SPELL_RAGNAROS_METEOR_IMPACT, false);
                                me->CastSpell(me, SPELL_RAGNAROS_FREEZE_ANIM, false);
                                me->RemoveAura(SPELL_RAGNAROS_COMBUSTIBLE);
                                me->RemoveAura(SPELL_RAGNAROS_LIVING_METEOR_PERIODIC);
                                me->RemoveAurasByType(SPELL_AURA_MOD_INCREASE_SPEED);
                                me->StopMoving();
                                me->SetTarget(ObjectGuid::Empty);
                                events.Reset();
                                events.ScheduleEvent(EVENT_LIVING_METEOR_RESET_BOOM_STATE, 2500);
                                events.ScheduleEvent(EVENT_LIVING_METEOR_COMBUSTIBLE, 2500);
                            }
                        }
                        break;
                    case ACTION_RAGNAROS_LIVING_METEOR_COMBUSTION:
                        defaultBoom = false;
                        vitimGUID.Clear();
                        me->CastStop();
                        me->StopMoving();
                        me->SetTarget(ObjectGuid::Empty);
                        me->RemoveAurasByType(SPELL_AURA_MOD_INCREASE_SPEED);
                        me->CastSpell(me, SPELL_RAGNAROS_FREEZE_ANIM, false);
                        events.Reset();
                        events.ScheduleEvent(EVENT_LIVING_METEOR_RESET_BOOM_STATE, 2000);
                        events.ScheduleEvent(EVENT_LIVING_METEOR_RESET_DEFAULT_BOOM, 2000);
                        events.ScheduleEvent(EVENT_LIVING_METEOR_COMBUSTIBLE, 5000);
                        break;
                    case ACTION_RAGNAROS_METEOR_REMOVED_STUN:
                        me->RemoveAurasByType(SPELL_AURA_MOD_INCREASE_SPEED);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LIVING_METEOR_RESET_BOOM_STATE, 2000);
                events.ScheduleEvent(EVENT_LIVING_METEOR_COMBUSTIBLE, 2000);

                if (IsHeroic())
                    me->CastSpell(me, SPELL_RAGNAROS_LIVING_METEOR_PERIODIC_SPEED, false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_STUNNED))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_LIVING_METEOR_COMBUSTIBLE:
                            me->CastSpell(me, SPELL_RAGNAROS_COMBUSTIBLE, false);
                            break;
                        case EVENT_LIVING_METEOR_RESET_DEFAULT_BOOM:
                            defaultBoom = true;
                            break;
                        case EVENT_LIVING_METEOR_RESET_BOOM_STATE:
                            canBoom = true;
                            me->RemoveAura(SPELL_RAGNAROS_FREEZE_ANIM);
                            me->CastSpell(me, SPELL_RAGNAROS_LIVING_METEOR_PERIODIC, false);
                            events.ScheduleEvent(EVENT_LIVING_METEOR_SELECT_TARGET, 250);
                            break;
                        case EVENT_LIVING_METEOR_SELECT_TARGET:
                            {
                                ThreatContainer::StorageType threatlist = me->getThreatManager().getThreatList();
                                threatlist.remove_if(MeteorInitialFilter(me));

                                if (threatlist.size() > 1)
                                    threatlist.remove_if(MeteorFilter(vitimGUID));

                                if (threatlist.empty())
                                {
                                    events.ScheduleEvent(EVENT_LIVING_METEOR_SELECT_TARGET, 1000);
                                    return;
                                }

                                Unit* controllTarget = NULL;

                                for (ThreatContainer::StorageType::const_iterator itr = threatlist.begin(); itr != threatlist.end(); ++itr)
                                {
                                    if (Unit* target = ObjectAccessor::GetUnit((*me), (*itr)->getUnitGuid()))
                                    {
                                        if (controllTarget && me->GetExactDist2dSq(controllTarget) < me->GetExactDist2dSq(target))
                                            continue;

                                        controllTarget = target;
                                    }
                                }

                                vitimGUID = controllTarget->GetGUID();
                                me->CastSpell(controllTarget, SPELL_RAGNAROS_FIXATE, false);
                                me->SetTarget(controllTarget->GetGUID());
                                events.ScheduleEvent(EVENT_LIVING_METEOR_CHASE_TARGET, 250);
                            }
                            break;
                        case EVENT_LIVING_METEOR_CHASE_TARGET:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, vitimGUID))
                                {
                                    if (!target->IsAlive() || target->GetPositionZ() < CONTROL_Z_MIN)
                                    {
                                        vitimGUID.Clear();
                                        me->StopMoving();
                                        me->CastStop();
                                        me->SetTarget(ObjectGuid::Empty);
                                        events.ScheduleEvent(EVENT_LIVING_METEOR_SELECT_TARGET, 250);
                                        return;
                                    }
                                    else if (me->GetExactDist2dSq(target) > 2.0f)
                                    {
                                        float x, y, z;
                                        target->GetPosition(x, y);
                                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, CONTROL_Z_MAX);
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z, false);
                                        init.SetFacing(target);
                                        init.SetVelocity(5.f);
                                        init.SetWalk(false);
                                        init.Launch();
                                    }
                                }

                                events.ScheduleEvent(EVENT_LIVING_METEOR_CHASE_TARGET, 250);
                            }
                            break;
                        case EVENT_LIVING_METEOR_RELOAD:
                            {
                                me->CastSpell(me, SPELL_RAGNAROS_LIVING_METEOR_PERIODIC, false);
                                events.ScheduleEvent(EVENT_LIVING_METEOR_SELECT_TARGET, 250);

                                if (IsHeroic())
                                    me->CastSpell(me, SPELL_RAGNAROS_LIVING_METEOR_PERIODIC_SPEED, false);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_ragnaros_hamuul : public CreatureScript
{
    public:
        npc_ragnaros_hamuul() : CreatureScript("npc_ragnaros_hamuul") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_hamuulAI (creature);
        }

        struct npc_ragnaros_hamuulAI : public ScriptedAI
        {
            npc_ragnaros_hamuulAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_DRUID_START_MOVING:
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        me->SetDisableGravity(true);
                        me->SetCanFly(true);
                        me->SetWalk(false);
                        me->GetMotionMaster()->MoveSplinePath(1, true, true, 25.0f);
                        events.ScheduleEvent(EVENT_HAMUUL_MOVE_GROUND, me->GetSplineDuration() + 500);
                        break;
                    case ACTION_RAGNAROS_DEFEAT:
                        events.ScheduleEvent(EVENT_HAMUUL_TALK_RAGNAROS_DEFEAT, 25000);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HAMUUL_MOVE_GROUND:
                            {
                                float x, y, z;
                                me->GetPosition(x, y, z);
                                me->UpdateGroundPositionZ(x, y, z);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, z, false);
                                init.SetSmooth();
                                init.SetAnimation(Movement::ToGround);
                                init.SetFly();
                                init.SetWalk(true);
                                init.Launch();
                                events.ScheduleEvent(EVENT_HAMUUL_TRANSFORM, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_HAMUUL_TRANSFORM:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->SetDisableGravity(false);
                            me->SetCanFly(false);
                            me->SendSetPlayHoverAnim(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->CastSpell(me, SPELL_RAGNAROS_TRANSFORM_HAMUUL, false);
                            break;
                        case EVENT_HAMUUL_TALK_RAGNAROS_DEFEAT:
                            Talk(HAMUUL_YELL_RAGNAROS_DEFEAT);
                            break;
                    }
                }
            }
        };
};

class npc_ragnaros_malfurion : public CreatureScript
{
    public:
        npc_ragnaros_malfurion() : CreatureScript("npc_ragnaros_malfurion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_malfurionAI (creature);
        }

        struct npc_ragnaros_malfurionAI : public ScriptedAI
        {
            npc_ragnaros_malfurionAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_DRUID_START_MOVING:
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        me->SetDisableGravity(true);
                        me->SetCanFly(true);
                        me->SetWalk(false);
                        me->GetMotionMaster()->MoveSplinePath(1, true, true, 25.0f);
                        events.ScheduleEvent(EVENT_MALFURION_MOVE_GROUND, me->GetSplineDuration() + 500);
                        break;
                    case ACTION_RAGNAROS_DRUID_TALK_RETREAT:
                        Talk(MALFURION_YELL_RAGNAROS_CANT_RETREAT);
                        break;
                    case ACTION_RAGNAROS_DEFEAT:
                        me->CastSpell((Unit*)NULL, SPELL_RAGNAROS_DELUGE_AURA_CANCEL, false);
                        events.ScheduleEvent(EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_1, 5000);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MALFURION_MOVE_GROUND:
                            {
                                float x, y, z;
                                me->GetPosition(x, y, z);
                                me->UpdateGroundPositionZ(x, y, z);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, z, false);
                                init.SetSmooth();
                                init.SetAnimation(Movement::ToGround);
                                init.SetFly();
                                init.SetWalk(true);
                                init.Launch();
                                events.ScheduleEvent(EVENT_MALFURION_TRANSFORM, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_MALFURION_TRANSFORM:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->SetDisableGravity(false);
                            me->SetCanFly(false);
                            me->SendSetPlayHoverAnim(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->CastSpell(me, SPELL_RAGNAROS_TRANSFORM_MALFURION, false);
                            break;
                        case EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_1:
                            me->PlayOneShotAnimKit(ANIM_KIT_MALFURION_TALK);
                            Talk(MALFURION_YELL_RAGNAROS_DEFEAT_1);
                            events.ScheduleEvent(EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_2, 8000);
                            break;
                        case EVENT_MALFURION_TALK_RAGNAROS_DEFEAT_2:
                            me->PlayOneShotAnimKit(ANIM_KIT_MALFURION_TALK);
                            Talk(MALFURION_YELL_RAGNAROS_DEFEAT_2);
                            break;
                    }
                }
            }
        };
};

class npc_ragnaros_cenarius : public CreatureScript
{
    public:
        npc_ragnaros_cenarius() : CreatureScript("npc_ragnaros_cenarius") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_cenariusAI (creature);
        }

        struct npc_ragnaros_cenariusAI : public ScriptedAI
        {
            npc_ragnaros_cenariusAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                events.Reset();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_DRUID_START_MOVING:
                        me->GetMotionMaster()->MoveSplinePath(1, false, false, 25.0f);
                        break;
                    case ACTION_RAGNAROS_DRUID_TALK_RETREAT:
                        Talk(CENARIUS_YELL_RAGNAROS_CANT_RETREAT);
                        break;
                    case ACTION_RAGNAROS_DEFEAT:
                        events.ScheduleEvent(EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_1, 9000);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_1:
                            Talk(CENARIUS_YELL_RAGNAROS_DEFEAT_1);
                            events.ScheduleEvent(EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_2, 9000);
                            break;
                        case EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_2:
                            Talk(CENARIUS_YELL_RAGNAROS_DEFEAT_2);
                            events.ScheduleEvent(EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_3, 12000);
                            break;
                        case EVENT_CENARIUS_TALK_RAGNAROS_DEFEAT_3:
                            Talk(CENARIUS_YELL_RAGNAROS_DEFEAT_3);
                            break;
                    }
                }
            }
        };
};

class npc_ragnaros_enrapping_roots : public CreatureScript
{
    public:
        npc_ragnaros_enrapping_roots() : CreatureScript("npc_ragnaros_enrapping_roots") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_enrapping_rootsAI (creature);
        }

        struct npc_ragnaros_enrapping_rootsAI : public ScriptedAI
        {
            npc_ragnaros_enrapping_rootsAI(Creature* creature) : ScriptedAI(creature) { }

            void SpellHitTarget(Unit* /*victim*/, const SpellInfo* spell)
            {
                switch (spell->Id)
                {
                    case SPELL_RAGNAROS_ENTRAPPING_ROOTS_RAGNAROS_STUN_10:
                    case SPELL_RAGNAROS_ENTRAPPING_ROOTS_RAGNAROS_STUN_25:
                        me->RemoveAllAuras();
                        me->DespawnOrUnsummon(2000);
                        break;
                }
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class npc_ragnaros_breadth_of_frost : public CreatureScript
{
    public:
        npc_ragnaros_breadth_of_frost() : CreatureScript("npc_ragnaros_breadth_of_frost") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_breadth_of_frostAI (creature);
        }

        struct npc_ragnaros_breadth_of_frostAI : public ScriptedAI
        {
            npc_ragnaros_breadth_of_frostAI(Creature* creature) : ScriptedAI(creature) { }

            void SpellHitTarget(Unit* /*victim*/, const SpellInfo* spell)
            {
                if (spell->Id == SPELL_RAGNAROS_BREADTH_OF_FROST_METEOR_STUN)
                {
                    me->RemoveAllAuras();
                    me->DespawnOrUnsummon(2000);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_RAGNAROS_MAGMA_GEYSER_HIT)
                {
                    me->RemoveAllAuras();
                    me->DespawnOrUnsummon(2000);
                }
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class npc_ragnaros_cloudburst : public CreatureScript
{
    public:
        npc_ragnaros_cloudburst() : CreatureScript("npc_ragnaros_cloudburst") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_cloudburstAI (creature);
        }

        struct npc_ragnaros_cloudburstAI : public ScriptedAI
        {
            npc_ragnaros_cloudburstAI(Creature* creature)
                : ScriptedAI(creature)
                , clickCount(0)
            { }

            uint8 clickCount;

            void Reset()
            {
                me->CastSpell(me, SPELL_RAGNAROS_CLOUDBURST, false);
            }

            void OnSpellClick(Unit* /*clicker*/, bool &/*result*/)
            {
                ++clickCount;

                if (clickCount >= RAID_MODE(1, 1, 1, 3))
                {
                    me->RemoveAllAuras();
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_ragnaros_dreadflame_controller : public CreatureScript
{
    public:
        npc_ragnaros_dreadflame_controller() : CreatureScript("npc_ragnaros_dreadflame_controller") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_ragnaros_dreadflame_controllerAI (creature);
        }

    public:
        struct npc_ragnaros_dreadflame_controllerAI : public ScriptedAI
        {
            npc_ragnaros_dreadflame_controllerAI(Creature* creature) : ScriptedAI(creature) { }

        public:
            struct DreadflameVortex
            {
                uint8 state;
                int16 neighborIndex[8];
                float x, y;
            };

            typedef std::vector<int16> DreadflameWaveType;
            typedef std::vector<DreadflameWaveType> DreadflameType;

            void CheckDreadflameTarget(Unit* target)
            {
                for (DreadflameType::iterator wave = dreadflameWave.begin(); wave != dreadflameWave.end(); ++wave)
                {
                    for (DreadflameWaveType::iterator flame = wave->begin(); flame != wave->end(); ++flame)
                    {
                        if (target->GetExactDist2dSq(dreadflame[*flame].x, dreadflame[*flame].y) <= 16)
                        {
                            me->CastSpell(target, SPELL_RAGNAROS_DREADFLAME_DAMAGE, false);
                            return;
                        }
                    }
                }
            }

            void CheckDelugeTarget(Unit* target)
            {
                int16 index = RAGNAROS_DREADFLAME_INDEX_NULL;

                for (DreadflameType::iterator wave = dreadflameWave.begin(); wave != dreadflameWave.end(); ++wave)
                {
                    for (DreadflameWaveType::iterator flame = wave->begin(); flame != wave->end(); ++flame)
                    {
                        if (target->GetExactDist2dSq(dreadflame[*flame].x, dreadflame[*flame].y) <= 9)
                        {
                            index = *flame;
                            wave->erase(flame);
                            break;
                        }
                    }

                    if (index != RAGNAROS_DREADFLAME_INDEX_NULL)
                    {
                        if (wave->empty())
                            dreadflameWave.erase(wave);

                        break;
                    }
                }

                if (index == RAGNAROS_DREADFLAME_INDEX_NULL)
                    return;

                if (dreadflame[index].state != RAGNAROS_DREADFLAME_STATE_ACTIVE)
                    return;

                me->CastSpell(dreadflame[index].x, dreadflame[index].y, RAGNAROS_DREADFLAME_POSITION_Z, SPELL_RAGNAROS_DELUGE, true);
                dreadflame[index].state = RAGNAROS_DREADFLAME_STATE_NULL;

                const Unit::DynObjectList& dList = me->getDynObjectList();

                for (Unit::DynObjectList::const_iterator itr = dList.begin(); itr != dList.end(); ++itr)
                {
                    DynamicObject* dynObj = *itr;

                    if (dynObj->GetSpellId() == SPELL_RAGNAROS_DREADFLAME_VISUAL_FLAME)
                    {
                        float x, y;
                        dynObj->GetPosition(x, y);

                        if (G3D::fuzzyEq(x, dreadflame[index].x) && G3D::fuzzyEq(y, dreadflame[index].y))
                            dynObj->SetDuration(500);
                    }
                }
            }

            void CheckWaveTarget(Creature* target)
            {
                float x, y;
                target->GetPosition(x, y);
                target->DespawnOrUnsummon();
                int16 index = RAGNAROS_DREADFLAME_INDEX_NULL;

                for (std::list<int16>::iterator itr = preparedWave.begin(); itr != preparedWave.end(); ++itr)
                {
                    if (dreadflame[*itr].state == RAGNAROS_DREADFLAME_STATE_PREPARED)
                    {
                        if (G3D::fuzzyEq(x, dreadflame[*itr].x) && G3D::fuzzyEq(y, dreadflame[*itr].y))
                        {
                            index = *itr;
                            preparedWave.erase(itr);
                            break;
                        }
                    }
                }

                if (index == RAGNAROS_DREADFLAME_INDEX_NULL)
                    return;

                dreadflame[index].state = RAGNAROS_DREADFLAME_STATE_ACTIVE;
                DreadflameWaveType newWave;
                newWave.push_back(index);
                dreadflameWave.push_back(newWave);
                me->CastSpell(dreadflame[index].x, dreadflame[index].y, RAGNAROS_DREADFLAME_POSITION_Z, SPELL_RAGNAROS_DREADFLAME_VISUAL_FLAME, true);
            }

            int16 FindInactiveVortex(float & x, float & y)
            {
                int16 startIndex = urand(0, RAGNAROS_DREADFLAME_MAX_COUNT - 1);
                int16 index = startIndex;

                do
                {
                    ++index;

                    if (index >= RAGNAROS_DREADFLAME_MAX_COUNT)
                        index = 0;

                    if (dreadflame[index].state == RAGNAROS_DREADFLAME_STATE_NULL)
                    {
                        x = dreadflame[index].x;
                        y = dreadflame[index].y;
                        dreadflame[index].state = RAGNAROS_DREADFLAME_STATE_PREPARED;
                        preparedWave.push_back(index);
                        return index;
                    }
                }
                while (index != startIndex);

                return RAGNAROS_DREADFLAME_INDEX_NULL;
            }

        private:
            DreadflameType dreadflameWave;
            DreadflameVortex dreadflame[RAGNAROS_DREADFLAME_MAX_COUNT];
            std::list<int16> preparedWave;

            void InitializeAI()
            {
                InitDreadflame();
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_DELUGE, false);
                me->CastSpell(me, SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_DAMAGE, false);
                me->CastSpell(me, SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_WAVE, false);
                me->CastSpell(me, SPELL_RAGNAROS_DREADFLAME_CONTROL_AURA_GROWTH, false);
            }

            void InitDreadflame()
            {
                int16 shiftLengths[27] = {6, 7, 8, 9, 10, 11, 13, 14, 15, 15, 15, 14, 13, 13, 12, 12, 12, 11, 11, 10, 9, 8, 7, 6, 5, 4, 2};
                float centralY = -58;
                float centralX = 983;
                int16 currIndex = 0;

                for (int16 rowIndex = 0; rowIndex < 27; ++rowIndex)
                {
                    float currY = centralY + 5 * shiftLengths[rowIndex];
                    float currX = centralX + 5 * rowIndex;

                    int16 currLengths = shiftLengths[rowIndex] * 2 + 1;
                    int16 currStart = currIndex;
                    int16 nextStart = 0;
                    int16 nextLength = 0;
                    int16 prevLength = 0;
                    int16 prevStart = 0;

                    if (rowIndex > 0)
                    {
                        prevLength = shiftLengths[rowIndex - 1] * 2 + 1;
                        prevStart = currStart - prevLength;
                    }

                    if (rowIndex < 26)
                    {
                        nextStart = currStart + currLengths;
                        nextLength = shiftLengths[rowIndex + 1] * 2 + 1;
                    }

                    for (int16 vortexIndex = 0; vortexIndex < currLengths; ++vortexIndex)
                    {
                        if (vortexIndex < currLengths - 1)
                            dreadflame[currIndex].neighborIndex[0] = currIndex + 1;
                        else dreadflame[currIndex].neighborIndex[0] = RAGNAROS_DREADFLAME_INDEX_NULL;

                        if (vortexIndex > 0)
                            dreadflame[currIndex].neighborIndex[4] = currIndex - 1;
                        else dreadflame[currIndex].neighborIndex[4] = RAGNAROS_DREADFLAME_INDEX_NULL;

                        if (nextLength)
                        {
                            int16 shift = shiftLengths[rowIndex + 1] - (shiftLengths[rowIndex] - vortexIndex) - 1;

                            for (int16 i = 0; i < 3; ++i)
                            {
                                if (shift < 0 || shift >= nextLength)
                                    dreadflame[currIndex].neighborIndex[5 + i] = RAGNAROS_DREADFLAME_INDEX_NULL;
                                else dreadflame[currIndex].neighborIndex[5 + i] = nextStart + shift;

                                ++shift;
                            }
                        }
                        else
                        {
                            for (int16 i = 0; i < 3; ++i)
                                dreadflame[currIndex].neighborIndex[5 + i] = RAGNAROS_DREADFLAME_INDEX_NULL;
                        }

                        if (prevLength)
                        {
                            int16 shift = shiftLengths[rowIndex - 1] - (shiftLengths[rowIndex] - vortexIndex) - 1;

                            for (int16 i = 0; i < 3; ++i)
                            {
                                if (shift < 0 || shift >= prevLength)
                                    dreadflame[currIndex].neighborIndex[3 - i] = RAGNAROS_DREADFLAME_INDEX_NULL;
                                else dreadflame[currIndex].neighborIndex[3 - i] = prevStart + shift;

                                ++shift;
                            }
                        }
                        else
                        {
                            for (int16 i = 0; i < 3; ++i)
                                dreadflame[currIndex].neighborIndex[3 - i] = RAGNAROS_DREADFLAME_INDEX_NULL;
                        }

                        dreadflame[currIndex].x = currX;
                        dreadflame[currIndex].y = currY;
                        dreadflame[currIndex].state = RAGNAROS_DREADFLAME_STATE_NULL;
                        currY -= 5;
                        ++currIndex;
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RAGNAROS_DREADFLAME_GROWTH:
                        {
                            for (DreadflameType::iterator wave = dreadflameWave.begin(); wave != dreadflameWave.end(); ++wave)
                            {
                                DreadflameWaveType temp_wave;

                                for (DreadflameWaveType::iterator flame = wave->begin(); flame != wave->end(); ++flame)
                                {
                                    for (int i = 0; i < 8; ++i)
                                    {
                                        int16 currIndex = dreadflame[*flame].neighborIndex[i];

                                        if (currIndex != RAGNAROS_DREADFLAME_INDEX_NULL)
                                            if (dreadflame[currIndex].state == RAGNAROS_DREADFLAME_STATE_NULL)
                                                temp_wave.push_back(currIndex);
                                    }
                                }

                                if (!temp_wave.empty())
                                {
                                    size_t maxCount = temp_wave.size() - 1;

                                    if (maxCount > 3)
                                        maxCount = 3;
                                    else if (maxCount == 0)
                                        maxCount = 1;

                                    std::random_shuffle(temp_wave.begin(), temp_wave.end());
                                    size_t count = urand(1, maxCount);
                                    temp_wave.resize(count);

                                    for (DreadflameWaveType::iterator flame = temp_wave.begin(); flame != temp_wave.end(); ++flame)
                                    {
                                        dreadflame[*flame].state = RAGNAROS_DREADFLAME_STATE_ACTIVE;
                                        me->CastSpell(dreadflame[*flame].x, dreadflame[*flame].y, RAGNAROS_DREADFLAME_POSITION_Z, SPELL_RAGNAROS_DREADFLAME_VISUAL_FLAME, true);
                                    }

                                    wave->insert(wave->end(), temp_wave.begin(), temp_wave.end());
                                }
                            }
                        }
                        break;
                    case ACTION_RAGNAROS_DREADFLAME_REMOVE:
                        me->RemoveAllAuras();
                        me->RemoveDynObject(SPELL_RAGNAROS_DREADFLAME_VISUAL_FLAME);
                        me->DespawnOrUnsummon();
                        break;
                }
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

typedef npc_ragnaros_dreadflame_controller::npc_ragnaros_dreadflame_controllerAI dreadflame_controllerAI;

class spell_ragnaros_dreadflame_control_aura_damage : public SpellScriptLoader
{
    public:
        spell_ragnaros_dreadflame_control_aura_damage() : SpellScriptLoader("spell_ragnaros_dreadflame_control_aura_damage") { }

    private:
        class spell_ragnaros_dreadflame_control_aura_damage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_damage_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (dreadflame_controllerAI* controllerAI = dynamic_cast<dreadflame_controllerAI*>(caster->GetAI()))
                    controllerAI->CheckDreadflameTarget(target);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_damage_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_dreadflame_control_aura_damage_SpellScript();
        }
};

class spell_ragnaros_dreadflame_control_aura_deluge : public SpellScriptLoader
{
    public:
        spell_ragnaros_dreadflame_control_aura_deluge() : SpellScriptLoader("spell_ragnaros_dreadflame_control_aura_deluge") { }

    private:
        class spell_ragnaros_dreadflame_control_aura_deluge_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_deluge_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (dreadflame_controllerAI* controllerAI = dynamic_cast<dreadflame_controllerAI*>(caster->GetAI()))
                    controllerAI->CheckDelugeTarget(target);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_deluge_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_dreadflame_control_aura_deluge_SpellScript();
        }
};

class spell_ragnaros_dreadflame_control_aura_wave : public SpellScriptLoader
{
    public:
        spell_ragnaros_dreadflame_control_aura_wave() : SpellScriptLoader("spell_ragnaros_dreadflame_control_aura_wave") { }

    private:
        class spell_ragnaros_dreadflame_control_aura_wave_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_dreadflame_control_aura_wave_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (!(caster && target))
                    return;

                if (dreadflame_controllerAI* controllerAI = dynamic_cast<dreadflame_controllerAI*>(caster->GetAI()))
                    controllerAI->CheckWaveTarget(target);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dreadflame_control_aura_wave_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_dreadflame_control_aura_wave_SpellScript();
        }
};

class spell_ragnaros_dreadflame_control_aura_growth : public SpellScriptLoader
{
    public:
        spell_ragnaros_dreadflame_control_aura_growth() : SpellScriptLoader("spell_ragnaros_dreadflame_control_aura_growth") { }

    private:
        class spell_ragnaros_dreadflame_control_aura_growth_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_dreadflame_control_aura_growth_AuraScript);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_DREADFLAME_GROWTH);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_dreadflame_control_aura_growth_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_dreadflame_control_aura_growth_AuraScript();
        }
};

class spell_ragnaros_dreadflame_control_aura_boss : public SpellScriptLoader
{
    public:
        spell_ragnaros_dreadflame_control_aura_boss() : SpellScriptLoader("spell_ragnaros_dreadflame_control_aura_boss") { }

    private:
        class spell_ragnaros_dreadflame_control_aura_boss_AuraScript : public AuraScript
        {
    public:
            spell_ragnaros_dreadflame_control_aura_boss_AuraScript()
                : tickCount(9)
                , tickTimer(3)
            { }

    private:
            PrepareAuraScript(spell_ragnaros_dreadflame_control_aura_boss_AuraScript);

            uint8 tickCount;
            uint8 tickTimer;

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                --tickTimer;

                if (tickTimer == 0)
                {
                    if (tickCount > 3)
                        tickCount -= 1;

                    tickTimer = tickCount;
                    Unit* target = GetTarget();

                    if (!target || !target->IsAIEnabled())
                        return;

                    target->GetAI()->DoAction(ACTION_RAGNAROS_DREADFLAME);

                    if (Creature* controller = ObjectAccessor::GetCreature(*target, target->GetAI()->GetGUID(TYPE_RAGNAROS_DREADFLAME_GUID)))
                    {
                        dreadflame_controllerAI* controllerAI = dynamic_cast<dreadflame_controllerAI*>(controller->GetAI());

                        if (!controllerAI)
                            return;

                        for (int i = 0; i < 2; ++i)
                        {
                            float x, y;
                            int16 index = controllerAI->FindInactiveVortex(x, y);

                            if (index == RAGNAROS_DREADFLAME_INDEX_NULL)
                                return;

                            target->CastSpell(x, y, RAGNAROS_DREADFLAME_POSITION_Z, SPELL_RAGNAROS_DREADFLAME_MISSILE, false);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_dreadflame_control_aura_boss_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_dreadflame_control_aura_boss_AuraScript();
        }
};

class at_ragnaros_sulfuron_keep : public AreaTriggerScript
{
    public:
        at_ragnaros_sulfuron_keep() : AreaTriggerScript("at_ragnaros_sulfuron_keep") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                for (int i = DATA_BETHTILAC; i <= DATA_MAJORDOMO_STAGHELM; ++i)
                    if (instance->GetBossState(i) != DONE)
                        return false;

                if (Creature* ragnaros = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_RAGNAROS)))
                {
                    if (ragnaros->IsAIEnabled())
                        ragnaros->AI()->DoAction(ACTION_RAGNAROS_SPAWN);

                    return true;
                }
            }

            return false;
        }
};

class spell_ragnaros_sulfuras_smash : public SpellScriptLoader
{
    public:
        spell_ragnaros_sulfuras_smash() : SpellScriptLoader("spell_ragnaros_sulfuras_smash") { }

    private:
        class spell_ragnaros_sulfuras_smash_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_sulfuras_smash_SpellScript)

            void InformLavaWave(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_LAVA_WAVE_MOVE);
            }

            void InitSulfurasSmash(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    target->RemoveAllAuras();
                    target->CastSpell(target, SPELL_RAGNAROS_SCORCHED_GROUND, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_sulfuras_smash_SpellScript::InformLavaWave, EFFECT_1, SPELL_EFFECT_DUMMY);
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_sulfuras_smash_SpellScript::InitSulfurasSmash, EFFECT_2, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_sulfuras_smash_SpellScript();
        }
};

class spell_ragnaros_dummy_selector : public SpellScriptLoader
{
    public:
        spell_ragnaros_dummy_selector() : SpellScriptLoader("spell_ragnaros_dummy_selector") { }

    private:
        class spell_ragnaros_dummy_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_dummy_selector_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false, NULL, NULL, GetOriginalCaster()->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_dummy_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_dummy_selector_SpellScript();
        }
};

class spell_ragnaros_magma_trap_finder : public SpellScriptLoader
{
    public:
        spell_ragnaros_magma_trap_finder() : SpellScriptLoader("spell_ragnaros_magma_trap_finder") { }

    private:
        class spell_ragnaros_magma_trap_finder_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_magma_trap_finder_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    if (Creature* trap = caster->ToCreature())
                    {
                        trap->RemoveAllAuras();
                        trap->CastSpell(trap, SPELL_RAGNAROS_MAGMA_TRAP_ERUPTION, false);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_magma_trap_finder_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_magma_trap_finder_SpellScript();
        }
};

class spell_ragnaros_splitting_blow : public SpellScriptLoader
{
    public:
        spell_ragnaros_splitting_blow() : SpellScriptLoader("spell_ragnaros_splitting_blow") { }

    private:
        class spell_ragnaros_splitting_blow_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_splitting_blow_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true, NULL, NULL, caster->GetGUID());
                target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_1].BasePoints, true, NULL, NULL, caster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_splitting_blow_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_splitting_blow_SpellScript();
        }
};

class spell_ragnaros_invoke_sons : public SpellScriptLoader
{
    public:
        spell_ragnaros_invoke_sons() : SpellScriptLoader("spell_ragnaros_invoke_sons") { }

    private:
        class spell_ragnaros_invoke_sons_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_invoke_sons_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, SPELL_RAGNAROS_INVOKE_SONS, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_invoke_sons_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_invoke_sons_SpellScript();
        }
};

class spell_ragnaros_invoke_sons_inform : public SpellScriptLoader
{
    public:
        spell_ragnaros_invoke_sons_inform() : SpellScriptLoader("spell_ragnaros_invoke_sons_inform") { }

    private:
        class spell_ragnaros_invoke_sons_inform_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_invoke_sons_inform_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_SON_INVOKE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_invoke_sons_inform_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_invoke_sons_inform_SpellScript();
        }
};

class spell_ragnaros_burning_speed : public SpellScriptLoader
{
    public:
        spell_ragnaros_burning_speed() : SpellScriptLoader("spell_ragnaros_burning_speed") { }

    private:
        class spell_ragnaros_burning_speed_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_burning_speed_AuraScript);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* target = GetTarget())
                {
                    uint32 spellEntry[4] = { SPELL_RAGNAROS_BURNING_SPEED_N_10, SPELL_RAGNAROS_BURNING_SPEED_N_25, SPELL_RAGNAROS_BURNING_SPEED_H_10, SPELL_RAGNAROS_BURNING_SPEED_H_25 };
                    float healthPct = target->GetHealthPct();

                    if (healthPct <= 50.0f)
                    {
                        target->RemoveAura(spellEntry[target->GetMap()->GetDifficulty()]);
                        return;
                    }

                    Aura* aura = target->GetAura(spellEntry[target->GetMap()->GetDifficulty()]);

                    if (!aura)
                        aura = target->AddAura(spellEntry[target->GetMap()->GetDifficulty()], target);

                    if (aura)
                    {
                        uint8 stackAmount = uint8((healthPct - 50) / 5);
                        aura->SetStackAmount(stackAmount);
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_burning_speed_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_burning_speed_AuraScript();
        }
};

class spell_ragnaros_molten_seed_periodic : public SpellScriptLoader
{
    public:
        spell_ragnaros_molten_seed_periodic() : SpellScriptLoader("spell_ragnaros_molten_seed_periodic") { }

    private:
        class spell_ragnaros_molten_seed_periodic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_molten_seed_periodic_AuraScript)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    target->SetFloatValue(OBJECT_FIELD_SCALE_X, target->GetFloatValue(OBJECT_FIELD_SCALE_X) + 0.2f);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_molten_seed_periodic_AuraScript::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_ragnaros_molten_seed_periodic_AuraScript();
        }
};

class spell_ragnaros_molten_seed_initial : public SpellScriptLoader
{
    public:
        spell_ragnaros_molten_seed_initial() : SpellScriptLoader("spell_ragnaros_molten_seed_initial") { }

    private:
        class spell_ragnaros_molten_seed_initial_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_molten_seed_initial_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true, NULL, NULL, caster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_seed_initial_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_molten_seed_initial_SpellScript();
        }
};

class spell_ragnaros_molten_seed_dummy : public SpellScriptLoader
{
    public:
        spell_ragnaros_molten_seed_dummy() : SpellScriptLoader("spell_ragnaros_molten_seed_dummy") { }

    private:
        class spell_ragnaros_molten_seed_dummy_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_molten_seed_dummy_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetOriginalCaster();

                if (target && caster && (target == caster))
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_MOLTEN_ELEMENTAL_MOLTEN_SEED);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_seed_dummy_SpellScript::ExtraEffect, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_molten_seed_dummy_SpellScript();
        }
};

class spell_ragnaros_molten_inferno : public SpellScriptLoader
{
    public:
        spell_ragnaros_molten_inferno() : SpellScriptLoader("spell_ragnaros_molten_inferno") { }

    private:
        class spell_ragnaros_molten_inferno_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_molten_inferno_SpellScript)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                float dist = 1.0f - GetCaster()->GetDistance(GetHitUnit()) / 50;

                if (dist < 0.1f)
                    dist = 0.1f;

                SetHitDamage(int32(GetHitDamage() * dist));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_molten_inferno_SpellScript::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ragnaros_molten_inferno_SpellScript();
        }
};

class spell_ragnaros_engulfing_flames_selector : public SpellScriptLoader
{
    class EngulfingFlamesFilter
    {
        public:
            EngulfingFlamesFilter(uint32 flamesId) : _flamesId(flamesId) { }

            bool operator()(WorldObject* target)
            {
                if (Unit* unit = target->ToUnit())
                    if (unit->IsAIEnabled())
                        return unit->GetAI()->GetData(TYPE_RAGNAROS_RAGNAROS_ENGULFING_FLAMES_ID) != _flamesId;

                return true;
            }

        private:
            uint32 _flamesId;
    };

    public:
        spell_ragnaros_engulfing_flames_selector() : SpellScriptLoader("spell_ragnaros_engulfing_flames_selector") { }

    private:
        class spell_ragnaros_engulfing_flames_selector_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_engulfing_flames_selector_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(EngulfingFlamesFilter(GetSpellInfo()->Effects[EFFECT_0].BasePoints));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_engulfing_flames_selector_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ragnaros_engulfing_flames_selector_SpellScript();
        }
};

class spell_ragnaros_engulfing_flames_base : public SpellScriptLoader
{
    public:
        spell_ragnaros_engulfing_flames_base() : SpellScriptLoader("spell_ragnaros_engulfing_flames_base") { }

    private:
        class spell_ragnaros_engulfing_flames_base_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_engulfing_flames_base_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    switch (urand(RAGNAROS_ENGULFING_FLAMES_FAR, RAGNAROS_ENGULFING_FLAMES_NEAR))
                    {
                        case RAGNAROS_ENGULFING_FLAMES_FAR:
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_FAR_VISUAL, false);
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_FAR, false);
                            break;
                        case RAGNAROS_ENGULFING_FLAMES_MIDDLE:
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_MIDDLE_VISUAL, false);
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_MIDDLE, false);
                            break;
                        case RAGNAROS_ENGULFING_FLAMES_NEAR:
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_NEAR_VISUAL, false);
                            caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_ENGULFING_FLAMES_NEAR, false);
                            break;
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_engulfing_flames_base_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_engulfing_flames_base_SpellScript();
        }
};

class spell_ragnaros_blazing_heat_dummy_summoner : public SpellScriptLoader
{
    public:
        spell_ragnaros_blazing_heat_dummy_summoner() : SpellScriptLoader("spell_ragnaros_blazing_heat_dummy_summoner") { }

    private:
        class spell_ragnaros_blazing_heat_dummy_summoner_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_blazing_heat_dummy_summoner_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        caster->CastSpell((Unit*)NULL, SPELL_RAGNAROS_BLAZING_HEAT_SUMMON, false, NULL, NULL, instance->GetGuidData(DATA_RAGNAROS));
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_blazing_heat_dummy_summoner_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_blazing_heat_dummy_summoner_SpellScript();
        }
};

class spell_ragnaros_living_meteor_player_detector : public SpellScriptLoader
{
    public:
        spell_ragnaros_living_meteor_player_detector() : SpellScriptLoader("spell_ragnaros_living_meteor_player_detector") { }

    private:
        class spell_ragnaros_living_meteor_player_detector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_living_meteor_player_detector_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_RAGNAROS_LIVING_METEOR_BOOM);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_living_meteor_player_detector_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_living_meteor_player_detector_SpellScript();
        }
};

class spell_ragnaros_living_meteor_combustible : public SpellScriptLoader
{
    public:
        spell_ragnaros_living_meteor_combustible() : SpellScriptLoader("spell_ragnaros_living_meteor_combustible") { }

    private:
        class spell_ragnaros_living_meteor_combustible_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_living_meteor_combustible_AuraScript);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = eventInfo.GetActionTarget();
                Unit* target = eventInfo.GetActor();

                if (!(caster && target))
                    return;

                if (caster->IsAIEnabled())
                    caster->GetAI()->DoAction(ACTION_RAGNAROS_LIVING_METEOR_COMBUSTION);

                caster->CastSpell(target, SPELL_RAGNAROS_COMBUSTION, false);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_ragnaros_living_meteor_combustible_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_living_meteor_combustible_AuraScript();
        }
};

class spell_ragnaros_magma_geyser_trigger : public SpellScriptLoader
{
    public:
        spell_ragnaros_magma_geyser_trigger() : SpellScriptLoader("spell_ragnaros_magma_geyser_trigger") { }

    private:
        class spell_ragnaros_magma_geyser_trigger_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_magma_geyser_trigger_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (GetCaster() && targets.size() >= 4)
                {
                    WorldObject* target = targets.front();
                    targets.clear();
                    targets.push_back(target);
                    return;
                }

                targets.clear();
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_magma_geyser_trigger_SpellScript::FilterTargets, EFFECT_0, TARGET_DEST_AREA_ENEMY_GROUP);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ragnaros_magma_geyser_trigger_SpellScript();
        }
};

class spell_ragnaros_empower_sulfuras_main : public SpellScriptLoader
{
    public:
        spell_ragnaros_empower_sulfuras_main() : SpellScriptLoader("spell_ragnaros_empower_sulfuras_main") { }

    private:
        class spell_ragnaros_empower_sulfuras_main_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_empower_sulfuras_main_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_empower_sulfuras_main_SpellScript::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_empower_sulfuras_main_SpellScript();
        }
};

class spell_ragnaros_empower_sulfuras_visual : public SpellScriptLoader
{
    public:
        spell_ragnaros_empower_sulfuras_visual() : SpellScriptLoader("spell_ragnaros_empower_sulfuras_visual") { }

    private:
        class spell_ragnaros_empower_sulfuras_visual_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_empower_sulfuras_visual_AuraScript);

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetTarget())
                    caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_ragnaros_empower_sulfuras_visual_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_empower_sulfuras_visual_AuraScript();
        }
};

class spell_ragnaros_summon_roots_and_breadth : public SpellScriptLoader
{
    public:
        spell_ragnaros_summon_roots_and_breadth() : SpellScriptLoader("spell_ragnaros_summon_roots_and_breadth") { }

    private:
        class spell_ragnaros_summon_roots_and_breadth_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_summon_roots_and_breadth_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].BasePoints, true, NULL, NULL, caster->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_summon_roots_and_breadth_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_summon_roots_and_breadth_SpellScript();
        }
};

class spell_ragnaros_entrapping_roots_check_target : public SpellScriptLoader
{
    public:
        spell_ragnaros_entrapping_roots_check_target() : SpellScriptLoader("spell_ragnaros_entrapping_roots_check_target") { }

    private:
        class spell_ragnaros_entrapping_roots_check_target_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_entrapping_roots_check_target_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ragnaros_entrapping_roots_check_target_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ragnaros_entrapping_roots_check_target_SpellScript();
        }
};

class spell_ragnaros_breadth_of_frost_clean_superheated : public SpellScriptLoader
{
    public:
        spell_ragnaros_breadth_of_frost_clean_superheated() : SpellScriptLoader("spell_ragnaros_breadth_of_frost_clean_superheated") { }

    private:
        class spell_ragnaros_breadth_of_frost_clean_superheated_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_breadth_of_frost_clean_superheated_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    uint32 spellEntry = sSpellMgr->GetSpellIdForDifficulty(GetSpellInfo()->Effects[effIndex].BasePoints, target);
                    target->RemoveAura(spellEntry);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_breadth_of_frost_clean_superheated_SpellScript::ScriptEffect, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_breadth_of_frost_clean_superheated_SpellScript();
        }
};

class spell_ragnaros_deluge_aura_cancel : public SpellScriptLoader
{
    public:
        spell_ragnaros_deluge_aura_cancel() : SpellScriptLoader("spell_ragnaros_deluge_aura_cancel") { }

    private:
        class spell_ragnaros_deluge_aura_cancel_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_deluge_aura_cancel_SpellScript)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->RemoveAura(GetSpellInfo()->Effects[effIndex].BasePoints);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_deluge_aura_cancel_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_deluge_aura_cancel_SpellScript();
        }
};

class spell_ragnaros_magma_geyser_inform : public SpellScriptLoader
{
    public:
        spell_ragnaros_magma_geyser_inform() : SpellScriptLoader("spell_ragnaros_magma_geyser_inform") { }

    private:
        class spell_ragnaros_magma_geyser_inform_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_magma_geyser_inform_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_MAGMA_GEYSER_HIT);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_ragnaros_magma_geyser_inform_SpellScript::ExtraEffect, EFFECT_2, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_ragnaros_magma_geyser_inform_SpellScript();
        }
};

class spell_ragnaros_lava_wave_knock_back : public SpellScriptLoader
{
    public:
        spell_ragnaros_lava_wave_knock_back() : SpellScriptLoader("spell_ragnaros_lava_wave_knock_back") { }

    private:
        class spell_ragnaros_lava_wave_knock_back_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_ragnaros_lava_wave_knock_back_SpellScript);

            void LeapBack(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Player* target = GetHitPlayer();

                if (!(caster && target))
                    return;

                float speedXY = float(GetSpellInfo()->Effects[effIndex].MiscValue) / 10;
                float speedZ = float(GetSpellInfo()->Effects[effIndex].BasePoints / 10);
                float vcos = std::cos(caster->GetOrientation());
                float vsin = std::sin(caster->GetOrientation());
                target->SendMoveKnockBack(target, speedXY, -speedZ, vcos, vsin);
            }

            void Register()
            {
                OnEffectLaunchTarget += SpellEffectFn(spell_ragnaros_lava_wave_knock_back_SpellScript::LeapBack, EFFECT_2, SPELL_EFFECT_LEAP_BACK);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_ragnaros_lava_wave_knock_back_SpellScript();
        }
};

class spell_ragnaros_meteor_stun_aura_inform : public SpellScriptLoader
{
    public:
        spell_ragnaros_meteor_stun_aura_inform() : SpellScriptLoader("spell_ragnaros_meteor_stun_aura_inform") { }

    private:
        class spell_ragnaros_meteor_stun_aura_inform_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_ragnaros_meteor_stun_aura_inform_AuraScript)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_RAGNAROS_METEOR_REMOVED_STUN);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_ragnaros_meteor_stun_aura_inform_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_ragnaros_meteor_stun_aura_inform_AuraScript();
        }
};

class spell_ragnaros_blazing_heat_selector : public SpellScriptLoader
{
    class HeatFilter
    {
        public:
            HeatFilter(Unit* boss) : _boss(boss) { }

            bool operator()(WorldObject* target)
            {
                return _boss->GetVictim() == target;
            }

        private:
            Unit* _boss;
    };

    public:
        spell_ragnaros_blazing_heat_selector() : SpellScriptLoader("spell_ragnaros_blazing_heat_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    if (Unit* caster = GetCaster())
                        targets.remove_if(HeatFilter(caster));

                Trinity::Containers::RandomResizeList(targets, 1);
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false, NULL, NULL, GetOriginalCaster()->GetGUID());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ragnaros_wrath_of_ragnaros_selector : public SpellScriptLoader
{
    class WrathFilter
    {
        public:
            WrathFilter(Unit* boss) : _boss(boss) { }

            bool operator()(WorldObject* target)
            {
                if (_boss->GetVictim() == target)
                    return true;

                if (Player* player = target->ToPlayer())
                {
                    switch (player->GetActiveTalentTree())
                    {
                        case TALENT_TREE_WARRIOR_ARMS:
                        case TALENT_TREE_WARRIOR_FURY:
                        case TALENT_TREE_WARRIOR_PROTECTION:
                        case TALENT_TREE_PALADIN_PROTECTION:
                        case TALENT_TREE_PALADIN_RETRIBUTION:
                        case TALENT_TREE_ROGUE_ASSASSINATION:
                        case TALENT_TREE_ROGUE_COMBAT:
                        case TALENT_TREE_ROGUE_SUBTLETY:
                        case TALENT_TREE_DEATH_KNIGHT_BLOOD:
                        case TALENT_TREE_DEATH_KNIGHT_FROST:
                        case TALENT_TREE_DEATH_KNIGHT_UNHOLY:
                        case TALENT_TREE_SHAMAN_ENHANCEMENT:
                        case TALENT_TREE_DRUID_FERAL_COMBAT:
                            return true;
                        default:
                            return false;
                    }
                }

                return true;

            }

        private:
            Unit* _boss;
    };

    public:
        spell_ragnaros_wrath_of_ragnaros_selector() : SpellScriptLoader("spell_ragnaros_wrath_of_ragnaros_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    uint8 targetsCount = 1;

                    if (caster->GetMap()->Is25ManRaid())
                        targetsCount = 3;

                    if (targets.size() > targetsCount)
                    {
                        WorldObjectList tempList(targets.begin(), targets.end());
                        targets.remove_if(WrathFilter(caster));
                        uint8 currTargetsCount = targets.size();

                        if (currTargetsCount > targetsCount)
                            Trinity::Containers::RandomResizeList(targets, targetsCount);
                        else if (currTargetsCount < targetsCount)
                        {
                            if (currTargetsCount == 0)
                            {
                                Trinity::Containers::RandomResizeList(tempList, targetsCount);
                                targets.swap(tempList);
                            }
                            else
                            {
                                uint8 targetsDiff = targetsCount - currTargetsCount;

                                for (WorldObjectList::const_iterator itr = tempList.begin(); itr != tempList.end(); ++itr)
                                {
                                    if (std::find(targets.begin(), targets.end(), *itr) == targets.end())
                                    {
                                        --targetsDiff;
                                        targets.push_back(*itr);

                                        if (targetsDiff == 0)
                                            return;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false, NULL, NULL, GetOriginalCaster()->GetGUID());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ragnaros_lavalogged : public SpellScriptLoader
{
    public:
        spell_ragnaros_lavalogged() : SpellScriptLoader("spell_ragnaros_lavalogged") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_RAGNAROS)))
                            if (ragnaros->IsAIEnabled())
                                ragnaros->GetAI()->SetData(TYPE_RAGNAROS_LIVING_METEORS, DATA_IGNITED_ADD);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* ragnaros = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_RAGNAROS)))
                            if (ragnaros->IsAIEnabled())
                                ragnaros->GetAI()->SetData(TYPE_RAGNAROS_LIVING_METEORS, DATA_IGNITED_FAIL);
            }

            void Register()
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_fireland_ragnaros()
{
    new boss_fireland_ragnaros();
    new npc_ragnaros_lava_wave();
    new npc_ragnaros_son_of_flame();
    new npc_ragnaros_molten_elemental();
    new npc_ragnaros_engulfing_flames();
    new npc_ragnaros_lava_scion();
    new npc_ragnaros_living_meteor();
    new npc_ragnaros_hamuul();
    new npc_ragnaros_malfurion();
    new npc_ragnaros_cenarius();
    new npc_ragnaros_enrapping_roots();
    new npc_ragnaros_breadth_of_frost();
    new npc_ragnaros_cloudburst();
    new npc_ragnaros_dreadflame_controller();

    new at_ragnaros_sulfuron_keep();

    new spell_ragnaros_dreadflame_control_aura_damage();
    new spell_ragnaros_dreadflame_control_aura_deluge();
    new spell_ragnaros_dreadflame_control_aura_wave();
    new spell_ragnaros_dreadflame_control_aura_growth();
    new spell_ragnaros_dreadflame_control_aura_boss();
    new spell_ragnaros_sulfuras_smash();
    new spell_ragnaros_dummy_selector();
    new spell_ragnaros_magma_trap_finder();
    new spell_ragnaros_splitting_blow();
    new spell_ragnaros_invoke_sons();
    new spell_ragnaros_invoke_sons_inform();
    new spell_ragnaros_burning_speed();
    new spell_ragnaros_molten_seed_periodic();
    new spell_ragnaros_molten_seed_initial();
    new spell_ragnaros_molten_seed_dummy();
    new spell_ragnaros_molten_inferno();
    new spell_ragnaros_engulfing_flames_selector();
    new spell_ragnaros_engulfing_flames_base();
    new spell_ragnaros_blazing_heat_dummy_summoner();
    new spell_ragnaros_living_meteor_player_detector();
    new spell_ragnaros_living_meteor_combustible();
    new spell_ragnaros_magma_geyser_trigger();
    new spell_ragnaros_empower_sulfuras_main();
    new spell_ragnaros_empower_sulfuras_visual();
    new spell_ragnaros_summon_roots_and_breadth();
    new spell_ragnaros_entrapping_roots_check_target();
    new spell_ragnaros_breadth_of_frost_clean_superheated();
    new spell_ragnaros_deluge_aura_cancel();
    new spell_ragnaros_magma_geyser_inform();
    new spell_ragnaros_lava_wave_knock_back();
    new spell_ragnaros_meteor_stun_aura_inform();
    new spell_ragnaros_blazing_heat_selector();
    new spell_ragnaros_wrath_of_ragnaros_selector();
    new spell_ragnaros_lavalogged();
}
