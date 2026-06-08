#ifndef DEF_DEADMINES_H
#define DEF_DEADMINES_H

#define DMScriptName "instance_deadmines"

enum Data
{
    TYPE_GLUBTOK                                    = 0,
    TYPE_HELIX_GEARBREAKER                          = 1,
    TYPE_FOE_REAPER_5000                            = 2,
    TYPE_ADMIRA_RIPSNARL                            = 3,
    TYPE_CAPTAIN_COOKIE                             = 4,
    TYPE_VANESSA_VANCLEEF                           = 5,
    MAX_BOSS_ENCOUNTER                              = 6,

    TYPE_NIGHTMARES_EVENT                           = 7,

    NIGHTMARES_EVENT_NOT_STARTED                    = 0,
    NIGHTMARES_EVENT_INTRO                          = 1,
    NIGHTMARES_EVENT_INTRO_DONE                     = 2,
    NIGHTMARES_EVENT_STEAM_VALVE_ACTIVATED          = 3,
    NIGHTMARES_EVENT_NIGHTMARES                     = 4,
    NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE              = 5,
    NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_SPEACH_DONE  = 6,
    NIGHTMARES_EVENT_GLUBTOK_NIGHTMARE_DONE         = 7,
    NIGHTMARES_EVENT_HELIX_NIGHTMARE                = 8,
    NIGHTMARES_EVENT_HELIX_NIGHTMARE_SPEACH_DONE    = 9,
    NIGHTMARES_EVENT_HELIX_NIGHTMARE_DONE           = 10,
    NIGHTMARES_EVENT_REAPER_NIGHTMARE               = 11,
    NIGHTMARES_EVENT_REAPER_NIGHTMARE_DONE          = 12,
    NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE             = 13,
    NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_SPEACH_DONE = 14,
    NIGHTMARES_EVENT_RIPSNARL_EMME                  = 15,
    NIGHTMARES_EVENT_RIPSNARL_EMME_DONE             = 16,
    NIGHTMARES_EVENT_RIPSNARL_ERIK                  = 17,
    NIGHTMARES_EVENT_RIPSNARL_ERIK_DONE             = 18,
    NIGHTMARES_EVENT_RIPSNARL_CALISSA               = 19,
    NIGHTMARES_EVENT_RIPSNARL_NIGHTMARE_DONE        = 20,
    NIGHTMARES_EVENT_FAIL                           = 21,
    NIGHTMARES_EVENT_DONE                           = 22,

    TYPE_ENGINEER_RUN                               = 9,
    TYPE_INVESTIGATOR_ID                            = 10,

    ACTION_ENGINEER_START_RUN                       = -100,
};

enum Creatures
{
    BOSS_GLUBTOK                = 47162,
    BOSS_HELIX                  = 47296,
    BOSS_FOE_REAPER_5000        = 43778,
    BOSS_CAPTAIN_COOKIE         = 47739,
};

template<class AI, typename... Arguments>
CreatureAI* GetDeadminesAI(Creature* creature, Arguments&... args)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(DMScriptName))
                return new AI(creature, args...);
    return NULL;
}

#endif
