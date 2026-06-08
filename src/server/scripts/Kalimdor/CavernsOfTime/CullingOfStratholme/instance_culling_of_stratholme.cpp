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

#include "CreatureTextMgr.h"
#include "culling_of_stratholme.h"

/* Culling of Stratholme encounters:
0 - Meathook
1 - Salramm the Fleshcrafter
2 - Chrono-Lord Epoch
3 - Mal'Ganis
4 - Infinite Corruptor (Heroic only)
*/

Position const ArthasPositions[5] =
{
    { 1920.8699f, 1287.1199f, 142.9349f, 6.2556f },
    { 2053.3742f, 1287.4409f, 142.5112f, 3.0913f },
    { 2364.0153f, 1193.1948f, 131.5131f, 3.2642f },
    { 2536.5407f, 1125.0069f, 130.6395f, 2.5536f },
    { 2356.7700f, 1407.2452f, 128.3908f, 3.2360f }
};

// Locations for necromancers and add to spawn
float Waves[ENCOUNTER_WAVES_NUMBER][ENCOUNTER_WAVES_MAX_SPAWNS][5] =
{
    {
        { NPC_GHOUL,        2177.512939f, 1247.313843f, 135.846695f, 1.696574f },
        { NPC_GHOUL,        2171.991943f, 1246.615845f, 135.745026f, 1.696574f },
        { NPC_GHOUL,        2164.698975f, 1255.392944f, 135.040878f, 0.490202f },
        { NPC_NECROMANCER,  2183.501465f, 1263.079102f, 134.859055f, 3.169981f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_GHOUL,        2254.434326f, 1163.427612f, 138.055038f, 2.077358f },
        { NPC_GHOUL,        2254.703613f, 1158.867798f, 138.212234f, 2.345532f },
        { NPC_GHOUL,        2257.615723f, 1162.310913f, 138.091202f, 2.077358f },
        { NPC_NECROMANCER,  2258.258057f, 1157.250732f, 138.272873f, 2.387766f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_GHOUL,        2352.863525f, 1207.819092f, 130.424271f, 4.949865f },
        { NPC_GHOUL,        2343.593750f, 1207.915039f, 130.781311f, 4.321547f },
        { NPC_STALKER,      2348.120117f, 1202.302490f, 130.491104f, 4.698538f },
        { NPC_NECROMANCER,  2348.257324f, 1212.202515f, 130.670135f, 4.450352f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_GHOUL,        2134.756840f, 1354.148071f, 131.885864f, 5.820131f },
        { NPC_GHOUL,        2137.073486f, 1362.464844f, 132.271637f, 5.820131f },
        { NPC_STALKER,      2139.825195f, 1356.277100f, 132.199615f, 5.820131f },
        { NPC_NECROMANCER,  2133.302246f, 1358.907837f, 132.037689f, 5.820131f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_MEATHOOK,     2232.190000f, 1331.933000f, 126.662000f, 3.150000f },
        { NPC_MEATHOOK,     2350.871094f, 1210.190674f, 130.397369f, 4.592840f },
        { NPC_MEATHOOK,     2259.661133f, 1154.442261f, 138.310562f, 2.399170f },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_GHOUL,        2264.207764f, 1170.892700f, 138.034973f, 2.860481f },
        { NPC_GHOUL,        2266.948975f, 1176.898926f, 137.976929f, 2.860481f },
        { NPC_NECROMANCER,  2264.013428f, 1174.055908f, 138.093094f, 2.860481f },
        { NPC_STALKER,      2269.215576f, 1170.109253f, 137.742691f, 2.860481f },
        { NPC_FIEND,        2273.106689f, 1176.101074f, 137.880508f, 2.860481f }
    },

    {
        { NPC_GHOUL,        2349.909180f, 1194.582642f, 130.417816f, 3.577001f },
        { NPC_GOLEM,        2349.701660f, 1188.436646f, 130.428864f, 3.908642f },
        { NPC_EGHOUL,       2354.662598f, 1185.692017f, 130.552032f, 3.577001f },
        { NPC_EGHOUL,       2354.716797f, 1191.614380f, 130.539810f, 3.577001f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_GHOUL,        2141.178223f, 1356.672607f, 132.235260f, 6.064591f },
        { NPC_CONSTRUCT,    2145.212891f, 1355.288086f, 132.288773f, 6.004838f },
        { NPC_NECROMANCER,  2137.078613f, 1357.612671f, 132.173340f, 6.004838f },
        { NPC_EGHOUL,       2139.402100f, 1352.541626f, 132.127518f, 5.812850f },
        { NPC_EGHOUL,       2142.408447f, 1360.760620f, 132.321564f, 5.812850f }
    },

    {
        { NPC_GHOUL,        2172.686279f, 1259.618164f, 134.391754f, 1.865499f },
        { NPC_FIEND,        2177.649170f, 1256.061157f, 135.096512f, 1.849572f },
        { NPC_CONSTRUCT,    2170.782959f, 1253.594849f, 134.973022f, 1.849572f },
        { NPC_NECROMANCER,  2175.595703f, 1249.041992f, 135.603531f, 1.849572f },
        { 0, 0, 0, 0, 0 }
    },

    {
        { NPC_SALRAMM,      2232.190000f, 1331.933000f, 126.662000f, 3.150000f },
        { NPC_SALRAMM,      2350.871094f, 1210.190674f, 130.397369f, 4.592840f },
        { NPC_SALRAMM,      2259.661133f, 1154.442261f, 138.310562f, 2.399170f },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 }
    }
};

// Locations for rifts to spawn to go
float RiftAndSpawnsLocations[ENCOUNTER_RIFT_NUMBER][ENCOUNTER_RIFT_MAX_SPAWNS][5] =
{
    {
        { NPC_TIME_RIFT,            2431.790039f, 1190.670044f, 148.076004f, 0.187923f },
        { NPC_INFINITE_ADVERSARY,   2433.857910f, 1185.612061f, 148.075974f, 4.566168f },
        { NPC_INFINITE_ADVERSARY,   2437.577881f, 1188.241089f, 148.075974f, 0.196999f },
        { NPC_INFINITE_AGENT,       2437.165527f, 1192.294922f, 148.075974f, 0.169247f },
        { NPC_INFINITE_HUNTER,      2434.989990f, 1197.679565f, 148.075974f, 0.715971f },
        { 0.0f, 0.0f, 0.0f, 0.0f }
    },

    {
        { NPC_TIME_RIFT,            2403.954834f, 1178.815430f, 148.075943f, 4.966126f },
        { NPC_INFINITE_AGENT,       2403.676758f, 1171.495850f, 148.075607f, 4.902797f },
        { NPC_INFINITE_HUNTER,      2407.691162f, 1172.162720f, 148.075607f, 4.963010f },
        { NPC_TIME_RIFT,            2414.217041f, 1133.446167f, 148.076050f, 1.706972f },
        { NPC_INFINITE_ADVERSARY,   2416.024658f, 1139.456177f, 148.076431f, 1.752129f },
        { NPC_INFINITE_HUNTER,      2410.866699f, 1139.680542f, 148.076431f, 1.752129f }
    },

    {
        { NPC_TIME_RIFT,            2433.081543f, 1099.869751f, 148.076157f, 1.809509f },
        { NPC_INFINITE_ADVERSARY,   2426.947998f, 1107.471680f, 148.076019f, 1.877580f },
        { NPC_INFINITE_HUNTER,      2432.944580f, 1108.896362f, 148.208160f, 2.199241f },
        { NPC_TIME_RIFT,            2444.077637f, 1114.366089f, 148.076157f, 3.049565f },
        { NPC_INFINITE_ADVERSARY,   2438.190674f, 1118.368164f, 148.076172f, 3.139232f },
        { NPC_INFINITE_AGENT,       2435.861328f, 1113.402954f, 148.169327f, 2.390271f }
    },

    {
        { NPC_TIME_RIFT,            2463.131592f, 1115.391724f, 152.473129f, 3.409651f },
        { NPC_EPOCH,                2451.809326f, 1112.901245f, 149.220459f, 3.363617f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f },
        { 0.0f, 0.0f, 0.0f, 0.0f }
    }
};

Position const ChromieSummonPos[] =
{
    { 1813.298f, 1283.578f, 142.3258f, 3.878161f },
    { 2273.725f, 1483.684f, 128.7205f, 6.057528f }
};

Position const HourglassSummonPos =     { 1811.764f, 1285.782f, 142.3466f, 4.00640f };

Position const MalganisSummonPos =      { 2296.559f, 1502.706f, 128.3623f, 5.27834f };

Position const InfiniteCorruptorPos =   { 2335.470f, 1262.040f, 132.9210f, 1.42079f };
Position const TimeRiftPos =            { 2334.626f, 1280.450f, 133.0066f, 1.72786f };
Position const GuardianOfTimePos =      { 2321.489f, 1268.383f, 132.8507f, 0.41887f };

enum Notifications
{
    POINT_KINGS_SQUARE_FOUNTAIN,
    POINT_MARKET_ROW_GATE,
    POINT_FESTIVAL_LANE_GATE,
    POINT_ELDERS_SQUARE_GATE,
    POINT_TOWN_HALL
};

DoorData const doorData[] =
{
    { GO_MALGANIS_GATE_2, DATA_MAL_GANIS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_EXIT_GATE,       DATA_MAL_GANIS, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { 0,                  0,              DOOR_TYPE_ROOM,    BOUNDARY_NONE } // END
};

class instance_culling_of_stratholme : public InstanceMapScript
{
    public:
        instance_culling_of_stratholme() : InstanceMapScript(CoSScriptName, 595) { }

        struct instance_culling_of_stratholme_InstanceMapScript : public InstanceScript
        {
            instance_culling_of_stratholme_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);

                eventTimer = 0;
                memset(&m_data, NOT_STARTED, sizeof(m_data));
                waveCounter = 0;
                riftCounter = 0;
                waveSpawnCount = 0;
                riftSpawnCount = 0;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_CHROMIE:
                        chromieGUID = creature->GetGUID();
                        break;
                    case NPC_ARTHAS:
                        arthasGUID = creature->GetGUID();
                        break;
                    case NPC_MEATHOOK:
                        meathookGUID = creature->GetGUID();
                        break;
                    case NPC_SALRAMM:
                        salrammGUID = creature->GetGUID();
                        break;
                    case NPC_EPOCH:
                        epochGUID = creature->GetGUID();
                        break;
                    case NPC_MAL_GANIS:
                        malGanisGUID = creature->GetGUID();
                        break;
                    case NPC_INFINITE:
                        infiniteGUID = creature->GetGUID();
                        DoUpdateWorldState(WORLDSTATE_TIME_GUARDIAN_SHOW, 1);
                        break;
                    case NPC_GENERIC_BUNNY:
                        genericBunnyGUID = creature->GetGUID();
                        break;
                    case NPC_LORDAERON_CRIER:
                        creature->setActive(true);
                        crierGUID = creature->GetGUID();
                        break;
                    case NPC_ZOMBIE:
                        creature->Respawn();
                        zombieGUIDs.push_back(creature->GetGUID());
                        if (m_data[DATA_PURGE] < IN_PROGRESS)
                            creature->SetPhaseMask(2, true);
                        break;
                    case NPC_STRATHOLME_CITIZEN:
                    case NPC_STRATHOLME_RESIDENT:
                        if (creature->IsSummon())
                            break;

                        creature->Respawn();
                        civiliansToHorrify.push_back(creature->GetGUID());

                        if (m_data[DATA_PURGE] == DONE)
                        {
                            creature->SetReactState(REACT_PASSIVE);
                            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                            creature->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
                        }
                        break;
                    case NPC_AGITATED_STRATH_CITIZEN:
                    case NPC_AGITATED_STRATH_RESIDENT:
                    case 30994:
                    case 31028:
                    case 30570:
                        civiliansToDespawn.push_back(creature->GetGUID());
                        if (m_data[DATA_PURGE] == DONE)
                            creature->DespawnOrUnsummon();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_SHKAF_GATE:
                        shkafGateGUID = go->GetGUID();
                        if (GetBossState(DATA_EPOCH) == DONE)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        break;
                    case GO_MALGANIS_GATE_1:
                        malGanisGate1GUID = go->GetGUID();
                        break;
                    case GO_MALGANIS_GATE_2:
                        malGanisGate2GUID = go->GetGUID();
                        AddDoor(go, true);
                        break;
                    case GO_EXIT_GATE:
                        exitGateGUID = go->GetGUID();
                        AddDoor(go, true);
                        break;
                    case GO_MALGANIS_CHEST_N:
                    case GO_MALGANIS_CHEST_H:
                        malGanisChestGUID = go->GetGUID();
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_MALGANIS_GATE_2:
                    case GO_EXIT_GATE:
                        AddDoor(go, false);
                        break;
                }
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case DATA_EPOCH:
                        if (state == DONE)
                            m_data[DATA_TOWN_HALL] = DONE;
                        break;
                    case DATA_INFINITE:
                        if (state == DONE)
                        {
                            DoUpdateWorldState(WORLDSTATE_TIME_GUARDIAN_SHOW, 0);
                            DoUpdateWorldState(WORLDSTATE_TIME_GUARDIAN, 0);
                        }
                        break;
                    case DATA_MAL_GANIS:
                        if (state == DONE)
                        {
                            if (GameObject* go = instance->GetGameObject(malGanisChestGUID))
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                            instance->SummonCreature(NPC_CHROMIE_3, ChromieSummonPos[1]);
                        }
                        break;
                }

                SaveToDB();
                return true;
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() == TYPEID_UNIT)
                {
                    switch (unit->GetEntry())
                    {
                        // Waves
                        case NPC_MEATHOOK:
                        case NPC_SALRAMM:
                        case NPC_ZOMBIE:
                        case NPC_GHOUL:
                        case NPC_NECROMANCER:
                        case NPC_STALKER:
                        case NPC_FIEND:
                        case NPC_GOLEM:
                        case NPC_EGHOUL:
                        case NPC_CONSTRUCT:
                        {
                            for (auto& guid : waveGUIDs)
                            {
                                if (guid == unit->GetGUID())
                                {
                                    --waveSpawnCount;

                                    if (!waveSpawnCount)
                                        events.ScheduleEvent(EVENT_SPAWN_WAVE, unit->GetEntry() == NPC_MEATHOOK ? 30000 : 1000);
                                }
                            }

                            break;
                        }
                        // Rifts
                        case NPC_EPOCH:
                        case NPC_INFINITE_ADVERSARY:
                        case NPC_INFINITE_AGENT:
                        case NPC_INFINITE_HUNTER:
                        {
                            --riftSpawnCount;

                            if (!riftSpawnCount)
                                DespawnCreatureContainer(riftGUIDs);

                            break;
                        }
                    }
                }
            }

            ObjectGuid GetGuidData(uint32 identifier) const override
            {
                switch (identifier)
                {
                    case DATA_ARTHAS:
                        return arthasGUID;
                    case DATA_MEATHOOK:
                        return meathookGUID;
                    case DATA_SALRAMM:
                        return salrammGUID;
                    case DATA_EPOCH:
                        return epochGUID;
                    case DATA_MAL_GANIS:
                        return malGanisGUID;
                    case DATA_INFINITE:
                        return infiniteGUID;
                    case DATA_SHKAF_GATE:
                        return shkafGateGUID;
                    case DATA_MAL_GANIS_GATE_1:
                        return malGanisGate1GUID;
                    case DATA_MAL_GANIS_GATE_2:
                        return malGanisGate2GUID;
                    case DATA_EXIT_GATE:
                        return exitGateGUID;
                    case DATA_MAL_GANIS_CHEST:
                        return malGanisChestGUID;
                }

                return ObjectGuid::Empty;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_REVEAL_CRATE:
                        if (m_data[DATA_CRATE_COUNT] == 5)
                            return;

                        ++m_data[DATA_CRATE_COUNT];

                        if (m_data[DATA_CRATE_COUNT] == 5)
                        {
                            if (Creature* bunny = instance->GetCreature(genericBunnyGUID))
                                bunny->CastSpell(bunny, SPELL_CRATES_CREDIT, true);

                            instance->SummonCreature(NPC_HOURGLASS, HourglassSummonPos);

                            // Summon Chromie and global whisper
                            if (Creature* chromie = instance->SummonCreature(NPC_CHROMIE_2, ChromieSummonPos[0]))
                                if (!instance->GetPlayers().isEmpty())
                                    chromie->AI()->Talk(SAY_CRATES_COMPLETED);
                        }

                        DoUpdateWorldState(WORLDSTATE_CRATES_REVEALED, m_data[DATA_CRATE_COUNT]);
                        break;
                    case ACTION_START_INTRO:
                        if (Creature* arthas = instance->GetCreature(arthasGUID))
                            arthas->AI()->DoAction(ACTION_START_INTRO);

                        DoUpdateWorldState(WORLDSTATE_SHOW_CRATES, 0);
                        m_data[DATA_INTRO] = IN_PROGRESS;
                        break;
                    case ACTION_SKIP_INTRO:
                        if (Creature* arthas = instance->GetCreature(arthasGUID))
                            arthas->DespawnOrUnsummon();

                        if (Creature* arthas = instance->SummonCreature(NPC_ARTHAS, ArthasPositions[1]))
                            arthas->AI()->DoAction(ACTION_SKIP_INTRO);

                        m_data[DATA_INTRO] = SPECIAL;
                        break;
                    case ACTION_TURN_ZOMBIES:
                        for (auto& guid : zombieGUIDs)
                            if (Creature* zombie = instance->GetCreature(guid))
                                zombie->SetPhaseMask(1, true);

                        if (!civiliansToDespawn.empty())
                            DespawnCreatureContainer(civiliansToDespawn);

                        for (auto& guid : civiliansToHorrify)
                            if (Creature* civilian = instance->GetCreature(guid))
                            {
                                if (civilian->GetEntry() == NPC_ZOMBIE)
                                    continue;

                                civilian->SetReactState(REACT_PASSIVE);
                                civilian->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                                civilian->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
                            }
                        break;
                    case ACTION_START_INFINITE_COUNTER:
                        if (!infiniteGUID)
                        {
                            eventTimer = 25;
                            events.ScheduleEvent(EVENT_INFINITE_TIMER, 0);
                        }
                        break;
                    case ACTION_START_WAVES:
                        if (instance->IsHeroic())
                            DoAction(ACTION_START_INFINITE_COUNTER);

                        waveCounter = 0;
                        events.ScheduleEvent(EVENT_SPAWN_WAVE, 15000);
                        break;
                    case ACTION_START_TOWN_HALL:
                        if (Creature* arthas = instance->GetCreature(arthasGUID))
                            arthas->DespawnOrUnsummon();

                        if (Creature* arthas = instance->SummonCreature(NPC_ARTHAS, ArthasPositions[2]))
                        {
                            arthas->AI()->DoAction(ACTION_START_TOWN_HALL);
                            sCreatureTextMgr->SendChat(arthas, 15, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_MAP, 14297);
                        }

                        DoUpdateWorldState(WORLDSTATE_WAVE_COUNT, 0);

                        riftCounter = 0;

                        if (m_data[DATA_TOWN_HALL] != DONE)
                            m_data[DATA_TOWN_HALL] = IN_PROGRESS;

                        m_data[DATA_PURGE] = DONE;
                        break;
                    case ACTION_NEXT_RIFT:
                        SpawnRift(riftCounter);
                        ++riftCounter;
                        break;
                    case ACTION_SPAWN_MALGANIS:
                        if (Creature* malganis = instance->SummonCreature(NPC_MAL_GANIS, MalganisSummonPos))
                            malganis->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_PACIFIED);
                        break;
                    case ACTION_RESPAWN_ARTHAS:
                        events.ScheduleEvent(EVENT_RESPAWN_ARTHAS, 20000);
                }

                SaveToDB();
            }

            class DelayEventStartCombat : public BasicEvent
            {
            public:
                DelayEventStartCombat(Creature* creature) : me(creature) { }

                bool Execute(uint64, uint32) override
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);

                    if (Creature* arthas = me->FindNearestCreature(NPC_ARTHAS, 100.0f))
                        me->GetMotionMaster()->MoveSplinePoint(arthas->GetPosition(), 0.0f, false, false, (Unit*)0, 0.0f, false, true);

                    return true;
                }

            private:
                Creature* me;
            };

            void SpawnRift(uint8 id)
            {
                Position pos;
                riftGUIDs.clear();
                riftSpawnGUIDs.clear();
                riftSpawnCount = 0;

                for (uint8 i = 0; i < ENCOUNTER_RIFT_MAX_SPAWNS; i++)
                {
                    if (RiftAndSpawnsLocations[id][i][0] == NPC_TIME_RIFT)
                    {
                        pos = Position(RiftAndSpawnsLocations[id][i][1], RiftAndSpawnsLocations[id][i][2], RiftAndSpawnsLocations[id][i][3], RiftAndSpawnsLocations[id][i][4]);

                        if (Creature* rift = instance->SummonCreature(RiftAndSpawnsLocations[id][i][0], pos))
                            riftGUIDs.push_back(rift->GetGUID());

                        continue;
                    }

                    if (!RiftAndSpawnsLocations[id][i][0])
                        break;

                    if (Creature* spawn = instance->SummonCreature(RiftAndSpawnsLocations[id][i][0], pos))
                    {
                        spawn->GetMotionMaster()->MoveSplinePoint(RiftAndSpawnsLocations[id][i][1], RiftAndSpawnsLocations[id][i][2], RiftAndSpawnsLocations[id][i][3], 0.0f, false);
                        spawn->m_Events.AddEvent(new DelayEventStartCombat(spawn), spawn->m_Events.CalculateTime(spawn->GetSplineDuration() + (spawn->GetEntry() == NPC_EPOCH ? 8000 : 500)));
                        riftSpawnGUIDs.push_back(spawn->GetGUID());
                        ++riftSpawnCount;
                    }
                }
            }

            void SendPOI(float x, float y, std::string text)
            {
                Map::PlayerList const& players = instance->GetPlayers();

                if (players.isEmpty())
                    return;

                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        WorldPacket data(SMSG_GOSSIP_POI, 4 + 4 + 4 + 4 + 4 + 10);
                        data << uint32(99);
                        data << float(x);
                        data << float(y);
                        data << uint32(ICON_POI_REDFLAG);
                        data << uint32(0);
                        data << text;
                        player->GetSession()->SendPacket(&data);
                    }
                }
            }

            void NotifyPlayers(uint8 pos)
            {
                if (Creature* crier = instance->GetCreature(crierGUID))
                    sCreatureTextMgr->SendChat(crier, pos, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_AREA);

                float x = 0, y = 0;
                std::string string;

                switch (pos)
                {
                    case POINT_KINGS_SQUARE_FOUNTAIN:
                        x = 2123.5f;
                        y = 1355.0f;
                        string = "King's Square Fountain";
                        break;
                    case POINT_MARKET_ROW_GATE:
                        x = 2227.0f;
                        y = 1330.6f;
                        string = "Market Row Gate";
                        break;
                    case POINT_FESTIVAL_LANE_GATE:
                        x = 2351.4f;
                        y = 1213.2f;
                        string = "Festival Lane Gate";
                        break;
                    case POINT_ELDERS_SQUARE_GATE:
                        x = 2180.9f;
                        y = 1239.8f;
                        string = "Elders Square Gate";
                        break;
                    case POINT_TOWN_HALL:
                        x = 2260.8f;
                        y = 1162.6f;
                        string = "Town Hall";
                        break;
                }

                SendPOI(x, y, string);
            }

            class DelayEventMovePath : public BasicEvent
            {
            public:
                DelayEventMovePath(Creature* creature, uint8 pathId) : me(creature), m_path(pathId) { }

                bool Execute(uint64, uint32) override
                {
                    me->GetMotionMaster()->MoveSplinePath(m_path, false, true, 2.0f, true);
                    return true;
                }

            private:
                Creature* me;
                uint8 m_path;
            };

            void SpawnWaveGroup(uint32 id)
            {
                uint8 notifyPoint = 0;
                waveGUIDs.clear();

                // At wave 5 and 10, spawn the boss
                if (id == 4 || id == 9)
                {
                    // Randomizes boss spawn point
                    uint8 rand = urand(0, 2);
                    if (Creature* boss = instance->SummonCreature(Waves[id][0][0], Position(Waves[id][rand][1], Waves[id][rand][2], Waves[id][rand][3], Waves[id][rand][4])))
                    {
                        waveGUIDs.push_back(boss->GetGUID());
                        boss->setActive(true);
                        boss->GetMotionMaster()->MoveSplinePath(rand + 1, false, true, 0.0f, true);
                    }

                    switch (rand)
                    {
                        case 0:
                            notifyPoint = POINT_MARKET_ROW_GATE;
                            break;
                        case 1:
                            notifyPoint = POINT_FESTIVAL_LANE_GATE;
                            break;
                        case 2:
                            notifyPoint = POINT_TOWN_HALL;
                            break;
                    }

                    NotifyPlayers(notifyPoint);
                    ++waveSpawnCount;
                    return;
                }

                Creature* leader = nullptr;
                // Spawns the group, sets a follow leader, and inititates the path
                for (uint32 i = 0; i < ENCOUNTER_WAVES_MAX_SPAWNS; ++i)
                {
                    if (!Waves[id][i][0])
                        break;

                    if (Creature* spawn = instance->SummonCreature(Waves[id][i][0], Position(Waves[id][i][1], Waves[id][i][2], Waves[id][i][3], Waves[id][i][4])))
                    {
                        if (leader)
                        {
                            leader->SetWalk(true);
                            spawn->GetMotionMaster()->MoveFollow(leader, 1.5f, M_PI_2 + (i * (M_PI / 4.0f)));
                            spawn->SetWalk(true);
                        }
                        else
                        {
                            leader = spawn;
                            // 5 second delay to finish their spawn animation
                            leader->m_Events.AddEvent(new DelayEventMovePath(leader, id + 1), leader->m_Events.CalculateTime(5000));
                        }

                        spawn->setActive(true);
                        waveGUIDs.push_back(spawn->GetGUID());
                    }

                    ++waveSpawnCount;
                }

                switch (id)
                {
                    case 0:
                    case 8:
                        notifyPoint = POINT_ELDERS_SQUARE_GATE;
                        break;
                    case 1:
                    case 5:
                        notifyPoint = POINT_TOWN_HALL;
                        break;
                    case 2:
                    case 6:
                        notifyPoint = POINT_FESTIVAL_LANE_GATE;
                        break;
                    case 3:
                    case 7:
                        notifyPoint = POINT_KINGS_SQUARE_FOUNTAIN;
                        break;
                }

                NotifyPlayers(notifyPoint);
            }

            void Update(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESPAWN_ARTHAS:
                            SpawnArthas();
                            break;
                        case EVENT_SPAWN_WAVE:
                            if (waveCounter == ENCOUNTER_WAVES_NUMBER)
                            {
                                DoAction(ACTION_START_TOWN_HALL);
                                DoUpdateWorldState(WORLDSTATE_WAVE_COUNT, 0);
                                return;
                            }

                            SpawnWaveGroup(waveCounter);
                            ++waveCounter;
                            DoUpdateWorldState(WORLDSTATE_WAVE_COUNT, waveCounter);
                            break;
                        case EVENT_INFINITE_TIMER:
                            DoUpdateWorldState(WORLDSTATE_TIME_GUARDIAN, eventTimer);

                            switch (eventTimer)
                            {
                                case 25:
                                    if (instance->HavePlayers())
                                        if (Creature* chromie = instance->GetCreature(chromieGUID))
                                            chromie->AI()->Talk(SAY_INFINITE_START);

                                    instance->SummonCreature(NPC_INFINITE, InfiniteCorruptorPos);
                                    instance->SummonCreature(NPC_TIME_RIFT, TimeRiftPos);
                                    instance->SummonCreature(NPC_GUARDIAN_OF_TIME, GuardianOfTimePos);
                                    break;
                                case 5:
                                    if (instance->HavePlayers())
                                        if (Creature* chromie = instance->GetCreature(chromieGUID))
                                            chromie->AI()->Talk(SAY_INFINITE);
                                    break;
                                case 0:
                                    if (instance->HavePlayers())
                                        if (Creature* chromie = instance->GetCreature(chromieGUID))
                                            chromie->AI()->Talk(SAY_INFINITE_FAIL);

                                    if (Creature* infinite = instance->GetCreature(infiniteGUID))
                                    {
                                        if (Creature* guardian = infinite->FindNearestCreature(NPC_GUARDIAN_OF_TIME, 100.0f))
                                            infinite->Kill(guardian);

                                        if (Creature* rift = infinite->FindNearestCreature(NPC_TIME_RIFT, 100.0f))
                                        {
                                            infinite->GetMotionMaster()->MovePoint(0, rift->GetPositionX(), rift->GetPositionY(), rift->GetPositionZ());
                                            rift->DespawnOrUnsummon(3000);
                                        }

                                        infinite->DespawnOrUnsummon(3000);
                                        infinite->AI()->Talk(SAY_FAIL_EVENT);
                                    }

                                    DoUpdateWorldState(WORLDSTATE_TIME_GUARDIAN_SHOW, 0);
                                    return;
                            }

                            events.ScheduleEvent(EVENT_INFINITE_TIMER, 60000);
                            --eventTimer;
                            break;
                    }

                    SaveToDB();
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type < MAX_DATA)
                    m_data[type] = data;

                SaveToDB();
            }

            uint32 GetData(uint32 type) const override
            {
                if (type < MAX_DATA)
                    return m_data[type];

                return 0;
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                for (uint8 i = 0; i < MAX_DATA; ++i)
                    data << m_data[i] << ' ';
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                for (uint8 i = 0; i < MAX_DATA; ++i)
                    data >> m_data[i];
            }

            void InitializeAfterLoad() override
            {
                if (m_data[DATA_CRATE_COUNT] == 5)
                {
                    if (Creature* bunny = instance->GetCreature(genericBunnyGUID))
                        bunny->CastSpell(bunny, SPELL_CRATES_CREDIT, true);

                    instance->SummonCreature(NPC_HOURGLASS, HourglassSummonPos);
                    instance->SummonCreature(NPC_CHROMIE_2, ChromieSummonPos[0]);
                }

                if (m_data[DATA_INTRO] <= IN_PROGRESS)
                {
                    DoUpdateWorldState(WORLDSTATE_CRATES_REVEALED, m_data[DATA_CRATE_COUNT]);
                    m_data[DATA_INTRO] = NOT_STARTED;
                }
                else
                    DoUpdateWorldState(WORLDSTATE_CRATES_REVEALED, 0);

                SpawnArthas();
            }

            Position ChooseRespawnPos()
            {
                Position pos = ArthasPositions[0];

                if (m_data[DATA_GAUNTLET] == DONE)
                    pos = ArthasPositions[4];
                else if (m_data[DATA_TOWN_HALL] == DONE)
                    pos = ArthasPositions[3];
                else if (m_data[DATA_PURGE] == DONE)
                    pos = ArthasPositions[2];
                else if (m_data[DATA_INTRO] == DONE || m_data[DATA_INTRO] == SPECIAL)
                    pos = ArthasPositions[1];

                return pos;
            }

            void SpawnArthas()
            {
                if (!riftGUIDs.empty())
                    DespawnCreatureContainer(riftGUIDs);

                if (!riftSpawnGUIDs.empty())
                    DespawnCreatureContainer(riftSpawnGUIDs);

                waveSpawnCount = 0;
                riftSpawnCount = 0;
                riftCounter = 0;

                if (m_data[DATA_CRUSADERS_SQUARE] == DONE)
                    return;

                if (Creature* arthas = instance->SummonCreature(NPC_ARTHAS, ArthasPositions[0]))
                    arthas->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                if (m_data[DATA_INTRO] == DONE || m_data[DATA_INTRO] == SPECIAL)
                    DoAction(ACTION_SKIP_INTRO);

                if (m_data[DATA_TOWN_HALL] == DONE || m_data[DATA_GAUNTLET] == DONE)
                {
                    if (Creature* arthas = instance->GetCreature(arthasGUID))
                        arthas->DespawnOrUnsummon();

                    if (Creature* arthas = instance->SummonCreature(NPC_ARTHAS, ChooseRespawnPos()))
                    {
                        if (m_data[DATA_INTRO] != NOT_STARTED)
                        {
                            arthas->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC);
                            arthas->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        }
                    }
                }
                else if (m_data[DATA_PURGE] == DONE)
                    DoAction(ACTION_START_TOWN_HALL);
            }

        private:
            ObjectGuid chromieGUID;
            ObjectGuid arthasGUID;
            ObjectGuid meathookGUID;
            ObjectGuid salrammGUID;
            ObjectGuid epochGUID;
            ObjectGuid malGanisGUID;
            ObjectGuid infiniteGUID;
            ObjectGuid shkafGateGUID;
            ObjectGuid malGanisGate1GUID;
            ObjectGuid malGanisGate2GUID;
            ObjectGuid exitGateGUID;
            ObjectGuid malGanisChestGUID;
            ObjectGuid genericBunnyGUID;
            ObjectGuid crierGUID;

            GuidVector waveGUIDs;
            GuidVector riftGUIDs;
            GuidVector riftSpawnGUIDs;
            GuidVector zombieGUIDs;
            GuidVector civiliansToHorrify;
            GuidVector civiliansToDespawn;

            uint32 m_data[MAX_DATA];

            uint32 eventTimer;
            uint8 waveCounter;
            uint8 waveSpawnCount;
            uint8 riftCounter;
            uint8 riftSpawnCount;

            EventMap events;
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_culling_of_stratholme_InstanceMapScript(map);
        }
};

void AddSC_instance_culling_of_stratholme()
{
    new instance_culling_of_stratholme();
}
