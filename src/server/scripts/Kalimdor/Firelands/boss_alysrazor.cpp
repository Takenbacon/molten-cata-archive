#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MoveSplineInit.h"
#include "SpellAuras.h"
#include "firelands.h"
#include "Util.h"

#include <unordered_map>

enum eEvents
{
    // Alysrazor
    EVENT_ALYSRAZOR_FLY_FROM_ROOST                      = 1,
    EVENT_ALYSRAZOR_FLY_FROM_VOLCANO                    = 2,
    EVENT_ALYSRAZOR_INITIAL_FIGHT                       = 3,
    EVENT_ALYSRAZOR_CALL_BROODMOTHER                    = 4,
    EVENT_ALYSRAZOR_CALL_INITIATE                       = 5,
    EVENT_ALYSRAZOR_MOVE_MOLTING_FACING                 = 6,
    EVENT_ALYSRAZOR_MOVE_MOLTING_FALL                   = 7,
    EVENT_ALYSRAZOR_MOVE_MOLTING_MOVING                 = 8,
    EVENT_ALYSRAZOR_MOVE_MOLTING_TO_SKY                 = 9,
    EVENT_ALYSRAZOR_MOVE_SKY_FLY_AROUND                 = 10,
    EVENT_ALYSRAZOR_MOVE_SKY_TO_DOWN                    = 11,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_TO_START            = 12,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_FLY_AROUND          = 13,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_VORTEX       = 14,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_TORNADO      = 15,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BLAZING_POWER       = 16,
    EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BURNOUT             = 17,
    EVENT_ALYSRAZOR_BURNOUT_DESTROY_GROUND              = 18,
    EVENT_ALYSRAZOR_SPARK                               = 19,
    EVENT_ALYSRAZOR_CHECK_POWER_TO_50                   = 20,
    EVENT_ALYSRAZOR_CHECK_POWER_TO_100                  = 21,
    EVENT_ALYSRAZOR_REBORN_IN_FLAME                     = 22,
    EVENT_ALYSRAZOR_BLAZING_POWER                       = 23,
    EVENT_ALYSRAZOR_INCINDIARY_CLOUD                    = 24,
    EVENT_ALYSRAZOR_HARSH_WINDS                         = 25,
    EVENT_ALYSRAZOR_SUMMON_LAVA_WORM                    = 26,
    EVENT_ALYSRAZOR_CHECK_PLAYERS_AREA                  = 27,
    EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_1  = 28,
    EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_2  = 30,
    EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_FACING           = 31,
    EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_MOLTING          = 32,
    EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM                  = 33,
    EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_1                = 34,
    EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_2                = 35,
    EVENT_ALYSRAZOR_FIRESTORM_DESTROY_METEOR            = 36,
    EVENT_ENTER_EVADE_MODE                              = 37,
    // Blazing Broodmother
    EVENT_BROODMOTHER_FLY_EGG                           = 1,
    EVENT_BROODMOTHER_DROP_EGG                          = 2,
    EVENT_BROODMOTHER_FLY_BACK                          = 3,
    // Molten Egg
    EVENT_MOLTEN_EGG_EXPLOSION                          = 1,
    EVENT_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING         = 2,
    // Blazing Talon Initiate
    EVENT_INITIATE_FLY                                  = 1,
    EVENT_INITIATE_INITIAL_FIGHT                        = 2,
    EVENT_INITIATE_BRUSHFIRE                            = 3,
    EVENT_INITIATE_FIEROBLAST                           = 4,
    // Brushfire
    EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT                = 1,
    // Voracious Hatchling
    EVENT_HATCHLING_CHECK_IMPRINTED_TARGET              = 1,
    EVENT_HATCHLING_GUSHING_WOUND                       = 2,
    EVENT_HATCHLING_HUNGRY                              = 3,
    // Plump Lava Worm
    EVENT_PLUMP_LAVA_WORM_UPDATE_ORIENTATION            = 1,
    EVENT_PLUMP_LAVA_WORM_START_TURN                    = 2,
    // Fiery Tornado
    EVENT_TORNADO_MOVE_AROUND                           = 1,
    // Blazing Talon Clawshaper
    EVENT_CLAWSHAPER_FLY_DONE                           = 1,
    EVENT_CLAWSHAPER_INITIAL_FIGHT                      = 2,
    EVENT_CLAWSHAPER_IGNITION_DONE_TRIGGER              = 3,
    EVENT_CLAWSHAPER_IGNITION                           = 4,
    // Majordomo Staghelm
    EVENT_MAJORDOMO_MOVE_1                              = 1,
    EVENT_MAJORDOMO_MOVE_2                              = 2,
    EVENT_MAJORDOMO_MOVE_3                              = 3,
    EVENT_MAJORDOMO_MOVE_4                              = 4,
    EVENT_MAJORDOMO_MOVE_5                              = 5,
    EVENT_MAJORDOMO_MOVE_6                              = 6,
    EVENT_MAJORDOMO_MOVE_7                              = 7,
    EVENT_MAJORDOMO_MOVE_8                              = 8,
    EVENT_MAJORDOMO_PLAY_RAND_EMOTE                     = 9,
    EVENT_MAJORDOMO_TALK_1                              = 10,
    EVENT_MAJORDOMO_TALK_2                              = 11,
    EVENT_MAJORDOMO_SACRIFICE                           = 12,
    EVENT_MAJORDOMO_FLY_AWAY                            = 13,
    EVENT_CALL_ALYSRAZOR                                = 14,
    // Herald of the Burning End
    EVENT_HERALD_CATACLYSM_1                            = 1,
    EVENT_HERALD_CATACLYSM_2                            = 2,
};

enum eSpells
{
    // Alysrazor
    SPELL_ALYSRAZOR_FIRE_IT_UP                          = 100093,
    SPELL_ALYSRAZOR_ENERGY_FULL                         = 99920,
    SPELL_ALYSRAZOR_MOLTEN_FEATHER_BAR                  = 101410,
    SPELL_ALYSRAZOR_BURNOUT_1                           = 100399,
    SPELL_ALYSRAZOR_BURNOUT_2                           = 99432,
    SPELL_ALYSRAZOR_ANIM_REPLACEMENT_SET                = 99595,
    SPELL_ALYSRAZOR_FIRESTORM                           = 99605,
    SPELL_ALYSRAZOR_MOLTEN_FEATHER_AURA_MULTI_CANCEL    = 99933,
    SPELL_ALYSRAZOR_REMOVE_SMOULDERING_ROOTS            = 100561,
    SPELL_ALYSRAZOR_MOLTING_1                           = 99464,
    SPELL_ALYSRAZOR_MOLTING_2                           = 99504,
    SPELL_ALYSRAZOR_BLAZING_POWER_SUMMON                = 99528,
    SPELL_ALYSRAZOR_INCINDIARY_CLOUD_SUMMON             = 99529,
    SPELL_ALYSRAZOR_RUN_LOOP                            = 99604,
    SPELL_ALYSRAZOR_HARSH_WINDS                         = 100640,
    SPELL_ALYSRAZOR_FIERY_VORTEX                        = 99793,
    SPELL_ALYSRAZOR_WINGS_OF_FLAME_CANCEL_AURA          = 99932,
    SPELL_ALYSRAZOR_ZERO_POWER_ZERO_REGEN               = 99905,
    SPELL_ALYSRAZOR_SPARK                               = 99921,
    SPELL_ALYSRAZOR_IGNITED                             = 99922,
    SPELL_ALYSRAZOR_BERZERK_AURA                        = 100021,
    SPELL_ALYSRAZOR_BERZERK_AURA_2                      = 100022,
    SPELL_ALYSRAZOR_BLAZING_CLAW                        = 99843,
    SPELL_ALYSRAZOR_FIRE_HAWK_SMOKE_COSMETIC            = 100712,
    SPELL_ALYSRAZOR_CHEATER_BURNING                     = 98950,
    SPELL_ALYSRAZOR_BLAZING_SHIELD                      = 101484,
    SPELL_ALYSRAZOR_FACING_CHANNEL                      = 74508,
    SPELL_ALYSRAZOR_MOLTING_HEROIC                      = 100836,
    SPELL_ALYSRAZOR_FIRESTORM_HEROIC                    = 100744,
    SPELL_ALYSRAZOR_MOLTEN_BOULDER                      = 99275,
    // Volcano Fire Bunny
    SPELL_VOLCANO_VOLCANIC_FIRE                         = 98462,
    SPELL_VOLCANO_ERUPTION                              = 98402,
    // Blazing Broodmother
    SPELL_BROODMOTHER_BLAZING_BROODMOTHER_COSMETIC      = 99734,
    SPELL_BROODMOTHER_EJECT_ALL_PASSENGERS              = 50630,
    // Molten Egg
    SPELL_MOLTEN_EGG_EGG_EXPLOSION                      = 99943,
    SPELL_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING_1       = 100363,
    SPELL_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING_2       = 99723,
    // Voracious Hatchling
    SPELL_HATCHLING_HUNGRY                              = 99361,
    SPELL_HATCHLING_TANTRUM                             = 99362,
    SPELL_HATCHLING_IMPRINTED_1                         = 100359,
    SPELL_HATCHLING_IMPRINTED_2                         = 99389,
    SPELL_HATCHLING_IMPRINTED_TAUNT_1                   = 100360,
    SPELL_HATCHLING_IMPRINTED_TAUNT_2                   = 99390,
    SPELL_HATCHLING_IMPRINTED_CANCEL_1                  = 100362,
    SPELL_HATCHLING_IMPRINTED_CANCEL_2                  = 100023,
    SPELL_HATCHLING_IMPRINTED_TARGETING_1               = 100358,
    SPELL_HATCHLING_IMPRINTED_TARGETING_2               = 99388,
    SPELL_HATCHLING_SATIATED                            = 99359,
    SPELL_HATCHLING_COSMETIC_STAND_VARIATION_2          = 87463,
    SPELL_HATCHLING_GUSHING_WOUND_1                     = 100024,
    SPELL_HATCHLING_GUSHING_WOUND_2                     = 99308,
    // Plump Lava Worm
    SPELL_LAVA_WORM_FIRE_WORM_COSMETIC                  = 99327,
    SPELL_LAVA_WORM_LAVA_WORM_TRIGGER_SPELL             = 99367,
    SPELL_LAVA_WORM_LAVA_SPEW                           = 99335,
    // Blazing Talon
    SPELL_BLAZING_TALON_INITIATE_TRANSFORM_1            = 100350,
    SPELL_BLAZING_TALON_INITIATE_TRANSFORM_2            = 99550,
    SPELL_BLAZING_TALON_CLAWSHAPER_TRANSFORM            = 99923,
    SPELL_BLAZING_TALON_CLEAR_ALL_DEBUFFS               = 34098,
    SPELL_BLAZING_TALON_TRANSFORM_REMOVAL               = 99924,
    SPELL_BLAZING_TALON_BRUSHFIRE                       = 98868,
    SPELL_BLAZING_TALON_FIEROBLAST                      = 101223,
    SPELL_BLAZING_TALON_IGNITION                        = 99919,
    // Brushfire
    SPELL_BRUSHFIRE                                     = 98884,
    // Fiery Tornado
    SPELL_FIERY_TORNADO                                 = 99817,
    // Blazing Power
    SPELL_BLAZING_POWER                                 = 99461,
    SPELL_BLAZING_POWER_TRIGGER                         = 99462,
    SPELL_BLAZING_ALYSRAS_RAZOR                         = 100029,
    SPELL_BLAZING_POWER_PREVENTION_AURA                 = 99565,
    // Molten Feather
    SPELL_MOLTEN_FEATHER_TRIGGER                        = 97128,
    SPELL_MOLTEN_FEATHER_MAGE                           = 98761,
    SPELL_MOLTEN_FEATHER_WARRIOR                        = 98762,
    SPELL_MOLTEN_FEATHER_WARLOCK                        = 98764,
    SPELL_MOLTEN_FEATHER_PRIEST                         = 98765,
    SPELL_MOLTEN_FEATHER_DRUID                          = 98766,
    SPELL_MOLTEN_FEATHER_ROGUE                          = 98767,
    SPELL_MOLTEN_FEATHER_HUNTER                         = 98768,
    SPELL_MOLTEN_FEATHER_PALADIN                        = 98769,
    SPELL_MOLTEN_FEATHER_SHAMAN                         = 98770,
    SPELL_MOLTEN_FEATHER_DEATHKNIGHT                    = 98771,
    SPELL_MOLTEN_FEATHERWINGS_OF_FLAME                  = 98619,
    SPELL_MOLTEN_FEATHERWINGS_OF_FLAME_TRIGGER          = 98624,
    // Majordomo Staghelm
    SPELL_MAJORDOMO_COSMETIC_NPC_DEATH_EFFECT           = 100564,
    SPELL_MAJORDOMO_SMOULDERING_ROOTS                   = 100559,
    SPELL_MAJORDOMO_SACRIFICE_TO_THE_FLAME              = 100557,
    SPELL_MAJORDOMO_COSMETIC_EARTHQUAKE                 = 100582,
    SPELL_MAJORDOMO_FANDRAL_TRANSFORM                   = 100565,
    // Herald
    SPELL_HERALD_RITUAL_OF_THE_FLAME                    = 99199,
    SPELL_HERALD_CATACLYSM_1                            = 100761,
    SPELL_HERALD_CATACLYSM_2                            = 102111,
    SPELL_HERALD_MOLTEN_METEOR                          = 99215,
    SPELL_HERALD_EXPLOSIVE_SUICIDE                      = 91738,
    // Molten Meteor
    SPELL_METEOR_METEORIC_IMPACT                        = 99558,
    SPELL_METEOR_MOLTEN_METEOR                          = 100055,
    SPELL_METEOR_METEOR_CRACK                           = 99266,
    SPELL_METEOR_MOLTEN_BOULDER                         = 99265,
};

enum eCreatures
{
    NPC_GENERIC_FIRELANDS_RAID_BUNNY                    = 53154,
    NPC_ALYSRSAZOR_TIMING_BUNNY                         = 53723,
    NPC_BLAZING_TALON_INITIATE_1                        = 53369,
    NPC_BLAZING_TALON_INITIATE_2                        = 53896,
    NPC_BLAZING_TALON_CLAWSHAPER                        = 53734,
    NPC_BLAZING_POWER                                   = 53554,
    NPC_INCINDIARY_CLOUD                                = 53541,
    NPC_MOLTEN_EGG_1                                    = 53899,
    NPC_MOLTEN_EGG_2                                    = 53681,
    NPC_LAVA_SPEW_TARGET                                = 53521,
    NPC_MOLTEN_FEATHER                                  = 53089,
    NPC_GENERAL_PURPOSE_BUNNY_JMF                       = 45979,
    NPC_VOLCANO_FIRE_BUNNY                              = 53158,
    NPC_FIERY_VORTEX                                    = 53693,
    NPC_FIERY_TORNADO                                   = 53698,
    NPC_BLAZING_BROODMOTHER_1                           = 53900,
    NPC_BLAZING_BROODMOTHER_2                           = 53680,
    NPC_VORACIOUS_HATCHLING_1                           = 53898,
    NPC_VORACIOUS_HATCHLING_2                           = 53509,
    NPC_CAPTIVE_DRUID_OF_THE_TALON                      = 54019,
    NPC_MAJORDOMO_STAGHELM                              = 54015,
    NPC_GENERAL_PURPOSE_BUNNY                           = 47242,
    NPC_PLUMP_LAVA_WORM                                 = 53520,
    NPC_HERALD_OF_THE_BURNING_END                       = 53375,
};

enum eTexts
{
    // Alysrazor
    ALYSRAZOR_YELL_AGGRO                                = 1,
    ALYSRAZOR_YELL_PHASE1_FLY_AROUND                    = 2,
    ALYSRAZOR_EMOTE_PHASE2_FLY_AROUND                   = 3,
    ALYSRAZOR_EMOTE_BURNS_OUT                           = 4,
    ALYSRAZOR_YELL_BURNS_OUT                            = 5,
    ALYSRAZOR_EMOTE_RE_IGNITES                          = 6,
    ALYSRAZOR_YELL_RE_IGNITES                           = 7,
    ALYSRAZOR_EMOTE_FULL_POWER                          = 8,
    ALYSRAZOR_EMOTE_CANT_FULL_POWER                     = 9,
    ALYSRAZOR_YELL_KILL_PLAYER                          = 10,
    ALYSRAZOR_YELL_DIED                                 = 11,
    ALYSRAZOR_EMOTE_KILL_CHEATER                        = 12,
    // Blazing Talon Clawshaper
    CLAWSHAPER_YELL_START                               = 1,
    // Plump Lava Worm
    PLUMP_LAVA_WORM_EMOTE                               = 1,
};

enum eMisc
{
    ACTION_ALYSRAZOR_START_EVENT                        = 0,
    ACTION_ALYSRAZOR_VOLCANO_ERUPTION                   = 1,
    ACTION_ALYSRAZOR_INITIATE_FLY                       = 2,
    ACTION_ALYSRAZOR_HATCHLING_EAT_WORM                 = 3,
    ACTION_ALYSRAZOR_DRUID_FLY_AWAY                     = 4,
    ACTION_ALYSRAZOR_INITIATE_FIEROBLAST                = 5,
    ACTION_ALYSRAZOR_HATCHLING_DIED                     = 6,
    ACTION_ALYSRAZOR_DRUID_BLAZING_SHIELD               = 7,

    TYPE_ALYSRAZOR_VOLCANO_ERUPTION                     = 1,
    TYPE_ALYSRAZOR_BROODMOTHER_ID                       = 2,
    TYPE_ALYSRAZOR_TORNADO_ID                           = 3,
    TYPE_ALYSRAZOR_CLAWSHAPER_ID                        = 4,
    TYPE_ALYSRAZOR_PHASE                                = 5,
    TYPE_ALYSRAZOR_HERALD_ID                            = 6,
    TYPE_ALYSRAZOR_WORM_ID                              = 7,
    TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA                 = 8,

    DATA_ALYSRAZOR_BARREL_ROLL_CRITERIA_FAIL            = 0,
    DATA_ALYSRAZOR_BARREL_ROLL_CRITERIA_MEET            = 1,

    ALYSRAZOR_HERALD_ID_1                               = 1,
    ALYSRAZOR_HERALD_ID_2                               = 2,

    ALYSRAZOR_PHASE_AIR                                 = 1,
    ALYSRAZOR_PHASE_GROUND                              = 2,

    CREATURE_INVIS_MODEL                                = 11686,

    ANIM_KIT_BROODMOTHER_DROP_EGG                       = 1442,

    CRITERIA_INDEX_BRUSHFIRE                               = 0,
    CRITERIA_INDEX_LAVA_SPEW                               = 1,
    CRITERIA_INDEX_INCENDIARY_CLOUD                        = 2,
    CRITERIA_INDEX_FIERY_TORNADO                           = 3,
};

const Position VolcanoBunnySP[20]=
{
    { 20.13194f, -318.5746f, 50.96414f, 2.495821f  },
    { -107.2587f, -279.651f, 55.96024f, 6.265732f  },
    { 47.34549f, -240.9774f, 78.19806f, 3.333579f  },
    { -30.88368f, -386.6806f, 77.17059f, 1.53589f  },
    { 0.6822917f, -192.276f, 88.71888f, 4.24115f   },
    { -44.21354f, -204.3715f, 65.878f, 5.113815f   },
    { -65.69965f, -351.7604f, 62.26969f, 1.27409f  },
    { 24.99306f, -308.3385f, 51.08988f, 2.70526f   },
    { 14.15625f, -328.3611f, 51.06239f, 2.443461f  },
    { -107.6354f, -288.8038f, 56.10593f, 0.122173f },
    { -108.6424f, -269.7951f, 56.22831f, 5.51524f  },
    { 50.82118f, -269.6667f, 72.21393f, 2.897247f  },
    { 39.50347f, -211.217f, 77.87461f, 3.787364f   },
    { -11.61979f, -375.441f, 63.41417f, 1.727876f  },
    { -53.36458f, -372.2899f, 78.90104f, 1.291544f },
    { -24.35417f, -191.9288f, 77.80108f, 4.485496f },
    { 28.13194f, -298.8594f, 51.84296f, 2.775074f  },
    { 6.623264f, -335.3507f, 51.5699f, 2.181662f   },
    { -108.2934f, -298.6528f, 56.13418f, 0.3316126f},
    { -104.8038f, -263.1892f, 63.94822f, 5.550147f },
};

const Position VolcanoEruptionSP = {108.041f, -408.3056f, 21.55273f, 0.0f};

const Position BroodmotherSP[2]=
{
    {-38.349f, -355.38f, 147.969f, 1.46608f},
    {9.52778f, -228.783f, 148.04f, 3.7001f },
};

const Position BroodmotherFlySP[2]=
{
    {-30.95768f, -285.0569f, 77.25846f, 0.0f},
    {-50.43828f, -266.2539f, 77.32887f, 0.0f},
};

const Position InitiateSP[8]=
{
    {-106.536f, -292.63f, 96.6301f, 0.261799f},
    {-60.599f, -345.507f, 96.6262f, 1.29154f},
    {-66.0434f, -214.964f, 97.6712f, 5.07891f},
    {-87.184f, -321.658f, 96.684f, 0.750492f},
    {3.158f, -267.835f, 96.7215f, 3.26377f},
    {-17.2778f, -342.273f, 96.7023f, 1.90241f},
    {-22.026f, -209.717f, 96.7053f, 4.41568f},
    {15.1667f, -236.271f, 95.2826f, 3.75246f},
};

const Position InitiateFP[8]=
{
    {-87.21794f, -287.4538f, 61.98905f, 0.0f},
    {-55.08621f, -326.2817f, 61.98514f, 0.0f},
    {-58.87605f, -233.6352f, 63.03018f, 0.0f},
    {-72.55695f, -308.018f,  62.04293f, 0.0f},
    {3.307064f, -270.2725f, 62.08048f,  0.0f},
    {-23.78914f, -323.3622f, 62.06128f, 0.0f},
    {-27.87348f, -228.8431f, 62.06429f, 0.0f},
    {-1.216372f, -247.7424f, 60.64155f, 0.0f},
};

const float BossFlySP[][3]=
{
    { 90.07118f, -390.4445f, 121.3248f },
    { 5.97222f,  -310.5f,    79.5106f  }
};

const float MoltenGroundSP[3] = {-41.6476f, -275.177f, 48.0395f};

const Position TimingBunnySP = {-42.0312f, -275.745f, 54.4607f, 0.0f};

const Position VortexSP = {-41.8576f, -275.274f, 54.1136f, 0.0f};

const Position ClawshaperPos[2][3]=
{
    {{2.081597f, -236.901f, 100.2516f, 0.0f},{-14.09874f, -248.6568f, 65.61057f, 0.0f},{-37.43897f, -261.0589f, 85.81408f, 0.0f}},
    {{-51.71354f, -333.8142f, 98.13007f, 0.0f},{-49.97043f, -313.8904f, 63.48905f, 0.0f},{-41.26424f, -329.8461f, 85.09021f, 0.0f}},
};

const Position MoltenFeatherSP = {-11.3316f, -299.3941f, 52.85963f, 5.585053f};

const Position MajordomoFP = {98.9362f, -280.589f, 162.535f, 0.0f};

const Position HeraldSP = {-41.57118f, -275.8698f, 54.44014f, 2.583087f};

const Position vehicleSeatExtraPos[5]=
{
    {6.0458f, -12.f,   12.1206f, 0.f},
    {6.0458f,   0.f,   12.1206f, 0.f},
    {6.0458f,  12.f,   12.1206f, 0.f},
    {6.0458f, -10.f, 0.1205997f, 0.f},
    {6.0458f,  10.f, 0.1205997f, 0.f},
};

const Position WallHitP[21]=
{
    {13.9890f, -268.359f, 52.486f, 0.f},
    {12.2410f, -249.053f, 55.861f, 0.f},
    {14.2200f, -233.815f, 56.247f, 0.f},
    {7.35700f, -226.137f, 58.099f, 0.f},
    {-17.362f, -214.600f, 58.120f, 0.f},
    {-8.8540f, -221.370f, 57.108f, 0.f},
    {-28.516f, -216.592f, 57.159f, 0.f},
    {-39.725f, -218.740f, 56.311f, 0.f},
    {-52.676f, -218.930f, 56.184f, 0.f},
    {-68.035f, -226.636f, 55.724f, 0.f},
    {-82.236f, -237.017f, 57.330f, 0.f},
    {-91.914f, -249.767f, 56.313f, 0.f},
    {-95.927f, -261.562f, 55.543f, 0.f},
    {-92.884f, -310.076f, 57.329f, 0.f},
    {-86.964f, -322.024f, 58.032f, 0.f},
    {-74.246f, -326.926f, 57.203f, 0.f},
    {-54.188f, -341.768f, 54.651f, 0.f},
    {-66.450f, -334.624f, 55.964f, 0.f},
    {-41.986f, -341.650f, 54.107f, 0.f},
    {-31.585f, -339.815f, 52.555f, 0.f},
    {-21.368f, -332.775f, 52.146f, 0.f},
};

struct MajordomoEventCreature
{
    uint32 entry;
    Position pos;
};

const MajordomoEventCreature MajordomoEvent[9]=
{
    {NPC_MAJORDOMO_STAGHELM, {31.4776f, -335.127f, 51.723f, 2.465152f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {29.4236f, -345.201f, 52.4132f, 1.72788f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {18.4201f, -350.056f, 52.2795f, 1.13446f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {50.151f, -325.12f, 53.1455f, 3.35103f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {22.125f, -340.493f, 51.7278f, 1.09956f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {40.4931f, -340.543f, 52.382f, 2.3911f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {41.2135f, -319.108f, 52.0421f, 3.57792f}},
    {NPC_CAPTIVE_DRUID_OF_THE_TALON, {37.9879f, -329.587f, 52.0573f, 3.22886f}},
    {NPC_GENERAL_PURPOSE_BUNNY, {-11.5486f, -299.019f, 52.8379f, 5.5676f}},
};

#define MAX_GROUND_Z         60.0f

class boss_alysrazor : public CreatureScript
{
    public:
        boss_alysrazor() : CreatureScript("boss_alysrazor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new boss_alysrazorAI (creature);
        }

    public:
        struct boss_alysrazorAI : public BossAI
        {
            boss_alysrazorAI(Creature* creature)
                : BossAI(creature, DATA_ALYSRAZOR)
                , druids(creature)
            { }

        typedef std::list<GameObjectModel*> Meteors;

        void GetMeteors(Meteors & meteors)
        {
            for (GuidList::const_iterator itr = alysrazorMeteorGUID.begin(); itr != alysrazorMeteorGUID.end(); ++itr)
                if (GameObject* meteor = ObjectAccessor::GetGameObject(*me, *itr))
                    meteors.push_back(meteor->m_model);
        }

        private:
            bool wormIndexes[8];
            SummonList druids;
            uint8 barrelRollCriteria[4];
            std::map<ObjectGuid, uint8> exploiters;
            GuidList alysrazorMeteorGUID;
            ObjectGuid volcanoGUID;
            ObjectGuid volcanoBunnyGUID[20];
            ObjectGuid bunnyGUID[5];
            ObjectGuid timingBunnyGUID;
            uint8 moltingCount;
            uint8 donwCount;
            uint8 wormCount;
            uint8 hatchlingCount;
            uint8 phaseId;
            bool canCallWorms;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_POWER_BURN, true);

                if (!me->IsAlive())
                    return;

                if (Creature* volcano = me->SummonCreature(NPC_GENERIC_FIRELANDS_RAID_BUNNY, VolcanoEruptionSP))
                {
                    volcano->setActive(true);
                    volcanoGUID = volcano->GetGUID();
                }

                if (Creature* bunny = me->SummonCreature(NPC_ALYSRSAZOR_TIMING_BUNNY, TimingBunnySP))
                {
                    bunny->setActive(true);
                    timingBunnyGUID = bunny->GetGUID();
                }

                for (int i = 0; i < 9; ++i)
                    instance->instance->SummonCreature(MajordomoEvent[i].entry, MajordomoEvent[i].pos);

                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                druids.DespawnAll();
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->CastSpell(me, SPELL_ALYSRAZOR_FIRE_HAWK_SMOKE_COSMETIC, false);
                me->CastSpell(me, SPELL_ALYSRAZOR_ZERO_POWER_ZERO_REGEN, false);
                me->CastSpell(me, SPELL_ALYSRAZOR_ANIM_REPLACEMENT_SET, false);
                me->CastSpell(me, SPELL_ALYSRAZOR_ENERGY_FULL, false);
                me->SetReactState(REACT_PASSIVE);
                memset(&barrelRollCriteria, DATA_ALYSRAZOR_BARREL_ROLL_CRITERIA_MEET, sizeof(barrelRollCriteria));
                memset(&volcanoBunnyGUID, 0, sizeof(volcanoBunnyGUID));
                memset(&bunnyGUID, 0, sizeof(bunnyGUID));
                RemoveEncounterAurasFromPlayers();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                DestroyMeteors();
                moltingCount = 0;
                donwCount = 0;
                wormCount = 0;
                hatchlingCount = 0;
                phaseId = ALYSRAZOR_PHASE_AIR;
                canCallWorms = true;
                memset(&wormIndexes, false, sizeof(wormIndexes));
            }

            void RemoveEncounterAurasFromPlayers()
            {
                uint32 const aurasToRemove[]=
                {
                    SPELL_ALYSRAZOR_MOLTEN_FEATHER_BAR,
                    SPELL_HATCHLING_IMPRINTED_1,
                    SPELL_HATCHLING_IMPRINTED_2,
                };

                instance->DoRemoveAurasDueToSpellOnPlayers(std::begin(aurasToRemove), std::end(aurasToRemove));
            }

            void EnterEvadeMode()
            {
                me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_MOLTEN_FEATHER_AURA_MULTI_CANCEL, false);
                BossAI::EnterEvadeMode();
            }

            void JustReachedHome()
            {
                float x, y, z, o;
                MoltenFeatherSP.GetPosition(x, y, z, o);
                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                me->SummonCreature(NPC_MOLTEN_FEATHER, x, y, z, o);
            }

            void DestroyMeteors()
            {
                for (GuidList::const_iterator itr = alysrazorMeteorGUID.begin(); itr != alysrazorMeteorGUID.end(); ++itr)
                    if (GameObject* meteor = ObjectAccessor::GetGameObject(*me, *itr))
                        meteor->RemoveFromWorld();

                alysrazorMeteorGUID.clear();
            }

            void CastBunnySpell(ObjectGuid casterGUID, Unit* target, int32 basePoint)
            {
                Unit* caster = ObjectAccessor::GetUnit(*me, casterGUID);

                if (!(caster && target))
                    return;

                caster->CastCustomSpell(target, SPELL_VOLCANO_ERUPTION, &basePoint, NULL, NULL, false, NULL, NULL, me->GetGUID());

                for (int i = 0; i < 2; ++i)
                    caster->CastSpell(target, SPELL_VOLCANO_ERUPTION, false, NULL, NULL, me->GetGUID());
            }

            void SetGUID(ObjectGuid guid, int32 id)
            {
                switch (id)
                {
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 0:
                        {
                            for (int i = 7; i <= 8; ++i)
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[i]))
                                    CastBunnySpell(guid, bunny, TYPE_ALYSRAZOR_VOLCANO_ERUPTION + i);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 1:
                        {
                            for (int i = 9; i <= 10; ++i)
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[i]))
                                    CastBunnySpell(guid, bunny, TYPE_ALYSRAZOR_VOLCANO_ERUPTION + i);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 2:
                        {
                            for (int i = 11; i <= 12; ++i)
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[i]))
                                    CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 3:
                        {
                            for (int i = 13; i <= 14; ++i)
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[i]))
                                    CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 4:
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 5:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[15]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 6:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[14]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 7:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[16]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 8:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[17]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 9:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[18]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_VOLCANO_ERUPTION + 10:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[19]))
                                CastBunnySpell(guid, bunny, 0);
                        }
                        break;
                    case TYPE_ALYSRAZOR_METEOR_CASTER_1:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[0]))
                                if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                                    bunny->CastSpell(target, 99553, false, NULL, NULL, me->GetGUID());
                        }
                        break;
                    case TYPE_ALYSRAZOR_METEOR_CASTER_2:
                        {
                            if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[0]))
                                if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                                    bunny->CastSpell(target, 102109, false, NULL, NULL, me->GetGUID());
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_ALYSRAZOR_WORM_ID:
                        {
                            wormIndexes[data] = false;
                            --wormCount;

                            if (!wormCount && hatchlingCount && canCallWorms)
                            {
                                canCallWorms = false;
                                events.ScheduleEvent(EVENT_ALYSRAZOR_SUMMON_LAVA_WORM, urand(10000, 20000));
                            }
                        }
                        break;
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_BRUSHFIRE:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_LAVA_SPEW:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_INCENDIARY_CLOUD:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_FIERY_TORNADO:
                        {
                            uint8 criteriaId = type - TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA;
                            barrelRollCriteria[criteriaId] = data;
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const
            {
                switch (type)
                {
                    case TYPE_ALYSRAZOR_PHASE:
                        return phaseId;
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_BRUSHFIRE:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_LAVA_SPEW:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_INCENDIARY_CLOUD:
                    case TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + CRITERIA_INDEX_FIERY_TORNADO:
                        {
                            uint8 criteriaId = type - TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA;
                            return barrelRollCriteria[criteriaId];
                        }
                }

                return 0;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ALYSRAZOR_START_EVENT:
                        me->SetInCombatWithZone();
                        break;
                    case ACTION_ALYSRAZOR_HATCHLING_DIED:
                        {
                            --hatchlingCount;

                            if (!hatchlingCount)
                                events.CancelEvent(EVENT_ALYSRAZOR_SUMMON_LAVA_WORM);
                        }
                        break;
                }
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == 208966)
                    alysrazorMeteorGUID.push_back(go->GetGUID());
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_BLAZING_TALON_INITIATE_1:
                    case NPC_BLAZING_TALON_INITIATE_2:
                    case NPC_BLAZING_TALON_CLAWSHAPER:
                        druids.Despawn(summoned);
                        return;
                    case NPC_GENERIC_FIRELANDS_RAID_BUNNY:
                    case NPC_ALYSRSAZOR_TIMING_BUNNY:
                    case NPC_BLAZING_POWER:
                    case NPC_INCINDIARY_CLOUD:
                        return;
                    default:
                        summons.Despawn(summoned);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_BLAZING_TALON_INITIATE_1:
                    case NPC_BLAZING_TALON_INITIATE_2:
                    case NPC_BLAZING_TALON_CLAWSHAPER:
                        {
                            if (me->IsInCombat())
                                summoned->SetInCombatWithZone();

                            druids.Summon(summoned);
                        }
                        return;
                    case NPC_GENERIC_FIRELANDS_RAID_BUNNY:
                    case NPC_ALYSRSAZOR_TIMING_BUNNY:
                    case NPC_BLAZING_POWER:
                    case NPC_INCINDIARY_CLOUD:
                        return;
                    case NPC_MOLTEN_EGG_1:
                    case NPC_MOLTEN_EGG_2:
                    case NPC_LAVA_SPEW_TARGET:
                    case NPC_MOLTEN_FEATHER:
                    case NPC_GENERAL_PURPOSE_BUNNY_JMF:
                        summons.Summon(summoned);
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                if (passenger->GetEntry() == NPC_GENERAL_PURPOSE_BUNNY_JMF)
                {
                    switch (seatId)
                    {
                        case 0:
                        case 1:
                        case 2:
                        case 3:
                        case 4:
                            passenger->m_movementInfo.transport.pos.Relocate(vehicleSeatExtraPos[seatId]);
                            enterPos.Relocate(vehicleSeatExtraPos[seatId]);
                            break;
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_PLAYERS_AREA, 1000);
                events.ScheduleEvent(EVENT_ALYSRAZOR_FLY_FROM_ROOST, 1500);

                for (int i = 0; i < 5; ++i)
                {
                    if (Creature* bunny = me->SummonCreature(NPC_GENERAL_PURPOSE_BUNNY_JMF, *me))
                    {
                        bunny->EnterVehicle(me);
                        bunnyGUID[i] = bunny->GetGUID();
                    }
                }

                for (int i = 0; i < 20; ++i)
                    if (Creature* bunny = me->SummonCreature(NPC_VOLCANO_FIRE_BUNNY, VolcanoBunnySP[i]))
                        volcanoBunnyGUID[i] = bunny->GetGUID();

                for (int i = 0; i < 7; ++i)
                    if (Unit* bunny = ObjectAccessor::GetUnit(*me, volcanoBunnyGUID[i]))
                        CastBunnySpell(volcanoGUID, bunny, TYPE_ALYSRAZOR_VOLCANO_ERUPTION + i);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(ALYSRAZOR_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                RemoveEncounterAurasFromPlayers();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_MOLTEN_FEATHER_AURA_MULTI_CANCEL, false);
                me->CastSpell(me, SPELL_ALYSRAZOR_BURNOUT_1, false);
                Talk(ALYSRAZOR_YELL_DIED);
                DestroyMeteors();

                druids.SetDespawnLock(true);

                for (SummonList::iterator itr = druids.begin(); itr != druids.end(); )
                {
                    if (Creature* druid = ObjectAccessor::GetCreature(*me, *itr))
                    {
                        if (druid->IsAlive() && druid->IsAIEnabled())
                            druid->AI()->DoAction(ACTION_ALYSRAZOR_DRUID_FLY_AWAY);
                    }

                    itr = druids.erase(itr);
                }

                druids.SetDespawnLock(false);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ALYSRAZOR_FLY_FROM_ROOST:
                            {
                                me->SetCanFly(true);
                                me->SetDisableGravity(true);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(BossFlySP[0][0], BossFlySP[0][1], BossFlySP[0][2], false);
                                init.SetAnimation(Movement::ToFly);
                                init.SetWalk(true);
                                init.SetSmooth();
                                init.SetFly();
                                init.SetVelocity(42.0f);
                                init.Launch();
                                events.ScheduleEvent(EVENT_ALYSRAZOR_FLY_FROM_VOLCANO, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_FLY_FROM_VOLCANO:
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                            me->RemoveAura(SPELL_ALYSRAZOR_ANIM_REPLACEMENT_SET);
                            me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_REMOVE_SMOULDERING_ROOTS, false);
                            me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_MOLTEN_FEATHER_AURA_MULTI_CANCEL, false);
                            me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_MOLTEN_FEATHER_BAR, false);
                            me->CastSpell(me, SPELL_ALYSRAZOR_FIRESTORM, false);
                            me->GetMotionMaster()->MovePoint(0, BossFlySP[1][0], BossFlySP[1][1], BossFlySP[1][2]);
                            Talk(ALYSRAZOR_YELL_AGGRO);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_INITIAL_FIGHT, me->GetSplineDuration());
                            break;
                        case EVENT_ALYSRAZOR_INITIAL_FIGHT:
                            events.ScheduleEvent(EVENT_ALYSRAZOR_CALL_BROODMOTHER, 5000);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_FACING, 1000);
                            break;
                        case EVENT_ALYSRAZOR_MOVE_MOLTING_FACING:
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, timingBunnyGUID))
                                    me->SetFacingTo(me->GetAngle(bunny));

                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_FALL, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_MOLTING_FALL:
                            {
                                float x, y, z;
                                me->GetPosition(x, y);
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, z + 15.0f, false);
                                init.SetFall();
                                init.SetWalk(true);
                                init.SetVelocity(2.5f);
                                init.Launch();
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_MOVING, me->GetSplineDuration() + 500);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_MOLTING_MOVING:
                            {
                                float x, y, z, angle;
                                angle = me->GetAngle(MoltenGroundSP[0], MoltenGroundSP[1]);
                                x = MoltenGroundSP[0] + 50.0f * std::cos(angle);
                                y = MoltenGroundSP[1] + 50.0f * std::sin(angle);
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                                me->GetMotionMaster()->MovePoint(0, x, y, z + 15.0f);
                                me->CastSpell(me, SPELL_ALYSRAZOR_BLAZING_CLAW, false);
                                me->CastSpell(me, SPELL_ALYSRAZOR_MOLTING_1, false);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_TO_SKY, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_MOLTING_TO_SKY:
                            {
                                float x, y, z;
                                me->GetPosition(x, y, z);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(x, y, 131.5f, false);
                                init.SetAnimation(Movement::ToFly);
                                init.SetWalk(true);
                                init.SetSmooth();
                                init.SetFly();
                                init.SetVelocity(25.0f);
                                init.Launch();
                                me->RemoveAura(SPELL_ALYSRAZOR_BLAZING_CLAW);
                                events.CancelEvent(EVENT_ALYSRAZOR_BLAZING_POWER);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_CALL_INITIATE, 5000);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FLY_AROUND, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FLY_AROUND:
                            {
                                ++moltingCount;

                                if (moltingCount < 3)
                                {
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_BLAZING_POWER, urand(1000, 2000));
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD, urand(1000, 3000));

                                    if (IsHeroic())
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_1, 40000);
                                    else
                                    {
                                        Talk(ALYSRAZOR_YELL_PHASE1_FLY_AROUND);
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_TO_DOWN, 45000);
                                    }
                                }
                                else
                                {
                                    moltingCount = 0;

                                    if (IsHeroic())
                                    {
                                        events.CancelEvent(EVENT_ALYSRAZOR_BLAZING_POWER);
                                        events.CancelEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD);
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_TO_START, 3000);
                                        return;
                                    }
                                    else
                                    {
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_BLAZING_POWER, urand(1000, 2000));
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD, urand(1000, 3000));
                                        events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_TO_START, urand(20000, 30000));
                                    }
                                }

                                float x, y, z = me->GetPositionZ();
                                float angle = M_PI + me->GetAngle(MoltenGroundSP[0], MoltenGroundSP[1]);
                                float dist = me->GetExactDist2d(MoltenGroundSP[0], MoltenGroundSP[1]);
                                Movement::MoveSplineInit init(me);
                                // TODO: need implement Enter_Cycle flag
                                for (int j = 0; j < 8; ++j)
                                {
                                    x = MoltenGroundSP[0] + dist * std::cos(angle);
                                    y = MoltenGroundSP[1] + dist * std::sin(angle);
                                    G3D::Vector3 vertice(x, y, z);
                                    init.Path().push_back(vertice);
                                    angle -= M_PI / 4;

                                    if (angle < -M_PI * 2)
                                        angle += M_PI * 2;
                                }

                                init.SetSmooth();
                                init.SetCyclic();
                                init.SetUncompressed();
                                init.SetVelocity(22.5f);
                                init.Launch();
                            }
                            break;
                        case EVENT_ALYSRAZOR_BLAZING_POWER:
                            {
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, bunnyGUID[3]))
                                    bunny->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_BLAZING_POWER_SUMMON, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_ALYSRAZOR_BLAZING_POWER, 4000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BLAZING_POWER:
                            {
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, bunnyGUID[3]))
                                    bunny->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_BLAZING_POWER_SUMMON, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BLAZING_POWER, urand(1000, 2000));
                            }
                            break;
                        case EVENT_ALYSRAZOR_INCINDIARY_CLOUD:
                            {
                                int id = irand(0, 2);

                                for (int i = 0; i < irand(0, 2); ++i)
                                    if (Unit* bunny = ObjectAccessor::GetUnit(*me, bunnyGUID[id + i]))
                                        bunny->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_INCINDIARY_CLOUD_SUMMON, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD, urand(3000, 6000));
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_TO_DOWN:
                            {
                                me->StopMoving();

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, timingBunnyGUID))
                                    me->SetFacingTo(me->GetAngle(bunny));

                                float x, y, z;
                                me->GetPosition(x, y, z);
                                me->GetMotionMaster()->MovePoint(0, x, y, z - frand(20, 40));
                                events.CancelEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD);
                                events.RescheduleEvent(EVENT_ALYSRAZOR_BLAZING_POWER, me->GetSplineDuration() + 3000);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_FACING, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_1:
                            {
                                float x, y, z, o;
                                HeraldSP.GetPosition(x, y, z, o);
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                                if (Creature* herlad = me->SummonCreature(53375, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 25000))
                                    if (herlad->IsAIEnabled())
                                        herlad->AI()->SetData(TYPE_ALYSRAZOR_HERALD_ID, ALYSRAZOR_HERALD_ID_1);

                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_2, 30000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_SUMMON_HERALD_2:
                            {
                                float x, y, z, o;
                                HeraldSP.GetPosition(x, y, z, o);
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                                if (Creature* herlad = me->SummonCreature(53375, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, 25000))
                                    if (herlad->IsAIEnabled())
                                        herlad->AI()->SetData(TYPE_ALYSRAZOR_HERALD_ID, ALYSRAZOR_HERALD_ID_2);

                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_FACING, 40000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_FACING:
                            {
                                me->StopMoving();

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, timingBunnyGUID))
                                {
                                    me->SetFacingTo(me->GetAngle(bunny));
                                    me->CastSpell(bunny, SPELL_ALYSRAZOR_FACING_CHANNEL, true);
                                }

                                events.CancelEvent(EVENT_ALYSRAZOR_BLAZING_POWER);
                                events.CancelEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_MOLTING, 2000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM_MOLTING:
                            me->CastSpell(me, SPELL_ALYSRAZOR_MOLTING_HEROIC, false);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM, 5000);
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_FIRESTORM:
                            me->CastSpell(me, SPELL_ALYSRAZOR_FIRESTORM_HEROIC, false);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_FLY_AROUND, 10000);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_FIRESTORM_DESTROY_METEOR, 11000);
                            events.ScheduleEvent(EVENT_ALYSRAZOR_CALL_INITIATE, urand(10000, 15000));
                            break;
                        case EVENT_ALYSRAZOR_FIRESTORM_DESTROY_METEOR:
                            DestroyMeteors();
                            summons.DespawnEntry(53784);
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_TO_START:
                            {
                                float x, y;
                                float angle = M_PI + me->GetAngle(MoltenGroundSP[0], MoltenGroundSP[1]);
                                x = MoltenGroundSP[0] + 40.0f * std::cos(angle);
                                y = MoltenGroundSP[1] + 40.0f * std::sin(angle);
                                me->GetMotionMaster()->MovePoint(0, x, y, 85.0f);
                                events.CancelEvent(EVENT_ALYSRAZOR_BLAZING_POWER);
                                events.CancelEvent(EVENT_ALYSRAZOR_INCINDIARY_CLOUD);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_FLY_AROUND, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_FLY_AROUND:
                            {
                                Talk(ALYSRAZOR_EMOTE_PHASE2_FLY_AROUND);
                                me->CastSpell(me, SPELL_ALYSRAZOR_RUN_LOOP, false);
                                float x, y, z = me->GetPositionZ();
                                float angle = M_PI + me->GetAngle(MoltenGroundSP[0], MoltenGroundSP[1]);
                                float dist = me->GetExactDist2d(MoltenGroundSP[0], MoltenGroundSP[1]);
                                Movement::MoveSplineInit init(me);
                                // TODO: need implement Enter_Cycle flag + fly from center
                                for (int j = 0; j < 16; ++j)
                                {
                                    x = MoltenGroundSP[0] + dist * std::cos(angle);
                                    y = MoltenGroundSP[1] + dist * std::sin(angle);
                                    G3D::Vector3 vertice(x, y, z);
                                    init.Path().push_back(vertice);
                                    angle -= M_PI / 8;

                                    if (angle < -M_PI * 2)
                                        angle += M_PI * 2;
                                }

                                init.SetSmooth();
                                init.SetCyclic();
                                init.SetUncompressed();
                                init.SetVelocity(30.0f);
                                init.Launch();
                                phaseId = ALYSRAZOR_PHASE_GROUND;
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BLAZING_POWER, 1000);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_HARSH_WINDS, 1000);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_VORTEX, 1000);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BURNOUT, 40000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_HARSH_WINDS:
                            {
                                if (Unit* bunny = ObjectAccessor::GetUnit(*me, bunnyGUID[3]))
                                    bunny->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_HARSH_WINDS, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_ALYSRAZOR_HARSH_WINDS, urand(2000, 4000));
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_VORTEX:
                            {
                                float x, y, z, o;
                                VortexSP.GetPosition(x, y, z, o);
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                                if (Creature* vortex = me->SummonCreature(NPC_FIERY_VORTEX, x, y, z, o))
                                    vortex->CastSpell(vortex, SPELL_ALYSRAZOR_FIERY_VORTEX, false);

                                if (IsHeroic())
                                {
                                    druids.SetDespawnLock(true);

                                    for (SummonList::iterator itr = druids.begin(); itr != druids.end(); )
                                    {
                                        if (Creature* druid = ObjectAccessor::GetCreature(*me, *itr))
                                        {
                                            if (druid->GetEntry() == NPC_BLAZING_TALON_CLAWSHAPER)
                                            {
                                                ++itr;
                                                continue;
                                            }

                                            if (druid->IsAlive() && druid->IsAIEnabled())
                                                druid->AI()->DoAction(ACTION_ALYSRAZOR_DRUID_FLY_AWAY);
                                        }

                                        itr = druids.erase(itr);
                                    }

                                    druids.SetDespawnLock(false);
                                }

                                events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_TORNADO, 6000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_SUMMON_TORNADO:
                            {
                                me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_WINGS_OF_FLAME_CANCEL_AURA, false);

                                for (int i = 0; i < 4; ++i)
                                {
                                    float x, y, z, o;
                                    VortexSP.GetPosition(x, y, z, o);
                                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                                    if (Creature* tornado = me->SummonCreature(NPC_FIERY_TORNADO, x, y, z, o))
                                        if (tornado->IsAIEnabled())
                                            tornado->AI()->SetData(TYPE_ALYSRAZOR_TORNADO_ID, i + 1);

                                    if (Creature* tornado = me->SummonCreature(NPC_FIERY_TORNADO, x, y, z, o))
                                        if (tornado->IsAIEnabled())
                                            tornado->AI()->SetData(TYPE_ALYSRAZOR_TORNADO_ID + 1, i + 1);

                                    if (Creature* tornado = me->SummonCreature(NPC_FIERY_TORNADO, x, y, z, o))
                                        if (tornado->IsAIEnabled())
                                            tornado->AI()->SetData(TYPE_ALYSRAZOR_TORNADO_ID + 2, i + 1);

                                    if (Creature* tornado = me->SummonCreature(NPC_FIERY_TORNADO, x, y, z, o))
                                        if (tornado->IsAIEnabled())
                                            tornado->AI()->SetData(TYPE_ALYSRAZOR_TORNADO_ID + 3, i + 1);
                                }

                                if (IsHeroic())
                                {
                                    for (SummonList::iterator itr = druids.begin(); itr != druids.end(); ++itr)
                                    {
                                        if (Creature* druid = ObjectAccessor::GetCreature(*me, *itr))
                                        {
                                            if (druid->GetEntry() != NPC_BLAZING_TALON_CLAWSHAPER)
                                                if (druid->IsAlive() && druid->IsAIEnabled())
                                                    druid->AI()->DoAction(ACTION_ALYSRAZOR_DRUID_BLAZING_SHIELD);
                                        }
                                    }
                                }
                            }
                            break;
                        case EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BURNOUT:
                            {
                                Talk(ALYSRAZOR_EMOTE_BURNS_OUT);
                                Talk(ALYSRAZOR_YELL_BURNS_OUT);
                                me->StopMoving();
                                me->RemoveAura(SPELL_ALYSRAZOR_RUN_LOOP);
                                me->CastSpell(me, SPELL_ALYSRAZOR_ZERO_POWER_ZERO_REGEN, false);
                                me->CastSpell(me, SPELL_ALYSRAZOR_BURNOUT_2, false);
                                me->SetDisableGravity(false);
                                me->SetCanFly(false);
                                me->SendSetPlayHoverAnim(false);
                                me->SendMovementSetSplineAnim(Movement::ToGround);
                                me->GetMotionMaster()->MoveJump(MoltenGroundSP[0], MoltenGroundSP[1], MoltenGroundSP[2], 70.0f, 7.0f);

                                for (SummonList::iterator itr = summons.begin(); itr != summons.end(); )
                                {
                                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        if (bunny->GetEntry() == NPC_FIERY_TORNADO || bunny->GetEntry() == NPC_FIERY_VORTEX)
                                        {
                                            bunny->RemoveAllAuras();
                                            bunny->DespawnOrUnsummon(3000);
                                            itr = summons.erase(itr);
                                            continue;
                                        }
                                    }

                                    ++itr;
                                }

                                events.CancelEvent(EVENT_ALYSRAZOR_MOVE_SKY_PHASE2_BLAZING_POWER);
                                events.CancelEvent(EVENT_ALYSRAZOR_HARSH_WINDS);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_BURNOUT_DESTROY_GROUND, me->GetSplineDuration() - 250);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_SPARK, me->GetSplineDuration() + 1500);
                            }
                            break;
                        case EVENT_ALYSRAZOR_BURNOUT_DESTROY_GROUND:
                            {
                                instance->SetData(TYPE_ALYSRAZOR_MOLTEN_GROUND, DONE);

                                for (SummonList::const_iterator itr = summons.begin(); itr != summons.end(); ++itr)
                                {
                                    if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                        if (minion->GetEntry() != NPC_BLAZING_POWER && minion->GetPositionZ() < MAX_GROUND_Z)
                                            minion->GetMotionMaster()->MoveFall();
                                }
                            }
                            break;
                        case EVENT_ALYSRAZOR_SPARK:
                            {
                                for (int i = 0; i < 2; ++i)
                                    if (Creature* clawshaper = me->SummonCreature(NPC_BLAZING_TALON_CLAWSHAPER, ClawshaperPos[i][0]))
                                        if (clawshaper->IsAIEnabled())
                                            clawshaper->AI()->SetData(TYPE_ALYSRAZOR_CLAWSHAPER_ID, i);

                                me->CastSpell(me, SPELL_ALYSRAZOR_SPARK, false);
                                events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_POWER_TO_50, 1000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_CHECK_POWER_TO_50:
                            {
                                if (me->GetPower(POWER_MANA) >= 50)
                                {
                                    Talk(ALYSRAZOR_EMOTE_RE_IGNITES);
                                    Talk(ALYSRAZOR_YELL_RE_IGNITES);
                                    EntryCheckPredicate pred(NPC_BLAZING_TALON_CLAWSHAPER);
                                    druids.DoAction(ACTION_ALYSRAZOR_DRUID_FLY_AWAY, pred);
                                    me->RemoveAura(SPELL_ALYSRAZOR_SPARK);
                                    me->RemoveAura(SPELL_ALYSRAZOR_BURNOUT_2);
                                    me->CastSpell(me, SPELL_ALYSRAZOR_IGNITED, false);
                                    me->SetDisableGravity(true);
                                    me->SetCanFly(true);
                                    me->SendSetPlayHoverAnim(true);
                                    me->SendMovementSetSplineAnim(Movement::ToFly);
                                    float x, y, z;
                                    me->GetPosition(x, y, z);
                                    me->GetMotionMaster()->MovePoint(0, x, y, z + 10.0f);
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_REBORN_IN_FLAME, me->GetSplineDuration());
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_POWER_TO_100, 500);
                                }
                                else
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_POWER_TO_50, 500);
                            }
                            break;
                        case EVENT_ALYSRAZOR_CHECK_POWER_TO_100:
                            {
                                if (me->GetPower(POWER_MANA) >= 100)
                                {
                                    ++donwCount;

                                    if (donwCount == 1)
                                        me->CastSpell(me, SPELL_ALYSRAZOR_BERZERK_AURA, false);

                                    if (donwCount == 2)
                                        me->CastSpell(me, SPELL_ALYSRAZOR_BERZERK_AURA_2, false);

                                    if (donwCount == 3)
                                    {
                                        Talk(ALYSRAZOR_EMOTE_CANT_FULL_POWER);
                                        return;
                                    }

                                    Talk(ALYSRAZOR_EMOTE_FULL_POWER);
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    phaseId = ALYSRAZOR_PHASE_AIR;
                                    float x, y, z, angle;
                                    angle = M_PI - me->GetAngle(MoltenGroundSP[0], MoltenGroundSP[1]);
                                    x = MoltenGroundSP[0] + 50.0f * std::cos(angle);
                                    y = MoltenGroundSP[1] + 50.0f * std::sin(angle);
                                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                                    me->GetMotionMaster()->MovePoint(0, x, y, z + 15.0f);
                                    me->RemoveAura(SPELL_ALYSRAZOR_IGNITED);
                                    me->CastSpell((Unit*)NULL, SPELL_ALYSRAZOR_MOLTEN_FEATHER_AURA_MULTI_CANCEL, false);
                                    me->CastSpell(me, SPELL_ALYSRAZOR_MOLTING_2, false);
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_CALL_BROODMOTHER, urand(5000, 10000));
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_MOVE_MOLTING_TO_SKY, me->GetSplineDuration());
                                }
                                else
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_POWER_TO_100, 500);
                            }
                            break;
                        case EVENT_ALYSRAZOR_REBORN_IN_FLAME:
                            me->CastSpell(me, SPELL_ALYSRAZOR_BLAZING_CLAW, false);
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_ALYSRAZOR_CALL_BROODMOTHER:
                        case EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_1:
                        case EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_2:
                            {
                                static const uint32 BroodmotherEntry[2]=
                                {
                                    NPC_BLAZING_BROODMOTHER_1,
                                    NPC_BLAZING_BROODMOTHER_2,
                                };

                                static const uint32 EggEntry[2]=
                                {
                                    NPC_MOLTEN_EGG_1,
                                    NPC_MOLTEN_EGG_2,
                                };

                                for (int i = 0; i < 2; ++i)
                                {
                                    if (Creature* broodmother = me->SummonCreature(BroodmotherEntry[i], BroodmotherSP[i]))
                                    {
                                        if (Creature* egg = me->SummonCreature(EggEntry[i], *broodmother))
                                        {
                                            egg->SetVisible(false);
                                            egg->EnterVehicle(broodmother);
                                            egg->SetVisible(true);
                                        }

                                        if (broodmother->IsAIEnabled())
                                            broodmother->AI()->SetData(TYPE_ALYSRAZOR_BROODMOTHER_ID, i);
                                    }
                                }

                                canCallWorms = true;
                                hatchlingCount += 2;

                                if (IsHeroic())
                                {
                                    uint32 nextEvent = 0;

                                    switch (eventId)
                                    {
                                        case EVENT_ALYSRAZOR_CALL_BROODMOTHER:
                                            nextEvent = EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_1;
                                            break;
                                        case EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_1:
                                            nextEvent = EVENT_ALYSRAZOR_CALL_BROODMOTHER_H_2;
                                            break;
                                    }

                                    events.ScheduleEvent(EVENT_ALYSRAZOR_SUMMON_LAVA_WORM, 15000);

                                    if (nextEvent)
                                        events.ScheduleEvent(nextEvent, 85000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_ALYSRAZOR_SUMMON_LAVA_WORM, 30000);
                            }
                            break;
                        case EVENT_ALYSRAZOR_SUMMON_LAVA_WORM:
                            {
                                static const Position PlumpLavaWormSP[8]=
                                {
                                    {   -71.7144f, -272.503f, 54.7056f, 2.97f      },
                                    {   -60.1406f, -251.654f, 53.8803f, 4.71239f   },
                                    {   -17.7621f, -255.837f, 53.6293f, 4.34587f   },
                                    {   -45.6545f, -306.559f, 54.0813f, 4.06662f   },
                                    {   -36.8941f, -246.403f, 54.0004f, 0.837758f  },
                                    {   -63.1371f, -292.809f, 53.5244f, 0.663225f  },
                                    {   -23.0694f, -302.121f, 51.791f, 0.15708f    },
                                    {   -11.6389f, -278.009f, 52.3292f, 3.05433f   },
                                };

                                uint8 indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
                                std::random_shuffle(indexes, indexes + 8);
                                uint8 i = 0;
                                uint8 maxCount = hatchlingCount * 2;

                                if (maxCount < 4)
                                    maxCount = 4;

                                while (wormCount < maxCount && i < 8)
                                {
                                    if (!wormIndexes[indexes[i]])
                                    {
                                        ++wormCount;
                                        wormIndexes[indexes[i]] = true;
                                        float x, y, z, o;
                                        PlumpLavaWormSP[indexes[i]].GetPosition(x, y, z, o);
                                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                                        if (Creature* worm = me->SummonCreature(NPC_PLUMP_LAVA_WORM, x, y, z, o))
                                        {
                                            if (worm->IsAIEnabled())
                                            {
                                                if (i == 0)
                                                    worm->AI()->Talk(PLUMP_LAVA_WORM_EMOTE);

                                                worm->AI()->SetData(TYPE_ALYSRAZOR_WORM_ID, indexes[i]);
                                            }
                                        }
                                    }

                                    ++i;
                                }
                            }
                            break;
                        case EVENT_ALYSRAZOR_CALL_INITIATE:
                            {
                                uint8 firstId = urand(0, 3);
                                uint8 secondId = urand(4, 7);

                                if (Creature* initiate = me->SummonCreature(NPC_BLAZING_TALON_INITIATE_1, InitiateSP[firstId]))
                                {
                                    initiate->GetMotionMaster()->MovePoint(0, InitiateFP[firstId]);

                                    if (initiate->IsAIEnabled())
                                        initiate->GetAI()->DoAction(ACTION_ALYSRAZOR_INITIATE_FLY);
                                }

                                if (Creature* initiate = me->SummonCreature(NPC_BLAZING_TALON_INITIATE_2, InitiateSP[secondId]))
                                {
                                    initiate->GetMotionMaster()->MovePoint(0, InitiateFP[secondId]);

                                    if (initiate->IsAIEnabled())
                                        initiate->GetAI()->DoAction(ACTION_ALYSRAZOR_INITIATE_FLY);
                                }
                            }
                            break;
                        case EVENT_ALYSRAZOR_CHECK_PLAYERS_AREA:
                            {
                                typedef std::map<ObjectGuid, uint8> ExploitersContainer;
                                Map* map = me->GetMap();
                                ASSERT(map);

                                for (ExploitersContainer::iterator itr = exploiters.begin(); itr != exploiters.end();)
                                {
                                    if (Unit* target = ObjectAccessor::GetUnit(*me, itr->first))
                                    {
                                        if (target->IsFalling() || target->GetPower(POWER_ALTERNATE_POWER) >= 3)
                                        {
                                            ++itr;
                                            continue;
                                        }

                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), MAX_GROUND_Z);
                                        float dist = target->GetExactDist2dSq(MoltenGroundSP[0], MoltenGroundSP[1]);

                                        if ((target->GetPositionZ() - groundZ >= 2.5f || dist > 5000.f) &&
                                            !(target->GetPower(POWER_ALTERNATE_POWER) >= 3) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                        {
                                            if (itr->second > 0)
                                            {
                                                --itr->second;
                                                ++itr;
                                                continue;
                                            }

                                            Talk(ALYSRAZOR_EMOTE_KILL_CHEATER, target->GetGUID(), true);
                                            target->CastSpell(target, SPELL_ALYSRAZOR_CHEATER_BURNING, false);

                                            if (Aura* aura = target->GetAura(SPELL_ALYSRAZOR_CHEATER_BURNING))
                                                aura->SetDuration(5000);
                                        }
                                    }

                                    itr = exploiters.erase(itr);
                                }

                                auto const & players = me->GetMap()->GetPlayers();
                                bool playerOnGround = false;
                                bool diedPlayerOnGround = false;

                                for (auto itr = players.begin(); itr != players.end(); ++itr)
                                {
                                    if (Player* target = itr->GetSource())
                                    {
                                        if (target->IsGameMaster())
                                            continue;

                                        float groundZ = map->GetHeight(me->GetPhaseMask(), target->GetPositionX(), target->GetPositionY(), MAX_GROUND_Z);
                                        float dist = target->GetExactDist2dSq(MoltenGroundSP[0], MoltenGroundSP[1]);

                                        if (target->GetPositionZ() - groundZ >= 2.5f || dist > 5000.f)
                                        {
                                            if (!(target->GetPower(POWER_ALTERNATE_POWER) >= 3) && !target->HasAuraType(SPELL_AURA_FEATHER_FALL))
                                                if (exploiters.find(target->GetGUID()) == exploiters.end())
                                                    exploiters.insert(std::make_pair(target->GetGUID(), 3));
                                        }
                                        else if (!playerOnGround && !target->IsFalling())
                                        {
                                            if (target->IsAlive())
                                                playerOnGround = true;
                                            else
                                                diedPlayerOnGround = true;
                                        }
                                    }
                                }

                                if (!playerOnGround && !diedPlayerOnGround)
                                {
                                    // No players on the ground, evade
                                    EnterEvadeMode();
                                    return;
                                }
                                else if (diedPlayerOnGround)
                                {
                                    // Only died players on the ground, give 30 secods for air players for finish the boss or evade
                                    events.ScheduleEvent(EVENT_ENTER_EVADE_MODE, 30000);
                                    return;
                                }

                                events.ScheduleEvent(EVENT_ALYSRAZOR_CHECK_PLAYERS_AREA, 2500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_herald_of_the_burning_end : public CreatureScript
{
    public:
        npc_alysrazor_herald_of_the_burning_end() : CreatureScript("npc_alysrazor_herald_of_the_burning_end") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_herald_of_the_burning_endAI (creature);
        }

        struct npc_alysrazor_herald_of_the_burning_endAI : public ScriptedAI
        {
            npc_alysrazor_herald_of_the_burning_endAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->CastSpell(me, SPELL_HERALD_RITUAL_OF_THE_FLAME, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ALYSRAZOR_HERALD_ID)
                {
                    switch (data)
                    {
                        case ALYSRAZOR_HERALD_ID_1:
                            events.ScheduleEvent(EVENT_HERALD_CATACLYSM_1, 5000);
                            break;
                        case ALYSRAZOR_HERALD_ID_2:
                            events.ScheduleEvent(EVENT_HERALD_CATACLYSM_2, 5000);
                            break;
                    }
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HERALD_CATACLYSM_1:
                            me->CastSpell(me, SPELL_HERALD_CATACLYSM_1, false);
                            break;
                        case EVENT_HERALD_CATACLYSM_2:
                            me->CastSpell(me, SPELL_HERALD_CATACLYSM_2, false);
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_molten_meteor : public CreatureScript
{
    public:
        npc_alysrazor_molten_meteor() : CreatureScript("npc_alysrazor_molten_meteor") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_molten_meteorAI (creature);
        }

        struct npc_alysrazor_molten_meteorAI : public ScriptedAI
        {
            npc_alysrazor_molten_meteorAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 wallId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_HERALD_MOLTEN_METEOR, false);
                wallId = 0;
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                if (Creature* herald = me->FindNearestCreature(53375, 10.f))
                    herald->CastSpell(herald, SPELL_HERALD_EXPLOSIVE_SUICIDE, false);

                me->CastSpell((Unit*)NULL, SPELL_METEOR_METEORIC_IMPACT, false);
                wallId = urand(0, 20);
                me->GetMotionMaster()->MovePointSmooth(WallHitP[wallId]);
                events.ScheduleEvent(EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT, me->GetSplineDuration());
            }

            void JustDied(Unit* /*killer*/)
            {
                me->CastSpell((Unit*)NULL, SPELL_METEOR_MOLTEN_METEOR, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT)
                {
                    me->RemoveAllAuras();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->CastSpell((Unit*)NULL, SPELL_METEOR_METEOR_CRACK, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_alysrazor_molten_boulder : public CreatureScript
{
    public:
        npc_alysrazor_molten_boulder() : CreatureScript("npc_alysrazor_molten_boulder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_molten_boulderAI (creature);
        }

        struct npc_alysrazor_molten_boulderAI : public ScriptedAI
        {
            npc_alysrazor_molten_boulderAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                me->CastSpell(me, SPELL_METEOR_MOLTEN_BOULDER, false);
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                float angle = M_PI;

                switch (me->GetEntry())
                {
                    case 53496:
                        angle = M_PI;
                        break;
                    case 53497:
                        angle = M_PI + M_PI / 6;
                        break;
                    case 53498:
                        angle = M_PI - M_PI / 6;
                        break;
                }

                angle += me->GetOrientation();

                if (angle >= 2 * M_PI)
                    angle -= 2 * M_PI;

                float x, y, z;
                me->GetNearPoint2D(x, y, 25.0f, angle);
                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                me->GetMotionMaster()->MovePoint(0, x, y, z);
                events.ScheduleEvent(EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT, me->GetSplineDuration());
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT)
                {
                    float x, y, z;
                    me->GetNearPoint2D(x, y, 10.0f, me->GetOrientation());
                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                    me->GetMotionMaster()->MovePoint(0, x, y, z);

                    if (me->GetExactDist2dSq(MoltenGroundSP[0], MoltenGroundSP[1]) < 2750.0f)
                        events.ScheduleEvent(EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT, me->GetSplineDuration());
                    else
                    {
                        me->RemoveAllAuras();
                        me->StopMoving();
                        me->DespawnOrUnsummon(2000);
                    }
                }
            }
        };
};

class npc_alysrazor_majordomo_staghelm : public CreatureScript
{
    public:
        npc_alysrazor_majordomo_staghelm() : CreatureScript("npc_alysrazor_majordomo_staghelm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_majordomo_staghelmAI (creature);
        }

        struct npc_alysrazor_majordomo_staghelmAI : public ScriptedAI
        {
            npc_alysrazor_majordomo_staghelmAI(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
                events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_1, 500);
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetEntry() == NPC_CAPTIVE_DRUID_OF_THE_TALON)
                {
                    victim->CastSpell(victim, SPELL_MAJORDOMO_COSMETIC_NPC_DEATH_EFFECT, false);
                    victim->ToCreature()->DespawnOrUnsummon(15000);
                }
            }

            void EnterCombat(Unit* who)
            {
                Talk(1);
                events.Reset();
                me->StopMoving();
                me->SetFacingTo(me->GetAngle(who));
                me->CastSpell((Unit*)NULL, SPELL_MAJORDOMO_SMOULDERING_ROOTS, false);
                events.ScheduleEvent(EVENT_MAJORDOMO_TALK_1, 8000);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MAJORDOMO_MOVE_1:
                            me->GetMotionMaster()->MoveSplinePath(1, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_2, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_2:
                            me->GetMotionMaster()->MoveSplinePath(2, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_3, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_3:
                            me->GetMotionMaster()->MoveSplinePath(3, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_4, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_4:
                            me->GetMotionMaster()->MoveSplinePath(4, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_5, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_5:
                            me->GetMotionMaster()->MoveSplinePath(5, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_6, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_6:
                            me->GetMotionMaster()->MoveSplinePath(6, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_7, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_7:
                            me->GetMotionMaster()->MoveSplinePath(7, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_PLAY_RAND_EMOTE, me->GetSplineDuration() + 500);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_8, me->GetSplineDuration() + 3500);
                            break;
                        case EVENT_MAJORDOMO_MOVE_8:
                            me->GetMotionMaster()->MoveSplinePath(8, false, true);
                            events.ScheduleEvent(EVENT_MAJORDOMO_MOVE_1, me->GetSplineDuration() + 5000);
                            break;
                        case EVENT_MAJORDOMO_PLAY_RAND_EMOTE:
                            {
                                static const uint32 emotes[4]=
                                {
                                    EMOTE_ONESHOT_LAUGH,
                                    EMOTE_ONESHOT_KNEEL,
                                    EMOTE_ONESHOT_APPLAUD,
                                    EMOTE_ONESHOT_ATTACK_UNARMED,
                                };

                                if (!urand(0, 2))
                                    me->HandleEmoteCommand(emotes[urand(0, 3)]);
                            }
                            break;
                        case EVENT_MAJORDOMO_TALK_1:
                            Talk(2);
                            events.ScheduleEvent(EVENT_MAJORDOMO_SACRIFICE, 6000);
                            break;
                        case EVENT_MAJORDOMO_SACRIFICE:
                            me->CastSpell(me, SPELL_MAJORDOMO_SACRIFICE_TO_THE_FLAME, false);
                            events.ScheduleEvent(EVENT_MAJORDOMO_TALK_2, 6000);
                            break;
                        case EVENT_MAJORDOMO_TALK_2:
                            Talk(3);
                            me->CastSpell(me, SPELL_MAJORDOMO_COSMETIC_EARTHQUAKE, false);
                            events.ScheduleEvent(EVENT_MAJORDOMO_FLY_AWAY, 4000);
                            break;
                        case EVENT_MAJORDOMO_FLY_AWAY:
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->SetDisableGravity(true);
                            me->SendSetPlayHoverAnim(true);
                            me->SetCanFly(true);
                            me->CastSpell(me, SPELL_MAJORDOMO_FANDRAL_TRANSFORM, false);
                            me->GetMotionMaster()->MovePoint(0, MajordomoFP);
                            events.ScheduleEvent(EVENT_CALL_ALYSRAZOR, 5000);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                            break;
                        case EVENT_CALL_ALYSRAZOR:
                            {
                                if (Creature* alysrazor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALYSRAZOR)))
                                    if (alysrazor->IsAIEnabled())
                                        alysrazor->AI()->DoAction(ACTION_ALYSRAZOR_START_EVENT);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_molten_feather : public CreatureScript
{
    public:
        npc_alysrazor_molten_feather() : CreatureScript("npc_alysrazor_molten_feather") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_molten_featherAI (creature);
        }

        struct npc_alysrazor_molten_featherAI : public ScriptedAI
        {
            npc_alysrazor_molten_featherAI(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
            }

            void OnSpellClick(Unit* player, bool& /*result*/)
            {
                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);

                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    if (instance->GetBossState(DATA_ALYSRAZOR) == IN_PROGRESS)
                    {
                        player->CastSpell(player, SPELL_MOLTEN_FEATHER_TRIGGER, false);
                        me->DespawnOrUnsummon();
                        return;
                    }

                    if (Creature* alysrazor = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALYSRAZOR)))
                    {
                        if (alysrazor->IsAIEnabled())
                            alysrazor->AI()->DoAction(ACTION_ALYSRAZOR_START_EVENT);

                        me->DespawnOrUnsummon(3000);
                    }
                }
            }
        };
};

class npc_alysrazor_volcano_fire_bunny : public CreatureScript
{
    public:
        npc_alysrazor_volcano_fire_bunny() : CreatureScript("npc_alysrazor_volcano_fire_bunny") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_volcano_fire_bunnyAI (creature);
        }

        struct npc_alysrazor_volcano_fire_bunnyAI : public ScriptedAI
        {
            npc_alysrazor_volcano_fire_bunnyAI(Creature* creature) : ScriptedAI(creature) { }

            void DoAction(int32 action)
            {
                if (action == ACTION_ALYSRAZOR_VOLCANO_ERUPTION && !me->HasAura(SPELL_VOLCANO_VOLCANIC_FIRE))
                    me->CastSpell(me, SPELL_VOLCANO_VOLCANIC_FIRE, false);
            }
        };
};

class npc_alysrazor_blazing_broodmother : public CreatureScript
{
    public:
        npc_alysrazor_blazing_broodmother() : CreatureScript("npc_alysrazor_blazing_broodmother") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_blazing_broodmotherAI (creature);
        }

        struct npc_alysrazor_blazing_broodmotherAI : public ScriptedAI
        {
            npc_alysrazor_blazing_broodmotherAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 broodmotherId;

            void InitializeAI()
            {
                Reset();
                broodmotherId = 0;
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_ALYSRAZOR_FIRE_HAWK_SMOKE_COSMETIC, false);
                me->CastSpell(me, SPELL_BROODMOTHER_BLAZING_BROODMOTHER_COSMETIC, false);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ALYSRAZOR_BROODMOTHER_ID)
                {
                    broodmotherId = data;
                    events.ScheduleEvent(EVENT_BROODMOTHER_FLY_EGG, 750);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BROODMOTHER_FLY_EGG:
                            me->GetMotionMaster()->MovePoint(0, BroodmotherFlySP[broodmotherId]);
                            events.ScheduleEvent(EVENT_BROODMOTHER_DROP_EGG, me->GetSplineDuration());
                            break;
                        case EVENT_BROODMOTHER_DROP_EGG:
                            me->CastSpell(me, SPELL_BROODMOTHER_EJECT_ALL_PASSENGERS, false);
                            me->PlayOneShotAnimKit(ANIM_KIT_BROODMOTHER_DROP_EGG);
                            events.ScheduleEvent(EVENT_BROODMOTHER_FLY_BACK, 3500);
                            break;
                        case EVENT_BROODMOTHER_FLY_BACK:
                            {
                                if (broodmotherId == 1)
                                    Talk(1);

                                me->GetMotionMaster()->MovePoint(0, BroodmotherSP[broodmotherId]);
                                me->DespawnOrUnsummon(me->GetSplineDuration());
                            }
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_molten_egg : public CreatureScript
{
    public:
        npc_alysrazor_molten_egg() : CreatureScript("npc_alysrazor_molten_egg") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_molten_eggAI (creature);
        }

        struct npc_alysrazor_molten_eggAI : public ScriptedAI
        {
            npc_alysrazor_molten_eggAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    events.ScheduleEvent(EVENT_MOLTEN_EGG_EXPLOSION, 3500);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOLTEN_EGG_EXPLOSION:
                            me->CastSpell(me, SPELL_MOLTEN_EGG_EGG_EXPLOSION, false);
                            events.ScheduleEvent(EVENT_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING, 5000);
                            break;
                        case EVENT_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING:
                            me->CastSpell(me, me->GetEntry() == NPC_MOLTEN_EGG_1 ? SPELL_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING_1 : SPELL_MOLTEN_EGG_SUMMON_VORACIOUS_HATCHLING_2, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            me->SetDisplayId(CREATURE_INVIS_MODEL);
                            me->DespawnOrUnsummon(3000);
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_voracious_hatchling : public CreatureScript
{
    public:
        npc_alysrazor_voracious_hatchling() : CreatureScript("npc_alysrazor_voracious_hatchling") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_voracious_hatchlingAI (creature);
        }

        struct npc_alysrazor_voracious_hatchlingAI : public ScriptedAI
        {
            npc_alysrazor_voracious_hatchlingAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            ObjectGuid imprintedTargetGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                imprintedTargetGUID.Clear();
                me->CastSpell(me, SPELL_ALYSRAZOR_FIRE_HAWK_SMOKE_COSMETIC, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ALYSRAZOR_HATCHLING_EAT_WORM)
                {
                    me->RemoveAura(SPELL_HATCHLING_HUNGRY);
                    me->RemoveAura(SPELL_HATCHLING_TANTRUM);
                    me->CastSpell(me, SPELL_HATCHLING_SATIATED, false);
                    events.RescheduleEvent(EVENT_HATCHLING_HUNGRY, 17000);
                }
            }

            void ImprintTarget(ObjectGuid guid)
            {
                imprintedTargetGUID = guid;
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell)
            {
                switch (spell->Id)
                {
                    case SPELL_HATCHLING_IMPRINTED_1:
                        target->CastSpell(me, SPELL_HATCHLING_IMPRINTED_TAUNT_1, false);
                        ImprintTarget(target->GetGUID());
                        break;
                    case SPELL_HATCHLING_IMPRINTED_2:
                        target->CastSpell(me, SPELL_HATCHLING_IMPRINTED_TAUNT_2, false);
                        ImprintTarget(target->GetGUID());
                        break;
                }
            }

            void AttackStart(Unit* who)
            {
                if (who->GetGUID() != imprintedTargetGUID)
                    return;

                ScriptedAI::AttackStart(who);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, SPELL_HATCHLING_SATIATED, false);
                events.ScheduleEvent(EVENT_HATCHLING_HUNGRY, 17000);
                events.ScheduleEvent(EVENT_HATCHLING_CHECK_IMPRINTED_TARGET, 250);
                events.ScheduleEvent(EVENT_HATCHLING_GUSHING_WOUND, urand(3000, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, me->GetEntry() == NPC_VORACIOUS_HATCHLING_1 ? SPELL_HATCHLING_IMPRINTED_CANCEL_1 : SPELL_HATCHLING_IMPRINTED_CANCEL_2, false);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_ALYSRAZOR_HATCHLING_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!me->IsInCombat())
                    return;

                if (me->getThreatManager().isThreatListEmpty())
                {
                    EnterEvadeMode();
                    return;
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HATCHLING_CHECK_IMPRINTED_TARGET:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, imprintedTargetGUID))
                                {
                                    if (target->IsAlive() && !target->HasAura(SPELL_MOLTEN_FEATHERWINGS_OF_FLAME))
                                    {
                                        AttackStart(target);
                                        events.ScheduleEvent(EVENT_HATCHLING_CHECK_IMPRINTED_TARGET, 250);
                                        return;
                                    }
                                }

                                if (imprintedTargetGUID)
                                {
                                    imprintedTargetGUID.Clear();
                                    AttackStop();
                                    me->CastSpell(me, SPELL_HATCHLING_COSMETIC_STAND_VARIATION_2, false);
                                    me->CastSpell((Unit*)NULL, me->GetEntry() == NPC_VORACIOUS_HATCHLING_1 ? SPELL_HATCHLING_IMPRINTED_CANCEL_1 : SPELL_HATCHLING_IMPRINTED_CANCEL_2, false);
                                    me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                                    me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
                                    events.ScheduleEvent(EVENT_HATCHLING_CHECK_IMPRINTED_TARGET, 3000);
                                    return;
                                }

                                me->CastSpell((Unit*)NULL, me->GetEntry() == NPC_VORACIOUS_HATCHLING_1 ? SPELL_HATCHLING_IMPRINTED_TARGETING_1 : SPELL_HATCHLING_IMPRINTED_TARGETING_2, false);
                                events.ScheduleEvent(EVENT_HATCHLING_CHECK_IMPRINTED_TARGET, 250);
                            }
                            break;
                        case EVENT_HATCHLING_GUSHING_WOUND:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, imprintedTargetGUID))
                                    me->CastSpell(target, RAND(SPELL_HATCHLING_GUSHING_WOUND_1, SPELL_HATCHLING_GUSHING_WOUND_2), false);

                                events.ScheduleEvent(EVENT_HATCHLING_GUSHING_WOUND, urand(7000, 21000));
                            }
                            break;
                        case EVENT_HATCHLING_HUNGRY:
                            me->CastSpell(me, SPELL_HATCHLING_HUNGRY, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_alysrazor_plump_lava_worm : public CreatureScript
{
    public:
        npc_alysrazor_plump_lava_worm() : CreatureScript("npc_alysrazor_plump_lava_worm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_plump_lava_wormAI (creature);
        }

        struct npc_alysrazor_plump_lava_wormAI : public ScriptedAI
        {
            npc_alysrazor_plump_lava_wormAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            ObjectGuid wormTargetGUID;
            uint8 wormId;
            bool increaseAngle;
            bool eaten;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                wormTargetGUID.Clear();
                increaseAngle = bool(urand(0, 1));
                eaten = false;
                wormId = 0;
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, SPELL_LAVA_WORM_FIRE_WORM_COSMETIC, false);
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ALYSRAZOR_WORM_ID)
                    wormId = data;
            }

            void SpellHitTarget(Unit* target, const SpellInfo* spell)
            {
                if (spell->Id == SPELL_LAVA_WORM_LAVA_WORM_TRIGGER_SPELL && !eaten)
                {
                    eaten = true;

                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_ALYSRAZOR_HATCHLING_EAT_WORM);

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->SetData(TYPE_ALYSRAZOR_WORM_ID, wormId);

                    if (Creature* wormTarget = ObjectAccessor::GetCreature(*me, wormTargetGUID))
                        wormTarget->DespawnOrUnsummon();

                    me->DespawnOrUnsummon();
                }
            }

            void TargetMoveCircle(Unit* target)
            {
                Movement::MoveSplineInit init(target);
                float x, y, z;
                target->GetPosition(x, y, z);
                G3D::Vector3 vertice(x, y, z);
                init.Path().push_back(vertice);
                float angle = me->GetOrientation();
                float angle_mult = increaseAngle ? M_PI / 4 : -M_PI / 4;

                for (int j = 0; j < 8; ++j)
                {
                    me->GetNearPoint2D(x, y, 3.5f, angle);
                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                    G3D::Vector3 vertice(x, y, z);
                    init.Path().push_back(vertice);
                    angle += angle_mult;

                    if (angle > M_PI * 2)
                        angle -= M_PI * 2;
                    else if (angle < -M_PI * 2)
                        angle += M_PI * 2;
                }

                init.SetSmooth();
                init.SetCyclic();
                init.SetWalk(true);
                init.SetUncompressed();
                init.Launch();
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == NPC_LAVA_SPEW_TARGET)
                {
                    wormTargetGUID = summoned->GetGUID();
                    me->CastSpell(summoned, SPELL_LAVA_WORM_LAVA_SPEW, false);
                    events.ScheduleEvent(EVENT_PLUMP_LAVA_WORM_START_TURN, 7000);

                    if (Creature* summoner = me->ToTempSummon()->GetSummonerCreature())
                        if (summoner->IsAIEnabled())
                            summoner->AI()->JustSummoned(summoned);
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PLUMP_LAVA_WORM_START_TURN:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, wormTargetGUID))
                                    TargetMoveCircle(target);

                                events.ScheduleEvent(EVENT_PLUMP_LAVA_WORM_UPDATE_ORIENTATION, 250);
                            }
                            break;
                        case EVENT_PLUMP_LAVA_WORM_UPDATE_ORIENTATION:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, wormTargetGUID))
                                    me->SetOrientation(me->GetAngle(target) + (increaseAngle ? 0.05f : -0.05f));

                                events.ScheduleEvent(EVENT_PLUMP_LAVA_WORM_UPDATE_ORIENTATION, 250);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_blazing_talon_initiate : public CreatureScript
{
    public:
        npc_alysrazor_blazing_talon_initiate() : CreatureScript("npc_alysrazor_blazing_talon_initiate") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_blazing_talon_initiateAI (creature);
        }

        struct npc_alysrazor_blazing_talon_initiateAI : public ScriptedAI
        {
            npc_alysrazor_blazing_talon_initiateAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool inFly;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                inFly = false;
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ALYSRAZOR_INITIATE_FLY:
                        inFly = true;
                        events.ScheduleEvent(EVENT_INITIATE_FLY, me->GetSplineDuration() + 1500);
                        break;
                    case ACTION_ALYSRAZOR_DRUID_FLY_AWAY:
                        {
                            if (inFly)
                            {
                                me->DespawnOrUnsummon();
                                return;
                            }

                            me->GetEntry() == NPC_BLAZING_TALON_INITIATE_1 ? Talk(2) : me->RemoveAura(SPELL_BLAZING_TALON_INITIATE_TRANSFORM_1);
                            inFly = true;
                            events.Reset();
                            me->CastStop();
                            me->CastSpell(me, SPELL_BLAZING_TALON_CLEAR_ALL_DEBUFFS, false);
                            me->CastSpell(me, SPELL_BLAZING_TALON_TRANSFORM_REMOVAL, false);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->SetDisableGravity(true);
                            me->SendSetPlayHoverAnim(true);
                            me->SetCanFly(true);
                            me->GetMotionMaster()->MovePoint(0, InitiateSP[urand(0, 7)]);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                        }
                        break;
                    case ACTION_ALYSRAZOR_INITIATE_FIEROBLAST:
                        events.RescheduleEvent(EVENT_INITIATE_FIEROBLAST, 0);
                        break;
                    case ACTION_ALYSRAZOR_DRUID_BLAZING_SHIELD:
                        {
                            if (!inFly)
                                me->CastSpell(me, SPELL_ALYSRAZOR_BLAZING_SHIELD, false);
                        }
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim() || me->HasFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_STUNNED))
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INITIATE_FLY:
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->SetDisableGravity(false);
                            me->SendSetPlayHoverAnim(false);
                            me->CastSpell(me, me->GetEntry() == NPC_BLAZING_TALON_INITIATE_1 ? SPELL_BLAZING_TALON_INITIATE_TRANSFORM_2 : SPELL_BLAZING_TALON_INITIATE_TRANSFORM_1, false);
                            me->GetMotionMaster()->MoveFall();
                            events.ScheduleEvent(EVENT_INITIATE_INITIAL_FIGHT, 1000);
                            break;
                        case EVENT_INITIATE_INITIAL_FIGHT:
                            Talk(1);
                            inFly = false;
                            me->SetDisableGravity(true);
                            events.ScheduleEvent(EVENT_INITIATE_FIEROBLAST, 250);
                            events.ScheduleEvent(EVENT_INITIATE_BRUSHFIRE, 3000);
                            break;
                        case EVENT_INITIATE_BRUSHFIRE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, true, -SPELL_MOLTEN_FEATHERWINGS_OF_FLAME))
                                    me->CastSpell(target, SPELL_BLAZING_TALON_BRUSHFIRE, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());

                                events.ScheduleEvent(EVENT_INITIATE_BRUSHFIRE, urand(4000, 8000));
                            }
                            break;
                        case EVENT_INITIATE_FIEROBLAST:
                            me->CastSpell((Unit*)NULL, SPELL_BLAZING_TALON_FIEROBLAST, false);
                            events.ScheduleEvent(EVENT_INITIATE_FIEROBLAST, 3500);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_alysrazor_brushfire : public CreatureScript
{
    public:
        npc_alysrazor_brushfire() : CreatureScript("npc_alysrazor_brushfire") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_brushfireAI (creature);
        }

        struct npc_alysrazor_brushfireAI : public ScriptedAI
        {
            npc_alysrazor_brushfireAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_BRUSHFIRE, false);
                events.ScheduleEvent(EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT, 250);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT)
                {
                    float x, y, z;
                    me->GetNearPoint2D(x, y, 10.0f, me->GetOrientation());
                    z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                    me->SetWalk(false);
                    me->GetMotionMaster()->MovePoint(0, x, y, z);

                    if (me->GetExactDist2dSq(MoltenGroundSP[0], MoltenGroundSP[1]) < 2750.0f)
                        events.ScheduleEvent(EVENT_BRUSHFIRE_MOVE_TO_NEXT_SEGMENT, me->GetSplineDuration());
                    else
                        me->DespawnOrUnsummon();
                }
            }
        };
};

class npc_alysrazor_fiery_tornado : public CreatureScript
{
    public:
        npc_alysrazor_fiery_tornado() : CreatureScript("npc_alysrazor_fiery_tornado") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_fiery_tornadoAI (creature);
        }

        struct npc_alysrazor_fiery_tornadoAI : public ScriptedAI
        {
            npc_alysrazor_fiery_tornadoAI(Creature* creature)
                : ScriptedAI(creature)
                , dist(0)
                , diff_angle(0)
                , angle(0)
            { }

            EventMap events;
            float dist;
            float diff_angle;
            float angle;

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void StartMove(uint32 data, float _angle)
            {
                dist = 12.5f * data + 7;
                diff_angle = data % 2 ? - M_PI / 16 : M_PI / 16;
                angle = _angle;
                float x, y, z;
                x = VortexSP.GetPositionX() + dist * std::cos(angle);
                y = VortexSP.GetPositionY() + dist * std::sin(angle);
                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);
                me->GetMotionMaster()->MovePoint(0, x, y, z);
                // TODO: here must be flag enter_cycle, not delayed event
                me->CastSpell(me, SPELL_FIERY_TORNADO, false);
                events.ScheduleEvent(EVENT_TORNADO_MOVE_AROUND, 5000);
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_ALYSRAZOR_TORNADO_ID + 0:
                        StartMove(data, M_PI);
                        break;
                    case TYPE_ALYSRAZOR_TORNADO_ID + 1:
                        StartMove(data, 0);
                        break;
                    case TYPE_ALYSRAZOR_TORNADO_ID + 2:
                        StartMove(data, M_PI / 2);
                        break;
                    case TYPE_ALYSRAZOR_TORNADO_ID + 3:
                        StartMove(data, -M_PI / 2);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TORNADO_MOVE_AROUND)
                {
                    float x, y, z;
                    Movement::MoveSplineInit init(me);
                    // TODO: need implement Enter_Cycle flag + move from center
                    for (int j = 0; j < 32; ++j)
                    {
                        x = VortexSP.GetPositionX() + dist * std::cos(angle);
                        y = VortexSP.GetPositionY() + dist * std::sin(angle);
                        z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_GROUND_Z);

                        if (z > 55)
                            z = 55;

                        G3D::Vector3 vertice(x, y, z);
                        init.Path().push_back(vertice);
                        angle += diff_angle;

                        if (angle < -M_PI * 2)
                            angle += M_PI * 2;

                        if (angle > M_PI * 2)
                            angle -= M_PI * 2;
                    }

                    init.SetSmooth();
                    init.SetCyclic();
                    init.SetFly();
                    init.SetUncompressed();
                    init.Launch();
                }
            }
        };
};

class npc_alysrazor_blazing_talon_clawshaper : public CreatureScript
{
    public:
        npc_alysrazor_blazing_talon_clawshaper() : CreatureScript("npc_alysrazor_blazing_talon_clawshaper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_blazing_talon_clawshaperAI (creature);
        }

        struct npc_alysrazor_blazing_talon_clawshaperAI : public ScriptedAI
        {
            npc_alysrazor_blazing_talon_clawshaperAI(Creature* creature)
                : ScriptedAI(creature)
                , clawshaperId(0)
            { }

            uint8 clawshaperId;
            EventMap events;
            bool inFly;

            void InitializeAI()
            {
                Reset();
                inFly = false;
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ALYSRAZOR_CLAWSHAPER_ID)
                {
                    inFly = true;
                    clawshaperId = data;
                    me->GetMotionMaster()->MovePoint(clawshaperId, ClawshaperPos[clawshaperId][1]);
                    events.ScheduleEvent(EVENT_CLAWSHAPER_FLY_DONE, me->GetSplineDuration() + 1500);
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ALYSRAZOR_DRUID_FLY_AWAY)
                {
                    if (inFly)
                    {
                        me->DespawnOrUnsummon();
                        return;
                    }

                    inFly = true;
                    events.Reset();
                    me->CastStop();
                    me->CastSpell(me, SPELL_BLAZING_TALON_CLEAR_ALL_DEBUFFS, false);
                    me->CastSpell(me, SPELL_BLAZING_TALON_TRANSFORM_REMOVAL, false);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetDisableGravity(true);
                    me->SendSetPlayHoverAnim(true);
                    me->SetCanFly(true);
                    me->GetMotionMaster()->MovePoint(clawshaperId, ClawshaperPos[clawshaperId][2]);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CLAWSHAPER_FLY_DONE:
                            inFly = false;
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->SetDisableGravity(false);
                            me->SendSetPlayHoverAnim(false);
                            me->CastSpell(me, SPELL_BLAZING_TALON_CLAWSHAPER_TRANSFORM, false);
                            me->GetMotionMaster()->MoveFall();
                            events.ScheduleEvent(EVENT_CLAWSHAPER_IGNITION, 1000);
                            events.ScheduleEvent(EVENT_CLAWSHAPER_INITIAL_FIGHT, 1250);
                            break;
                        case EVENT_CLAWSHAPER_INITIAL_FIGHT:
                            {
                                if (clawshaperId)
                                    Talk(CLAWSHAPER_YELL_START);

                                me->SetReactState(REACT_AGGRESSIVE);
                            }
                            break;
                        case EVENT_CLAWSHAPER_IGNITION:
                            me->CastSpell((Unit*)NULL, SPELL_BLAZING_TALON_IGNITION, false);
                            events.ScheduleEvent(EVENT_CLAWSHAPER_IGNITION_DONE_TRIGGER, 250);
                            break;
                        case EVENT_CLAWSHAPER_IGNITION_DONE_TRIGGER:
                            events.ScheduleEvent(EVENT_CLAWSHAPER_IGNITION, 3500);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_alysrazor_blazing_power : public CreatureScript
{
    public:
        npc_alysrazor_blazing_power() : CreatureScript("npc_alysrazor_blazing_power") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new ai_impl(creature);
        }

    public:
        class ai_impl : public ScriptedAI
        {
            typedef std::unordered_map<ObjectGuid, G3D::Vector3> PositionMap;

        public:
            ai_impl(Creature* creature)
                : ScriptedAI(creature)
                , center_(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ())
                , plane_(G3D::Vector3(std::cos(me->GetOrientation()), std::sin(me->GetOrientation()), 0.0f), center_)
            { }

            void UpdateTargetsPosition(WorldObjectList& targets)
            {
                PositionMap tempMap;

                for (WorldObjectList::iterator i = targets.begin(); i != targets.end(); )
                {
                    G3D::Vector3 startPos;
                    (*i)->GetPosition(startPos.x, startPos.y, startPos.z);

                    tempMap.insert(PositionMap::value_type((*i)->GetGUID(), startPos));

                    PositionMap::iterator j = players_.find((*i)->GetGUID());

                    if (j != players_.end())
                    {
                        G3D::Vector3 &endPos = j->second;

                        bool startInSpace = plane_.halfSpaceContainsFinite(startPos);
                        bool endInSpace = plane_.halfSpaceContainsFinite(endPos);

                        if (startInSpace != endInSpace)
                        {
                            if (endInSpace)
                            {
                                G3D::Vector3 tmp(endPos);
                                endPos = startPos;
                                startPos = tmp;
                            }

                            G3D::Ray ray(startPos, (endPos - startPos).direction());
                            G3D::Vector3 intersection = ray.intersection(plane_);

                            if ((intersection - center_).squaredLength() <= 9.0f)
                            {
                                ++i;
                                continue;
                            }
                        }
                    }

                    i = targets.erase(i);
                }

                players_.swap(tempMap);
                blazingPowerTargets_ = targets;
            }

            void UpdateTargets(WorldObjectList& targets)
            {
                targets.swap(blazingPowerTargets_);
                blazingPowerTargets_.clear();
            }

        private:
            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_BLAZING_POWER_TRIGGER, false);
            }

            G3D::Vector3 center_;
            G3D::Plane plane_;
            PositionMap players_;
            WorldObjectList blazingPowerTargets_;
        };
};

typedef npc_alysrazor_blazing_power::ai_impl blazing_powerAI;

class spell_alysrazor_blazing_power_selector : public SpellScriptLoader
{
    class BlazingPowerFilter
    {
        public:
            BlazingPowerFilter(ObjectGuid casterGUID) : _casterGUID(casterGUID) { }

            bool operator()(WorldObject* target)
            {
                if (Unit* unit = target->ToUnit())
                    return unit->HasAura(SPELL_BLAZING_POWER_PREVENTION_AURA, _casterGUID);

                return true;
            }

        ObjectGuid _casterGUID;
    };

    public:
        spell_alysrazor_blazing_power_selector() : SpellScriptLoader("spell_alysrazor_blazing_power_selector") { }

    private:
        class spell_alysrazor_blazing_power_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_blazing_power_selector_SpellScript)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                Unit* caster = GetCaster();

                if (!caster)
                    return;

                if (!targets.empty())
                {
                    targets.remove_if(BlazingPowerFilter(caster->GetGUID()));

                    if (Unit* caster = GetCaster())
                        if (blazing_powerAI* powerAI = dynamic_cast<blazing_powerAI*>(caster->GetAI()))
                            powerAI->UpdateTargetsPosition(targets);
                }

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedTargets);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_blazing_power_selector_SpellScript::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_blazing_power_selector_SpellScript::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_blazing_power_selector_SpellScript();
        }
};

class spell_alysrazor_blazing_power_prevention_aura_selector : public SpellScriptLoader
{
    public:
        spell_alysrazor_blazing_power_prevention_aura_selector() : SpellScriptLoader("spell_alysrazor_blazing_power_prevention_aura_selector") { }

    private:
        class spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    if (blazing_powerAI* powerAI = dynamic_cast<blazing_powerAI*>(caster->GetAI()))
                        powerAI->UpdateTargets(targets);

                sharedTargets = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets = sharedTargets;
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_blazing_power_prevention_aura_selector_SpellScript();
        }
};

class spell_alysrazor_volcano_eruption : public SpellScriptLoader
{
    public:
        spell_alysrazor_volcano_eruption() : SpellScriptLoader("spell_alysrazor_volcano_eruption") { }

    private:
        class spell_alysrazor_volcano_eruption_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_volcano_eruption_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetOriginalCaster();
                Unit* target = GetHitUnit();

                if (!(caster && caster->IsAIEnabled() && target && target->IsAIEnabled()))
                    return;

                caster->GetAI()->SetGUID(target->GetGUID(), GetEffectValue());
                target->GetAI()->DoAction(ACTION_ALYSRAZOR_VOLCANO_ERUPTION);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_volcano_eruption_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_volcano_eruption_SpellScript();
        }
};

class spell_alysrazor_molten_feather_aura_multi_cancel : public SpellScriptLoader
{
    public:
        spell_alysrazor_molten_feather_aura_multi_cancel() : SpellScriptLoader("spell_alysrazor_molten_feather_aura_multi_cancel") { }

    private:
        class spell_alysrazor_molten_feather_aura_multi_cancel_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_molten_feather_aura_multi_cancel_SpellScript)

            void OnEffect(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    static const uint32 MoltenFeatherSpell[10]=
                    {
                        SPELL_MOLTEN_FEATHER_MAGE,
                        SPELL_MOLTEN_FEATHER_WARRIOR,
                        SPELL_MOLTEN_FEATHER_WARLOCK,
                        SPELL_MOLTEN_FEATHER_PRIEST,
                        SPELL_MOLTEN_FEATHER_DRUID,
                        SPELL_MOLTEN_FEATHER_ROGUE,
                        SPELL_MOLTEN_FEATHER_HUNTER,
                        SPELL_MOLTEN_FEATHER_PALADIN,
                        SPELL_MOLTEN_FEATHER_SHAMAN,
                        SPELL_MOLTEN_FEATHER_DEATHKNIGHT,
                    };

                    if (Unit* target = GetHitUnit())
                        for (int i = 0; i < 10; ++i)
                            target->RemoveAura(MoltenFeatherSpell[i]);

                    target->RemoveAura(SPELL_MOLTEN_FEATHER_TRIGGER);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_molten_feather_aura_multi_cancel_SpellScript::OnEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_molten_feather_aura_multi_cancel_SpellScript();
        }
};

class spell_alysrazor_molten_feather : public SpellScriptLoader
{
    public:
        spell_alysrazor_molten_feather() : SpellScriptLoader("spell_alysrazor_molten_feather") { }

    private:
        class spell_alysrazor_molten_feather_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_molten_feather_SpellScript)

            void OnEffect(SpellEffIndex /*effIndex*/)
            {
                static const uint32 MoltenFeatherSpell[10]=
                {
                    SPELL_MOLTEN_FEATHER_MAGE,
                    SPELL_MOLTEN_FEATHER_WARRIOR,
                    SPELL_MOLTEN_FEATHER_WARLOCK,
                    SPELL_MOLTEN_FEATHER_PRIEST,
                    SPELL_MOLTEN_FEATHER_DRUID,
                    SPELL_MOLTEN_FEATHER_ROGUE,
                    SPELL_MOLTEN_FEATHER_HUNTER,
                    SPELL_MOLTEN_FEATHER_PALADIN,
                    SPELL_MOLTEN_FEATHER_SHAMAN,
                    SPELL_MOLTEN_FEATHER_DEATHKNIGHT,
                };

                if (Unit* target = GetHitUnit())
                    for (int i = 0; i < 10; ++i)
                        target->CastSpell(target, MoltenFeatherSpell[i], true);
            }

            void CheckFeatherCount()
            {
                if (Unit* target = GetHitUnit())
                    if (target->GetPower(POWER_ALTERNATE_POWER) >= 3 && !target->HasAura(SPELL_MOLTEN_FEATHERWINGS_OF_FLAME))
                        target->CastSpell(target, SPELL_MOLTEN_FEATHERWINGS_OF_FLAME_TRIGGER, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_molten_feather_SpellScript::OnEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                AfterHit += SpellHitFn(spell_alysrazor_molten_feather_SpellScript::CheckFeatherCount);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_molten_feather_SpellScript();
        }
};

class spell_alysrazor_blazing_power_update_wings : public SpellScriptLoader
{
    public:
        spell_alysrazor_blazing_power_update_wings() : SpellScriptLoader("spell_alysrazor_blazing_power_update_wings") { }

    private:
        class spell_alysrazor_blazing_power_update_wings_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_blazing_power_update_wings_SpellScript)

            void Script(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (Aura* aura = caster->GetAura(SPELL_MOLTEN_FEATHERWINGS_OF_FLAME))
                        aura->SetDuration(aura->GetMaxDuration());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_blazing_power_update_wings_SpellScript::Script, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_blazing_power_update_wings_SpellScript();
        }
};

class spell_alysrazor_alysras_razor_trigger : public SpellScriptLoader
{
    public:
        spell_alysrazor_alysras_razor_trigger() : SpellScriptLoader("spell_alysrazor_alysras_razor_trigger") { }

    private:
        class spell_alysrazor_alysras_razor_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_alysras_razor_trigger_SpellScript)

            void Script(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (Aura* aura = caster->GetAura(SPELL_BLAZING_POWER))
                        if (aura->GetStackAmount() >= 24)
                            caster->CastSpell(caster, SPELL_BLAZING_ALYSRAS_RAZOR, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_alysras_razor_trigger_SpellScript::Script, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_alysras_razor_trigger_SpellScript();
        }
};

class spell_alysrazor_fieroblast : public SpellScriptLoader
{
    public:
        spell_alysrazor_fieroblast() : SpellScriptLoader("spell_alysrazor_fieroblast") { }

    private:
        class spell_alysrazor_fieroblast_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_fieroblast_SpellScript);

            void FireItUp()
            {
                if (Unit* caster = GetCaster())
                {
                    if (caster->IsAIEnabled())
                    {
                        caster->GetAI()->DoAction(ACTION_ALYSRAZOR_INITIATE_FIEROBLAST);
                        caster->CastSpell(caster, SPELL_ALYSRAZOR_FIRE_IT_UP, true);
                    }
                }
            }

            void Register()
            {
                BeforeHit += SpellHitFn(spell_alysrazor_fieroblast_SpellScript::FireItUp);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_fieroblast_SpellScript();
        }
};

class spell_alysrazor_gushing_wound : public SpellScriptLoader
{
    public:
        spell_alysrazor_gushing_wound() : SpellScriptLoader("spell_alysrazor_gushing_wound") { }

    private:
        class spell_alysrazor_gushing_wound_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_alysrazor_gushing_wound_AuraScript)

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (GetTarget()->GetHealthPct() <= 50.0f)
                {
                    PreventDefaultAction();
                    Remove(AURA_REMOVE_BY_DEFAULT);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_alysrazor_gushing_wound_AuraScript::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_alysrazor_gushing_wound_AuraScript();
        }
};

class spell_alysrazor_harsh_winds : public SpellScriptLoader
{
    class HarshWindsFilter
    {
        public:
            HarshWindsFilter() { }

            bool operator()(WorldObject* target)
            {
                return target->GetExactDist(MoltenGroundSP[0], MoltenGroundSP[1], MoltenGroundSP[2]) < 50.0f;
            }
    };

    public:
        spell_alysrazor_harsh_winds() : SpellScriptLoader("spell_alysrazor_harsh_winds") { }

    private:
        class spell_alysrazor_harsh_winds_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_harsh_winds_SpellScript)

            WorldObjectList sharedTargets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(HarshWindsFilter());
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_harsh_winds_SpellScript::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_harsh_winds_SpellScript();
        }
};

class spell_alysrazor_blazing_power_summon : public SpellScriptLoader
{
    public:
        spell_alysrazor_blazing_power_summon() : SpellScriptLoader("spell_alysrazor_blazing_power_summon") { }

    private:
        class spell_alysrazor_blazing_power_summon_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_blazing_power_summon_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetOriginalCaster())
                {
                    if (caster->IsAIEnabled())
                    {
                        if (caster->GetAI()->GetData(TYPE_ALYSRAZOR_PHASE) == ALYSRAZOR_PHASE_GROUND)
                        {
                            float x, y, z;
                            GetHitDest()->GetPosition(x, y, z);
                            z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, MAX_GROUND_Z) + 1.5f;
                            GetHitDest()->Relocate(x, y, z);
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectLaunch += SpellEffectFn(spell_alysrazor_blazing_power_summon_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_alysrazor_blazing_power_summon_SpellScript();
        }
};

class spell_alysrazor_molten_feather_trigger : public SpellScriptLoader
{
    public:
        spell_alysrazor_molten_feather_trigger() : SpellScriptLoader("spell_alysrazor_molten_feather_trigger") { }

    private:
        class spell_alysrazor_molten_feather_trigger_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_alysrazor_molten_feather_trigger_AuraScript);

            void OnRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->SetPower(POWER_ALTERNATE_POWER, 0);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_alysrazor_molten_feather_trigger_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_MOD_INCREASE_SPEED, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_alysrazor_molten_feather_trigger_AuraScript();
        }
};

class spell_alysrazor_firestorm_filter : public SpellScriptLoader
{
    typedef boss_alysrazor::boss_alysrazorAI boss_alysrazorAI;

    class MeteorFilter
    {
        public:
            explicit MeteorFilter(boss_alysrazorAI::Meteors const & meteors, G3D::Vector3 casterPos)
                : _meteors(&meteors)
                , _casterPos(casterPos)
            { }

            bool operator()(WorldObject* unit) const
            {
                float x, y, z;
                unit->GetPosition(x, y, z);
                G3D::Vector3 _targetPos(x, y, z);
                G3D::Ray ray(_casterPos, (_targetPos - _casterPos).direction());
                float dist = 250.f;

                for (boss_alysrazorAI::Meteors::const_iterator itr = _meteors->begin(); itr != _meteors->end(); ++itr)
                    if ((*itr)->intersectRay(ray, dist, true, unit->GetPhaseMask()))
                        return true;

                return false;
            }

        private:
            boss_alysrazorAI::Meteors const * _meteors;
            G3D::Vector3 _casterPos;
    };

    public:
        spell_alysrazor_firestorm_filter() : SpellScriptLoader("spell_alysrazor_firestorm_filter") { }

        class spell_alysrazor_firestorm_filter_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_firestorm_filter_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (boss_alysrazorAI* alysrazorAI = dynamic_cast<boss_alysrazorAI*>(GetCaster()->GetAI()))
                    {
                        boss_alysrazorAI::Meteors meteors;
                        alysrazorAI->GetMeteors(meteors);
                        float x, y, z;
                        caster->GetPosition(x, y, z);
                        G3D::Vector3 casterPos(x, y, z);
                        targets.remove_if(MeteorFilter(meteors, casterPos));
                    }
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_firestorm_filter_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_firestorm_filter_SpellScript();
        }
};

// TODO: Hacky way to remove size of boss model from dest target selector
class spell_alysrazor_molting_normal : public SpellScriptLoader
{
    public:
        spell_alysrazor_molting_normal() : SpellScriptLoader("spell_alysrazor_molting_normal") { }

    private:
        class spell_alysrazor_molting_normal_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_molting_normal_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    float x, y, z;
                    float angle = frand(-M_PI, M_PI);
                    float dist = frand(3.f, 7.f);
                    x = caster->GetPositionX() + dist * std::cos(angle);
                    y = caster->GetPositionY() + dist * std::sin(angle);
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, MAX_GROUND_Z);
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_alysrazor_molting_normal_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_molting_normal_SpellScript();
        }
};

// TODO: Hacky way to remove size of boss model from dest target selector
class spell_alysrazor_molting_heroic : public SpellScriptLoader
{
    public:
        spell_alysrazor_molting_heroic() : SpellScriptLoader("spell_alysrazor_molting_heroic") { }

    private:
        class spell_alysrazor_molting_heroic_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_molting_heroic_SpellScript);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    float x, y, z;
                    float angle = caster->GetOrientation() + frand(-M_PI / 6, M_PI / 6);
                    float dist = frand(25.f, 50.f);
                    x = caster->GetPositionX() + dist * std::cos(angle);
                    y = caster->GetPositionY() + dist * std::sin(angle);
                    z = caster->GetMap()->GetHeight(caster->GetPhaseMask(), x, y, MAX_GROUND_Z);
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_alysrazor_molting_heroic_SpellScript::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_molting_heroic_SpellScript();
        }
};

class spell_alysrazor_barrel_roll_damage_spells : public SpellScriptLoader
{
    public:
        spell_alysrazor_barrel_roll_damage_spells(const char* scriptName, uint8 criteriaIndex)
            : SpellScriptLoader(scriptName)
            , _criteriaIndex(criteriaIndex)
        { }

    private:
        uint8 _criteriaIndex;

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

        public:
            aura_script_impl(uint8 criteriaIndex) : _criteriaIndex(criteriaIndex) { }

        private:
            uint8 _criteriaIndex;

            void InformBoss(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* alysrazor = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_ALYSRAZOR)))
                            if (alysrazor->IsAIEnabled())
                                alysrazor->GetAI()->SetData(TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + _criteriaIndex, DATA_ALYSRAZOR_BARREL_ROLL_CRITERIA_FAIL);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::InformBoss, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl(_criteriaIndex);
        }
};

class achievement_alysrazor_do_a_barrel_roll : public AchievementCriteriaScript
{
    public:
        achievement_alysrazor_do_a_barrel_roll() : AchievementCriteriaScript("achievement_alysrazor_do_a_barrel_roll") { }

        enum
        {
            CRITERIA_ID_BRUSHFIRE           = 17533,
            CRITERIA_ID_LAVA_SPEW           = 17535,
            CRITERIA_ID_INCENDIARY_CLOUD    = 17536,
            CRITERIA_ID_FIERY_TORNADO       = 17538,
        };

        bool OnCheck(uint32 criteriaId, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            uint8 criteriaIndex;

            switch (criteriaId)
            {
                case CRITERIA_ID_BRUSHFIRE:
                    criteriaIndex = CRITERIA_INDEX_BRUSHFIRE;
                    break;
                case CRITERIA_ID_LAVA_SPEW:
                    criteriaIndex = CRITERIA_INDEX_LAVA_SPEW;
                    break;
                case CRITERIA_ID_INCENDIARY_CLOUD:
                    criteriaIndex = CRITERIA_INDEX_INCENDIARY_CLOUD;
                    break;
                case CRITERIA_ID_FIERY_TORNADO:
                    criteriaIndex = CRITERIA_INDEX_FIERY_TORNADO;
                    break;
                default:
                    return false;
            }

            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ALYSRAZOR_BARREL_ROLL_CRITERIA + criteriaIndex));

            return false;
        }
};

class spell_alysrazor_burnout : public SpellScriptLoader
{
    public:
        spell_alysrazor_burnout() : SpellScriptLoader("spell_alysrazor_burnout") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = eventInfo.GetActionTarget();
                Unit* target = eventInfo.GetActor();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_1].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_1, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_alysrazor()
{
    new boss_alysrazor();
    new npc_alysrazor_herald_of_the_burning_end();
    new npc_alysrazor_molten_meteor();
    new npc_alysrazor_molten_boulder();
    new npc_alysrazor_majordomo_staghelm();
    new npc_alysrazor_molten_feather();
    new npc_alysrazor_volcano_fire_bunny();
    new npc_alysrazor_blazing_broodmother();
    new npc_alysrazor_molten_egg();
    new npc_alysrazor_voracious_hatchling();
    new npc_alysrazor_plump_lava_worm();
    new npc_alysrazor_blazing_talon_initiate();
    new npc_alysrazor_brushfire();
    new npc_alysrazor_fiery_tornado();
    new npc_alysrazor_blazing_talon_clawshaper();
    new npc_alysrazor_blazing_power();

    new spell_alysrazor_blazing_power_selector();
    new spell_alysrazor_blazing_power_prevention_aura_selector();
    new spell_alysrazor_volcano_eruption();
    new spell_alysrazor_molten_feather_aura_multi_cancel();
    new spell_alysrazor_molten_feather();
    new spell_alysrazor_blazing_power_update_wings();
    new spell_alysrazor_alysras_razor_trigger();
    new spell_alysrazor_fieroblast();
    new spell_alysrazor_gushing_wound();
    new spell_alysrazor_harsh_winds();
    new spell_alysrazor_blazing_power_summon();
    new spell_alysrazor_molten_feather_trigger();
    new spell_alysrazor_firestorm_filter();
    new spell_alysrazor_molting_normal();
    new spell_alysrazor_molting_heroic();
    new spell_alysrazor_barrel_roll_damage_spells("spell_alysrazor_barrel_roll_brushfire", CRITERIA_INDEX_BRUSHFIRE);
    new spell_alysrazor_barrel_roll_damage_spells("spell_alysrazor_barrel_roll_lava_spew", CRITERIA_INDEX_LAVA_SPEW);
    new spell_alysrazor_barrel_roll_damage_spells("spell_alysrazor_barrel_roll_incendiary_cloud", CRITERIA_INDEX_INCENDIARY_CLOUD);
    new spell_alysrazor_barrel_roll_damage_spells("spell_alysrazor_barrel_roll_fiery_tornado", CRITERIA_INDEX_FIERY_TORNADO);
    new spell_alysrazor_burnout();

    new achievement_alysrazor_do_a_barrel_roll();
}
