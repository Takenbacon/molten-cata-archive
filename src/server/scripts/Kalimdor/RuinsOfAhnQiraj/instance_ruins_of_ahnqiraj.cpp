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
#include "ruins_of_ahnqiraj.h"

static DoorData const doorData[] =
{
    { GO_ANCIENT_DOOR, DATA_KURINNAXX, DOOR_TYPE_ROOM, BOUNDARY_NONE },
    { 0,               0,              DOOR_TYPE_ROOM, BOUNDARY_NONE },
};

const Position AndorovForcesInitialSP[5] =
{
    // Kaldorei Elite
    { -8701.02f, 1561.42f, 32.1665f, 2.42869f },
    { -8696.84f, 1561.53f, 31.9333f, 2.39335f },
    { -8695.58f, 1563.97f, 31.9921f, 2.39335f },
    { -8696.05f, 1567.60f, 32.1135f, 2.39335f },
    // Andorov
    { -8699.19f, 1565.76f, 31.9209f, 2.42869f },
};

const Position AndorovForcesPrefightPos[5] =
{
    // Kaldorei Elite
    { -8871.975f, 1643.247f, 21.51133f, 5.637414f },
    { -8868.268f, 1642.517f, 21.51133f, 5.637414f },
    { -8865.104f, 1644.647f, 21.44188f, 5.637414f },
    { -8864.378f, 1648.417f, 21.44188f, 5.637414f },
    // Andorov
    { -8870.721f, 1648.401f, 21.51133f, 5.637414f },
};

const Position AndorovForcesFightPos[5] =
{
    // Kaldorei Elite
    { -8938.53f, 1546.18f, 21.4625f, 3.39473f },
    { -8935.06f, 1547.80f, 21.3868f, 3.23765f },
    { -8935.36f, 1554.86f, 21.3867f, 3.23765f },
    { -8933.75f, 1551.39f, 21.3867f, 3.23765f },
    // Andorov
    { -8939.95f, 1551.13f, 21.5264f, 3.15811f },
};

class instance_ruins_of_ahnqiraj : public InstanceMapScript
{
    public:
        instance_ruins_of_ahnqiraj() : InstanceMapScript("instance_ruins_of_ahnqiraj", 509) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(NUM_ENCOUNTER);
                LoadDoorData(doorData);
            }

            ObjectGuid andorovForcesGUID[5];
            ObjectGuid kurinaxxGUID;
            ObjectGuid rajaxxGUID;
            ObjectGuid moamGUID;
            ObjectGuid buruGUID;
            ObjectGuid ayamissGUID;
            ObjectGuid ossirianGUID;
            ObjectGuid paralyzedGUID;
            uint8 rajaxxEvent;

            void InitializeAfterLoad() override
            {
                rajaxxEvent = DATA_RAJAXX_EVENT_NOT_STARTED;

                if (GetBossState(DATA_KURINNAXX) == DONE && GetBossState(DATA_RAJAXX) != DONE)
                {
                    for (uint8 i = 0; i < 4; ++i)
                        if (Creature* elite = instance->SummonCreature(NPC_KALDOREI_ELITE, AndorovForcesPrefightPos[i]))
                            andorovForcesGUID[i] = elite->GetGUID();

                    if (Creature* andorov = instance->SummonCreature(NPC_ANDOROV, AndorovForcesPrefightPos[4]))
                        andorovForcesGUID[4] = andorov->GetGUID();
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_RAJAXX_EVENT)
                {
                    rajaxxEvent = data;

                    switch (data)
                    {
                        case DATA_RAJAXX_EVENT_STARTED:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                {
                                    if (Creature* elite = instance->GetCreature(andorovForcesGUID[i]))
                                    {
                                        elite->SetHomePosition(AndorovForcesFightPos[i]);
                                        elite->GetMotionMaster()->MoveSplinePath(i);
                                    }
                                }

                                if (Creature* andorov = instance->GetCreature(andorovForcesGUID[4]))
                                {
                                    andorov->SetHomePosition(AndorovForcesFightPos[4]);
                                    andorov->GetMotionMaster()->MoveSplinePath(4);

                                    if (andorov->IsAIEnabled())
                                        andorov->GetAI()->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_STARTED);
                                }
                            }
                            break;
                        case DATA_RAJAXX_EVENT_DONE:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                    if (Creature* elite = instance->GetCreature(andorovForcesGUID[i]))
                                        elite->DespawnOrUnsummon(180000);

                                if (Creature* andorov = instance->GetCreature(andorovForcesGUID[4]))
                                {
                                    andorov->DespawnOrUnsummon(180000);

                                    if (andorov->IsAIEnabled())
                                        andorov->GetAI()->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_DONE);
                                }
                            }
                            break;
                        case DATA_RAJAXX_EVENT_FAILED:
                            {
                                rajaxxEvent = DATA_RAJAXX_EVENT_NOT_STARTED;

                                for (uint8 i = 0; i < 4; ++i)
                                {
                                    DespawnCreature(andorovForcesGUID[i]);

                                    if (Creature* elite = instance->SummonCreature(NPC_KALDOREI_ELITE, AndorovForcesPrefightPos[i]))
                                        andorovForcesGUID[i] = elite->GetGUID();
                                }

                                DespawnCreature(andorovForcesGUID[4]);

                                if (Creature* andorov = instance->SummonCreature(NPC_ANDOROV, AndorovForcesPrefightPos[4]))
                                    andorovForcesGUID[4] = andorov->GetGUID();
                            }
                            break;
                        case DATA_RAJAXX_EVENT_IN_PROGRESS:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                {
                                    if (Creature* elite = instance->GetCreature(andorovForcesGUID[i]))
                                    {
                                        elite->SetFacingTo(AndorovForcesFightPos[i].GetOrientation());
                                        elite->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                                        elite->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                                    }
                                }

                                if (Creature* andorov = instance->GetCreature(andorovForcesGUID[4]))
                                {
                                    andorov->SetFacingTo(AndorovForcesFightPos[4].GetOrientation());
                                    andorov->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H);
                                    andorov->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC);
                                }
                            }
                            break;
                    }
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_RAJAXX_EVENT)
                    return rajaxxEvent;

                return 0;
            }

            bool SetBossState(uint32 bossId, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(bossId, state))
                    return false;

                if (bossId == DATA_KURINNAXX && state == DONE)
                {
                    for (uint8 i = 0; i < 4; ++i)
                    {
                        if (Creature* elite = instance->SummonCreature(NPC_KALDOREI_ELITE, AndorovForcesInitialSP[i]))
                        {
                            andorovForcesGUID[i] = elite->GetGUID();
                            elite->SetHomePosition(AndorovForcesPrefightPos[i]);
                            elite->GetMotionMaster()->MoveSplinePoint(AndorovForcesPrefightPos[i], 0.f, false, false, NULL, AndorovForcesPrefightPos[i].GetOrientation(), false, true);
                        }
                    }

                    if (Creature* andorov = instance->SummonCreature(NPC_ANDOROV, AndorovForcesInitialSP[4]))
                    {
                        andorovForcesGUID[4] = andorov->GetGUID();
                        andorov->SetHomePosition(AndorovForcesPrefightPos[4]);
                        andorov->GetMotionMaster()->MoveSplinePoint(AndorovForcesPrefightPos[4], 0.f, false, false, NULL, AndorovForcesPrefightPos[4].GetOrientation(), false, true);
                    }
                }

                return true;
            }

            void SetGuidData(uint32 type, ObjectGuid data) override
            {
                if (type == DATA_PARALYZED)
                    paralyzedGUID = data;
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_KURINNAXX:
                        return kurinaxxGUID;
                    case DATA_ANDOROV:
                        return andorovForcesGUID[4];
                    case DATA_RAJAXX:
                        return rajaxxGUID;
                    case DATA_MOAM:
                        return moamGUID;
                    case DATA_BURU:
                        return buruGUID;
                    case DATA_AYAMISS:
                        return ayamissGUID;
                    case DATA_OSSIRIAN:
                        return ossirianGUID;
                    case DATA_PARALYZED:
                        return paralyzedGUID;
                }

                return ObjectGuid::Empty;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_KURINAXX:
                        kurinaxxGUID = creature->GetGUID();
                        break;
                    case NPC_RAJAXX:
                        rajaxxGUID = creature->GetGUID();
                        break;
                    case NPC_MOAM:
                        moamGUID = creature->GetGUID();
                        break;
                    case NPC_BURU:
                        buruGUID = creature->GetGUID();
                        break;
                    case NPC_AYAMISS:
                        ayamissGUID = creature->GetGUID();
                        break;
                    case NPC_OSSIRIAN:
                        ossirianGUID = creature->GetGUID();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                if (go->GetEntry() == GO_ANCIENT_DOOR)
                    AddDoor(go, true);
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                if (go->GetEntry() == GO_ANCIENT_DOOR)
                    AddDoor(go, false);
            }
        };
};

void AddSC_instance_ruins_of_ahnqiraj()
{
    new instance_ruins_of_ahnqiraj();
}
