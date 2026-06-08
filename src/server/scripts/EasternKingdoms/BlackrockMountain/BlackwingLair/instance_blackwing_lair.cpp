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
#include "ScriptedCreature.h"
#include "PassiveAI.h"
#include "blackwing_lair.h"
#include "Player.h"

static DoorData const doorData[] =
{
    { 176964,   BOSS_RAZORGORE,     DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 176965,   BOSS_RAZORGORE,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 176965,   BOSS_VAELASTRAZ,    DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 175185,   BOSS_VAELASTRAZ,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 179364,   BOSS_VAELASTRAZ,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 179365,   BOSS_BROODLORD,     DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 179365,   BOSS_FIREMAW,       DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 185483,   BOSS_EBONROC,       DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 185483,   BOSS_FLAMEGOR,      DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 185483,   BOSS_CHROMAGGUS,    DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 179117,   BOSS_CHROMAGGUS,    DOOR_TYPE_PASSAGE,  BOUNDARY_NONE },
    { 176966,   BOSS_NEFARIAN,      DOOR_TYPE_ROOM,     BOUNDARY_NONE },
    { 0,        0,                  DOOR_TYPE_ROOM,     BOUNDARY_NONE },
};

Position const RazorgoreMinionsSP[8] =
{
    { -7661.207520f, -1043.268188f, 407.199554f, 6.280452f },
    { -7644.145020f, -1065.628052f, 407.204956f, 0.501492f },
    { -7624.260742f, -1095.196899f, 407.205017f, 0.544694f },
    { -7608.501953f, -1116.077271f, 407.199921f, 0.816443f },
    { -7531.841797f, -1063.765381f, 407.199615f, 2.874187f },
    { -7547.319336f, -1040.971924f, 407.205078f, 3.789175f },
    { -7568.547852f, -1013.112488f, 407.204926f, 3.773467f },
    { -7584.175781f, -989.6691289f, 407.199585f, 4.527447f },
};

const GOPosition EggSP[30] =
{
    { -7619.756f, -1058.941f, 408.4904f, 1.815142f, 0.f, 0.f, 0.78801060f, 0.6156617f },
    { -7601.142f, -1077.111f, 408.2178f, 5.009095f, 0.f, 0.f, -0.5948229f, 0.8038568f },
    { -7597.528f, -1094.538f, 408.4904f, 2.373644f, 0.f, 0.f, 0.92718320f, 0.3746083f },
    { -7618.098f, -1069.328f, 408.4904f, 4.956738f, 0.f, 0.f, -0.6156607f, 0.7880114f },
    { -7594.374f, -1102.896f, 408.4904f, 5.375615f, 0.f, 0.f, -0.4383707f, 0.8987942f },
    { -7628.317f, -1044.573f, 408.4904f, 6.108654f, 0.f, 0.f, -0.0871553f, 0.9961947f },
    { -7604.356f, -1060.245f, 408.1571f, 3.508117f, 0.f, 0.f, -0.9832544f, 0.1822380f },
    { -7609.944f, -1035.106f, 408.4904f, 4.345870f, 0.f, 0.f, -0.8241262f, 0.5664061f },
    { -7584.680f, -1075.842f, 408.4904f, 3.019413f, 0.f, 0.f, 0.99813460f, 0.0610517f },
    { -7598.997f, -1044.769f, 408.1571f, 5.253442f, 0.f, 0.f, -0.4924231f, 0.8703560f },
    { -7576.924f, -1083.691f, 413.3812f, 3.385940f, 0.f, 0.f, -0.9925461f, 0.1218700f },
    { -7578.640f, -1089.948f, 413.3812f, 2.216565f, 0.f, 0.f, 0.89493370f, 0.4461992f },
    { -7588.843f, -1053.786f, 408.1571f, 4.555311f, 0.f, 0.f, -0.7604055f, 0.6494485f },
    { -7572.491f, -1095.034f, 413.3812f, 3.420850f, 0.f, 0.f, -0.9902678f, 0.1391754f },
    { -7626.688f, -1011.714f, 413.3809f, 0.226892f, 0.f, 0.f, 0.11320300f, 0.9935719f },
    { -7592.379f, -1035.677f, 408.1571f, 1.623156f, 0.f, 0.f, 0.72537420f, 0.6883547f },
    { -7568.621f, -1086.578f, 413.3812f, 0.855210f, 0.f, 0.f, 0.41469290f, 0.9099615f },
    { -7611.604f, -1020.322f, 413.3812f, 3.089183f, 0.f, 0.f, 0.99965670f, 0.0262016f },
    { -7568.273f, -1097.680f, 413.3809f, 2.792518f, 0.f, 0.f, 0.98480700f, 0.1736523f },
    { -7580.799f, -1067.292f, 408.4904f, 3.298687f, 0.f, 0.f, -0.9969168f, 0.0784664f },
    { -7569.380f, -1079.727f, 413.3812f, 3.595379f, 0.f, 0.f, -0.9743700f, 0.2249513f },
    { -7579.486f, -1051.485f, 408.1571f, 0.523598f, 0.f, 0.f, 0.25881860f, 0.9659259f },
    { -7564.887f, -1058.870f, 408.4904f, 2.286379f, 0.f, 0.f, 0.90996070f, 0.4146944f },
    { -7563.152f, -1088.705f, 413.3812f, 5.829401f, 0.f, 0.f, -0.2249508f, 0.9743701f },
    { -7577.844f, -1035.970f, 408.4904f, 5.166176f, 0.f, 0.f, -0.5299187f, 0.8480484f },
    { -7586.365f, -1024.429f, 408.4904f, 3.351047f, 0.f, 0.f, -0.9945211f, 0.1045355f },
    { -7566.002f, -1045.929f, 408.4904f, 3.054327f, 0.f, 0.f, 0.99904820f, 0.0436192f },
    { -7549.479f, -1069.964f, 408.4904f, 5.759587f, 0.f, 0.f, -0.2588186f, 0.9659259f },
    { -7554.418f, -1061.500f, 408.4904f, 3.996807f, 0.f, 0.f, -0.9099607f, 0.4146944f },
    { -7592.354f, -1010.842f, 408.4904f, 3.735006f, 0.f, 0.f, -0.9563046f, 0.2923723f },
};

const Position GrethokSP = { -7616.541f, -1024.097f, 413.4645f, 5.270895f };

const Position RazorgoreSP = { -7571.695f, -1088.246f, 413.4645f, 2.164208f };

const Position OrbTriggerSP = { -7615.508f, -1025.585f, 413.4645f, 5.235988f };

uint32 const RazorgoreMinionsEntry[4] =
{
    NPC_BLACKWING_TASKMASTER,
    NPC_BLACKWING_LEGIONAIRE,
    NPC_BLACKWING_MAGE,
    NPC_BLACKWING_WARLOCK,
};

const Position NefariusSP = { -7587.759766f, -1261.430054f, 482.209991f, 0.61f };

class instance_blackwing_lair : public InstanceMapScript
{
    public:
        instance_blackwing_lair() : InstanceMapScript(BRLScriptName, 469) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetBossNumber(MAX_BOSSES);
                SetHeaders(DataHeader);
                LoadDoorData(doorData);
            }

            enum
            {
                EVENT_RAZOR_SPAWN       = 1,
                EVENT_RAZOR_PHASE_TWO   = 2,
                EVENT_RESPAWN_NEFARIUS  = 3,
                EVENT_RESPAWN_RAZORGORE = 4,
                EVENT_RELOAD_RAZORGORE  = 5,

                GO_RAZORGORE_EGG        = 177807,
            };

            // Misc
            EventMap events;

            // Razorgore
            GuidList razorgoreOrcs;
            GuidList razorgoreDragons;
            ObjectGuid razorgoreGUID;
            ObjectGuid orbTriggerGUID;
            ObjectGuid orbOfDominationGUID;
            ObjectGuid grethokGUID;
            ObjectGuid eggGUID[30];
            uint32 eggsEvent;
            uint8 eggsCount;

            // Vaelastrasz the Corrupt
            ObjectGuid vaelastraszTheCorruptGUID;

            // Broodlord Lashlayer
            ObjectGuid broodlordLashlayerGUID;

            // 3 Dragons
            ObjectGuid firemawGUID;
            ObjectGuid ebonrocGUID;
            ObjectGuid flamegorGUID;

            // Chormaggus
            uint32 chromaggusBreathData[2];
            ObjectGuid chromaggusGUID;
            ObjectGuid chromaggusDoorGUID;

            // Nefarian
            ObjectGuid lordVictorNefariusGUID;
            ObjectGuid nefarianGUID;
            ObjectGuid throneGUID;

            void Initialize() override
            {
                eggsCount = 0;
                eggsEvent = NOT_STARTED;
                memset(&chromaggusBreathData, 0, sizeof(chromaggusBreathData));
            }

            void InitializeAfterLoad() override
            {
                if (GetBossState(BOSS_RAZORGORE) != DONE)
                {
                    LoadRazorgoreEncounter();

                    if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                        orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                }

                if (!(chromaggusBreathData[0] && chromaggusBreathData[1]))
                {
                    uint32 values[5] = { 23308, 23310, 23313, 23315, 23187 };
                    std::random_shuffle(values, values + 5);

                    for (int i = 0; i < 2; ++i)
                        chromaggusBreathData[i] = values[i];

                    SaveToDB();
                }

                if (GetBossState(BOSS_NEFARIAN) != DONE)
                    if (Creature* nefarius = instance->SummonCreature(NPC_VICTOR_NEFARIUS, NefariusSP))
                        lordVictorNefariusGUID = nefarius->GetGUID();
            }

            void FailRazorgoreEncounter()
            {
                eggsCount = 0;
                eggsEvent = NOT_STARTED;
                events.Reset();
                DespawnCreature(razorgoreGUID);
                DespawnCreature(orbTriggerGUID);
                DespawnCreature(grethokGUID);
                DespawnCreatureContainer(razorgoreOrcs);
                DespawnCreatureContainer(razorgoreDragons);

                for (uint8 i = 0; i < 30; ++i)
                    DespawnGO(eggGUID[i]);

                if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                    orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                events.ScheduleEvent(EVENT_RELOAD_RAZORGORE, 5000);
            }

            void LoadRazorgoreEncounter()
            {
                if (Creature* razorgore = instance->SummonCreature(NPC_RAZORGORE, RazorgoreSP))
                    razorgoreGUID = razorgore->GetGUID();

                if (Creature* orbTrigger = instance->SummonCreature(NPC_ORB_TRIGGER, OrbTriggerSP))
                {
                    orbTriggerGUID = orbTrigger->GetGUID();
                    orbTrigger->CastSpell((Unit*)NULL, 23014, false);
                }

                if (TempSummon* grethok = instance->SummonCreature(NPC_GRETHOK_THE_CONTROLLER, GrethokSP, NULL, 30000))
                {
                    grethokGUID = grethok->GetGUID();
                    grethok->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                    grethok->CastSpell((Unit*)NULL, 23018, false);
                }

                for (uint8 i = 0; i < 30; ++i)
                    if (GameObject* egg = instance->SummonGameObject(GO_RAZORGORE_EGG, EggSP[i]))
                        eggGUID[i] = egg->GetGUID();
            }

            void OnUnitDeath(Unit* unit) override
            {
                switch (unit->GetEntry())
                {
                    case NPC_RAZORGORE:
                        {
                            if (eggsEvent != DONE)
                                FailRazorgoreEncounter();
                        }
                        break;
                    case NPC_BLACKWING_DRAGON:
                        razorgoreDragons.remove(unit->GetGUID());
                        break;
                    case NPC_BLACKWING_TASKMASTER:
                    case NPC_BLACKWING_LEGIONAIRE:
                    case NPC_BLACKWING_WARLOCK:
                    case NPC_BLACKWING_MAGE:
                        razorgoreOrcs.remove(unit->GetGUID());
                        break;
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
                        case EVENT_RAZOR_SPAWN:
                            {
                                bool canSummonDragon = razorgoreDragons.size() < 12;
                                bool canSummonOrc = razorgoreOrcs.size() < 40;

                                if (canSummonDragon && urand(0, 1))
                                {
                                    if (TempSummon* minion = instance->SummonCreature(NPC_BLACKWING_DRAGON, RazorgoreMinionsSP[urand(0, 7)], NULL, 10000))
                                    {
                                        minion->SetInCombatWithZone();
                                        razorgoreDragons.push_back(minion->GetGUID());
                                        minion->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                                    }
                                }

                                if (canSummonOrc)
                                {
                                    for (uint8 i = urand(2, 5); i > 0; --i)
                                    {
                                        if (TempSummon* minion = instance->SummonCreature(RazorgoreMinionsEntry[urand(0, 3)], RazorgoreMinionsSP[urand(0, 7)], NULL, 10000))
                                        {
                                            minion->SetInCombatWithZone();
                                            razorgoreOrcs.push_back(minion->GetGUID());
                                            minion->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);

                                            if (razorgoreOrcs.size() >= 40)
                                                break;
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_RAZOR_SPAWN, urand(12000, 17000));
                            }
                            break;
                        case EVENT_RAZOR_PHASE_TWO:
                            {
                                if (Creature* razor = instance->GetCreature(razorgoreGUID))
                                    razor->AI()->DoAction(ACTION_EGGS_DESTROYED);
                            }
                            break;
                        case EVENT_RELOAD_RAZORGORE:
                            LoadRazorgoreEncounter();
                            break;
                        case EVENT_RESPAWN_NEFARIUS:
                            {
                                if (Creature* nefarius = instance->SummonCreature(NPC_VICTOR_NEFARIUS, NefariusSP))
                                    lordVictorNefariusGUID = nefarius->GetGUID();
                            }
                            break;
                    }
                }
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/) override
            {
                if (eventId == 8302)
                {
                    if (Creature* trigger = instance->GetCreature(orbTriggerGUID))
                        trigger->CastSpell((Unit*)NULL, 23014, false);

                    if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                        orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case DATA_RAZORGORE_EVENT:
                        {
                            eggsEvent = data;

                            switch (data)
                            {
                                case IN_PROGRESS:
                                    {
                                        if (Creature* razorgore = instance->GetCreature(razorgoreGUID))
                                        {
                                            razorgore->RemoveAllAurasOnEvade();
                                            razorgore->SetInCombatWithZone();
                                        }

                                        if (Creature* trigger = instance->GetCreature(orbTriggerGUID))
                                            trigger->RemoveAllAurasOnEvade();

                                        if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                                            orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                        events.ScheduleEvent(EVENT_RAZOR_SPAWN, 45000);
                                    }
                                    break;
                                case SPECIAL:
                                    {
                                        ++eggsCount;

                                        if (eggsCount == 30)
                                        {
                                            if (Creature* razorgore = instance->GetCreature(razorgoreGUID))
                                            {
                                                razorgore->RemoveAllAurasOnEvade();
                                                razorgore->ResetPlayerDamageReq();
                                                razorgore->SetHealth(razorgore->GetMaxHealth());
                                            }

                                            if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                                                orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                            eggsEvent = DONE;
                                            events.ScheduleEvent(EVENT_RAZOR_PHASE_TWO, 1000);
                                            events.CancelEvent(EVENT_RAZOR_SPAWN);
                                        }
                                    }
                                    break;
                            }
                        }
                        break;
                    case DATA_RAZORGORE_ORB:
                        {
                            if (data == NOT_STARTED && eggsEvent != DONE)
                            {
                                if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                                    orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                if (Creature* razorgore = instance->GetCreature(razorgoreGUID))
                                    razorgore->RemoveAura(23014);
                            }
                        }
                        break;
                    case TYPE_CHROMAGGUS_BREATH1:
                    case TYPE_CHROMAGGUS_BREATH2:
                        chromaggusBreathData[type] = data;
                        SaveToDB();
                        break;
                    case TYPE_CHROMAGGUS_LEVER:
                        {
                            if (data == DONE)
                            {
                                if (Creature* chromaggus = instance->GetCreature(chromaggusGUID))
                                    if (chromaggus->IsAIEnabled())
                                        chromaggus->AI()->SetData(TYPE_CHROMAGGUS_LEVER, DONE);

                                HandleGameObject(chromaggusDoorGUID, true);
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_CHROMAGGUS_BREATH1:
                    case TYPE_CHROMAGGUS_BREATH2:
                        return chromaggusBreathData[type];
                }

                return 0;
            }

            bool CheckRequiredBosses(uint32 bossId, Player const* player = nullptr) const override
            {
                if (_SkipCheckRequiredBosses(player))
                    return true;

                switch (bossId)
                {
                    case BOSS_VAELASTRAZ:
                        return GetBossState(BOSS_RAZORGORE) == DONE;
                    case BOSS_BROODLORD:
                        return GetBossState(BOSS_VAELASTRAZ) == DONE;
                    case BOSS_FIREMAW:
                    case BOSS_EBONROC:
                    case BOSS_FLAMEGOR:
                        return GetBossState(BOSS_BROODLORD) == DONE;
                    case BOSS_CHROMAGGUS:
                        return GetBossState(BOSS_FIREMAW) == DONE && GetBossState(BOSS_EBONROC) == DONE && GetBossState(BOSS_FLAMEGOR) == DONE;
                    case BOSS_NEFARIAN:
                        return GetBossState(BOSS_CHROMAGGUS) == DONE;
                }

                return true;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                switch (type)
                {
                    case BOSS_RAZORGORE:
                        {
                            switch (state)
                            {
                                case FAIL:
                                    FailRazorgoreEncounter();
                                    break;
                                case DONE:
                                    {
                                        events.Reset();

                                        if (GameObject* orb = instance->GetGameObject(orbOfDominationGUID))
                                            orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                    case BOSS_NEFARIAN:
                        {
                            switch (state)
                            {
                                case FAIL:
                                    DespawnCreature(nefarianGUID);
                                    DespawnCreature(lordVictorNefariusGUID);
                                    events.ScheduleEvent(EVENT_RESPAWN_NEFARIUS, 900000);
                                    break;
                                case IN_PROGRESS:
                                    break;
                                case DONE:
                                    {
                                        DespawnCreature(lordVictorNefariusGUID);

                                        if (GameObject* go = instance->GetGameObject(throneGUID))
                                            go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                    }
                                    break;
                                default:
                                    break;
                            }
                        }
                        break;
                }

                return true;
            }

            ObjectGuid GetGuidData(uint32 id) const override
            {
                switch (id)
                {
                    case DATA_RAZORGORE_THE_UNTAMED:  return razorgoreGUID;
                    case DATA_VAELASTRAZ_THE_CORRUPT: return vaelastraszTheCorruptGUID;
                    case DATA_BROODLORD_LASHLAYER:    return broodlordLashlayerGUID;
                    case DATA_FIRENAW:                return firemawGUID;
                    case DATA_EBONROC:                return ebonrocGUID;
                    case DATA_FLAMEGOR:               return flamegorGUID;
                    case DATA_CHROMAGGUS:             return chromaggusGUID;
                    case DATA_LORD_VICTOR_NEFARIUS:   return lordVictorNefariusGUID;
                    case DATA_NEFARIAN:               return nefarianGUID;
                }

                return ObjectGuid::Empty;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_VAELASTRAZ:
                        vaelastraszTheCorruptGUID = creature->GetGUID();
                        break;
                    case NPC_BROODLORD:
                        broodlordLashlayerGUID = creature->GetGUID();
                        break;
                    case NPC_FIRENAW:
                        firemawGUID = creature->GetGUID();
                        break;
                    case NPC_EBONROC:
                        ebonrocGUID = creature->GetGUID();
                        break;
                    case NPC_FLAMEGOR:
                        flamegorGUID = creature->GetGUID();
                        break;
                    case NPC_CHROMAGGUS:
                        chromaggusGUID = creature->GetGUID();
                        break;
                    case NPC_NEFARIAN:
                        nefarianGUID = creature->GetGUID();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 176964:
                    case 176965:
                    case 175185:
                    case 179364:
                    case 179365:
                    case 185483:
                    case 179117:
                    case 176966:
                        AddDoor(go, true);
                        break;
                    case 179116:
                        chromaggusDoorGUID = go->GetGUID();
                        break;
                    case 179118:
                        {
                            throneGUID = go->GetGUID();

                            if (GetBossState(BOSS_NEFARIAN) != DONE)
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case 177808:
                        {
                            if (GetBossState(BOSS_RAZORGORE) == DONE)
                                go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                            orbOfDominationGUID = go->GetGUID();
                        }
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 176964:
                    case 176965:
                    case 175185:
                    case 179364:
                    case 179365:
                    case 185483:
                    case 179117:
                    case 176966:
                        AddDoor(go, false);
                        break;
                }
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                for (uint8 i = 0; i < 2; ++i)
                    data << chromaggusBreathData[i] << ' ';
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                for (uint8 i = 0; i < 2; ++i)
                    data >> chromaggusBreathData[i];
            }
        };
};

void AddSC_instance_blackwing_lair()
{
    new instance_blackwing_lair();
}
