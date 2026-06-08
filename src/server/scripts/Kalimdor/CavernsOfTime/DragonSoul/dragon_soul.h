#ifndef DRAGON_SOUL_H_
#define DRAGON_SOUL_H_

#include "SpellAuras.h"
#include "Unit.h"

#define DSScriptName "instance_dragon_soul"

enum EncounterData
{
    TYPE_MORCHOK                    = 0,
    TYPE_WARLORD_ZONOZZ             = 1,
    TYPE_YORSAHJ_THE_UNSLEEPING     = 2,
    TYPE_HAGARA_THE_STORMBINDER     = 3,
    TYPE_ULTRAXION                  = 4,
    TYPE_WARMASTER_BLACKHORN        = 5,
    TYPE_SPINE_OF_DEATHWING         = 6,
    TYPE_MADNESS_OF_DEATHWING       = 7,
    MAX_BOSS_ENCOUNTER              = 8,
    TYPE_HAGARA_INTRO_EVENT         = 9,
    TYPE_HAGARA_OUTRO_EVENT         = 10,
    TYPE_ULTRAXION_INTRO_EVENT      = 11,
    TYPE_ULTRAXION_OUTRO_EVENT      = 12,
    TYPE_ULTRAXION_THRALL           = 13,
    TYPE_ULTRAXION_ALEXSTRASZA      = 14,
    TYPE_ULTRAXION_YSERA            = 15,
    TYPE_ULTRAXION_KALECGOS         = 16,
    TYPE_ULTRAXION_NOZDORMU         = 17,
    TYPE_ULTRAXION_DRAGON_SOUL      = 18,
    TYPE_ULTRAXION_GAUNTLET         = 19,
    TYPE_SKYFIRE_GUID               = 20,
    TYPE_WYRMREST_DEATHWING_ID      = 21,
    TYPE_POWER_OF_THE_ASPECTS       = 22,
    TYPE_ACHIEVEMENT_DATA           = 23,
    TYPE_GREATER_CACHE              = 24,
    TYPE_JUMP_PAD                   = 25, // 25-30

    TYPE_ACTIVE_ASPECT_GUID         = 100,
    TYPE_ACTIVE_PLATFORM_GUID       = 101,
    TYPE_WARDEN_GORATH              = 102,
    TYPE_WARDEN_SHUMA               = 103,
    TYPE_TYRYGOSA                   = 104
};

enum EventMisc
{
    TYPE_PORTAL_ID                  = 10,
};

namespace DragonSoul
{
    inline void RemoveAllAurasFromCreature(Unit* me, uint32 exceptAuraEntry = 0)
    {
        // don't remove auras with attribute SPELL_ATTR0_CANT_CANCEL
        Unit::AuraApplicationMap& appliedAuras = me->GetAppliedAuras();
        for (Unit::AuraApplicationMap::iterator iter = appliedAuras.begin(); iter != appliedAuras.end();)
        {
            Aura const* aura = iter->second->GetBase();

            if ((aura->IsPermanent() && aura->IsDeathPersistent() && aura->GetSpellInfo()->Attributes & SPELL_ATTR0_CANT_CANCEL)
                || (exceptAuraEntry && aura->GetId() == exceptAuraEntry))
                ++iter;
            else
                me->_UnapplyAura(iter, AURA_REMOVE_BY_DEFAULT);
        }

        Unit::AuraMap& auras = me->GetOwnedAuras();
        for (Unit::AuraMap::iterator iter = auras.begin(); iter != auras.end();)
        {
            Aura* aura = iter->second;
            if ((aura->IsPermanent() && aura->IsDeathPersistent() && aura->GetSpellInfo()->Attributes & SPELL_ATTR0_CANT_CANCEL)
                || (exceptAuraEntry && aura->GetId() == exceptAuraEntry))
                ++iter;
            else
                me->RemoveOwnedAura(iter, AURA_REMOVE_BY_DEFAULT);
        }
    }
}

template<class AI, typename... Arguments>
CreatureAI* GetDragonSoulAI(Creature* creature, Arguments&... args)
{
    if (InstanceMap* instance = creature->GetMap()->ToInstanceMap())
        if (instance->GetInstanceScript())
            if (instance->GetScriptId() == sObjectMgr->GetScriptId(DSScriptName))
                return new AI(creature, args...);
    return NULL;
}

#endif
