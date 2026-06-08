#ifndef DEF_SHADOWFANG_H
#define DEF_SHADOWFANG_H

#define SKScriptName "instance_shadowfang_keep"

enum
{
    TYPE_BARON_ASHBURY                      = 0,
    TYPE_BARON_SILVERLAINE                  = 1,
    TYPE_COMMANDER_SPRINGVALE               = 2,
    TYPE_LORD_WALDEN                        = 3,
    TYPE_LORD_GODFREY                       = 4,
    MAX_BOSS_ENCOUNTER                      = 5,

    TYPE_CROMUSH                            = 6,
    TYPE_IVAR                               = 7,

    TYPE_GARGOYLE_FG                        = 100,
    TYPE_GARGOYLE_SG                        = 101,
    TYPE_SHADOWFANG_EVENT                   = 102,

    SHADOWFANG_EVENT_NOT_STARTED            = 0,
    SHADOWFANG_EVENT_ASHBURY_OUTRO          = 1,
    SHADOWFANG_EVENT_ASHBURY_DOOR_OPENED    = 2,
    SHADOWFANG_EVENT_SILVERLAINE_OUTRO      = 3,
    SHADOWFANG_EVENT_SPRINGVALE_INTRO       = 4,
    SHADOWFANG_EVENT_SPRINGVALE_OUTRO       = 5,
    SHADOWFANG_EVENT_SPRINGVALE_BRIDGE      = 6,
    SHADOWFANG_EVENT_SPRINGVALE_BRIDGE_DONE = 7,
    SHADOWFANG_EVENT_WALDEN_DOOR_OPENED     = 8,
    SHADOWFANG_EVENT_WALDEN_INTRO           = 9,
    SHADOWFANG_EVENT_WALDEN_OUTRO           = 10,
    SHADOWFANG_EVENT_WALDEN_OUTRO_DONE      = 11,
    SHADOWFANG_EVENT_GODGREY_INTRO          = 12,
    SHADOWFANG_EVENT_GODGREY_DOOR_OPENED    = 13,
};

template<class AI, typename... Arguments>
CreatureAI* GetShadowfangAI(Creature* creature, Arguments&... args)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(SKScriptName))
                return new AI(creature, args...);
    return NULL;
}

#endif
