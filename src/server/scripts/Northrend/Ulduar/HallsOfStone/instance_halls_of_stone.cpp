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

#include "halls_of_stone.h"

DoorData const doorData[] =
{
    { GO_SJONNIR_CONSOLE, DATA_SJONNIR, DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { 0,               0,                     DOOR_TYPE_ROOM,    BOUNDARY_NONE } // END
};

class instance_halls_of_stone : public InstanceMapScript
{
    public:
        instance_halls_of_stone() : InstanceMapScript(HoSScriptName, 599) { }

        struct instance_halls_of_stone_InstanceMapScript : public InstanceScript
        {
            instance_halls_of_stone_InstanceMapScript(Map* map) : InstanceScript(map)
            {
            }

            void Initialize() override
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                //LoadDoorData(doorData);

                memset(&m_auiEncounter, 0, sizeof(m_auiEncounter));
                instance->LoadGrid(aBrannBossPos.GetPositionX(), aBrannBossPos.GetPositionY());
            }

            uint32 m_auiEncounter[2];

            void WriteSaveDataMore(std::ostringstream &str) override
            {
                for (int i = 0; i < 2; ++i)
                    str << m_auiEncounter[i] << ' ';
            }

            void ReadSaveDataMore(std::istringstream &str) override
            {
                for (int i = 0; i < 2; ++i)
                    str >> m_auiEncounter[i];
            }

            void SetData(uint32 uiType, uint32 uiData) override
            {
                if (uiType == DATA_BRANN_INTRO)
                    m_auiEncounter[0] = uiData;
                else if (uiType == DATA_SJONNIR_INTRO)
                    m_auiEncounter[1] = uiData;

                SaveToDB();
            }

            uint32 GetData(uint32 uiType) const override
            {
                return m_auiEncounter[uiType == DATA_BRANN_INTRO ? 0 : 1];
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case 28235:
                        creature->SetReactState(REACT_PASSIVE);
                        break;
                    case NPC_KRYSTALLUS:
                        KrystallusGUID = creature->GetGUID();
                        creature->setActive(true);
                        break;
                    case NPC_MAIDEN:
                        MaidenOfGriefGUID = creature->GetGUID();
                        creature->setActive(true);
                        break;
                    case NPC_SJONNIR:
                        SjonnirGUID = creature->GetGUID();
                        creature->setActive(true);
                        instance->LoadGrid(creature->GetPositionX(), creature->GetPositionY());
                        break;
                    case NPC_MARNAK:
                        MarnakGUID = creature->GetGUID();
                        break;
                    case NPC_KADDRAK:
                        KaddrakGUID = creature->GetGUID();
                        break;
                    case NPC_ABEDNEUM:
                        AbedneumGUID = creature->GetGUID();
                        break;
                    case NPC_BRANN:
                        instance->LoadGrid(creature->GetPositionX(), creature->GetPositionY());
                        creature->setActive(true);
                        BrannGUID = creature->GetGUID();
                        
                        if (!creature->IsAlive())
                            creature->Respawn();

                        if (GetData(DATA_BRANN_INTRO) == DONE)
                        {
                            creature->SetVisible(false);

                            if (GetBossState(DATA_TRIBUNAL_OF_AGES) == DONE)
                            {
                                creature->NearTeleportTo(aBrannBossPos);
                                creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                creature->SetReactState(REACT_PASSIVE);
                                creature->AddAura(58506, creature);
                            }
                            else
                                creature->NearTeleportTo(941.102f, 377.373f, 207.421f, 3.471f);

                            creature->SetVisible(true);
                            creature->SendMovementUpdate();
                        }
                        break;
                    case NPC_TRIBUNAL:
                        instance->LoadGrid(creature->GetPositionX(), creature->GetPositionY());
                        creature->setActive(true);
                        TribunalGuid = creature->GetGUID();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_ABEDNEUM:
                        AbedneumGoGUID = go->GetGUID();
                        break;
                    case GO_MARNAK:
                        MarnakGoGUID = go->GetGUID();
                        break;
                    case GO_KADDRAK:
                        KaddrakGoGUID = go->GetGUID();
                        break;
                    case GO_TRIBUNAL_CONSOLE:
                        TribunalConsoleGUID = go->GetGUID();
                        break;
                    case GO_TRIBUNAL_CHEST:
                    case GO_TRIBUNAL_CHEST_HERO:
                        TribunalChestGUID = go->GetGUID();
                        if (GetBossState(DATA_TRIBUNAL_OF_AGES) == DONE)
                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    case GO_TRIBUNAL_SKY_FLOOR:
                        TribunalSkyFloorGUID = go->GetGUID();
                        break;
                    case GO_SJONNIR_DOOR:
                        SjonnirDoorGUID = go->GetGUID();
                        break;
                    case GO_SJONNIR_CONSOLE:
                        ConsoleGUID = go->GetGUID();
                        AddDoor(go, true);
                        break;
                    case GO_LEFT_PIPE:
                        LeftPipeGUID = go->GetGUID();
                        break;
                    case GO_RIGHT_PIPE:
                        RightPipeGUID = go->GetGUID();
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SJONNIR_DOOR:
                        AddDoor(go, false);
                        break;
                    default:
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_MAIDEN_OF_GRIEF:
                        return MaidenOfGriefGUID;
                    case DATA_KRYSTALLUS:
                        return KrystallusGUID;
                    case DATA_SJONNIR:
                        return SjonnirGUID;
                    case DATA_KADDRAK:
                        return KaddrakGUID;
                    case DATA_MARNAK:
                        return MarnakGUID;
                    case DATA_ABEDNEUM:
                        return AbedneumGUID;
                    case DATA_TRIBUNAL:
                        return TribunalGuid;
                    case DATA_BRANN:
                        return BrannGUID;
                    case DATA_GO_TRIBUNAL_CONSOLE:
                        return TribunalConsoleGUID;
                    case DATA_GO_KADDRAK:
                        return KaddrakGoGUID;
                    case DATA_GO_ABEDNEUM:
                        return AbedneumGoGUID;
                    case DATA_GO_MARNAK:
                        return MarnakGoGUID;
                    case DATA_GO_SKY_FLOOR:
                        return TribunalSkyFloorGUID;
                    case DATA_GO_SJONNIR_CONSOLE:
                        return ConsoleGUID;
                    case DATA_GO_RIGHT_PIPE:
                        return RightPipeGUID;
                    case DATA_GO_LEFT_PIPE:
                        return LeftPipeGUID;
                    case GO_SJONNIR_DOOR:
                        return SjonnirDoorGUID;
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
                    case DATA_TRIBUNAL_OF_AGES:
                        if (state == DONE)
                        {
                            if (GameObject* go = instance->GetGameObject(TribunalChestGUID))
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND);
                        }
                        break;
                    default:
                        break;
                }

                return true;
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                switch (bossId)
                {
                    case DATA_SJONNIR:
                        if (GetBossState(DATA_TRIBUNAL_OF_AGES) != DONE)
                            return false;
                        break;
                    default:
                        break;
                }

                return true;
            }

        protected:
            ObjectGuid KrystallusGUID;
            ObjectGuid MaidenOfGriefGUID;
            ObjectGuid SjonnirGUID;
            ObjectGuid SjonnirDoorGUID;

            ObjectGuid KaddrakGUID;
            ObjectGuid AbedneumGUID;
            ObjectGuid MarnakGUID;
            ObjectGuid BrannGUID;
            ObjectGuid TribunalGuid;

            ObjectGuid TribunalConsoleGUID;
            ObjectGuid TribunalChestGUID;
            ObjectGuid TribunalSkyFloorGUID;
            ObjectGuid KaddrakGoGUID;
            ObjectGuid AbedneumGoGUID;
            ObjectGuid MarnakGoGUID;

            ObjectGuid RightPipeGUID;
            ObjectGuid LeftPipeGUID;
            ObjectGuid ConsoleGUID;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_halls_of_stone_InstanceMapScript(map);
        }
};

void AddSC_instance_halls_of_stone()
{
    new instance_halls_of_stone();
}
