#ifndef DEF_WELL_OF_ETERNITY_H
#define DEF_WELL_OF_ETERNITY_H

#define WoEScriptName "instance_well_of_eternity"

uint32 const EncounterCount = 3;

enum DataTypes
{
    TYPE_PEROTHARN                          = 0,
    TYPE_QUEEN_AZSHARA                      = 1,
    TYPE_MANNOROTH                          = 2,

    TYPE_TROUBLEMAKER_GUID                  = 101,
    TYPE_ILLIDAN_HUNTING                    = 102,
    TYPE_PATH_LEFT_STATUS                   = 103,
    TYPE_PATH_CENTER_STATUS                 = 104,
    TYPE_PATH_RIGHT_STATUS                  = 105,

    TYPE_LEGION_DEMON_ID                    = 106,
    TYPE_LEGION_PORTAL_ID                   = 107,
    TYPE_PORTAL_GUARD_SLAIN_ID              = 108,
    TYPE_PORTAL_L_STATE                     = 109,
    TYPE_PORTAL_C_STATE                     = 110,
    TYPE_PORTAL_R_STATE                     = 111,

    TYPE_PORTAL_REMOVE_LOCK_ID              = 112,
    TYPE_DEACTIVATE_CRYSTAL_ID              = 113,
    TYPE_DESTROYED_CRYSTAL_ID               = 114,
    TYPE_GUARDIAN_DEMON_ESCAPE_ID           = 115,

    TYPE_ILLIDAN_HUNTING_EVENT              = 116,

    TYPE_LEGION_DEMON_DOOR_GUARD_ID         = 117,
    TYPE_SLAIN_DEMON_DOOR_GUARD_ID          = 118,
    TYPE_PEROTHARN_ENTRANCE_INTRO           = 119,
    TYPE_FIRE_WALL_LAST_PORTAL              = 120,
    TYPE_PAUSE_AT_SECOND_PORTAL             = 121,

    TYPE_DOOMGUARD_ANNIHILATOR              = 122,
    TYPE_DOOMGUARD_ANNIHILATOR_ATTACKER     = 123,
    TYPE_MANNOROTH_EVENT                    = 124,
    TYPE_MANNOROTH_EVENT_RELOAD             = 125,
    TYPE_MANNOROTH_MALFURION                = 126,
    TYPE_MANNOROTH_LLIDAN                   = 127,
    TYPE_MANNOROTH_TYRANDE                  = 128,
    TYPE_MANNOROTH_DOOMBRINGER              = 129,
    TYPE_MANNOROTH_VAROTHEN                 = 130,

    MANNOROTH_EVENT_NOT_STARTED             = 0,
    MANNOROTH_EVENT_INTRO                   = 1,
    MANNOROTH_EVENT_ANNIHILATORS            = 2,
    MANNOROTH_EVENT_DOOMBRINGER             = 3,
    MANNOROTH_EVENT_SHADOWBATS              = 4,
    MANNOROTH_EVENT_VAROTHEN                = 5,
    MANNOROTH_EVENT_MANNOROTH               = 6,
    MANNOROTH_EVENT_MANNOROTH_PHASE_2       = 7,
    MANNOROTH_EVENT_DONE                    = 8,
    MANNOROTH_EVENT_INITIALIZE              = 101,
    MANNOROTH_EVENT_ANNIHILATORS_SPECIAL    = 102,
    MANNOROTH_EVENT_FAIL                    = 103,

    DATA_LEGION_DEMON_C_L                   = 1,
    DATA_LEGION_DEMON_C_R                   = 2,
    DATA_LEGION_DEMON_L_R                   = 3,
    DATA_LEGION_DEMON_L_L                   = 4,
    DATA_LEGION_DEMON_R_R                   = 5,
    DATA_LEGION_DEMON_R_L                   = 6,

    PATH_STATE_OPEN                         = 1,
    PATH_STATE_CLOSED                       = 0,

    DATA_PORTAL_UNPROTECTED                 = 0,
    DATA_PORTAL_PROTECTED                   = 1,

    DATA_FIRST_FIRE_WALL_GUARD              = 0,
    DATA_SECOND_FIRE_WALL_GUARD             = 1,

    ACTION_PORTAL_CLOSED                    = -101,
    ACTION_PLAYERS_DIED                     = -102,
    ACTION_ALL_PORTALS_CLOSED               = -103,
    ACTION_ILLIDAN_HUNTING_EVENT_RELOAD     = -104,
    ACTION_INIT_PRE_FIGHT                   = -105,
    ACTION_PEROTHARN_DIED                   = -106,
    ACTION_MANNOROTH_EVENT_FAIL             = -107,
    ACTION_MANNOROTH_EVENT_RELOAD           = -108,
    ACTION_MANNOROTH_NETHER_PORTAL          = -109,

    ILLIDAN_HUNTING_NOT_STARTED             = 0,
    ILLIDAN_HUNTING_INIT_NOZDORMU           = 1,
    ILLIDAN_HUNTING_INIT_PEROTHARN          = 2,
    ILLIDAN_HUNTING_INIT_ILLIDAN            = 3,
    ILLIDAN_HUNTING_IN_PROGRESS             = 4,
    ILLIDAN_HUNTING_FIRST_PORTAL            = 5,
    ILLIDAN_HUNTING_SECOND_PORTAL           = 6,
    ILLIDAN_HUNTING_THIRD_PORTAL_FIRE_WALL  = 7,
    ILLIDAN_HUNTING_THIRD_PORTAL            = 8,
    ILLIDAN_HUNTING_DONE                    = 9,
    ILLIDAN_HUNTING_RELOAD                  = 10,

    QUEST_DOCUMENTING_THE_TIMEWAYS          = 30104,
};

template<class AI, typename... Arguments>
CreatureAI* GetWellOfEternityAI(Creature* creature, Arguments&... args)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(WoEScriptName))
                return new AI(creature, args...);
    return NULL;
}

#endif
