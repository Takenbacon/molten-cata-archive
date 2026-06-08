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

#include "ScriptMgr.h"
#include "InstanceScript.h"
#include "black_temple.h"

DoorData const doorData[] =
{
    { GO_NAJENTUS_GATE,         DATA_HIGH_WARLORD_NAJENTUS, DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_NAJENTUS_GATE,         DATA_SUPREMUS,              DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_SUPREMUS_GATE,         DATA_SUPREMUS,              DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_SHADE_OF_AKAMA_DOOR,   DATA_SHADE_OF_AKAMA,        DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_TERON_DOOR_1,          DATA_TERON_GOREFIEND,       DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_TERON_DOOR_2,          DATA_TERON_GOREFIEND,       DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_GURTOGG_DOOR,          DATA_GURTOGG_BLOODBOIL,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_TEMPLE_DOOR,           DATA_RELIQUARY_OF_SOULS,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_TEMPLE_DOOR,           DATA_TERON_GOREFIEND,       DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_TEMPLE_DOOR,           DATA_GURTOGG_BLOODBOIL,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_TEMPLE_DOOR,           DATA_SHADE_OF_AKAMA,        DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_MOTHER_SHAHRAZ_DOOR,   DATA_MOTHER_SHAHRAZ,        DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { GO_COUNCIL_DOOR_1,        DATA_ILLIDARI_COUNCIL,      DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_COUNCIL_DOOR_2,        DATA_ILLIDARI_COUNCIL,      DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_ILLIDAN_DOOR_L,        DATA_ILLIDAN_STORMRAGE,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { GO_ILLIDAN_DOOR_R,        DATA_ILLIDAN_STORMRAGE,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

static const Position aAkamaSpawn[3] =
{
    { 654.7f, 305.6f, 271.7f, 6.28f }, // Start
    { 740.4f, 242.85f, 353.07f, 1.32f }, // pre illidan
    { 543.2f, 283.4f, 271.4f } // real start
};

class instance_black_temple : public InstanceMapScript
{
    public:
        instance_black_temple() : InstanceMapScript(BTScriptName, 564) { }

        struct instance_black_temple_InstanceMapScript : public InstanceScript
        {
            instance_black_temple_InstanceMapScript(Map* map) : InstanceScript(map)
            {
            }

            void Initialize() override
            {
                memset(m_auiEncounter, 0, sizeof(m_auiEncounter));

                SetHeaders(DataHeader);
                SetBossNumber(MAX_DATA);
                LoadDoorData(doorData);
            }

            void InitializeAfterLoad() override
            {
                if (GetBossState(DATA_ILLIDARI_COUNCIL) == DONE)
                {
                    if (GetData(DATA_ILLIDAN_INTRO) == DONE)
                    {
                        HandleGameObject(GetGuidData(GO_ILLIDAN_GATE), true);
                        instance->SummonCreature(NPC_AKAMA, aAkamaSpawn[1]);
                    }
                    else
                        instance->SummonCreature(NPC_AKAMA, aAkamaSpawn[0]);
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_HIGH_WARLORD_NAJENTUS:
                    case NPC_SUPREMUS:
                    case NPC_SHADE_OF_AKAMA:
                    case NPC_AKAMA_SHADE:
                    case NPC_AKAMA:
                    case NPC_GATHIOS_THE_SHATTERER:
                    case NPC_HIGH_NETHERMANCER_ZEREVOR:
                    case NPC_LADY_MALANDE:
                    case NPC_VERAS_DARKSHADOW:
                    case NPC_ILLIDARI_COUNCIL:
                    case NPC_BLOOD_ELF_COUNCIL_VOICE:
                    case NPC_ILLIDAN_STORMRAGE:
                    case NPC_TERON_GOREFIEND:
                    case NPC_MAIEV_SHADOWSONG:
                        NpcEntryGuidMap.insert(std::make_pair(creature->GetEntry(), creature->GetGUID()));
                        break;
                    case NPC_VENGEFUL_SPIRIT:
                        m_ghostGuids.push_back(creature->GetGUID());
                        break;
                    default:
                        break;
                }
            }

            void DoAction(int32 iAction) override
            {
                if (iAction == 1)
                {
                    if (Creature* pCreature = instance->SummonCreature(NPC_AKAMA, aAkamaSpawn[2]))
                        pCreature->m_Events.AddEvent(new DelayEventDoAction(pCreature, 1), pCreature->m_Events.CalculateTime(1200));
                }
            }

            void SetData(uint32 uiType, uint32 uiData) override
            {
                if (uiType >= MAX_SAVE_DATA)
                    return;

                m_auiEncounter[uiType] = uiData;
                SaveToDB();
            }

            uint32 GetData(uint32 uiType) const override
            {
                if (uiType >= MAX_SAVE_DATA)
                    return 0;

                return m_auiEncounter[uiType];
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                for (uint8 i = 0; i < MAX_SAVE_DATA; ++i)
                    data << m_auiEncounter[i] << ' ';
            }
            
            void ReadSaveDataMore(std::istringstream& data) override
            {
                for (uint8 i = 0; i < MAX_SAVE_DATA; ++i)
                    data >> m_auiEncounter[i];
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_NAJENTUS_GATE:
                    case GO_SUPREMUS_GATE:
                    case GO_SHADE_OF_AKAMA_DOOR:
                    case GO_TERON_DOOR_1:
                    case GO_TERON_DOOR_2:
                    case GO_GURTOGG_DOOR:
                    case GO_TEMPLE_DOOR:
                    case GO_MOTHER_SHAHRAZ_DOOR:
                    case GO_COUNCIL_DOOR_1:
                    case GO_COUNCIL_DOOR_2:
                    case GO_ILLIDAN_DOOR_R:
                    case GO_ILLIDAN_DOOR_L:
                        AddDoor(go, true);
                        break;
                    case GO_ILLIDAN_GATE:
                        if (GetData(DATA_ILLIDAN_INTRO) == DONE)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        GoEntryGuidMap.insert(std::make_pair(go->GetEntry(), go->GetGUID()));
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_NAJENTUS_GATE:
                    case GO_SUPREMUS_GATE:
                    case GO_SHADE_OF_AKAMA_DOOR:
                    case GO_TERON_DOOR_1:
                    case GO_TERON_DOOR_2:
                    case GO_GURTOGG_DOOR:
                    case GO_TEMPLE_DOOR:
                    case GO_MOTHER_SHAHRAZ_DOOR:
                    case GO_COUNCIL_DOOR_1:
                    case GO_COUNCIL_DOOR_2:
                        AddDoor(go, false);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 id, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(id, state))
                    return false;

                switch (id)
                {
                case DATA_TERON_GOREFIEND:
                    DespawnCreatureContainer(m_ghostGuids);
                    break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case NPC_HIGH_WARLORD_NAJENTUS:
                    case NPC_SUPREMUS:
                    case NPC_SHADE_OF_AKAMA:
                    case NPC_AKAMA_SHADE:
                    case NPC_AKAMA:
                    case NPC_GATHIOS_THE_SHATTERER:
                    case NPC_HIGH_NETHERMANCER_ZEREVOR:
                    case NPC_LADY_MALANDE:
                    case NPC_VERAS_DARKSHADOW:
                    case NPC_ILLIDARI_COUNCIL:
                    case NPC_BLOOD_ELF_COUNCIL_VOICE:
                    case NPC_ILLIDAN_STORMRAGE:
                    case NPC_TERON_GOREFIEND:
                    case NPC_MAIEV_SHADOWSONG:
                    {
                        std::unordered_map<uint32, ObjectGuid>::const_iterator find = NpcEntryGuidMap.find(type);
                        if (find != NpcEntryGuidMap.cend())
                            return find->second;
                        return ObjectGuid::Empty;
                    }
                    case GO_ILLIDAN_GATE:
                    case GO_ILLIDAN_DOOR_R:
                    case GO_ILLIDAN_DOOR_L:
                    {
                        std::unordered_map<uint32, ObjectGuid>::const_iterator find = GoEntryGuidMap.find(type);
                        if (find != GoEntryGuidMap.cend())
                            return find->second;
                        return ObjectGuid::Empty;
                    }
                    default:
                        break;
                }

                return ObjectGuid::Empty;
            }

            bool CheckRequiredBosses(uint32 bossId, const Player*) const override
            {      
                switch (bossId)
                {
                case DATA_SUPREMUS:
                case DATA_ILLIDARI_COUNCIL:
                case DATA_ILLIDAN_STORMRAGE:
                case DATA_MOTHER_SHAHRAZ:
                    return GetBossState(bossId - 1) == DONE;
                case DATA_SHADE_OF_AKAMA:
                case DATA_GURTOGG_BLOODBOIL:
                case DATA_RELIQUARY_OF_SOULS:
                case DATA_TERON_GOREFIEND:
                    return GetBossState(DATA_SUPREMUS) == DONE;
                case DATA_HIGH_WARLORD_NAJENTUS:
                    return true;
                }
                
                return false;
            }

        protected:
            std::unordered_map<uint32, ObjectGuid> NpcEntryGuidMap;
            std::unordered_map<uint32, ObjectGuid> GoEntryGuidMap;
            GuidVector m_ghostGuids;

            uint32 m_auiEncounter[MAX_SAVE_DATA];
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_black_temple_InstanceMapScript(map);
        }
};

void AddSC_instance_black_temple()
{
    new instance_black_temple();
}
