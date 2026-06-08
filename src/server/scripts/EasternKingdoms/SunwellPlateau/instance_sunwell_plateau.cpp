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

#include "sunwell_plateau.h"

/* Sunwell Plateau:
0 - Kalecgos and Sathrovarr
1 - Brutallus
2 - Felmyst
3 - Eredar Twins (Alythess and Sacrolash)
4 - M'uru
5 - Kil'Jaeden
*/

DoorData const doorData[] =
{
    { GO_ROHENDOR,     DATA_EREDAR_TWINS, DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_MURUS_GATE_1,     DATA_MURU,     DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_MURUS_GATE_2,     DATA_MURU,     DOOR_TYPE_PASSAGE, BOUNDARY_NONE },
    { GO_BOSS_COLLISION_1, DATA_KALECGOS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_BOSS_COLLISION_2, DATA_KALECGOS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { GO_FORCE_FIELD,      DATA_KALECGOS, DOOR_TYPE_ROOM,    BOUNDARY_NONE },
    { 0,                   0,             DOOR_TYPE_ROOM,    BOUNDARY_NONE } // END
};

MinionData const minionData[] =
{
    { NPC_LADY_SACROLASH, BOSS_EREDAR_TWINS },
    { NPC_GRAND_WARLOCK_ALYTHESS, BOSS_EREDAR_TWINS },
    { 0, 0, }
};

class instance_sunwell_plateau : public InstanceMapScript
{
    public:
        instance_sunwell_plateau() : InstanceMapScript(SunwellPlateauScriptName, 580) { }

        struct instance_sunwell_plateau_InstanceMapScript : public InstanceScript
        {
            instance_sunwell_plateau_InstanceMapScript(Map* map) : InstanceScript(map)
            {
                memset(m_auiEncounter, 0, sizeof(m_auiEncounter));

                SetHeaders(DataHeader);
                SetBossNumber(6);
                LoadDoorData(doorData);
                LoadMinionData(minionData);

                SpectralPlayers             = 0;
                SpectralRealmTimer          = 5000;
            }

            ObjectGuid KalecgosDragonGUID;
            ObjectGuid KalecgosHumanGUID;
            ObjectGuid SathrovarrGUID;
            ObjectGuid BrutallusGUID;
            ObjectGuid MadrigosaGUID;
            ObjectGuid FelmystGUID;
            ObjectGuid AlythessGUID;
            ObjectGuid SacrolashGUID;
            ObjectGuid MuruGUID;
            ObjectGuid KilJaedenGUID;
            ObjectGuid KilJaedenControllerGUID;
            ObjectGuid AnveenaGUID;
            ObjectGuid KalecgosKjGUID;
            ObjectGuid IceDoorGUID;
            ObjectGuid FireBarrierGUID;

            uint32 SpectralPlayers;
            uint32 SpectralRealmTimer;

            uint32 m_auiEncounter[MAX_DATA];
            GuidVector SpectralRealmList;

            Player const* GetPlayerInMap() const
            {
                Map::PlayerList const& players = instance->GetPlayers();

                if (!players.isEmpty())
                {
                    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                    {
                        Player* player = itr->GetSource();
                        if (player && !player->HasAura(45839))
                            return player;
                    }
                }
                else
                    TC_LOG_DEBUG("scripts", "Instance Sunwell Plateau: GetPlayerInMap, but PlayerList is empty!");

                return NULL;
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == BOSS_KALECGOS && state != IN_PROGRESS)
                    DespawnGOContainer(SpectralRealmList);

                return true;
            }

            void SetData(uint32 uiType, uint32 uiData) override
            {
                if (uiType < MAX_DATA)
                {
                    m_auiEncounter[uiType] = uiData;
                    SaveToDB();
                }
            }

            uint32 GetData(uint32 uiType) const override
            {
                if (uiType < MAX_DATA)
                    return m_auiEncounter[uiType];

                return 0;
            }

            void OnCreatureCreate(Creature* creature) override
            {
                // Sunwell Radiance
                if (creature->ToTempSummon())
                    creature->AddAura(45769, creature);

                switch (creature->GetEntry())
                {
                    case NPC_KALECGOS:
                        creature->setActive(true);
                        KalecgosDragonGUID = creature->GetGUID();
                        break;
                    case NPC_KALEC:
                        creature->setActive(true);
                        KalecgosHumanGUID = creature->GetGUID();
                        break;
                    case NPC_SATHROVARR:
                        creature->setActive(true);
                        SathrovarrGUID = creature->GetGUID();
                        break;
                    case NPC_BRUTALLUS:
                        if (GetData(DATA_BRUTALLUS_INTRO) != DONE)
                            creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
                        creature->setActive(true);
                        BrutallusGUID = creature->GetGUID();
                        break;
                    case NPC_MADRIGOSA:
                        instance->LoadGrid(creature->GetPositionX(), creature->GetPositionY());
                        MadrigosaGUID = creature->GetGUID();

                        if (GetData(DATA_BRUTALLUS_INTRO) != DONE)
                            creature->setActive(true);
                        else
                        {
                            if (GetBossState(DATA_FELMYST) != DONE && GetBossState(DATA_BRUTALLUS) == DONE)
                            {
                                creature->setActive(true);
                                creature->m_Events.AddEvent(new DelayEventDoAction(creature, ACTION_MOVE_MADRIGOSA_STARTINTRO), creature->m_Events.CalculateTime(5000));
                            }
                            creature->SetVisible(false);
                        }
                        break;
                    case NPC_FELMYST:
                        creature->setActive(true);
                        FelmystGUID = creature->GetGUID();
                        break;
                    case NPC_GRAND_WARLOCK_ALYTHESS:
                        instance->LoadGrid(creature->GetPositionX(), creature->GetPositionY());
                        AlythessGUID = creature->GetGUID();
                        creature->setActive(true);
                        AddMinion(creature, true);
                        break;
                    case NPC_LADY_SACROLASH:
                        SacrolashGUID = creature->GetGUID();
                        creature->setActive(true);
                        AddMinion(creature, true);
                        break;
                    case NPC_MURU:
                        MuruGUID = creature->GetGUID();
                        creature->setActive(true);
                        break;
                    case NPC_KILJAEDEN:
                        creature->setActive(true);
                        KilJaedenGUID = creature->GetGUID();
                        break;
                    case NPC_KILJAEDEN_CONTROLLER:
                        creature->setActive(true);
                        KilJaedenControllerGUID = creature->GetGUID();
                        break;
                    case NPC_ANVEENA:
                        creature->setActive(true);
                        AnveenaGUID = creature->GetGUID();
                        break;
                    case NPC_KALECGOS_KJ:
                        creature->setActive(true);
                        KalecgosKjGUID = creature->GetGUID();
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_FORCE_FIELD:
                    case GO_BOSS_COLLISION_1:
                    case GO_BOSS_COLLISION_2:
                    case GO_MURUS_GATE_1:
                    case GO_MURUS_GATE_2:
                        AddDoor(go, true);
                        break;
                    case GO_ICE_DOOR:
                        go->setActive(true);
                        instance->LoadGrid(go->GetPositionX(), go->GetPositionY());
                        IceDoorGUID = go->GetGUID();
                        break;
                    case GO_FIRE_BARRIER:
                        FireBarrierGUID = go->GetGUID();
                        if (GetBossState(DATA_FELMYST) == DONE)
                            HandleGameObject(ObjectGuid::Empty, true, go);
                        else
                            HandleGameObject(ObjectGuid::Empty, false, go);
                        break;
                    case 187055:
                        SpectralRealmList.push_back(go->GetGUID());
                        break;
                }
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_MURUS_GATE_1:
                    case GO_MURUS_GATE_2:
                    case GO_BOSS_COLLISION_1:
                    case GO_BOSS_COLLISION_2:
                    case GO_FORCE_FIELD:
                        AddDoor(go, false);
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 id) const override
            {
                switch (id)
                {
                    case NPC_KALECGOS:
                        return KalecgosDragonGUID;
                    case NPC_KALEC:
                        return KalecgosHumanGUID;
                    case NPC_SATHROVARR:
                        return SathrovarrGUID;
                    case NPC_BRUTALLUS:
                        return BrutallusGUID;
                    case NPC_MADRIGOSA:
                        return MadrigosaGUID;
                    case NPC_FELMYST:
                        return FelmystGUID;
                    case NPC_GRAND_WARLOCK_ALYTHESS:
                        return AlythessGUID;
                    case NPC_LADY_SACROLASH:
                        return SacrolashGUID;
                    case NPC_MURU:
                        return MuruGUID;
                    case NPC_KILJAEDEN:
                        return KilJaedenGUID;
                    case NPC_KILJAEDEN_CONTROLLER:
                        return KilJaedenControllerGUID;
                    case NPC_ANVEENA:
                        return AnveenaGUID;
                    case NPC_KALECGOS_KJ:
                        return KalecgosKjGUID;
                    case DATA_PLAYER_GUID:
                        {
                            Player const* target = GetPlayerInMap();
                            return target ? target->GetGUID() : ObjectGuid::Empty;
                        }
                    case GO_ICE_DOOR:
                        return IceDoorGUID;
                    case GO_FIRE_BARRIER:
                        return FireBarrierGUID;
                }

                return ObjectGuid::Empty;
            }

            void WriteSaveDataMore(std::ostringstream &str) override
            {
                for (int i = 0; i < MAX_DATA; ++i)
                    str << m_auiEncounter[i] << ' ';
            }

            void ReadSaveDataMore(std::istringstream &str) override
            {
                for (int i = 0; i < MAX_DATA; ++i)
                    str >> m_auiEncounter[i];
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_sunwell_plateau_InstanceMapScript(map);
        }
};

void AddSC_instance_sunwell_plateau()
{
    new instance_sunwell_plateau();
}
