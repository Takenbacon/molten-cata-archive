/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#define ERUPTION_INITIAL_TIME       2500
#define ERUPTION_TIME_DIST_FACTOR   80

#include "InstanceScript.h"
#include "onyxias_lair.h"

struct EruptionTimeSorter {
    bool operator()(std::pair<ObjectGuid, uint32> &left, std::pair<ObjectGuid, uint32> &right) const {
        return left.second < right.second;
    }
};

class DelayEventWhelpSpawnAnim : public BasicEvent
{
public:
    DelayEventWhelpSpawnAnim(Creature* creature) : me(creature) { }

private:
    bool Execute(uint64 /*time*/, uint32 /*diff*/)
    {
        if (GameObject* egg = me->FindNearestGameObject(GO_WHELP_EGG, 20.0f))
        {
            egg->SendCustomAnim(0);
            egg->SetRespawnTime(60);
            egg->UpdateObjectVisibility();
        }

        me->CastSpell(me, SPELL_WHELP_SPAWN_EFFECT);
        me->SetInCombatWithZone();
        return true;
    }

private:
    Creature* me;
};

class instance_onyxias_lair : public InstanceMapScript
{
public:
    instance_onyxias_lair() : InstanceMapScript("instance_onyxias_lair", 249) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_onyxias_lair_InstanceMapScript(map);
    }

    struct instance_onyxias_lair_InstanceMapScript : public InstanceScript
    {
        instance_onyxias_lair_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(EncounterCount);

            manyWhelpsCounter = 0;
            onyxiaLiftoffTimer = 0;
            eruptionTimer = 0;

            achievManyWhelpsHandleIt = false;
            achievSheDeepBreathMore = true;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_ONYXIA:
                    OnyxiaGUID = creature->GetGUID();
                    break;
                case NPC_WHELP:
                    creature->m_Events.AddEvent(new DelayEventWhelpSpawnAnim(creature), creature->m_Events.CalculateTime(400));
                    ++manyWhelpsCounter;
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            if (go->GetGOInfo()->trap.spellId == 17731)
            {
                FloorEruptionGUIDs.push_back(go->GetGUID());
                return;
            }

            switch (go->GetEntry())
            {
                case GO_WHELP_SPAWNER:
                    go->CastSpell((Unit*)0, SPELL_SUMMON_ONYXIA_WHELP);
                    break;
            }
        }

        void FloorEruption()
        {
            if (FloorEruptionGUIDs.empty())
                return;

            FloorEruptionTimes.clear();

            if (Creature* onyxia = instance->GetCreature(OnyxiaGUID))
            {
                for (auto& guid : FloorEruptionGUIDs)
                {
                    if (GameObject* floor = instance->GetGameObject(guid))
                    {
                        float dist = floor->GetDistance2d(onyxia);
                        uint32 time = ERUPTION_INITIAL_TIME + uint32(dist * ERUPTION_TIME_DIST_FACTOR);
                        FloorEruptionTimes.push_back(std::make_pair(floor->GetGUID(), time));
                    }
                }

                FloorEruptionTimes.sort(EruptionTimeSorter());

                eruptionTimer = 1;
            }
        }

        bool SetBossState(uint32 type, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            if (type == DATA_ONYXIA)
            {
                switch (state)
                {
                    case NOT_STARTED:
                        SetData(DATA_ONYXIA_ERUPTION, FAIL);
                        SetData(DATA_MANY_WHELPS_COUNT, FAIL);
                        SetData(DATA_SHE_DEEP_BREATH_MORE, FAIL);
                        break;
                    case IN_PROGRESS:
                        SetData(DATA_SHE_DEEP_BREATH_MORE, IN_PROGRESS);
                        break;
                    case DONE:
                        SetData(DATA_ONYXIA_ERUPTION, DONE);
                        break;
                }
            }

            return true;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case DATA_ONYXIA_PHASE:
                    if (data == PHASE_TWO)
                    {
                        onyxiaLiftoffTimer = 10000;
                        achievManyWhelpsHandleIt = false;
                        manyWhelpsCounter = 0;
                    }
                    break;
                case DATA_ONYXIA_ERUPTION:
                    switch (data)
                    {
                        case IN_PROGRESS:
                            FloorEruption();
                            break;
                        case FAIL:
                        case DONE:
                            eruptionTimer = 0;
                            break;
                    }
                    break;
                case DATA_SHE_DEEP_BREATH_MORE:
                    switch (data)
                    {
                        case IN_PROGRESS:
                            achievSheDeepBreathMore = true;
                            break;
                        case FAIL:
                            achievSheDeepBreathMore = false;
                            break;
                    }
                    break;
                case DATA_MANY_WHELPS_COUNT:
                    switch (data)
                    {
                        case FAIL:
                            achievManyWhelpsHandleIt = false;
                            manyWhelpsCounter = 0;
                            break;
                    }
                    break;
            }
        }

        void Update(uint32 diff) override
        {
            if (GetBossState(DATA_ONYXIA) == IN_PROGRESS)
            {
                if (onyxiaLiftoffTimer)
                {   
                    if (onyxiaLiftoffTimer <= diff)
                    {
                        onyxiaLiftoffTimer = 0;

                        if (manyWhelpsCounter >= 50)
                            achievManyWhelpsHandleIt = true;
                    }
                    else
                        onyxiaLiftoffTimer -= diff;
                }

                if (eruptionTimer)
                {
                    for (auto itr = FloorEruptionTimes.begin(); itr != FloorEruptionTimes.end();)
                    {
                        if (itr->second && itr->second < eruptionTimer)
                        {
                            if (GameObject* floor = instance->GetGameObject(itr->first))
                            {
                                floor->SendCustomAnim(floor->GetGoAnimProgress());
                                floor->CastSpell(NULL, instance->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? 17731 : 69294);
                            }

                            itr = FloorEruptionTimes.erase(itr);
                        }
                        else
                            ++itr;
                    }
                    
                    eruptionTimer = FloorEruptionTimes.empty() ? 0 : eruptionTimer + diff;
                }
            }
        }

        bool CheckAchievementCriteriaMeet(uint32 criteriaId, Player const* /*source*/, Unit const* /*target = NULL*/, uint32 /*miscValue1 = 0*/) override
        {
            switch (criteriaId)
            {
                case ACHIEV_CRITERIA_MANY_WHELPS_10_PLAYER:  // Criteria for achievement 4403: Many Whelps! Handle It! (10 player) Hatch 50 eggs in 10s
                case ACHIEV_CRITERIA_MANY_WHELPS_25_PLAYER:  // Criteria for achievement 4406: Many Whelps! Handle It! (25 player) Hatch 50 eggs in 10s
                    return achievManyWhelpsHandleIt;
                case ACHIEV_CRITERIA_DEEP_BREATH_10_PLAYER:  // Criteria for achievement 4404: She Deep Breaths More (10 player) Everybody evade Deep Breath
                case ACHIEV_CRITERIA_DEEP_BREATH_25_PLAYER:  // Criteria for achievement 4407: She Deep Breaths More (25 player) Everybody evade Deep Breath
                    return achievSheDeepBreathMore;
            }

            return false;
        }

    private:
        ObjectGuid OnyxiaGUID;
        GuidVector FloorEruptionGUIDs;
        std::list<std::pair<ObjectGuid, uint32>> FloorEruptionTimes;
        uint32 eruptionTimer;
        uint32 manyWhelpsCounter;
        uint32 onyxiaLiftoffTimer;
        bool achievManyWhelpsHandleIt;
        bool achievSheDeepBreathMore;
    };
};

void AddSC_instance_onyxias_lair()
{
    new instance_onyxias_lair();
}
