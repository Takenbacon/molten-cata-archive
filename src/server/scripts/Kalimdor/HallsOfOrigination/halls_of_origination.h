#ifndef HALLS_OF_ORIGINATION_H
#define HALLS_OF_ORIGINATION_H

#include "Define.h"

#define HoOScriptName "instance_halls_of_origination"

enum Data
{
    DATA_FLAME_WARDEN,
    DATA_WATER_WARDEN,
    DATA_AIR_WARDEN,
    DATA_EARTH_WARDEN,
    DATA_ANRAPHET,
    DATA_ANHUUR,
    DATA_PTAH,
    DATA_ISISET,
    DATA_AMMUNAE,
    DATA_SETESH,
    DATA_RAJH,
    MAX_BOSS_ENCOUNTER,
    DATA_BRANN,
    DATA_GO_ANRAPHET_DOOR_1,
    DATA_START_EVENT,

    TYPE_CONTROLLER_OPTION  = 100,
};

enum GameObjectIds
{
    GO_ANRAPHET_DOOR_1          = 202313,
    GO_ANRAPHET_DOOR_2          = 202314,
    GO_LIGHT_MACHINE_1          = 207374,
    GO_LIGHT_MACHINE_2          = 207375,
    GO_LIGHT_MACHINE_3          = 207376,
    GO_LIGHT_MACHINE_4          = 207377,
    GO_LASER_1                  = 207662,
    GO_LASER_2                  = 207663,
    GO_LASER_3                  = 207664,
    GO_LASER_4                  = 207665,
    GO_FLAME_ORB                = 207726,
    GO_ELEVATOR                 = 207547,
};

enum CreatureIds
{
    // Dungeon Bosses
    BOSS_TEMPLE_GUARDIAN_ANHUUR = 39425,
    BOSS_EARTHRAGER_PTAH        = 39428,
    BOSS_ANRAPHET               = 39788,
    BOSS_ISISET                 = 39587,
    BOSS_AMMUNAE                = 39731,
    BOSS_SETESH                 = 39732,
    BOSS_RAJH                   = 39378,
    NPC_WATER_WARDEN            = 39802,
    NPC_AIR_WARDEN              = 39803,
    NPC_EARTH_WARDEN            = 39801,
    NPC_FLAME_WARDEN            = 39800,
    NPC_BRANN_BRONZEBEARD       = 39908,
};

#endif
