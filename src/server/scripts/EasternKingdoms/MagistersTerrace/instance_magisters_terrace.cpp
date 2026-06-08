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

#include "InstanceScript.h"
#include "magisters_terrace.h"

/*
0  - Selin Fireheart
1  - Vexallus
2  - Priestess Delrissa
3  - Kael'thas Sunstrider
*/

DoorData const doorData[] =
{
    { GO_SELIN_DOOR,           DATA_SELIN,    DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_SELIN_ENCOUNTER_DOOR, DATA_SELIN,    DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_VEXALLUS_DOOR,        DATA_VEXALLUS, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_DELRISSA_DOOR,        DATA_DELRISSA, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_KAEL_DOOR,            DATA_KAELTHAS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { 0,                       0,             DOOR_TYPE_ROOM,    BOUNDARY_NONE } // END
};

class instance_magisters_terrace : public InstanceMapScript
{
    public:
        instance_magisters_terrace() : InstanceMapScript("instance_magisters_terrace", 585) { }

        struct instance_magisters_terrace_InstanceMapScript : public InstanceScript
        {
            instance_magisters_terrace_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(Header);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);

                DelrissaDeathCount = 0;
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_DELRISSA_DEATH_COUNT:
                        return DelrissaDeathCount;
                }

                return 0;
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_CINEMATIC:
                        for (auto& guid : cinematicGUIDs)
                            if (Creature* creature = instance->GetCreature(guid))
                                creature->setActive(data == IN_PROGRESS);
                        break;
                    case DATA_DELRISSA_DEATH_COUNT:
                        if (data == SPECIAL)
                            ++DelrissaDeathCount;
                        else
                            DelrissaDeathCount = 0;
                        break;
                    case DATA_KAELTHAS_STATUES:
                        HandleGameObject(KaelStatue[0], data != 0);
                        HandleGameObject(KaelStatue[1], data != 0);
                        break;
                    default:
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_SELIN:
                        SelinGUID = creature->GetGUID();
                        break;
                    case NPC_DELRISSA:
                        DelrissaGUID = creature->GetGUID();
                        break;
                    case 25959:
                    case 25960:
                    case 25954:
                    case 25955:
                    case 25956:
                    case 25957:
                    case 25958:
                    case 26579:
                    case 26057:
                        cinematicGUIDs.push_back(creature->GetGUID());
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_VEXALLUS_DOOR:
                    case GO_SELIN_DOOR:
                    case GO_SELIN_ENCOUNTER_DOOR:
                    case GO_DELRISSA_DOOR:
                    case GO_KAEL_DOOR:
                        AddDoor(go, true);
                        break;
                    case GO_KAEL_STATUE_1:
                        KaelStatue[0] = go->GetGUID();
                        break;
                    case GO_KAEL_STATUE_2:
                        KaelStatue[1] = go->GetGUID();
                        break;
                    case GO_ESCAPE_ORB:
                        EscapeOrbGUID = go->GetGUID();
                        break;
                    default:
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_VEXALLUS_DOOR:
                    case GO_SELIN_DOOR:
                    case GO_SELIN_ENCOUNTER_DOOR:
                    case GO_DELRISSA_DOOR:
                    case GO_KAEL_DOOR:
                        AddDoor(go, false);
                        break;
                    default:
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_DELRISSA:
                        if (state == IN_PROGRESS)
                            DelrissaDeathCount = 0;
                        break;
                    case DATA_KAELTHAS:
                        if (GameObject* orb = instance->GetGameObject(EscapeOrbGUID))
                            orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_SELIN:
                        return SelinGUID;
                    case DATA_DELRISSA:
                        return DelrissaGUID;
                }

                return ObjectGuid::Empty;
            }

        protected:
            ObjectGuid SelinGUID;
            ObjectGuid DelrissaGUID;
            ObjectGuid KaelStatue[2];
            ObjectGuid EscapeOrbGUID;
            GuidVector cinematicGUIDs;
            uint32 DelrissaDeathCount;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_magisters_terrace_InstanceMapScript(map);
        }
};

void AddSC_instance_magisters_terrace()
{
    new instance_magisters_terrace();
}
