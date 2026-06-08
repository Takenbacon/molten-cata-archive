#ifndef Teleport_Book_h__
#define Teleport_Book_h__

#include "Define.h"
#include "SharedDefines.h"

// Gossip Message Colors
#define C_BLK "|cff000000" // Black
#define C_WHT "|cffffffff" // White
#define C_BLU "|cff00ccff" // Blue
#define C_GRN "|cff00ff00" // Green
#define C_DGR "|cff00aa00" // Dark Green
#define C_RED "|cffff0000" // Red
#define C_BRW "|cffffcc44" // Brown
#define C_YLW "|cffffff00" // Yellow
#define C_ORG "|cffff5500" // Orange
#define C_PNK "|cffff00ff" // Pink
#define C_PRL "|cff7700ff" // Purple

// Dismount spell
#define SPELL_DISMOUNT 61286

// Gossip Menu Icons
enum MenuIcon
{
    MI_CHT,    // White Chat Bubble
    MI_BAG,    // Brown Bag
    MI_WNG,    // Flight Wing 1
    MI_BOK,    // Book
    MI_WL1,    // Interaction Wheel 1
    MI_WL2,    // Interaction Wheel 2
    MI_CBG,    // Brown Bag With Yellow Dot
    MI_CHD,    // White Chat Bubble With Black Dots
    MI_TBD,    // Tabard
    MI_PVP,    // Two Swords
    MI_YDT,    // Flight Wing 2
};

// Page Senders
enum PageSender
{
//  ================================================================================
    SEND_MAIN,        // Pages accessed via Main Menu
//  ================================================================================
    SEND_TRAVEL,    // Travel Pages
//  ================================================================================
    SEND_TE_CITY,    // City Teleport
    SEND_TE_T_AZ,    // Azeroth Town Teleport
    SEND_TE_T_OL,    // Outland Town Teleport
    SEND_TE_T_NR,    // Northrend Town Teleport
    SEND_TE_D_AZ,    // Azeroth Dungeons Teleport
    SEND_TE_D_OL,    // Outland Dungeons Teleport
    SEND_TE_D_NR,    // Northrend Dungeons Teleport
    SEND_TE_PVP,    // PvP Teleport
    SEND_TE_VEND,    // Vendors Teleport
//  ================================================================================
    SEND_TRAIN,        // Trainers
//  ================================================================================
    SEND_PROF_PG,    // Professions Pages
    SEND_PROF,        // Professions Learn / Unlearn
//  ================================================================================
    SEND_ENCH_PG,    // Enchantments Page
    SEND_ENCH_1H,    // Enchant 1H Weapon
    SEND_ENCH_2H,    // Enchant 2H Weapon
    SEND_ENCH_BR,    // Enchant Bracers
    SEND_ENCH_CH,    // Enchant Chest
    SEND_ENCH_CL,    // Enchant Cloak
    SEND_ENCH_FT,    // Enchant Feet
    SEND_ENCH_GL,    // Enchant Gloves
    SEND_ENCH_HE,    // Enchant Head
    SEND_ENCH_LG,    // Enchant Legs
    SEND_ENCH_RN,    // Enchant Rings
    SEND_ENCH_SH,    // Enchant Shield
    SEND_ENCH_SO,    // Enchant Shoulders
    SEND_ENCH_WS,
    SEND_ENCH_RG,
//  ================================================================================
    SEND_SUPPORT,    // Character Support
//  ================================================================================
};

// Menu Pages
enum MenuPage
{
//  ================================================================================
    PG_MAIN,        // Main Page
//  ================================================================================
    PG_TRAVEL,        // Travel Page
    PG_CITY_T,        // City Travel
//  ================================================================================
    PG_TOWN_T,        // Town Travel
    PG_AZ_T,        // Azeroth Town Travel
    PG_AZ_F_P1,        // Azeroth Faction Towns Page 1
    PG_AZ_F_P2,
    PG_AZ_N,        // Azeroth Neutral Towns
    PG_OL_T,        // Outland Town Travel
    PG_OL_F,        // Outland Faction Towns Page
    PG_OL_N,        // Outland Neutral Towns Page
    PG_NR_T,        // Northrend Town Travel
    PG_NR_F_P1,        // Northrend Faction Towns Page 1
    PG_NR_F_P2,
    PG_NR_N_P1,        // Northrend Neutral Towns Page 1
    PG_NR_N_P2,
//  ================================================================================
    PG_PVP_T,        // PvP Travel
//  ================================================================================
    PG_D_AND_R,        // Dungeons And Raids
    PG_AZ_D_P1,        // Azeroth Dungeons Page 1
    PG_AZ_D_P2,
    PG_AZ_R,        // Azeroth Raids
    PG_OL_D_P1,        // Outland Dungeons Page 1
    PG_OL_D_P2,
    PG_OL_R,        // Outland Raids
    PG_NR_D_P1,        // Northrend Dungeons Page 1
    PG_NR_D_P2,
    PG_NR_R,        // Northrend Raids
//  ================================================================================
    PG_TRAIN,        // Trainers Page
//  ================================================================================
    PG_PROF,        // Professions Page
    PG_PROF_L,        // Learn Profession
    PG_PROF_U,        // Unlearn Profession
    PG_SESK_L,        // Learn Secondary Skill
    PG_SESK_U,        // Unlearn Secondary Skill
//  ================================================================================
    PG_VENDOR,        // Vendors Page
    PG_ENCHANT,        // Enchantments Page
//  ================================================================================
    PG_ENCH_1H,        // Enchant 1H Weapon
    PG_ENCH_2H,        // Enchant 2H Weapon
    PG_ENCH_BR,        // Enchant Bracers
    PG_ENCH_CH,        // Enchant Chest
    PG_ENCH_CL,        // Enchant Cloak
    PG_ENCH_FT,        // Enchant Feet
    PG_ENCH_GL,        // Enchant Gloves
    PG_ENCH_HE,        // Enchant Head
    PG_ENCH_LG,        // Enchant Legs
    PG_ENCH_RN,        // Enchant Rings
    PG_ENCH_SH,        // Enchant Shield
    PG_ENCH_SO,        // Enchant Shoulders
    PG_ENCH_WS,
    PG_ENCH_RG,
//  ================================================================================
    PG_SUPPORT,        // Support Page
//  ================================================================================
};

#endif
