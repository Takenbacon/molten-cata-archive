#ifndef DEF_ENDTIME_H
#define DEF_ENDTIME_H

#define ETScriptName "instance_end_time"

enum Misc
{
    TYPE_ECHO_OF_BAINE                      = 0,
    TYPE_ECHO_OF_JAINA                      = 1,
    TYPE_ECHO_OF_SYLVANAS                   = 2,
    TYPE_ECHO_OF_TYRANDE                    = 3,
    TYPE_MUROZOND                           = 4,
    MAX_BOSS_ENCOUNTER                      = 5,
    TYPE_HOURGLASS_OF_TIME                  = 6,
    TYPE_ECHO_OF_TYRANDE_INTRO              = 7,
    TYPE_STAFF_USED                         = 8,
    TYPE_END_TIME_PLAYER_GUID               = 9,
    TYPE_END_TIME_NOZDORMU_ID               = 10,
    TYPE_END_TIME_TRIGGER                   = 11,
    TYPE_ECHO_OF_JAINA_INTRO                = 12,
    TYPE_ECHO_OF_TYRANDE_INTRO_PROGRESS     = 13,

    TYPE_ECHO_OF_BAINE_LOCK                 = 101,
    TYPE_ECHO_OF_JAINA_LOCK                 = 102,
    TYPE_ECHO_OF_SYLVANAS_LOCK              = 103,
    TYPE_ECHO_OF_TYRANDE_LOCK               = 104,
    TYPE_MUROZOND_LOCK                      = 105,

    DATA_LOCKED                             = 0,
    DATA_UNLOCKED                           = 1,

    ACTION_TYRANDE_START_INTRO_EVENT        = -101,
    ACTION_TYRANDE_ACHIEVEMENT_FAIL         = -102,
    ACTION_JAINA_START_INTRO_EVENT          = -103,
    ACTION_JAINA_DONE_INTRO_EVENT           = -104,
    ACTION_BOSS_UNLOCKED                    = -105,
    ACTION_TRIGGER_ALURMI                   = -106,
    ACTION_TRIGGER_ALURMI_EXTRA             = -107,
    ACTION_MUROZOND_ENCOUNTER_IN_PROGRESS   = -108,
    ACTION_MUROZOND_ENCOUNTER_DONE          = -109,

    QUEST_ARCHIVAL_PURPOSES                 = 30097,
    QUEST_DOCUMENTING_THE_TIMEWAYS          = 30104,

    NOZDORMU_AT_BAINE                       = 0,
    NOZDORMU_AT_JAINA                       = 1,
    NOZDORMU_AT_SYLVANAS                    = 2,
    NOZDORMU_AT_TYRANDE                     = 3,
    NOZDORMU_AT_MUROZOND                    = 4,
    NOZDORMU_AT_START                       = 5,
};

template<class AI, typename... Arguments>
CreatureAI* GeEndTimeAI(Creature* creature, Arguments&... args)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(ETScriptName))
                return new AI(creature, args...);
    return NULL;
}

#endif