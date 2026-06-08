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

/* ScriptData
SDName: Instance Trial of the Champion
SDComment:
SDCategory: Trial Of the Champion
EndScriptData */

#include "InstanceScript.h"
#include "trial_of_the_champion.h"
#include "Vehicle.h"

Position const BlackKnightSP = { 769.834f, 651.915f, 447.035f, 0.0f };

Position const SpawnPositions[4] =
{
    { 746.7333f, 674.2140f, 411.8492f, 4.65f },
    { 746.6979f, 677.4689f, 412.3389f, 4.65f },
    { 753.5211f, 678.7003f, 412.3811f, 4.65f },
    { 740.3479f, 678.5566f, 412.3815f, 4.65f }
};

Position const AnnouncerMP[2] = 
{
    { 735.81f, 661.92f, 412.39f, 4.714f },
    { 748.309f, 619.487f, 411.171f, 0.0f }
}; 

struct GrandChampionsData
{
    uint32 VehicleEntry;
    uint32 BossEntry;
    uint32 AddsEntry;
    uint32 Introduction;
};

GrandChampionsData GrandChampions[5] = 
{
    { VEHICLE_MOKRA_SKILLCRUSHER_MOUNT,  NPC_MOKRA, NPC_ORGRIMMAR_CHAMPION, SAY_INTRODUCE_WARRIOR },
    { VEHICLE_ERESSEA_DAWNSINGER_MOUNT, NPC_ERESSEA, NPC_SILVERMOON_CHAMPION, SAY_INTRODUCE_MAGE },
    { VEHICLE_RUNOK_WILDMANE_MOUNT, NPC_RUNOK, NPC_THUNDER_BLUFF_CHAMPION, SAY_INTRODUCE_SHAMAN },
    { VEHICLE_ZUL_TORE_MOUNT, NPC_ZULTORE, NPC_SENJIN_CHAMPION,  SAY_INTRODUCE_HUNTER },
    { VEHICLE_DEATHSTALKER_VESCERI_MOUNT, NPC_VISCERI, NPC_UNDERCITY_CHAMPION, SAY_INTRODUCE_ROGUE }
};

class DelayEventAnnouncerMove : public BasicEvent
{
public:
    DelayEventAnnouncerMove(Unit* me) : m_me(me) { }

    bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
    {
        m_me->GetMotionMaster()->MoveSplinePoint(AnnouncerMP[0], 0.0f, true, false, (Unit*)0, AnnouncerMP[0].GetOrientation());
        return true;
    }

private:
    Unit* m_me;
};

class instance_trial_of_the_champion : public InstanceMapScript
{
public:
    instance_trial_of_the_champion() : InstanceMapScript("instance_trial_of_the_champion", 650) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_trial_of_the_champion_InstanceMapScript(map);
    }

    struct instance_trial_of_the_champion_InstanceMapScript : public InstanceScript
    {
        instance_trial_of_the_champion_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            SetBossNumber(MAX_ENCOUNTER);
            memset(&grandChampions, 0, sizeof(grandChampions));

            grandChampionsDeaths = 0;
            argentSoldierDeaths = 0;
            championsCount = 0;

            argentChampionLoot = 0;
            argentChampionEntry = 0;

            skipIntro = false;

            SetGrandChampions();
            SetArgentChampion();
        }

        void OnUnitDeath(Unit* unit) override
        {
            switch (unit->GetEntry())
            {
                case NPC_ORGRIMMAR_CHAMPION:
                case NPC_SILVERMOON_CHAMPION:
                case NPC_THUNDER_BLUFF_CHAMPION:
                case NPC_SENJIN_CHAMPION:
                case NPC_UNDERCITY_CHAMPION:
                case NPC_STORMWIND_CHAMPION:
                case NPC_GOMEREGAN_CHAMPION:
                case NPC_EXODAR_CHAMPION:
                case NPC_DARNASSUS_CHAMPION:
                case NPC_IRONFORGE_CHAMPION:
                    DoAction(ACTION_CHAMPION_DEFEATED);
                    break;
                case NPC_ARGENT_LIGHWIELDER:
                case NPC_ARGENT_MONK:
                case NPC_PRIESTESS:
                    DoAction(ACTION_ARGENT_SOLDIER_DEFEATED);
                    break;
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_OPEN_GATE:
                    HandleGameObject(mainGateGUID, true);
                    break;
                case ACTION_CLOSE_GATE:
                    HandleGameObject(mainGateGUID, false);
                    break;
                case ACTION_START_NEXT_ENCOUNTER_SKIP_INTRO:
                    skipIntro = true;
                case ACTION_START_NEXT_ENCOUNTER:
                    NextEncounter();
                    break;
                case ACTION_SUMMON_FIRST_GRAND_CHAMPION:
                    DoSummonGrandChampion(0);
                    events.ScheduleEvent(ACTION_SUMMON_SECOND_GRAND_CHAMPION, skipIntro ? 3000 : 12000);
                    break;
                case ACTION_SUMMON_SECOND_GRAND_CHAMPION:
                    DoSummonGrandChampion(1);
                    events.ScheduleEvent(ACTION_SUMMON_THIRD_GRAND_CHAMPION, skipIntro ? 3000 : 12000);
                    break;
                case ACTION_SUMMON_THIRD_GRAND_CHAMPION:
                    DoSummonGrandChampion(2);
                    events.ScheduleEvent(ACTION_CLOSE_GATE, 5000);
                    events.ScheduleEvent(ACTION_CHAMPIONS_ON_POSITIONS, skipIntro ? 8000 : 12000);
                    break;
                case ACTION_CHAMPIONS_ON_POSITIONS:
                    if (Creature* announcer = instance->GetCreature(announcerGUID))
                        announcer->m_Events.AddEvent(new DelayEventAnnouncerMove(announcer), announcer->m_Events.CalculateTime(skipIntro ? 500 : 6000));

                    events.ScheduleEvent(ACTION_CHAMPION_GROUP_1_ATTACK, skipIntro ? 2000 : 8000);
                    break;
                case ACTION_CHAMPION_GROUP_1_ATTACK:
                    if (Creature* tirion = instance->GetCreature(tirionGUID))
                        tirion->AI()->Talk(SAY_TIRION_BEGIN_1);
                case ACTION_CHAMPION_GROUP_2_ATTACK:
                case ACTION_CHAMPION_GROUP_3_ATTACK:
                    if (!championsGUIDs[action - ACTION_CHAMPION_GROUP_1_ATTACK].empty())
                    {
                        for (auto guid : championsGUIDs[action - ACTION_CHAMPION_GROUP_1_ATTACK])
                            if (Creature* summon = instance->GetCreature(guid))
                                AggroAllPlayers(summon);
                    }
                    break;
                case ACTION_CHAMPION_DEFEATED:
                {
                    ++championsCount;

                    switch (championsCount)
                    {
                        case 3:
                            DoAction(ACTION_CHAMPION_GROUP_2_ATTACK);
                            break;
                        case 6:
                            DoAction(ACTION_CHAMPION_GROUP_3_ATTACK);
                            break;
                        case 9:
                            StartGrandChampionsAttack();
                            break;
                    }
                    break;
                }
                case ACTION_ARGENT_SOLDIERS_START:
                    for (auto guid : argentSoldierGUIDs)
                    {
                        if (Creature* add = instance->GetCreature(guid))
                            add->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                    }
                    break;
                case ACTION_ARGENT_SOLDIER_DEFEATED:
                    if (++argentSoldierDeaths == 9)
                    {
                        if (Creature* boss = instance->GetCreature(argentChampionGUID))
                        {
                            boss->setFaction(14);
                            boss->AI()->DoZoneInCombat();
                        }
                    }
                    break;
                case ACTION_SUMMON_BLACK_KNIGHT:
                    if (Creature* knightsVehicle = instance->SummonCreature(VEHICLE_BLACK_KNIGHT, BlackKnightSP))
                    {
                        if (Creature* knight = instance->SummonCreature(NPC_BLACK_KNIGHT, BlackKnightSP))
                            knightsVehicle->HandleSpellClick(knight, 0);

                        if (Creature* announcer = instance->GetCreature(announcerGUID))
                        {
                            announcer->SetFacingToObject(knightsVehicle);
                            announcer->AI()->Talk(SAY_INTRODUCE_BLACK_KNIGHT);
                        }
                    }
                    break;
            }
        }

        void NextEncounter()
        {
            if (GetBossState(BOSS_GRAND_CHAMPIONS) == NOT_STARTED)
                DoStartGrandChampionsEncounter();
            else if (GetBossState(BOSS_ARGENT_CHALLENGE) == NOT_STARTED)
                DoStartArgentChampionEncounter();
            else if (GetBossState(BOSS_BLACK_KNIGHT) == NOT_STARTED)
                DoStartBlackKnightEncounter();
        }

        void DoStartBlackKnightEncounter()
        {
            if (Creature* tirion = instance->GetCreature(tirionGUID))
                tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_WELL_DONE, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(3000));

            events.ScheduleEvent(ACTION_SUMMON_BLACK_KNIGHT, 6000);
        }

        void DoStartArgentChampionEncounter()
        {
            if (Creature* argentChampion = instance->SummonCreature(argentChampionEntry, SpawnPositions[0]))
            {
                argentChampion->setFaction(35);

                argentChampion->GetMotionMaster()->MoveSplinePoint(746.8284f, 660.5120f, 411.6872f);

                for (uint8 i = 0; i < 3; ++i)
                {
                    if (Creature* trash = instance->SummonCreature(NPC_ARGENT_LIGHWIELDER, SpawnPositions[0]))
                        trash->AI()->SetData(i, 0);
                    if (Creature* trash = instance->SummonCreature(NPC_ARGENT_MONK, SpawnPositions[0]))
                        trash->AI()->SetData(i, 0);
                    if (Creature* trash = instance->SummonCreature(NPC_PRIESTESS, SpawnPositions[0]))
                        trash->AI()->SetData(i, 0);
                }

                if (Creature* announcer = instance->GetCreature(announcerGUID))
                {
                    announcer->m_Events.AddEvent(new DelayEventTalkTo(announcer, argentChampionEntry == NPC_PALETRESS ? SAY_INTRODUCE_PALETRESS : SAY_INTRODUCE_EADRIC, ObjectGuid::Empty, false), announcer->m_Events.CalculateTime(3000));
                    announcer->m_Events.AddEvent(new DelayEventAnnouncerMove(announcer), announcer->m_Events.CalculateTime(5000));
                }

                if (Creature* tirion = instance->GetCreature(tirionGUID))
                {
                    tirion->AI()->Talk(SAY_TIRION_ARGENT_CHAMPIONS);
                    tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_BEGIN_2, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(10000));
                }

                if (Creature* spectator = instance->GetCreature(allianceSpectator))
                    spectator->m_Events.AddEvent(new DelayEventTalkTo(spectator, 0, argentChampion->GetGUID(), false), spectator->m_Events.CalculateTime(15000));

                if (Creature* spectator = instance->GetCreature(hordeSpectator))
                    spectator->m_Events.AddEvent(new DelayEventTalkTo(spectator, 0, argentChampion->GetGUID(), false), spectator->m_Events.CalculateTime(20000));
            }

            events.ScheduleEvent(ACTION_OPEN_GATE, 2000);
            events.ScheduleEvent(ACTION_CLOSE_GATE, 10000);
            events.ScheduleEvent(ACTION_ARGENT_SOLDIERS_START, 15000);
        }

        void AggroAllPlayers(Creature* creature)
        {
            creature->SetHomePosition(creature->GetPosition());
            creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
            creature->SetReactState(REACT_AGGRESSIVE);
            creature->AI()->DoZoneInCombat();
        }

        void SetGrandChampions()
        {
            uint32 bosses[5] = { 0, 1, 2, 3, 4 };
            std::random_shuffle(std::begin(bosses), std::end(bosses));

            for (uint8 i = 0; i < 3; i++)
                grandChampions[i] = bosses[i];
        }

        void SetArgentChampion()
        {
           uint8 boss = urand(0, 1);

           switch (boss)
           {
                case 0:
                    argentChampionEntry = NPC_EADRIC;
                    break;
                case 1:
                    argentChampionEntry = NPC_PALETRESS;
                    break;
           }
        }
        
        void StartGrandChampionsAttack()
        {
            for (uint8 i = 0; i < 3; i++)
            {
                if (Creature* grandChampion = instance->GetCreature(grandChampionGUIDs[i]))
                    grandChampion->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);

                if (Creature* grandChampionVehicle = instance->GetCreature(grandChapmionVehicleGUIDs[i]))
                    AggroAllPlayers(grandChampionVehicle);
            }
        }

        void DoStartGrandChampionsEncounter()
        {
            if (!skipIntro)
            {
                if (Creature* announcer = instance->GetCreature(announcerGUID))
                {
                    if (Creature* tirion = instance->GetCreature(tirionGUID))
                    {
                        announcer->SetFacingToObject(tirion);
                        tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_WELCOME, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(6000));
                        tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_GRAND_CHAMPIONS, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(10000));
                    }

                    announcer->m_Events.AddEvent(new DelayEventTalkTo(announcer, SAY_INTRODUCE_FACTION, ObjectGuid::Empty, false), announcer->m_Events.CalculateTime(2000));
                }

                events.ScheduleEvent(ACTION_SUMMON_FIRST_GRAND_CHAMPION, 8000);
                events.ScheduleEvent(ACTION_OPEN_GATE, 7500);
            }
            else
            {
                DoAction(ACTION_OPEN_GATE);
                events.ScheduleEvent(ACTION_SUMMON_FIRST_GRAND_CHAMPION, 1000);
            }
        }

        void DoSummonGrandChampion(uint8 index)
        {
            uint8 bossIndex = grandChampions[index];

            if (Creature* bossVehicle = instance->SummonCreature(GrandChampions[bossIndex].VehicleEntry, SpawnPositions[0]))
            {
                if (Creature* boss = instance->SummonCreature(GrandChampions[bossIndex].BossEntry, SpawnPositions[0]))
                {
                    bossVehicle->HandleSpellClick(boss, 0);

                    SetGuidData(DATA_GRAND_CHAMPION_VEHICLE_1 + index, bossVehicle->GetGUID());
                    SetGuidData(DATA_GRAND_CHAMPION_1 + index, boss->GetGUID());

                    bossVehicle->AI()->SetData(0, index);
                    boss->ToCreature()->AI()->SetData(0, index);

                    bossVehicle->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                    boss->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);

                    if (!skipIntro)
                    {
                        if (Creature* announcer = instance->GetCreature(announcerGUID))
                        {
                            announcer->SetFacingToObject(boss);
                            announcer->m_Events.AddEvent(new DelayEventTalkTo(announcer, GrandChampions[bossIndex].Introduction, ObjectGuid::Empty, false), announcer->m_Events.CalculateTime(3000));
                        }

                        if (Creature* spectator = instance->GetCreature(spectatorGUIDs[bossIndex]))
                            spectator->m_Events.AddEvent(new DelayEventTalkTo(spectator, 0, boss->GetGUID(), false), spectator->m_Events.CalculateTime(8000));
                    }
                }

                bossVehicle->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                bossVehicle->SetReactState(REACT_PASSIVE);

                for (uint8 i = 0; i < 3; ++i)
                {
                    if (Creature* add = instance->SummonCreature(GrandChampions[bossIndex].AddsEntry, SpawnPositions[i + 1]))
                    {

                        add->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        add->SetReactState(REACT_PASSIVE);
                        add->AddUnitState(UNIT_STATE_IGNORE_PATHFINDING);

                        championsGUIDs[index].push_back(add->GetGUID());

                        add->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        add->SetReactState(REACT_PASSIVE);

                        float angle = 0;

                        switch (i)
                        {
                            case 0:
                                angle = float(M_PI);
                                break;
                            case 1:
                                angle = float(M_PI * 2 / 3);
                                break;
                            case 2:
                                angle = float(M_PI / 3 + M_PI);
                                break;
                        }

                        add->GetMotionMaster()->MoveFollow(bossVehicle, 2.0f, angle, MOTION_SLOT_ACTIVE, 0, false, 8.0f);
                    }
                }
            }
        }

        void Update(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
                DoAction(eventId);
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                // Announcer
                case NPC_JAEREN:
                    if (GetOwnerTeam() == ALLIANCE)
                    {
                        if (Creature* arelas = instance->SummonCreature(NPC_ARELAS, creature->GetPosition()))
                        {
                            announcerGUID = arelas->GetGUID();
                            creature->DespawnOrUnsummon();
                        }
                    }
                    else
                        announcerGUID = creature->GetGUID();
                    break;
                case NPC_TIRION_FORDRING:
                    tirionGUID = creature->GetGUID();
                    break;
                // Mounts
                case VEHICLE_ARGENT_WARHORSE:
                    if (GetOwnerTeam() == ALLIANCE)
                        creature->setFaction(35);
                    else
                    {
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        creature->setFaction(14);
                    }

                    vehicleList.push_back(creature->GetGUID());
                    break;
                case VEHICLE_ARGENT_BATTLEWORG:
                    if (GetOwnerTeam() == HORDE)
                        creature->setFaction(35);
                    else
                    {
                        creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        creature->setFaction(14);
                    }

                    vehicleList.push_back(creature->GetGUID());
                    break;
                // Champions
                case NPC_ORGRIMMAR_CHAMPION:
                    if (GetOwnerTeam() == HORDE)
                    {
                        creature->UpdateEntry(NPC_STORMWIND_CHAMPION);
                        creature->LoadCreaturesAddon();
                    }
                    break;
                case NPC_SILVERMOON_CHAMPION:
                    if (GetOwnerTeam() == HORDE)
                    {
                        creature->UpdateEntry(NPC_GOMEREGAN_CHAMPION);
                        creature->LoadCreaturesAddon();
                    }
                    break;
                case NPC_THUNDER_BLUFF_CHAMPION:
                    if (GetOwnerTeam() == HORDE)
                    {
                        creature->UpdateEntry(NPC_EXODAR_CHAMPION);
                        creature->LoadCreaturesAddon();
                    }
                    break;
                case NPC_SENJIN_CHAMPION:
                    if (GetOwnerTeam() == HORDE)
                    {
                        creature->UpdateEntry(NPC_DARNASSUS_CHAMPION);
                        creature->LoadCreaturesAddon();
                    }
                    break;
                case NPC_UNDERCITY_CHAMPION:
                    if (GetOwnerTeam() == HORDE)
                    {
                        creature->UpdateEntry(NPC_IRONFORGE_CHAMPION);
                        creature->LoadCreaturesAddon();
                    }
                    break;
                // Grand Champions
                case VEHICLE_MOKRA_SKILLCRUSHER_MOUNT:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(VEHICLE_MARSHAL_JACOB_ALERIUS_MOUNT);
                    break;
                case VEHICLE_ERESSEA_DAWNSINGER_MOUNT:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(VEHICLE_AMBROSE_BOLTSPARK_MOUNT);
                    break;
                case VEHICLE_RUNOK_WILDMANE_MOUNT:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(VEHICLE_COLOSOS_MOUNT);
                    break;
                case VEHICLE_ZUL_TORE_MOUNT:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(VEHICLE_EVENSONG_MOUNT);
                    break;
                case VEHICLE_DEATHSTALKER_VESCERI_MOUNT:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(VEHICLE_LANA_STOUTHAMMER_MOUNT);
                    break;
                case NPC_MOKRA:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(NPC_JACOB);
                    break;
                case NPC_ERESSEA:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(NPC_AMBROSE);
                    break;
                case NPC_RUNOK:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(NPC_COLOSOS);
                    break;
                case NPC_ZULTORE:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(NPC_JAELYNE);
                    break;
                case NPC_VISCERI:
                    if (GetOwnerTeam() == HORDE)
                        creature->UpdateEntry(NPC_LANA);
                    break;
                // Argent Soldiers
                case NPC_ARGENT_LIGHWIELDER:
                case NPC_ARGENT_MONK:
                case NPC_PRIESTESS:
                    argentSoldierGUIDs.push_back(creature->GetGUID());
                    break;
                // Argent Champions
                case NPC_EADRIC:
                    argentChampionLoot = instance->IsHeroic() ? GO_EADRIC_LOOT_H : GO_EADRIC_LOOT;
                    argentChampionGUID = creature->GetGUID();
                    break;
                case NPC_PALETRESS:
                    argentChampionLoot = instance->IsHeroic() ? GO_PALETRESS_LOOT_H : GO_PALETRESS_LOOT;
                    argentChampionGUID = creature->GetGUID();
                    break;
                // Spectators
                case SPECTATOR_FX_ALLIANCE:
                    allianceSpectator = creature->GetGUID();
                    break;
                case SPECTATOR_FX_HORDE:
                    hordeSpectator = creature->GetGUID();
                    break;
                case SPECTATOR_FX_HUMAN:
                    if (GetOwnerTeam() == HORDE)
                        spectatorGUIDs[0] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_ORC:
                    if (GetOwnerTeam() == ALLIANCE)
                        spectatorGUIDs[0] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_BLOOD_ELF:
                    if (GetOwnerTeam() == ALLIANCE)
                        spectatorGUIDs[1] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_GNOME:
                    if (GetOwnerTeam() == HORDE)
                        spectatorGUIDs[1] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_TAUREN:
                    if (GetOwnerTeam() == ALLIANCE)
                        spectatorGUIDs[2] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_DRAENEI:
                    if (GetOwnerTeam() == HORDE)
                        spectatorGUIDs[2] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_TROLL:
                    if (GetOwnerTeam() == ALLIANCE)
                        spectatorGUIDs[3] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_NIGHT_ELF:
                    if (GetOwnerTeam() == HORDE)
                        spectatorGUIDs[3] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_UNDEAD:
                    if (GetOwnerTeam() == ALLIANCE)
                        spectatorGUIDs[4] = creature->GetGUID();
                    break;
                case SPECTATOR_FX_DWARF:
                    if (GetOwnerTeam() == HORDE)
                        spectatorGUIDs[4] = creature->GetGUID();
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GO_MAIN_GATE:
                    mainGateGUID = go->GetGUID();
                    break;
                case GO_CHAMPIONS_LOOT:
                case GO_CHAMPIONS_LOOT_H:
                    championLootGUID = go->GetGUID();
                    break;
            }
        }

        void InitializeAfterLoad() override
        {
            for (uint8 i = 0; i < 3; i++)
                if (GetBossState(i) != DONE)
                    SetBossState(i, NOT_STARTED);
        }

        bool SetBossState(uint32 boss, EncounterState state) override
        {
            if (!InstanceScript::SetBossState(boss, state))
                return false;

            switch (boss)
            {
                case BOSS_GRAND_CHAMPIONS:
                    if (state == SPECIAL)
                    {
                        SetBossState(boss, IN_PROGRESS);

                        ++grandChampionsDeaths;

                        if (grandChampionsDeaths == 3)
                        {
                            DespawnCreatureContainer(vehicleList);

                            if (Creature* announcer =  instance->GetCreature(announcerGUID))
                            {
                                announcer->GetMotionMaster()->MovePoint(0, AnnouncerMP[1]);
                                announcer->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                announcer->SummonGameObject(instance->IsHeroic() ? GO_CHAMPIONS_LOOT_H : GO_CHAMPIONS_LOOT, 744.7210f, 618.3070f, 411.0889f, 1.5358f, 0, 0, 0, 0, 90000);
                            }

                            SetBossState(BOSS_GRAND_CHAMPIONS, DONE);
                        }
                    }

                    if (state == FAIL)
                    {
                        for (uint8 i = 0; i < 3; i++)
                        {
                            DespawnCreature(grandChapmionVehicleGUIDs[i]);
                            DespawnCreature(grandChampionGUIDs[i]);
                            DespawnCreatureContainer(championsGUIDs[i]);
                        }

                        grandChampionsDeaths = 0;
                        argentSoldierDeaths = 0;
                        championsCount = 0;

                        if (Creature* announcer = instance->GetCreature(announcerGUID))
                        {
                            announcer->GetMotionMaster()->MovePoint(0, AnnouncerMP[1]);
                            announcer->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        }

                        SetBossState(BOSS_GRAND_CHAMPIONS, NOT_STARTED);
                    }
                    break;
                case BOSS_ARGENT_CHALLENGE:
                    if (state == DONE)
                    {
                        if (Creature* announcer = instance->GetCreature(announcerGUID))
                        {
                            announcer->GetMotionMaster()->MovePoint(0, AnnouncerMP[1]);
                            announcer->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            announcer->SummonGameObject(argentChampionLoot, 744.7210f, 618.3070f, 411.0889f, 1.5358f, 0, 0, 0, 0, 90000);
                        }
                    }

                    if (state == FAIL)
                    {
                        DespawnCreature(argentChampionGUID);
                        DespawnCreatureContainer(argentSoldierGUIDs);

                        argentSoldierDeaths = 0;

                        if (Creature* announcer = instance->GetCreature(announcerGUID))
                        {
                            announcer->GetMotionMaster()->MovePoint(0, AnnouncerMP[1]);
                            announcer->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                        }

                        SetBossState(BOSS_ARGENT_CHALLENGE, NOT_STARTED);
                    }
                    break;
                case BOSS_BLACK_KNIGHT:
                    if (state == DONE)
                    {
                        if (Creature* tirion = instance->GetCreature(tirionGUID))
                        {
                            tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_CONGRATS, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(4000));
                            tirion->m_Events.AddEvent(new DelayEventTalkTo(tirion, SAY_TIRION_GO_NOW, ObjectGuid::Empty, false), tirion->m_Events.CalculateTime(10000));
                        }
                    }
                    break;
            }

            return true;
        }

        ObjectGuid GetGuidData(uint32 uiData) const override
        {
            switch (uiData)
            {
                case DATA_ANNOUNCER: return announcerGUID;
                case DATA_MAIN_GATE: return mainGateGUID;
                case DATA_GRAND_CHAMPION_1: return grandChampionGUIDs[0];
                case DATA_GRAND_CHAMPION_2: return grandChampionGUIDs[1];
                case DATA_GRAND_CHAMPION_3: return grandChampionGUIDs[2];
                case DATA_GRAND_CHAMPION_VEHICLE_1: return grandChapmionVehicleGUIDs[0];
                case DATA_GRAND_CHAMPION_VEHICLE_2: return grandChapmionVehicleGUIDs[1];
                case DATA_GRAND_CHAMPION_VEHICLE_3: return grandChapmionVehicleGUIDs[2];
            }

            return ObjectGuid::Empty;
        }

        void SetGuidData(uint32 type, ObjectGuid data) override
        {
            switch (type)
            {
                case DATA_GRAND_CHAMPION_1:
                    grandChampionGUIDs[0] = data;
                    break;
                case DATA_GRAND_CHAMPION_2:
                    grandChampionGUIDs[1] = data;
                    break;
                case DATA_GRAND_CHAMPION_3:
                    grandChampionGUIDs[2] = data;
                    break;
                case DATA_GRAND_CHAMPION_VEHICLE_1:
                    grandChapmionVehicleGUIDs[0] = data;
                    break;
                case DATA_GRAND_CHAMPION_VEHICLE_2:
                    grandChapmionVehicleGUIDs[1] = data;
                    break;
                case DATA_GRAND_CHAMPION_VEHICLE_3:
                    grandChapmionVehicleGUIDs[2] = data;
                    break;
            }
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << argentChampionEntry;
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            uint32 temp = 0;
            data >> temp;
            if (temp)
                argentChampionEntry = temp;
        }

    private:
        uint8 grandChampionsDeaths;
        uint8 argentSoldierDeaths;
        uint8 championsCount;

        uint32 argentChampionLoot;
        uint32 argentChampionEntry;
        uint32 grandChampions[3];

        ObjectGuid announcerGUID;
        ObjectGuid tirionGUID;
        ObjectGuid mainGateGUID;
        ObjectGuid championLootGUID;
        ObjectGuid argentChampionGUID;

        ObjectGuid allianceSpectator;
        ObjectGuid hordeSpectator;
        ObjectGuid spectatorGUIDs[5];
        ObjectGuid grandChampionGUIDs[3];
        ObjectGuid grandChapmionVehicleGUIDs[3];

        GuidVector championsGUIDs[3];
        GuidVector argentSoldierGUIDs;
        GuidVector vehicleList;

        bool skipIntro;

        EventMap events;
    };

};

void AddSC_instance_trial_of_the_champion()
{
    new instance_trial_of_the_champion();
}
