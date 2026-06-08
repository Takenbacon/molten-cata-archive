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
#include "scarlet_monastery.h"

DoorData const doorData[] =
{
    { GO_HIGH_INQUISITORS_DOOR, DATA_MOGRAINE_AND_WHITE_EVENT, DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { 0,                        0,                             DOOR_TYPE_ROOM, BOUNDARY_NONE } // END
};

class instance_scarlet_monastery : public InstanceMapScript
{
    public:
        instance_scarlet_monastery() : InstanceMapScript(SMScriptName, 189) { }

    private:
        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
            }

            ObjectGuid PumpkinShrineGUID;
            ObjectGuid SoilGUID;
            ObjectGuid HorsemanGUID;
            ObjectGuid MograineGUID;
            ObjectGuid WhitemaneGUID;
            ObjectGuid MograineDoorGUID;
            ObjectGuid VorrelGUID;

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_PUMPKIN_SHRINE:
                        PumpkinShrineGUID = go->GetGUID();
                        break;
                    case GO_LOOSELY_TURNED_SOIL:
                        SoilGUID = go->GetGUID();
                        break;
                    case GO_HIGH_INQUISITORS_DOOR:
                        MograineDoorGUID = go->GetGUID();
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_HEADLESS_HORSEMAN_MOUNTED:
                        HorsemanGUID = creature->GetGUID();
                        break;
                    case NPC_MOGRAINE:
                        MograineGUID = creature->GetGUID();
                        break;
                    case NPC_WHITEMANE:
                        WhitemaneGUID = creature->GetGUID();
                        break;
                    case NPC_VORREL:
                        VorrelGUID = creature->GetGUID();
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                switch (unit->GetEntry())
                {
                    case NPC_HEADLESS_HORSEMAN_MOUNTED:
                        HorsemanGUID.Clear();
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_HORSEMAN_EVENT:
                        {
                            switch (state)
                            {
                                case DONE:
                                    {
                                        HorsemanGUID.Clear();

                                        if (GameObject* go = instance->GetGameObject(PumpkinShrineGUID))
                                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                        if (GameObject* go = instance->GetGameObject(SoilGUID))
                                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    }
                                    break;
                                default:
                                    {
                                        if (GameObject* go = instance->GetGameObject(PumpkinShrineGUID))
                                            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                        if (GameObject* go = instance->GetGameObject(SoilGUID))
                                            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    }
                                    break;
                            }
                        }
                        break;
                    case DATA_MOGRAINE_AND_WHITE_EVENT:
                        {
                            if (state == IN_PROGRESS)
                                HandleGameObject(MograineDoorGUID, true);
                        }
                        break;
                    case DATA_WHITEMANE:
                        {
                            if (state == NOT_STARTED)
                                HandleGameObject(MograineDoorGUID, false);
                        }
                        break;
                }
                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_MOGRAINE:
                        return MograineGUID;
                    case DATA_WHITEMANE:
                        return WhitemaneGUID;
                    case DATA_VORREL:
                        return VorrelGUID;
                    case DATA_HORSEMAN:
                        return HorsemanGUID;
                    default:
                        break;
                }

                return ObjectGuid::Empty;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }
};

void AddSC_instance_scarlet_monastery()
{
    new instance_scarlet_monastery();
}
