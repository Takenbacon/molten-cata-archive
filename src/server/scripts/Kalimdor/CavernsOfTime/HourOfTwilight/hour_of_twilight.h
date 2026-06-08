#ifndef DEF_HOUR_OF_TWILIGHT_H
#define DEF_HOUR_OF_TWILIGHT_H

#define HoTScriptName "instance_hour_of_twilight"

uint32 const EncounterCount = 3;

enum DataTypes
{
    TYPE_ARCURION                       = 0,
    TYPE_ASIRA_DAWNSLAYER               = 1,
    TYPE_ARCHBISHOP_BENEDICTUS          = 2,
    TYPE_THRALL                         = 3,

    TYPE_SUMMONED_TRASH_ID              = 100,
    ACTION_ENCOUNTER_FAIL               = -1000,
    ACTION_THRALL_RELOAD                = -1001,

    // Arcurion
    TYPE_ARCURION_EVENT                 = 101,
    TYPE_ARCURION_MINION                = 102,
    TYPE_ARCURION_MINION_ATTACKER       = 103,

    ARCURION_EVENT_NOT_STARTED          = 0,
    ARCURION_EVENT_INTRO                = 1,
    ARCURION_EVENT_WAVE_1_SUMMONED      = 2,
    ARCURION_EVENT_WAVE_1_DONE          = 3,
    ARCURION_EVENT_WAVE_2_SUMMONED      = 4,
    ARCURION_EVENT_WAVE_2_DONE          = 5,
    ARCURION_EVENT_WAVE_3_SUMMONED      = 6,
    ARCURION_EVENT_WAVE_3_DONE          = 7,
    ARCURION_EVENT_ROAD_TO_ARCURION     = 8,
    ARCURION_EVENT_ARCURION             = 9,
    ARCURION_EVENT_ARCURION_FALL        = 10,
    ARCURION_EVENT_ARCURION_TO_ASIRA    = 11,
    ARCURION_EVENT_FROST_WALL_DESTROYED = 12,
    ARCURION_EVENT_DONE                 = 100,
    ARCURION_EVENT_ENGAGE_THRALL        = 101,
    ARCURION_EVENT_INITIALIZE           = 102,
    ARCURION_EVENT_FAIL                 = 103,

    // Asira
    TYPE_ASIRA_EVENT                    = 201,
    TYPE_ASIRA_MINION                   = 202,
    TYPE_ASIRA_DRAKE                    = 203,

    ASIRA_EVENT_NOT_STARTED             = 0,
    ASIRA_EVENT_START                   = 1,
    ASIRA_EVENT_AMBUSH_1_SUMMONED       = 2,
    ASIRA_EVENT_AMBUSH_1_DONE           = 3,
    ASIRA_EVENT_AMBUSH_2_SUMMONED       = 4,
    ASIRA_EVENT_AMBUSH_2_DONE           = 5,
    ASIRA_EVENT_AMBUSH_3_SUMMONED       = 6,
    ASIRA_EVENT_AMBUSH_3_DONE           = 7,
    ASIRA_EVENT_AMBUSH_4_SUMMONED       = 8,
    ASIRA_EVENT_AMBUSH_4_DONE           = 9,
    ASIRA_EVENT_DRAKE_FLY               = 10,
    ASIRA_EVENT_DRAKE_NEAR_ASIRA        = 11,
    ASIRA_EVENT_ASIRA                   = 12,
    ASIRA_EVENT_DONE                    = 100,
    ASIRA_EVENT_INITIALIZE              = 101,
    ASIRA_EVENT_FAIL                    = 102,
    ASIRA_EVENT_SUMMON_DRAKES           = 103,

    // Archbishop
    TYPE_ARCHBISHOP_EVENT               = 301,
    TYPE_ARCHBISHOP_FACELESS            = 302,
    TYPE_DARK_HAZE                      = 303,

    ARCHBISHOP_EVENT_NOT_STARTED        = 0,
    ARCHBISHOP_EVENT_START              = 1,
    ARCHBISHOP_EVENT_AMBUSH_1           = 2,
    ARCHBISHOP_EVENT_AMBUSH_1_DONE      = 3,
    ARCHBISHOP_EVENT_AMBUSH_2           = 4,
    ARCHBISHOP_EVENT_AMBUSH_2_DONE      = 5,
    ARCHBISHOP_EVENT_AMBUSH_3           = 6,
    ARCHBISHOP_EVENT_AMBUSH_3_DONE      = 7,
    ARCHBISHOP_EVENT_INTRO_DONE         = 8,
    ARCHBISHOP_EVENT_ARCHBISHOP         = 9,
    ARCHBISHOP_EVENT_DONE               = 100,
    ARCHBISHOP_EVENT_INITIALIZE         = 101,
    ARCHBISHOP_EVENT_FAIL               = 102,

    BLOOD_TYPE_SPAWNER                  = 1,
    BLOOD_TYPE_TARGET                   = 2,
    BLOOD_TYPE_TARGET_DISABLED          = 3,

    ACTION_FACELESS_AMBUSH              = -100,
};

template<class AI>
CreatureAI* GetHourOfTwilightAI(Creature* creature)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(HoTScriptName))
                return new AI(creature);
    return NULL;
}

#endif
