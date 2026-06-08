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
#include "InstanceScript.h"
#include "CreatureTextMgr.h"
#include "naxxramas.h"

DoorData const doorData[] =
{
    { GO_ROOM_ANUBREKHAN,       BOSS_ANUBREKHAN,    DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_PASSAGE_ANUBREKHAN,    BOSS_ANUBREKHAN,    DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_PASSAGE_FAERLINA,      BOSS_FAERLINA,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_MAEXXNA,          BOSS_FAERLINA,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_MAEXXNA,          BOSS_MAEXXNA,       DOOR_TYPE_ROOM,         BOUNDARY_SW     },
    { GO_ROOM_NOTH,             BOSS_NOTH,          DOOR_TYPE_ROOM,         BOUNDARY_N      },
    { GO_PASSAGE_NOTH,          BOSS_NOTH,          DOOR_TYPE_PASSAGE,      BOUNDARY_E      },
    { GO_ROOM_HEIGAN,           BOSS_NOTH,          DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_HEIGAN,           BOSS_HEIGAN,        DOOR_TYPE_ROOM,         BOUNDARY_N      },
    { GO_PASSAGE_HEIGAN,        BOSS_HEIGAN,        DOOR_TYPE_PASSAGE,      BOUNDARY_E      },
    { GO_ROOM_LOATHEB,          BOSS_HEIGAN,        DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_LOATHEB,          BOSS_LOATHEB,       DOOR_TYPE_ROOM,         BOUNDARY_W      },
    { GO_ROOM_GROBBULUS,        BOSS_PATCHWERK,     DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_GROBBULUS,        BOSS_GROBBULUS,     DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
    { GO_PASSAGE_GLUTH,         BOSS_GLUTH,         DOOR_TYPE_PASSAGE,      BOUNDARY_NW     },
    { GO_ROOM_THADDIUS,         BOSS_GLUTH,         DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_THADDIUS,         BOSS_THADDIUS,      DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
    { GO_ROOM_GOTHIK,           BOSS_RAZUVIOUS,     DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ROOM_GOTHIK,           BOSS_GOTHIK,        DOOR_TYPE_ROOM,         BOUNDARY_N      },
    { GO_PASSAGE_GOTHIK,        BOSS_GOTHIK,        DOOR_TYPE_PASSAGE,      BOUNDARY_S      },
    { GO_ROOM_HORSEMEN,         BOSS_GOTHIK,        DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_GOTHIK_GATE,           BOSS_GOTHIK,        DOOR_TYPE_ROOM,         BOUNDARY_NONE   },
    { GO_ROOM_HORSEMEN,         BOSS_HORSEMEN,      DOOR_TYPE_ROOM,         BOUNDARY_NE     },
    { GO_PASSAGE_SAPPHIRON,     BOSS_SAPPHIRON,     DOOR_TYPE_PASSAGE,      BOUNDARY_W      },
    { GO_ROOM_KELTHUZAD,        BOSS_KELTHUZAD,     DOOR_TYPE_ROOM,         BOUNDARY_S      },
    { GO_ARAC_EYE_RAMP,         BOSS_MAEXXNA,       DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_ARAC_EYE_RAMP_BOSS,    BOSS_MAEXXNA,       DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_PLAG_EYE_RAMP,         BOSS_LOATHEB,       DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_PLAG_EYE_RAMP_BOSS,    BOSS_LOATHEB,       DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_MILI_EYE_RAMP,         BOSS_HORSEMEN,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_MILI_EYE_RAMP_BOSS,    BOSS_HORSEMEN,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_CONS_EYE_RAMP,         BOSS_THADDIUS,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { GO_CONS_EYE_RAMP_BOSS,    BOSS_THADDIUS,      DOOR_TYPE_PASSAGE,      BOUNDARY_NONE   },
    { 0,                        0,                  DOOR_TYPE_ROOM,         BOUNDARY_NONE   }
};

MinionData const minionData[] =
{
    { NPC_SIR,                  BOSS_HORSEMEN   },
    { NPC_THANE,                BOSS_HORSEMEN   },
    { NPC_LADY,                 BOSS_HORSEMEN   },
    { NPC_BARON,                BOSS_HORSEMEN   },
    { 0,                        0,              }
};

ObjectData const objectData[] =
{
    { GO_NAXX_PORTAL_ARACHNID,  DATA_NAXX_PORTAL_ARACHNID  },
    { GO_NAXX_PORTAL_CONSTRUCT, DATA_NAXX_PORTAL_CONSTRUCT },
    { GO_NAXX_PORTAL_PLAGUE,    DATA_NAXX_PORTAL_PLAGUE    },
    { GO_NAXX_PORTAL_MILITARY,  DATA_NAXX_PORTAL_MILITARY  },
    { 0,                        0,                         }
};

class instance_naxxramas : public InstanceMapScript
{
    public:
        instance_naxxramas() : InstanceMapScript(NaxxramasScriptName, 533) { }

    private:
        struct instance_naxxramas_InstanceMapScript : public InstanceScript
        {
            instance_naxxramas_InstanceMapScript(Map* map) : InstanceScript(map) { }

            /* The Arachnid Quarter */
            // Grand Widow Faerlina
            ObjectGuid anubGUID;
            ObjectGuid faerlinaGUID;

            /* The Plague Quarter */
            // Heigan the Unclean
            ObjectGuid heiganGUID;
            GuidList maggots;

            /* The Military Quarter */
            // Gothik the Harvester
            ObjectGuid gothikGateGUID;
            // The Four Horsemen
            ObjectGuid thaneGUID;
            ObjectGuid ladyGUID;
            ObjectGuid baronGUID;
            ObjectGuid sirGUID;
            ObjectGuid horsemenChestGUID;
            time_t minHorsemenDiedTime;
            time_t maxHorsemenDiedTime;

            /* The Construct Quarter */
            // Thaddius
            ObjectGuid thaddiusGUID;
            ObjectGuid feugenGUID;
            ObjectGuid stalaggGUID;

            /* Frostwyrm Lair */
            ObjectGuid orbOfNaxxramasGUID[2];
            // Sapphiron
            ObjectGuid sapphironGUID;
            // Kel'Thuzad
            ObjectGuid kelthuzadGUID;
            ObjectGuid kelthuzadTriggerGUID;
            ObjectGuid portalsGUID[4];
            ObjectGuid kelthuzadDoorGUID;
            ObjectGuid lichKingGUID;
            uint8 abominationCount;
            uint8 currentWingTaunt;

            /* The Immortal / The Undying */
            uint32 playerDied;

            EventMap events;

            void Initialize()
            {
                SetHeaders(DataHeader);
                SetBossNumber(EncounterCount);
                LoadDoorData(doorData);
                LoadMinionData(minionData);
                LoadObjectData(nullptr, objectData);

                minHorsemenDiedTime = 0;
                maxHorsemenDiedTime = 0;
                abominationCount = 0;
                currentWingTaunt = SAY_KELTHUZAD_FIRST_WING_TAUNT;

                playerDied = 0;
            }

            void InitializeAfterLoad() override
            {
                // Load KT and Horsemen grids
                instance->LoadGrid(3749.67f, -5114.06f);
                instance->LoadGrid(2517.620117f, -2959.379883f);
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_ANUBREKHAN:
                        anubGUID = creature->GetGUID();
                        break;
                    case NPC_FAERLINA:
                        faerlinaGUID = creature->GetGUID();
                        break;
                    case NPC_THADDIUS:
                        thaddiusGUID = creature->GetGUID();
                        break;
                    case NPC_FEUGEN:
                        feugenGUID = creature->GetGUID();
                        break;
                    case NPC_STALAGG:
                        stalaggGUID = creature->GetGUID();
                        break;
                    case NPC_HEIGAN:
                        heiganGUID = creature->GetGUID();
                        break;
                    case NPC_THANE:
                        thaneGUID = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_LADY:
                        ladyGUID = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_BARON:
                        baronGUID = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_SIR:
                        sirGUID = creature->GetGUID();
                        AddMinion(creature, true);
                        break;
                    case NPC_SAPPHIRON:
                        sapphironGUID = creature->GetGUID();
                        break;
                    case NPC_KEL_THUZAD:
                        kelthuzadGUID = creature->GetGUID();
                        break;
                    case NPC_LICH_KING:
                        lichKingGUID = creature->GetGUID();
                        break;
                }
            }

            void OnCreatureRemove(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case NPC_THANE:
                    case NPC_LADY:
                    case NPC_BARON:
                    case NPC_SIR:
                        AddMinion(creature, false);
                        break;
                }
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_GOTHIK_GATE:
                        gothikGateGUID = go->GetGUID();
                        break;
                    case GO_HORSEMEN_CHEST:
                    case GO_HORSEMEN_CHEST_HERO:
                        horsemenChestGUID = go->GetGUID();
                        break;
                    case GO_KELTHUZAD_PORTAL01:
                        portalsGUID[0] = go->GetGUID();
                        break;
                    case GO_KELTHUZAD_PORTAL02:
                        portalsGUID[1] = go->GetGUID();
                        break;
                    case GO_KELTHUZAD_PORTAL03:
                        portalsGUID[2] = go->GetGUID();
                        break;
                    case GO_KELTHUZAD_PORTAL04:
                        portalsGUID[3] = go->GetGUID();
                        break;
                    case GO_KELTHUZAD_TRIGGER:
                        kelthuzadTriggerGUID = go->GetGUID();
                        break;
                    case GO_ROOM_KELTHUZAD:
                        kelthuzadDoorGUID = go->GetGUID();
                        break;
                    case GO_NAXX_PORTAL_ARACHNID:
                        {
                            if (GetBossState(BOSS_MAEXXNA) == DONE)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case GO_NAXX_PORTAL_CONSTRUCT:
                        {
                            if (GetBossState(BOSS_THADDIUS) == DONE)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case GO_NAXX_PORTAL_PLAGUE:
                        {
                            if (GetBossState(BOSS_LOATHEB) == DONE)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case GO_NAXX_PORTAL_MILITARY:
                        {
                            if (GetBossState(BOSS_HORSEMEN) == DONE)
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case 202277:
                        {
                            orbOfNaxxramasGUID[0] = go->GetGUID();
                        }
                        break;
                    case 202278:
                        {
                            orbOfNaxxramasGUID[1] = go->GetGUID();
                        }
                        break;
                }

                InstanceScript::OnGameObjectCreate(go);
            }

            void OnGameObjectRemove(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case GO_BIRTH:
                        {
                            if (sapphironGUID)
                                if (Creature* sapphiron = instance->GetCreature(sapphironGUID))
                                    sapphiron->m_Events.AddEvent(new DelayEventDoAction(sapphiron, ACTION_START_ENCOUNTER), sapphiron->m_Events.CalculateTime(23000));
                        }
                        break;
                }

                InstanceScript::OnGameObjectRemove(go);
            }

            void OnUnitDeath(Unit* unit) override
            {
                if (unit->GetTypeId() == TYPEID_PLAYER && IsEncounterInProgress())
                {
                    playerDied = 1;
                    SaveToDB();
                }
                else if (unit->GetEntry() == NPC_BIGGLESWORTH)
                {
                    if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                        sCreatureTextMgr->SendChat(kelthuzad, SAY_KELTHUZAD_CAT_DIED, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                }
            }

            void SetData(uint32 id, uint32 value) override
            {
                switch (id)
                {
                    case DATA_GOTHIK_GATE:
                        {
                            if (GameObject* gate = instance->GetGameObject(gothikGateGUID))
                                gate->SetGoState(GOState(value));
                        }
                        break;
                    case DATA_HORSEMEN:
                        {
                            if (value == DONE)
                            {
                                time_t now = time(NULL);

                                if (minHorsemenDiedTime == 0)
                                    minHorsemenDiedTime = now;

                                maxHorsemenDiedTime = now;
                            }
                        }
                        break;
                    case DATA_ABOMINATION_KILLED:
                        abominationCount = value;
                        break;
                }
            }

            uint32 GetData(uint32 id) const override
            {
                switch (id)
                {
                    case DATA_ABOMINATION_KILLED:
                        return abominationCount;
                }

                return 0;
            }

            ObjectGuid GetGuidData(uint32 id) const override
            {
                switch (id)
                {
                    case DATA_ANUB:
                        return anubGUID;
                    case DATA_FAERLINA:
                        return faerlinaGUID;
                    case DATA_THANE:
                        return thaneGUID;
                    case DATA_LADY:
                        return ladyGUID;
                    case DATA_BARON:
                        return baronGUID;
                    case DATA_SIR:
                        return sirGUID;
                    case DATA_THADDIUS:
                        return thaddiusGUID;
                    case DATA_FEUGEN:
                        return feugenGUID;
                    case DATA_STALAGG:
                        return stalaggGUID;
                    case DATA_HEIGAN:
                        return heiganGUID;
                    case DATA_KELTHUZAD:
                        return kelthuzadGUID;
                    case DATA_KELTHUZAD_PORTAL01:
                        return portalsGUID[0];
                    case DATA_KELTHUZAD_PORTAL02:
                        return portalsGUID[1];
                    case DATA_KELTHUZAD_PORTAL03:
                        return portalsGUID[2];
                    case DATA_KELTHUZAD_PORTAL04:
                        return portalsGUID[3];
                    case DATA_KELTHUZAD_TRIGGER:
                        return kelthuzadTriggerGUID;
                    case DATA_LICH_KING:
                        return lichKingGUID;
                }

                return ObjectGuid::Empty;
            }

            bool SetBossState(uint32 id, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(id, state))
                    return false;

                switch (id)
                {
                    case BOSS_MAEXXNA:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* teleporter = GetGameObject(DATA_NAXX_PORTAL_ARACHNID))
                                    teleporter->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                events.ScheduleEvent(EVENT_KELTHUZAD_WING_TAUNT, 6000);
                            }
                        }
                        break;
                    case BOSS_LOATHEB:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* teleporter = GetGameObject(DATA_NAXX_PORTAL_PLAGUE))
                                    teleporter->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                events.ScheduleEvent(EVENT_KELTHUZAD_WING_TAUNT, 6000);
                            }
                        }
                        break;
                    case BOSS_THADDIUS:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* teleporter = GetGameObject(DATA_NAXX_PORTAL_CONSTRUCT))
                                    teleporter->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                instance->SetSpecialPlayerCount(0);
                                events.ScheduleEvent(EVENT_KELTHUZAD_WING_TAUNT, 6000);
                            }
                            else if (state == IN_PROGRESS)
                                instance->SetSpecialPlayerCount(instance->GetPlayersCountExceptGMs());
                        }
                        break;
                    case BOSS_GOTHIK:
                        {
                            if (state == DONE)
                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_KORTHAZZ, 10000);
                        }
                        break;
                    case BOSS_HORSEMEN:
                        {
                            if (state == DONE)
                            {
                                if (GameObject* horsemenChest = instance->GetGameObject(horsemenChestGUID))
                                {
                                    horsemenChest->SetRespawnTime(horsemenChest->GetRespawnDelay());
                                    horsemenChest->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                }

                                if (GameObject* teleporter = GetGameObject(DATA_NAXX_PORTAL_MILITARY))
                                    teleporter->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                events.ScheduleEvent(EVENT_KELTHUZAD_WING_TAUNT, 6000);
                            }
                            else if (state == NOT_STARTED)
                            {
                                minHorsemenDiedTime = 0;
                                maxHorsemenDiedTime = 0;
                            }
                        }
                        break;
                    case BOSS_SAPPHIRON:
                        {
                            if (state == DONE)
                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD, 6000);
                        }
                        break;
                }

                return true;
            }

            void Update(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DIALOGUE_GOTHIK_KORTHAZZ:
                            {
                                if (Creature* korthazz = instance->GetCreature(thaneGUID))
                                    sCreatureTextMgr->SendChat(korthazz, SAY_DIALOGUE_GOTHIK_HORSEMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_ZELIEK, 5000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_ZELIEK:
                            {
                                if (Creature* zeliek = instance->GetCreature(sirGUID))
                                    sCreatureTextMgr->SendChat(zeliek, SAY_DIALOGUE_GOTHIK_HORSEMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_BLAUMEUX, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_BLAUMEUX:
                            {
                                if (Creature* blaumeux = instance->GetCreature(ladyGUID))
                                    sCreatureTextMgr->SendChat(blaumeux, SAY_DIALOGUE_GOTHIK_HORSEMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_RIVENDARE, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_RIVENDARE:
                            {
                                if (Creature* rivendare = instance->GetCreature(baronGUID))
                                    sCreatureTextMgr->SendChat(rivendare, SAY_DIALOGUE_GOTHIK_HORSEMAN, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_BLAUMEUX2, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_BLAUMEUX2:
                            {
                                if (Creature* blaumeux = instance->GetCreature(ladyGUID))
                                    sCreatureTextMgr->SendChat(blaumeux, SAY_DIALOGUE_GOTHIK_HORSEMAN2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_ZELIEK2, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_ZELIEK2:
                            {
                                if (Creature* zeliek = instance->GetCreature(sirGUID))
                                    sCreatureTextMgr->SendChat(zeliek, SAY_DIALOGUE_GOTHIK_HORSEMAN2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_KORTHAZZ2, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_KORTHAZZ2:
                            {
                                if (Creature* korthazz = instance->GetCreature(thaneGUID))
                                    sCreatureTextMgr->SendChat(korthazz, SAY_DIALOGUE_GOTHIK_HORSEMAN2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_GOTHIK_RIVENDARE2, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_GOTHIK_RIVENDARE2:
                            {
                                if (Creature* rivendare = instance->GetCreature(baronGUID))
                                    sCreatureTextMgr->SendChat(rivendare, SAY_DIALOGUE_GOTHIK_HORSEMAN2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            }
                            break;
                        case EVENT_KELTHUZAD_WING_TAUNT:
                            {
                                if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                                    sCreatureTextMgr->SendChat(kelthuzad, currentWingTaunt, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                ++currentWingTaunt;
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD:
                            {
                                if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                                    sCreatureTextMgr->SendChat(kelthuzad, SAY_DIALOGUE_SAPPHIRON_KELTHUZAD, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                HandleGameObject(kelthuzadDoorGUID, false);
                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_LICHKING, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_LICHKING:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                    sCreatureTextMgr->SendChat(lichKing, SAY_DIALOGUE_SAPPHIRON_LICH_KING, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD2, 16000);
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD2:
                            {
                                if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                                    sCreatureTextMgr->SendChat(kelthuzad, SAY_DIALOGUE_SAPPHIRON_KELTHUZAD2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_LICHKING2, 9000);
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_LICHKING2:
                            {
                                if (Creature* lichKing = instance->GetCreature(lichKingGUID))
                                    sCreatureTextMgr->SendChat(lichKing, SAY_DIALOGUE_SAPPHIRON_LICH_KING2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD3, 12000);
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD3:
                            {
                                if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                                    sCreatureTextMgr->SendChat(kelthuzad, SAY_DIALOGUE_SAPPHIRON_KELTHUZAD3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                events.ScheduleEvent(EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD4, 6000);
                            }
                            break;
                        case EVENT_DIALOGUE_SAPPHIRON_KELTHUZAD4:
                            {
                                if (Creature* kelthuzad = instance->GetCreature(kelthuzadGUID))
                                    sCreatureTextMgr->SendChat(kelthuzad, SAY_DIALOGUE_SAPPHIRON_KELTHUZAD4, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);

                                HandleGameObject(kelthuzadDoorGUID, true);
                            }
                            break;
                    }
                }
            }

            // This Function is called in CheckAchievementCriteriaMeet and CheckAchievementCriteriaMeet is called before SetBossState(bossId, DONE),
            // so to check if all bosses are done the checker must exclude 1 boss, the last done, if there is at most 1 encouter in progress when is
            // called this function then all bosses are done. The one boss that check is the boss that calls this function, so it is dead.
            bool AreAllEncoutersDone()
            {
                uint32 numBossAlive = 0;

                for (uint32 i = 0; i < EncounterCount; ++i)
                    if (GetBossState(i) != DONE)
                        numBossAlive++;

                if (numBossAlive > 1)
                    return false;

                return true;
            }

            bool CheckAchievementCriteriaMeet(uint32 criteria_id, Player const* /*source*/, Unit const* /*target = NULL*/, uint32 /*miscvalue1 = 0*/) override
            {
                switch (criteria_id)
                {
                    case 7600:  // Criteria for achievement 2176: And They Would All Go Down Together 15sec of each other 10-man
                        {
                            if (Difficulty(instance->GetSpawnMode()) == RAID_DIFFICULTY_10MAN_NORMAL && (maxHorsemenDiedTime - minHorsemenDiedTime) < 15)
                                return true;
                        }
                        return false;
                    case 7601:  // Criteria for achievement 2177: And They Would All Go Down Together 15sec of each other 25-man
                        {
                            if (Difficulty(instance->GetSpawnMode()) == RAID_DIFFICULTY_25MAN_NORMAL && (maxHorsemenDiedTime - minHorsemenDiedTime) < 15)
                                return true;
                        }
                        return false;
                    // Difficulty checks are done on DB.
                    // Criteria for achievement 2186: The Immortal (25-man)
                    case 13233: // The Four Horsemen
                    case 13234: // Maexxna
                    case 13235: // Thaddius
                    case 13236: // Loatheb
                    case 7616:  // Kel'Thuzad
                    // Criteria for achievement 2187: The Undying (10-man)
                    case 13237: // The Four Horsemen
                    case 13238: // Maexxna
                    case 13239: // Loatheb
                    case 13240: // Thaddius
                    case 7617:  // Kel'Thuzad
                        {
                            if (AreAllEncoutersDone() && !playerDied)
                                return true;
                        }
                        return false;
                }

                return false;
            }

            void WriteSaveDataMore(std::ostringstream& data) override
            {
                data << playerDied;
            }

            void ReadSaveDataMore(std::istringstream& data) override
            {
                data >> playerDied;
            }
        };

        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_naxxramas_InstanceMapScript(map);
        }
};

void AddSC_instance_naxxramas()
{
    new instance_naxxramas();
}
