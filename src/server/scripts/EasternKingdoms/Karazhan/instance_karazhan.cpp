/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "karazhan.h"
#include "boss_chess_event.h"

static DoorData const doorData[] =
{
    { 184278,   BOSS_OPERA,         DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 184279,   BOSS_OPERA,         DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 183932,   BOSS_OPERA,         DOOR_TYPE_CURTAIN,  BOUNDARY_NONE },
    { 184274,   BOSS_NIGHTBANE,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 184280,   BOSS_NIGHTBANE,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 185521,   BOSS_NETHERSPITE,   DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 184517,   BOSS_ARAN,          DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 184276,   BOSS_CURATOR,       DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 184276,   BOSS_ARAN,          DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 184276,   BOSS_NIGHTBANE,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 184276,   BOSS_TERESTIAN,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 184276,   BOSS_NETHERSPITE,   DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 185134,   BOSS_MALCHEZZAR,    DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 0,        0,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

const Position MidnightSP = { -11126.25f, -1929.111f, 49.32903f, 1.692969f };

const CreatureSpawn OperaCreature[7] =
{
    // Wizard of Oz
    { 17535, { -10896.60f, -1756.870f, 90.47670f, 4.622010f } },
    { 17543, { -10902.00f, -1756.230f, 90.47700f, 4.617290f } },
    { 17546, { -10890.00f, -1757.620f, 90.47700f, 4.613370f } },
    { 17547, { -10883.40f, -1758.590f, 90.47700f, 4.507340f } },
    { 18168, { -10891.96f, -1755.951f, 90.47700f, 4.614370f } },
    // Red Riding Hood
    { 17603, { -10893.25f, -1756.573f, 90.55984f, 4.485496f } },
    // Romulo and Julianne
    { 17534, { -10893.56f, -1760.438f, 90.55984f, 4.555309f } },
};

const GOSpawn OperaGO[]=
{
    // Wizard of Oz
    { 183442, { -10890.91f, -1744.060f, 90.47650f, -1.67552f, 0.f, 0.f, 0.743145f, -0.66913f } },
    { 183496, { -10909.51f, -1761.790f, 90.47730f, -1.65806f, 0.f, 0.f, 0.737277f, -0.67559f } },
    { 183496, { -10877.71f, -1763.180f, 90.47709f, -1.69297f, 0.f, 0.f, 0.748956f, -0.66262f } },
    { 183496, { -10883.01f, -1751.810f, 90.47650f, -1.72788f, 0.f, 0.f, 0.760406f, -0.64944f } },
    { 183496, { -10906.71f, -1750.010f, 90.47650f, -1.69297f, 0.f, 0.f, 0.748956f, -0.66262f } },
    // Red Riding Hood
    { 183491, { -10890.96f, -1744.324f, 90.47652f, 4.607672f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183492, { -10909.76f, -1763.952f, 90.47746f, 4.642576f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183492, { -10903.25f, -1754.088f, 90.47651f, 4.555311f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183492, { -10875.86f, -1761.304f, 90.47713f, 4.590216f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183493, { -10881.74f, -1754.594f, 90.47652f, 4.625124f, 0.f, 0.f, 0.000000f, 1.000000f } },
    // Romulo and Julianne 
    { 183443, { -10891.07f, -1744.869f, 90.47652f, 4.607672f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183494, { -10900.51f, -1748.726f, 110.1710f, 4.625124f, 0.f, 0.f, 0.000000f, 1.000000f } },
    { 183495, { -10890.16f, -1750.043f, 90.47651f, 4.625124f, 0.f, 0.f, 0.000000f, 1.000000f } },
};

class instance_karazhan : public InstanceMapScript
{
    public:
        instance_karazhan() : InstanceMapScript(KarazhanScriptName, 532) { }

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
                SetBossNumber(MAX_BOSS_DATA);
                LoadDoorData(doorData);
            }

            ~instance_script_impl()
            {
                sChessEventMgr->CloseGame(this);
            }

            enum
            {
                EVENT_RESPAWN_MIDNIGHT  = 1,

                OPERA_ID_WOZ            = 0,
                OPERA_ID_HOOD           = 1,
                OPERA_ID_RAJ            = 2,
            };

            EventMap events;
            // Attumen
            ObjectGuid attumenGUID;
            ObjectGuid attumenMountedGUID;
            ObjectGuid midnightGUID;
            // Opera
            GuidList operaCreatures;
            uint8 operaEvent;
            uint32 operaEventId;
            uint32 operaOzDeathCount;
            ObjectGuid operaCurtainGUID;
            ObjectGuid stageDoorLeftGUID;
            ObjectGuid stageDoorRightGUID;
            ObjectGuid sideEntranceDoor;
            // Chess event
            ObjectGuid medivhGUID;
            ObjectGuid dustCoveredChest;
            ObjectGuid gamesmansDoor;                                   // Door before Chess
            ObjectGuid gamesmansExitDoor;                               // Door after Chess
            ObjectGuid ImageGUID;
            // Other
            ObjectGuid nightbaneGUID;
            ObjectGuid strangeBookcase;

            void Initialize()
            {
                operaEvent = NOT_STARTED;
                operaEventId = urand(OPERA_ID_WOZ, OPERA_ID_RAJ);
                operaOzDeathCount = 0;

                sChessEventMgr->RegisterGame(this);
            }

            void InitializeAfterLoad()
            {
                if (GetBossState(BOSS_ATTUMEN) != DONE)
                    instance->SummonCreature(16151, MidnightSP);

                if (GetBossState(BOSS_OPERA) != DONE)
                    SetBossState(BOSS_OPERA, NOT_STARTED);

                if (GetBossState(BOSS_CHESS) != DONE)
                {
                    if (ChessGame* game = sChessEventMgr->GetGame(this))
                        game->SetAIAsPlayer(true);

                    SetBossState(BOSS_CHESS, NOT_STARTED);
                }

                switch (operaEventId)
                {
                    case OPERA_ID_WOZ:
                        {
                            for (uint8 i = 0; i < 5; ++i)
                                instance->SummonGameObject(OperaGO[i].entry, OperaGO[i].spawnPos);
                        }
                        break;
                    case OPERA_ID_HOOD:
                        {
                            for (uint8 i = 5; i < 10; ++i)
                                instance->SummonGameObject(OperaGO[i].entry, OperaGO[i].spawnPos);
                        }
                        break;
                    case OPERA_ID_RAJ:
                        {
                            for (uint8 i = 10; i < 13; ++i)
                                instance->SummonGameObject(OperaGO[i].entry, OperaGO[i].spawnPos);
                        }
                        break;
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_OPERA_OZ_CREATURE_DIED)
                {
                    ++operaOzDeathCount;

                    if (operaOzDeathCount == 4)
                    {
                        if (TempSummon* summon = instance->SummonCreature(OperaCreature[4].entry, OperaCreature[4].spawnPos, NULL, 600000))
                        {
                            summon->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                            operaCreatures.push_back(summon->GetGUID());
                        }
                    }
                }
            }

            void Update(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESPAWN_MIDNIGHT:
                            instance->SummonCreature(16151, MidnightSP);
                            break;
                    }
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case BOSS_ATTUMEN:
                        {
                            switch (state)
                            {
                                case FAIL:
                                    DespawnCreature(midnightGUID);
                                    DespawnCreature(attumenGUID);
                                    DespawnCreature(attumenMountedGUID);
                                    events.ScheduleEvent(EVENT_RESPAWN_MIDNIGHT, 5000);
                                    break;
                                case SPECIAL:
                                    DespawnCreature(midnightGUID);
                                    DespawnCreature(attumenGUID);
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case BOSS_OPERA:
                        {
                            switch (state)
                            {
                                case NOT_STARTED:
                                    HandleGameObject(operaCurtainGUID, false);
                                    break;
                                case IN_PROGRESS:
                                    {
                                        switch (operaEventId)
                                        {
                                            case OPERA_ID_WOZ:
                                                {
                                                    for (uint8 i = 0; i < 4; ++i)
                                                    {
                                                        if (TempSummon* summon = instance->SummonCreature(OperaCreature[i].entry, OperaCreature[i].spawnPos, NULL, 600000))
                                                        {
                                                            summon->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                                            operaCreatures.push_back(summon->GetGUID());
                                                        }
                                                    }
                                                }
                                                break;
                                            case OPERA_ID_HOOD:
                                                {
                                                    if (TempSummon* summon = instance->SummonCreature(OperaCreature[5].entry, OperaCreature[5].spawnPos, NULL, 600000))
                                                    {
                                                        summon->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                                        operaCreatures.push_back(summon->GetGUID());
                                                    }
                                                }
                                                break;
                                            case OPERA_ID_RAJ:
                                                {
                                                    if (TempSummon* summon = instance->SummonCreature(OperaCreature[6].entry, OperaCreature[6].spawnPos, NULL, 600000))
                                                    {
                                                        summon->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                                        operaCreatures.push_back(summon->GetGUID());
                                                    }
                                                }
                                                break;
                                        }

                                        HandleGameObject(operaCurtainGUID, true);
                                    }
                                    break;
                                case FAIL:
                                    operaEvent = FAIL;
                                    DespawnCreatureContainer(operaCreatures);
                                    HandleGameObject(stageDoorLeftGUID, true);
                                    SetBossState(BOSS_OPERA, NOT_STARTED);
                                    break;
                                case DONE:
                                    {
                                        if (GameObject* go = instance->GetGameObject(sideEntranceDoor))
                                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case BOSS_CHESS:
                        {
                            if (state == DONE)
                                DoRespawnGameObject(dustCoveredChest, DAY);
                        }
                        break;
                    case BOSS_TERESTIAN:
                        {
                            if (state == IN_PROGRESS)
                            {
                                if (GameObject* go = instance->GetGameObject(strangeBookcase))
                                {
                                    HandleGameObject(strangeBookcase, false, go);
                                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                }
                            }
                            else
                            {
                                if (GameObject* go = instance->GetGameObject(strangeBookcase))
                                {
                                    HandleGameObject(strangeBookcase, true, go);
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                }
                            }
                        }
                        break;
                }

                return true;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case 16151:
                        midnightGUID = creature->GetGUID();
                        break;
                    case 15550:
                        attumenGUID = creature->GetGUID();
                        break;
                    case 16152:
                        attumenMountedGUID = creature->GetGUID();
                        break;
                    case 17225:
                        nightbaneGUID = creature->GetGUID();
                        break;
                    case 16816:
                        medivhGUID = creature->GetGUID();
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_CHESS_GAME:
                        {
                            switch (data)
                            {
                                case CHESS_GAME_STARTED:
                                    HandleGameObject(gamesmansDoor, false);
                                    HandleGameObject(gamesmansExitDoor, false);
                                    break;
                                case CHESS_GAME_FINISHED:
                                    {
                                        HandleGameObject(gamesmansDoor, true);

                                        if (GetBossState(BOSS_CHESS) == DONE)
                                            HandleGameObject(gamesmansExitDoor, true);
                                    }
                                    break;
                            }
                        }
                        break;
                }
            }

             void SetGuidData(uint32 identifier, ObjectGuid data) override
             {
                 switch (identifier)
                 {
                    case DATA_IMAGE_OF_MEDIVH: ImageGUID = data;
                 }
             }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 183932:
                    case 184278:
                    case 184279:
                    case 184274:
                    case 184280:
                    case 185521:
                    case 184517:
                    case 185134:
                        AddDoor(go, true);
                        break;
                    case 184276:
                        AddDoor(go, true);
                        gamesmansDoor = go->GetGUID();
                        break;
                    case 184277:
                        {
                            gamesmansExitDoor = go->GetGUID();

                            if (GetBossState(BOSS_CHESS) == DONE)
                                HandleGameObject(gamesmansExitDoor, true, go);
                        }
                        break;
                    case 184275:
                        {
                            sideEntranceDoor = go->GetGUID();

                            if (GetBossState(BOSS_OPERA) == DONE)
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                            else
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED);
                        }
                        break;
                    case 185119:
                        dustCoveredChest = go->GetGUID();
                        break;
                    case 184453:
                        strangeBookcase = go->GetGUID();
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 183932:
                    case 184278:
                    case 184279:
                    case 184274:
                    case 184280:
                    case 185521:
                    case 184517:
                    case 185134:
                    case 184276:
                        AddDoor(go, false);
                        break;
                }
            }

            uint32 GetData(uint32 uiData) const override
            {
                switch (uiData)
                {
                    case TYPE_OPERA_PERFORMANCE:    return operaEventId;
                    case TYPE_OPERA_EVENT:          return operaEvent;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 uiData) const override
            {
                switch (uiData)
                {
                    case BOSS_NIGHTBANE:                return nightbaneGUID;
                    case DATA_GO_STAGEDOORLEFT:         return stageDoorLeftGUID;
                    case DATA_GO_STAGEDOORRIGHT:        return stageDoorRightGUID;
                    case DATA_GO_CURTAINS:              return operaCurtainGUID;
                    case DATA_GO_SIDE_ENTRANCE_DOOR:    return sideEntranceDoor;
                    case DATA_GO_GAME_DOOR:             return gamesmansDoor;
                    case DATA_GO_GAME_EXIT_DOOR:        return gamesmansExitDoor;
                    case DATA_IMAGE_OF_MEDIVH:          return ImageGUID;
                    case BOSS_MEDIVH:                   return medivhGUID;
                }

                return ObjectGuid::Empty;
            }
        };
};

void AddSC_instance_karazhan()
{
    new instance_karazhan();
}
