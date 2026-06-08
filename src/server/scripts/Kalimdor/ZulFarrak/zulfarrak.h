/* Copyright (C) 2006 - 2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
* This program is free software licensed under GPL version 2
* Please see the included DOCS/LICENSE.TXT for more information */

#ifndef DEF_ZF_H
#define DEF_ZF_H

#define DataHeader "ZF"

enum zfEntries
{
    ENTRY_ZUM_RAH       = 7271,
    ENTRY_BLY           = 7604,
    ENTRY_RAVEN         = 7605,
    ENTRY_ORO           = 7606,
    ENTRY_WEEGLI        = 7607,
    ENTRY_MURTA         = 7608,

    GO_END_DOOR         = 146084,
    GO_SHALLOW_GRAVE_1  = 128308,
    GO_SHALLOW_GRAVE_2  = 128403,

    EVENT_PYRAMID       = 1,
    EVENT_GAHZRILLA,
    EVENT_ZUM_RAH_ZOMBIES
};

enum DataTypes
{
    DATA_ZUM_RAH = 0
};

enum zfPyramidPhases
{
    PYRAMID_NOT_STARTED, //default
    PYRAMID_CAGES_OPEN, //happens in GO hello for cages
    PYRAMID_ARRIVED_AT_STAIR, //happens in Weegli's movementinform
    PYRAMID_WAVES,
    PYRAMID_MOVING_DOWN,
    PYRAMID_MINIBOSS,
    PYRAMID_KILLED_ALL_TROLLS,
    PYRAMID_FAILED
};

#endif