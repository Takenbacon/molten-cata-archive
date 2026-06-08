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

#include "arcatraz.h"
#include "MoveSplineInit.h"

DoorData const doorData[] =
{
    { GO_CONTAINMENT_CORE_SECURITY_FIELD_ALPHA, DATA_SOCCOTHRATES,  DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_CONTAINMENT_CORE_SECURITY_FIELD_BETA,  DATA_DALLIAH,       DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 0,                                        0,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE } // END
};

enum eEvents : uint32
{
    EVENT_PROTEREAN_HORROR      = 1,
    EVENT_PROTEREAN_NIGHTMARE   = 2
};

static const Position aProtereanSummon = { 218.28f, -141.78f, -10.1f, 1.41f };
static const Position aProtereanWp[] = 
{
    { 208.8f, -129.2f, -10.f },
    { 202.52f, -118.9f, -10.f },
    { 203.2f, -23.7f, -10.f },
    { 190.17f, -4.2f, -9.5f },
    { 165.5f, -0.01f, -10.f },
    { 106.27f, 0.43f, -10.17f }
};

class instance_arcatraz : public InstanceMapScript
{
    public:
        instance_arcatraz() : InstanceMapScript(ArcatrazScriptName, 552) { }

        struct instance_arcatraz_InstanceMapScript : public InstanceScript
        {
            instance_arcatraz_InstanceMapScript(Map* map) : InstanceScript(map), m_introDone(0)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);

                ConversationState = NOT_STARTED;

                StasisPodStates.fill(NOT_STARTED);
            }

            void InitializeAfterLoad() override
            {
                if (!m_introDone)
                {
                    m_mEvents.ScheduleEvent(EVENT_PROTEREAN_HORROR, 2000);
                    m_mEvents.ScheduleEvent(EVENT_PROTEREAN_NIGHTMARE, 4000);
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_DALLIAH:
                        DalliahGUID = creature->GetGUID();
                        break;
                    case NPC_SOCCOTHRATES:
                        SoccothratesGUID = creature->GetGUID();
                        break;
                    case NPC_MELLICHAR:
                        MellicharGUID = creature->GetGUID();
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_CONTAINMENT_CORE_SECURITY_FIELD_ALPHA:
                    case GO_CONTAINMENT_CORE_SECURITY_FIELD_BETA:
                        AddDoor(go, true);
                        break;
                    case GO_STASIS_POD_ALPHA:
                        StasisPodGUIDs[0] = go->GetGUID();
                        break;
                    case GO_STASIS_POD_BETA:
                        StasisPodGUIDs[1] = go->GetGUID();
                        break;
                    case GO_STASIS_POD_DELTA:
                        StasisPodGUIDs[2] = go->GetGUID();
                        break;
                    case GO_STASIS_POD_GAMMA:
                        StasisPodGUIDs[3] = go->GetGUID();
                        break;
                    case GO_STASIS_POD_OMEGA:
                        StasisPodGUIDs[4] = go->GetGUID();
                        break;
                    case GO_WARDENS_SHIELD:
                        WardensShieldGUID = go->GetGUID();
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_CONTAINMENT_CORE_SECURITY_FIELD_ALPHA:
                    case GO_CONTAINMENT_CORE_SECURITY_FIELD_BETA:
                        AddDoor(go, false);
                        break;
                    default:
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_WARDEN_1:
                    case DATA_WARDEN_2:
                    case DATA_WARDEN_3:
                    case DATA_WARDEN_4:
                    case DATA_WARDEN_5:
                        if (data == IN_PROGRESS)
                            HandleGameObject(StasisPodGUIDs[type - DATA_WARDEN_1], true);
                        StasisPodStates[type - DATA_WARDEN_1] = uint8(data);
                        break;
                    case DATA_CONVERSATION:
                        ConversationState = uint8(data);
                        break;
                    case DATA_INTRO:
                        m_introDone = uint8(data);
                        break;
                    default:
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_WARDEN_1:
                    case DATA_WARDEN_2:
                    case DATA_WARDEN_3:
                    case DATA_WARDEN_4:
                    case DATA_WARDEN_5:
                        return StasisPodStates[type - DATA_WARDEN_1];
                    case DATA_CONVERSATION:
                        return ConversationState;
                    case DATA_INTRO:
                        return m_introDone;
                    default:
                        break;
                }
                return 0;
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                    case DATA_DALLIAH:
                        return DalliahGUID;
                    case DATA_SOCCOTHRATES:
                        return SoccothratesGUID;
                    case DATA_MELLICHAR:
                        return MellicharGUID;
                    case DATA_WARDENS_SHIELD:
                        return WardensShieldGUID;
                    default:
                        break;
                }
                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_HARBINGER_SKYRISS:
                        if (state == NOT_STARTED || state == FAIL)
                        {
                            SetData(DATA_WARDEN_1, NOT_STARTED);
                            SetData(DATA_WARDEN_2, NOT_STARTED);
                            SetData(DATA_WARDEN_3, NOT_STARTED);
                            SetData(DATA_WARDEN_4, NOT_STARTED);
                            SetData(DATA_WARDEN_5, NOT_STARTED);
                        }
                        break;
                    default:
                        break;
                }
                return true;
            }

            void Update(uint32 uiDiff) override
            {
                m_mEvents.Update(uiDiff);

                if (uint32 eventId = m_mEvents.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_PROTEREAN_HORROR:
                    case EVENT_PROTEREAN_NIGHTMARE:
                    {
                        if (m_introDone)
                            return;

                        if (Creature* pCreature = instance->SummonCreature(eventId == 2 ? 20864 : 20865, aProtereanSummon, NULL, 4000 + rand() % 7000))
                        {
                            pCreature->ToTempSummon()->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                            pCreature->DespawnOrUnsummon(60000);
                            // No way we need more than this really

                            Movement::MoveSplineInit init(pCreature);

                            init.SetSmooth();

                            for (int i = 0; i < 6; ++i)
                            {
                                G3D::Vector3 vertice(aProtereanWp[i].GetPositionX(), aProtereanWp[i].GetPositionY(), aProtereanWp[i].GetPositionZ());

                                if (i == 3)
                                {
                                    vertice.x += frand(-5.f, 5.f);
                                    vertice.y += frand(-5.f, 5.f);
                                }
                                init.Path().push_back(vertice);
                            }

                            init.SetVelocity(8.f);
                            init.Launch();
                        }
                        m_mEvents.ScheduleEvent(eventId, eventId == 2 ? 24000 + rand() % 4000 : 4000 + rand() % 1000);
                    }
                    break;
                    }
                }
            }
            
            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << m_introDone << ' ';
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> m_introDone;
            }

        protected:
            ObjectGuid DalliahGUID;
            ObjectGuid SoccothratesGUID;
            ObjectGuid StasisPodGUIDs[5];
            ObjectGuid MellicharGUID;
            ObjectGuid WardensShieldGUID;

            uint8 ConversationState;
            std::array<uint8, 5> StasisPodStates;
            uint8 m_introDone;

            EventMap m_mEvents;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_arcatraz_InstanceMapScript(map);
        }
};

void AddSC_instance_arcatraz()
{
    new instance_arcatraz();
}

