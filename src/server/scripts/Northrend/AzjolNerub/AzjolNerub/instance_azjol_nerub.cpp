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

#include "azjol_nerub.h"
#include "MoveSplineInit.h"

DoorData const doorData[] =
{
    { GO_KRIKTHIR_DOOR,     DATA_KRIKTHIR_THE_GATEWATCHER,  DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_ANUBARAK_DOOR_1,   DATA_ANUBARAK,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_ANUBARAK_DOOR_2,   DATA_ANUBARAK,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_ANUBARAK_DOOR_3,   DATA_ANUBARAK,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 0,                    0,                              DOOR_TYPE_ROOM,     BOUNDARY_NONE } // END
};

ObjectData const creatureData[] =
{
    { NPC_KRIKTHIR,        DATA_KRIKTHIR_THE_GATEWATCHER },
    { NPC_WATCHER_NARJIL,  DATA_WATCHER_GASHRA           },
    { NPC_WATCHER_GASHRA,  DATA_WATCHER_SILTHIK          },
    { NPC_WATCHER_SILTHIK, DATA_WATCHER_NARJIL           },
    { 0,                   0                             } // END
};

class instance_azjol_nerub : public InstanceMapScript
{
    public:
        instance_azjol_nerub() : InstanceMapScript(AzjolNerubScriptName, 601) { }

        struct instance_azjol_nerub_InstanceScript : public InstanceScript
        {
            instance_azjol_nerub_InstanceScript(Map* map) : InstanceScript(map)
            {
            }

            void Initialize() override
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
                LoadObjectData(creatureData, nullptr);

                memset(&m_auiData, 0, sizeof(m_auiData));
            }

            void InitializeAfterLoad() override
            {
                if ((GetData(TYPE_CRUSHER_INTRO) > 0) && (GetBossState(DATA_HADRONOX) != DONE))
                    DoCrushersEvent();
            }

            void WriteSaveDataMore(std::ostringstream &str) override
            {
                for (int i = 0; i < MAX_DATA; ++i)
                    str << m_auiData[i] << ' ';
            }

            void ReadSaveDataMore(std::istringstream &str) override
            {
                for (int i = 0; i < MAX_DATA; ++i)
                    str >> m_auiData[i];
            }

            void DoCrushersEvent()
            {
                uint8 timesCount = 0;

                if (Creature* creature = instance->GetCreature(HadronoxGUID))
                    creature->m_Events.AddEvent(new DelayEventDoAction(creature, 1), creature->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);

                for (int i = 0; i < 2; ++i)
                {
                    for (int c = 0; c < 3; ++c)
                    {
                        if (Creature* creature = instance->SummonCreature(aMobs[c], aCrusherWps[i][0]))
                        {
                            Movement::MoveSplineInit init(creature);

                            init.SetSmooth();
                            init.SetWalk(false);
                            init.SetFacing(4.68442f);

                            for (int a = 0; a < 8; ++a)
                            {
                                G3D::Vector3 vc(aCrusherWps[i][a].GetPositionX(), aCrusherWps[i][a].GetPositionY(), aCrusherWps[i][a].GetPositionZ());
                                init.Path().push_back(vc);
                            }

                            float x, y, z;

                            x = aLineOffset.GetPositionX();
                            y = aLineOffset.GetPositionY();
                            z = aLineOffset.GetPositionZ();

                            if (timesCount)
                            {
                                float angle = 0.02f;

                                x += (timesCount * 8.88f) * cos(angle);
                                y += (timesCount * 8.88f) * sin(angle);
                                z = instance->GetHeight(x, y, aLineOffset.GetPositionZ());
                            }

                            creature->SetHomePosition(x, y, z, 4.68442f);
                            G3D::Vector3 v(x, y, z);
                            init.Path().push_back(v);
                            init.Launch();
                            ++timesCount;
                        }
                    }
                }
            }

            void SetData(uint32 uiType, uint32 uiData) override
            {
                if (uiType >= MAX_DATA)
                    return;

                switch (uiType)
                {
                case TYPE_HADRONOX_DENIED:
                    m_auiData[uiType] = uiData;
                    break;
                case TYPE_CRUSHERS_DEAD:
                    m_auiData[uiType] += 1;
                    if (m_auiData[uiType] == 3)
                    {
                        if (Creature* pHadronox = instance->GetCreature(HadronoxGUID))
                            pHadronox->m_Events.AddEvent(new DelayEventDoAction(pHadronox, 2), pHadronox->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID + 14);
                    }
                    break;
                case TYPE_CRUSHER_INTRO:
                    if (m_auiData[uiType] == uiData)
                        return;
                    m_auiData[uiType] = uiData;
                    DoCrushersEvent();
                    break;
                case TYPE_WATCHERS_DEAD:
                    m_auiData[uiType] += 1;
                    for (GuidList::iterator itr = AliveWatchers.begin(); itr != AliveWatchers.end();)
                    {
                        if (Creature* pWatcher = instance->GetCreature(*itr))
                        {
                            if (!pWatcher->IsAlive())
                                itr = AliveWatchers.erase(itr);
                            else
                                ++itr;
                        }
                        else
                            ++itr;
                    }

                    if (Creature* pBoss = instance->GetCreature(KrikthirGUID))
                    {
                        if (AliveWatchers.empty())
                            pBoss->m_Events.AddEvent(new DelayEventDoAction(pBoss, ACTION_SEND_BOSS), pBoss->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID + 1);
                        else
                            pBoss->m_Events.AddEvent(new DelayEventDoAction(pBoss, ACTION_SEND_WAVE), pBoss->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                    }

                    break;
                }

                SaveToDB();
            }

            uint32 GetData(uint32 uiType) const override
            {
                if (uiType >= MAX_DATA)
                    return 0;
                return m_auiData[uiType];
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_HADRONOX:
                        creature->setActive(true);
                        HadronoxGUID = creature->GetGUID();
                        if (GetData(TYPE_CRUSHER_INTRO) > 0 && creature->IsAlive())
                            creature->m_Events.AddEvent(new DelayEventDoAction(creature, 1), creature->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case NPC_KRIKTHIR:
                        creature->setActive(true);
                        KrikthirGUID = creature->GetGUID();
                        break;
                    case 23472:
                        creature->setActive(true);
                        if (GetData(TYPE_HADRONOX_DENIED) == 1 || GetBossState(DATA_HADRONOX) == DONE)
                        {
                            creature->AddAura(SPELL_WEB_FRONT_DOORS, creature);
                            creature->RemoveAura(53035);
                            creature->RemoveAura(53036);
                        }
                        break;
                    case NPC_WATCHER_GASHRA:
                        GashraGUID = creature->GetGUID();
                        if (creature->IsAlive())
                        {
                            creature->setActive(true);
                            AliveWatchers.push_back(GashraGUID);
                        }
                        break;
                    case NPC_WATCHER_NARJIL:
                        NarjilGUID = creature->GetGUID();
                        if (creature->IsAlive())
                        {
                            creature->setActive(true);
                            AliveWatchers.push_back(NarjilGUID);
                        }
                        break;
                    case NPC_WATCHER_SILTHIK:
                        SilthikGUID = creature->GetGUID();
                        if (creature->IsAlive())
                        {
                            creature->setActive(true);
                            AliveWatchers.push_back(SilthikGUID);
                        }
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 data) const override
            {
                switch (data)
                {
                case DATA_HADRONOX:
                    return HadronoxGUID;
                case DATA_KRIKTHIR_THE_GATEWATCHER:
                    return KrikthirGUID;
                case DATA_WATCHER_GASHRA:
                    return GashraGUID;
                case DATA_WATCHER_NARJIL:
                    return NarjilGUID;
                case DATA_WATCHER_SILTHIK:
                    return SilthikGUID;
                }

                return ObjectGuid::Empty;
            }

            void DoAction(int32 iAction) override
            {
                if (iAction == ACTION_SEND_WAVE)
                {
                    if (AliveWatchers.empty() || GetBossState(DATA_KRIKTHIR_THE_GATEWATCHER) == DONE)
                        return;

                    GuidList::const_iterator itr = AliveWatchers.begin();
                    std::advance(itr, urand(0, AliveWatchers.size() + 1));

                    if (Creature* pWatcher = instance->GetCreature(*itr))
                        pWatcher->m_Events.AddEvent(new AggroEvent(pWatcher), pWatcher->m_Events.CalculateTime(200), true, DEFAULT_BASIC_EVENT_ID);
                }
                else if (iAction == ACTION_SEND_BOSS)
                {
                    if (Creature* pKrikthir = instance->GetCreature(KrikthirGUID))
                        pKrikthir->m_Events.AddEvent(new AggroEvent(pKrikthir), pKrikthir->m_Events.CalculateTime(200), true, DEFAULT_BASIC_EVENT_ID + 2);
                }
                else if (iAction == ACTION_BOSS_AGGRO)
                {
                    for (ObjectGuid n : AliveWatchers)
                    {
                        if (Creature* pWatcher = instance->GetCreature(n))
                            pWatcher->m_Events.AddEvent(new AggroEvent(pWatcher), pWatcher->m_Events.CalculateTime(200), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
            }

            private:
                ObjectGuid HadronoxGUID;
                ObjectGuid KrikthirGUID;
                ObjectGuid GashraGUID;
                ObjectGuid NarjilGUID;
                ObjectGuid SilthikGUID;
                GuidList AliveWatchers;
                uint32 m_auiData[MAX_DATA];
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_azjol_nerub_InstanceScript(map);
        }
};

void AddSC_instance_azjol_nerub()
{
   new instance_azjol_nerub();
}
