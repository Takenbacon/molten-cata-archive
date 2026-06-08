/*
* Copyright (C) 2010-2011 Trinity <http://www.projecttrinity.org/>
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

#include "ScriptPCH.h"
#include "throne_of_the_tides.h"

#include "VMapFactory.h"
#define ENCOUNTERS 5

/*Boss Encounters
-----------------
Lady Naz'jar
Commander Ulthok
Erunak Stoneshaper & Mindbender Ghur'sha - TODO: These two will be treated like a single DATA_EVENT
Ozumat
*/

/*
5806 - first hall
6017 - right tentacle hall
6018 - left tentacle hall
5834 - Neptulon hall after elevator
5873 - Ulthrok room
6646 - Ozumat room
6774 - before the gate to Ulthrok room
*/

static const DoorData doorData[] =
{
    //{GO_LADY_NAZJAR_DOOR,              DATA_LADY_NAZJAR_EVENT,              DOOR_TYPE_ROOM,      BOUNDARY_S      },
    {GO_LADY_NAZJAR_DOOR,              DATA_COMMANDER_ULTHOK_EVENT,         DOOR_TYPE_ROOM,      BOUNDARY_N      },
    {GO_COMMANDER_ULTHOK_DOOR,         DATA_COMMANDER_ULTHOK_EVENT,         DOOR_TYPE_ROOM,      BOUNDARY_S      },
    {GO_ERUNAK_STONESPEAKER_DOOR,      DATA_ERUNAK_STONESPEAKER_EVENT,      DOOR_TYPE_ROOM,      BOUNDARY_S      },
    {GO_OZUMAT_DOOR,                   DATA_COMMANDER_ULTHOK_EVENT,         DOOR_TYPE_PASSAGE,   BOUNDARY_NONE   },
    {GO_OZUMAT_DOOR,                   DATA_OZUMAT_EVENT,                   DOOR_TYPE_ROOM,      BOUNDARY_S      },
    {GO_OZUMAT_TENTACLE_1,             DATA_LADY_NAZJAR_EVENT,              DOOR_TYPE_PASSAGE,   BOUNDARY_NONE      },
    {GO_OZUMAT_TENTACLE_2,             DATA_LADY_NAZJAR_EVENT,              DOOR_TYPE_PASSAGE,   BOUNDARY_NONE      },
    {0,                                0,                                   DOOR_TYPE_ROOM,      BOUNDARY_NONE   } // END
};

static const Position firstTrashPos[4] =
{
    {-413.5f,   798.38f,    248.561f, M_PI}, // Invader
    {-414.969f, 810.604f,   248.433f, M_PI},
    {-409.13f,  802.774f,   248.357f, M_PI}, // Spiritmender
    {-410.087f, 807.931f,   248.335f, M_PI}
};

enum
{
    POINT_GAUNTLET_MOVE     = 2000,
    POINT_GAUNTLET_JUMP,

    EVENT_START_JUMP        = 10,
    EVENT_FINALIZE_JUMP,
};

typedef GuidVector TrashGUIDStore;
typedef std::vector< TrashGUIDStore > TrashStore;

// Generic AI for the gauntlet npcs
struct npc_tott_trash_genericAI : public ScriptedAI
{
    npc_tott_trash_genericAI(Creature* creature) : ScriptedAI(creature)
    {
        inPosition = false;
    }

    void Reset() { _Reset(); }

    void _Reset()
    {
        events.Reset();
    }

    void MovementInform(uint32 type, uint32 id)
    {
        if (type == EFFECT_MOTION_TYPE && id == POINT_GAUNTLET_JUMP)
            events.ScheduleEvent(EVENT_FINALIZE_JUMP, 250);
        else if (type == POINT_MOTION_TYPE && id == POINT_GAUNTLET_MOVE)
            events.ScheduleEvent(EVENT_START_JUMP, urand(100, 1000));
    }

    void SetJumpPosition(const Position * pos)
    {
        jumpPosition.Relocate(*pos);
        me->SetHomePosition(jumpPosition);
        MoveToEdge();
    }

    // Move closer to the magic shield, then leap to the final position
    void MoveToEdge()
    {
        float destx, desty, destz;
        float angle = me->GetAngle(&jumpPosition);
        jumpPosition.GetPosition(destx, desty, destz);

        bool col = VMAP::VMapFactory::createOrGetVMapManager()->getObjectHitPos(me->GetMapId(), me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), destx, desty, destz, destx, desty, destz, 0.0f);

        if (col)
        {
            destx -= INTERACTION_DISTANCE * std::cos(angle);
            desty -= INTERACTION_DISTANCE * std::sin(angle);
        }

        me->GetMotionMaster()->MovePoint(POINT_GAUNTLET_MOVE, destx, desty, me->GetPositionZ());
    }

    void ExecuteEvent(uint32 /*eventId*/) { }

    void UpdateAI(uint32 diff)
    {
        if (inPosition && !UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
            case EVENT_FINALIZE_JUMP:
                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->RemoveAurasDueToSpell(SPELL_WINDOW_BREAK_EFFECT);
                me->SetFacingTo(jumpPosition.GetOrientation());
                inPosition = true;
                break;
            case EVENT_START_JUMP:
                DoCast(me, SPELL_WATER_WINDOW_VISUAL, false);
                me->GetMotionMaster()->MoveJump(jumpPosition, 15.0f, 10.0f, POINT_GAUNTLET_JUMP);
                break;
            default:
                ExecuteEvent(eventId);
                break;
            }
        }
    }

private:
    EventMap events;
    Position jumpPosition;
    bool inPosition;
};

static const Position ulthokJumpPostion = { 54.11389f, 802.0451f, 805.761f, 3.18887f };

class instance_throne_of_the_tides : public InstanceMapScript
{
    enum TrashTypes
    {
        TRASH_TYPE_CASTER,
        TRASH_TYPE_MELEE,
        TRASH_TYPE_MAX
    };

public:
    instance_throne_of_the_tides() : InstanceMapScript("instance_throne_of_the_tides", 643) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const
    {
        return new instance_throne_of_the_tides_InstanceMapScript(map);
    }

    struct instance_throne_of_the_tides_InstanceMapScript: public InstanceScript
    {
        instance_throne_of_the_tides_InstanceMapScript(InstanceMap* map): InstanceScript(map)
        {
            SetBossNumber(ENCOUNTERS);
            LoadDoorData(doorData);
        }

        uint32 uiEncounter[ENCOUNTERS];

        ObjectGuid uiLadyNazjar;
        ObjectGuid uiCommanderUlthok;
        ObjectGuid uiErunakStonespeaker;
        ObjectGuid uiMindbenderGhrusha;
        ObjectGuid uiOzumat;

        TrashStore firstTunnelTrash;
        GuidList secondTunnelTrash;
        GuidList tunnelObjects;

        bool firstTunnel;
        bool secondTunnel;
        bool ulthokSpawn;

        void Initialize()
        {
            _ulthokSpawn = false;
            firstTunnel = false;
            secondTunnel = false;
            ulthokSpawn = false;
            sentryCnt = 0;

            for (uint8 i = 0; i < ENCOUNTERS; ++i)
                uiEncounter[i] = NOT_STARTED;

            for (uint8 i = 0; i < TRASH_TYPE_MAX; ++i)
            {
                firstTunnelTrash.push_back(TrashGUIDStore());
            }
        }

        bool IsEncounterInProgress() const
        {
            for (uint8 i=0; i < ENCOUNTERS; ++i)
            {
                if (uiEncounter[i] == IN_PROGRESS)
                    return true;
            }
            return false;
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
            case BOSS_LADY_NAZJAR:
                uiLadyNazjar = creature->GetGUID();
                break;
            case BOSS_COMMANDER_ULTHOK:
                uiCommanderUlthok = creature->GetGUID();
                if (GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
                {
                    creature->SetVisible(true);
                    creature->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
                    creature->SetReactState(REACT_AGGRESSIVE);
                    creature->SetHomePosition(ulthokJumpPostion);
                    creature->NearTeleportTo(ulthokJumpPostion.GetPositionX(), ulthokJumpPostion.GetPositionY(), ulthokJumpPostion.GetPositionZ(), ulthokJumpPostion.GetOrientation());
                    creature->SetDisableGravity(false);
                }
                break;
            case BOSS_ERUNAK_STONESPEAKER:
                uiErunakStonespeaker = creature->GetGUID();
                break;
            case BOSS_MINDBENDER_GHURSHA:
                uiMindbenderGhrusha = creature->GetGUID();
                break;
            case BOSS_OZUMAT:
                uiOzumat = creature->GetGUID();
                break;
            case NPC_NAZJAR_INVADER:
                if (creature->GetWMOAreaId() != 0) // do not register npcs on the top floor
                    return;
                creature->SendSetPlayHoverAnim(true);
                firstTunnelTrash[TRASH_TYPE_CASTER].push_back(creature->GetGUID());
                break;
            case NPC_NAZJAR_SPIRITMENDER:
                if (creature->GetWMOAreaId() != 0)
                    return;
                creature->SendSetPlayHoverAnim(true);
                firstTunnelTrash[TRASH_TYPE_MELEE].push_back(creature->GetGUID());
                break;
            case NPC_NAZJAR_INVADER2:
            case NPC_NAZJAR_SPIRITMENDER2:
                if (creature->GetWMOAreaId() != 0)
                    return;
                secondTunnelTrash.push_back(creature->GetGUID());
                break;
            case NPC_OZUMAT_2:
                _ozumatCinematicGUID = creature->GetGUID();
            case NPC_OZUMAT_1:
                creature->setActive(true);
                break;
            case NPC_WORLD_TRIGGER_AOI:
                if (_ulthokTriggerGUID == 0 && creature->GetWMOAreaId() == WMO_AREA_NEPTULONS_RISE)
                    _ulthokTriggerGUID = creature->GetGUID();
                _triggerGUIDList.push_back(creature->GetGUID());
                creature->setActive(true);
                break;
            case NPC_LEGIONNAIRE_NAZGRIM:
                {
                    Map::PlayerList const &players = instance->GetPlayers();
                    uint32 TeamInInstance = 0;

                    if (!players.isEmpty())
                    {
                        if (Player* player = players.begin()->GetSource())
                            TeamInInstance = player->GetTeam();
                    }
                    if (TeamInInstance == ALLIANCE)
                        creature->UpdateEntry(NPC_CAPTAIN_TAYLOR, ALLIANCE);
                    creature->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                    creature->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    break;
                }
            case NPC_LADY_NAZJAR_GAUNTLET:
                _nazjarGrauntletGUID = creature->GetGUID();
                break;
            case NPC_DEEP_MURLOC_DRUDGE:
                creature->SetReactState(REACT_PASSIVE);
                creature->SetDisableGravity(false);
                break;
            case NPC_TELEPORTER_1:
                _teleporterGUID[0] = creature->GetGUID();
                break;
            case NPC_TELEPORTER_2:
                _teleporterGUID[1] = creature->GetGUID();
                break;
            case NPC_TAINTED_SENTRY:
                if (creature->IsAlive())
                    ++sentryCnt;
                break;
            default:
                break;
            }
        }

        void OnGameObjectCreate(GameObject * go)
        {
                switch (go->GetEntry())
                {
                    case GO_DEFENSE_SYSTEM:
                        _defenseGUID = go->GetGUID();
                        go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        break;
                    case GO_INVISIBLE_DOOR_1:
                        _invisDoorGUID[0] = go->GetGUID();
                        break;
                    case GO_INVISIBLE_DOOR_2:
                        _invisDoorGUID[1] = go->GetGUID();
                        break;
                    case GO_ERUNAK_STONESPEAKER_DOOR:
                        _erunakDoorGUID = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        break;
                    case GO_OZUMAT_DOOR:
                        _ozumatDoorGUID = go->GetGUID();
                        AddDoor(go, true);
                        go->setActive(true);
                        HandleGameObject(_ozumatDoorGUID, sentryCnt == 0);
                        break;
                    case GO_OZUMAT_TENTACLE_1:
                        _tentacle1GUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_OZUMAT_TENTACLE_2:
                        _tentacle2GUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case GO_OZUMAT_CHEST_NORMAL:
                    case GO_OZUMAT_CHEST_HEROIC:
                        _ozumatChestGUID = go->GetGUID();
                        break;
                    case GO_LADY_NAZJAR_DOOR:
                        _nazjarDoorGUID = go->GetGUID();
                        go->setActive(true);
                        HandleGameObject(_nazjarDoorGUID, secondTunnel);
                        break;
                    case GO_COMMANDER_ULTHOK_DOOR:
                        _ulthokDoorGUID = go->GetGUID();
                        AddDoor(go, true, false);
                        go->setActive(true);
                        HandleGameObject(_ulthokDoorGUID, secondTunnel);
                        break;
                    default:
                        break;
                }
        }


        void OnGameObjectRemove(GameObject* go) override
        {
            switch (go->GetEntry())
            {
            case GO_OZUMAT_DOOR:
            case GO_ERUNAK_STONESPEAKER_DOOR:
            case GO_COMMANDER_ULTHOK_DOOR:
                AddDoor(go, false);
                break;
            default:
                break;
            }
        }

        void OnUnitDeath(Unit* unit)
        {
            if (unit->GetTypeId() != TYPEID_UNIT)
                return;

            Creature* creature = unit->ToCreature();

            switch (creature->GetEntry())
            {
                case NPC_TAINTED_SENTRY:
                    if (sentryCnt)
                    {
                        --sentryCnt;

                        if (!sentryCnt)
                            HandleGameObject(GetGuidData(GO_OZUMAT_DOOR), true);
                    }
                    break;
            }
        }

        //void OnCreatureDeath(Creature* creature)
        //{
        //    switch(creature->GetEntry())
        //    {
        //    case NPC_TAINTED_SENTRY:
        //        if(GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
        //            if(--uiUlthokDoorCounter == 0)
        //                HandleGameObject(GetGuidData(GO_OZUMAT_DOOR), true);
        //        break;
        //    case NPC_GILGOBLIN_AQUAMAGE:
        //    case NPC_GILGOBLIN_HUNTER:
        //    case NPC_FACELESS_WATCHER:
        //        if(GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
        //            if(--uiMindbenderDoorCounter == 0)
        //                HandleGameObject(GetGuidData(GO_ERUNAK_STONESPEAKER_DOOR), true);
        //        break;
        //    }
        //}

        ObjectGuid GetGuidData(uint32 identifier) const
        {
            switch (identifier)
            {
            case DATA_LADY_NAZJAR:
                return uiLadyNazjar;
            case DATA_COMMANDER_ULTHOK:
                return uiCommanderUlthok;
            case DATA_ERUNAK_STONESPEAKER:
                return uiErunakStonespeaker;
            case DATA_MINDBENDER_GHURSHA:
                return uiMindbenderGhrusha;
            case DATA_OZUMAT:
                return uiOzumat;
            case GO_LADY_NAZJAR_DOOR:
                return _nazjarDoorGUID;
            case GO_ERUNAK_STONESPEAKER_DOOR:
                return _erunakDoorGUID;
            case DATA_TENTACLE_1:
                return _tentacle1GUID;
            case DATA_TENTACLE_2:
                return _tentacle2GUID;
            }
            return ObjectGuid::Empty;
        }

        bool SetBossState(uint32 type, EncounterState state)
        {
            if (!InstanceScript::SetBossState(type, state))
                return false;

            switch (type)
            {
            case DATA_OZUMAT_EVENT:
                if (state == DONE)
                    if (GameObject * go = instance->GetGameObject(_ozumatChestGUID))
                    {
                        go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_LOCKED | GO_FLAG_NOT_SELECTABLE | GO_FLAG_NODESPAWN);
                        go->SetRespawnTime(DAY);
                    }
                break;
            case DATA_LADY_NAZJAR_EVENT:
                if (state == DONE)
                    if (GameObject * go = instance->GetGameObject(_defenseGUID))
                        go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                break;
            case DATA_COMMANDER_ULTHOK:
                for (int i = 0; i < 2; ++i)
                    if (Creature* creature = instance->GetCreature(_teleporterGUID[i]))
                    {
                        creature->CastSpell(creature, SPELL_TELEPORTER_VISUAL, true);
                        creature->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    }
                break;
            default:
                break;
            }

            return true;
        }

        void SetData(uint32 type, uint32 data)
        {
            switch (type)
            {
            case DATA_LADY_NAZJAR_EVENT:
                uiEncounter[0] = data;
                break;
            case DATA_COMMANDER_ULTHOK_EVENT:
                uiEncounter[1] = data;
                break;
            case DATA_ERUNAK_STONESPEAKER_EVENT:
                uiEncounter[2] = data;
                break;
            case DATA_MINDBENDER_GHURSHA_EVENT:
                uiEncounter[3] = data;
                break;
            case DATA_OZUMAT_EVENT:
                uiEncounter[4] = data;
                break;
            case DATA_NAZJAR_GAUNTLET:
                HandleGameObject(_nazjarDoorGUID, true);
                HandleGameObject(_ulthokDoorGUID, true);
                for (auto itr : _teleporterGUID)
                    if (Creature* teleporter = instance->GetCreature(itr))
                        teleporter->AI()->DoAction(1);
                break;
            case DATA_FIRST_TUNNEL:
                {
                    if (firstTunnel)
                        return;

                    firstTunnel = true;

                    if (firstTunnelTrash[TRASH_TYPE_CASTER].size() > 2 || firstTunnelTrash[TRASH_TYPE_MELEE].size() > 2)
                    {
                        TC_LOG_FATAL("misc", "Throne of the Tides: invalid trash count (first gauntlet)");
                        return;
                    }

                    uint8 idx = 0;

                    for (TrashStore::const_iterator itr = firstTunnelTrash.begin(); itr != firstTunnelTrash.end(); ++itr)
                    {
                        for (TrashGUIDStore::const_iterator itr2 = (*itr).begin(); itr2 != (*itr).end(); ++itr2, ++idx)
                            if (Creature* creature = instance->GetCreature(*itr2))
                                CAST_AI(npc_tott_trash_genericAI, creature->AI())->SetJumpPosition(&firstTrashPos[idx]);
                    }
                }
                break;
            case DATA_SECOND_TUNNEL:
                {
                    if (secondTunnel)
                        return;

                    secondTunnel = true;

                    if (Creature* creature = instance->GetCreature(_nazjarGrauntletGUID))
                        creature->AI()->DoAction(ACTION_NAZJAR_AREATRIGGER);

                    float x,y;
                    // find a point in the middle of the tunnel
                    for (GuidList::const_iterator itr = secondTunnelTrash.begin(); itr != secondTunnelTrash.end(); ++itr)
                    {
                        if (Creature* creature = instance->GetCreature(*itr))
                        {
                            creature->GetPosition(x, y);
                            Position targetPos = { x, 802.48f, 797.0f, M_PI };

                            if (y > targetPos.GetPositionY())
                                targetPos.m_positionY += 3.0f;
                            else
                                targetPos.m_positionY -= 3.0f;

                            CAST_AI(npc_tott_trash_genericAI, creature->AI())->SetJumpPosition(&targetPos);
                        }
                    }

                    SaveToDB();
                }
                break;
            case DATA_ULTHOK_ROOM:
                // Ulthok spawn in
                if (!_ulthokSpawn)
                    if (Creature* ulthok = instance->GetCreature(uiCommanderUlthok))
                    {
                        _ulthokSpawn = true;
                        ulthok->CastSpell(ulthok, SPELL_ULTHOK_VISUAL_STATE, true);
                        ulthok->SendPlaySound(SOUND_ULTHOL_FALLING, false);
                        ulthok->SetDisableGravity(false, true);
                        ulthok->CastSpell(ulthok, SPELL_ULTHOK_JUMP, false);
                        if (Creature* trigger = instance->GetCreature(_ulthokTriggerGUID))
                            trigger->CastSpell(trigger, SPELL_ULTHOK_CEILING_IMPACT, false);
                    }
                break;
            case DATA_OZUMAT_CINEMATIC:
                {
                    if (data == IN_PROGRESS)
                    {
                        const Map::PlayerList &players = instance->GetPlayers();
                        Creature* ozumat = instance->GetCreature(_ozumatCinematicGUID);

                        for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                        {
                            Player * player = itr->GetSource();
                            player->SendCinematicStart(INSTANCE_CINEMATIC);
                        }

                        for (GuidList::const_iterator itr = _triggerGUIDList.begin(); itr != _triggerGUIDList.end(); ++itr)
                        {
                            if (Creature* trigger = instance->GetCreature(*itr))
                            {
                                trigger->CastSpell(trigger, SPELL_SHOCK_DEFENCE, true);
                                trigger->CastSpell(trigger, SPELL_SHOCK_DEFENCE_2, true);
                            }
                        }

                        ozumat->AI()->DoAction(ACTION_START_CINEMATIC);

                        HandleGameObject(_nazjarDoorGUID, true);
                        if(Creature* commander = instance->GetCreature(uiCommanderUlthok))
                        {
                            commander->SetVisible(true);
                            commander->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
                            commander->SetReactState(REACT_AGGRESSIVE);
                        }
                    }
                    else if (data == DONE)
                    {
                        for (int i = 0; i < 2; ++i)
                            if (GameObject * go = instance->GetGameObject(_invisDoorGUID[i]))
                                go->Delete();
                    }
                }
                break;
            default:
                break;
            }

            if (data == DONE)
                SaveToDB();
        }

        uint32 GetData(uint32 type) const
        {
            switch (type)
            {
            case DATA_LADY_NAZJAR_EVENT:
                return uiEncounter[0];
            case DATA_COMMANDER_ULTHOK_EVENT:
                return uiEncounter[1];
            case DATA_ERUNAK_STONESPEAKER_EVENT:
                return uiEncounter[2];
            case DATA_MINDBENDER_GHURSHA_EVENT:
                return uiEncounter[3];
            case DATA_OZUMAT_EVENT:
                return uiEncounter[4];
            case DATA_FIRST_TUNNEL:
                return firstTunnel;
            case DATA_SECOND_TUNNEL:
                return secondTunnel;
            }
            return 0;
        }

        std::string GetSaveData()
        {
            OUT_SAVE_INST_DATA;

            std::ostringstream saveStream;
            saveStream << "T H " << GetBossSaveData() << secondTunnel << ' ' << sentryCnt;

            OUT_SAVE_INST_DATA_COMPLETE;
            return saveStream.str();
        }

        void Load(const char* in)
        {
            if (!in)
            {
                OUT_LOAD_INST_DATA_FAIL;
                return;
            }

            OUT_LOAD_INST_DATA(in);

            char dataHead1, dataHead2;

            std::istringstream loadStream(in);
            loadStream >> dataHead1 >> dataHead2;

            if (dataHead1 == 'T' && dataHead2 == 'H')
            {
                for (uint8 i = 0; i < ENCOUNTERS; ++i)
                {
                    uint32 tmpState;
                    loadStream >> tmpState;
                    if (tmpState == IN_PROGRESS || tmpState > SPECIAL)
                        tmpState = NOT_STARTED;

                    SetBossState(i, EncounterState(tmpState));
                }
                loadStream >> secondTunnel;
                loadStream >> sentryCnt;
            } else OUT_LOAD_INST_DATA_FAIL;

            OUT_LOAD_INST_DATA_COMPLETE;
        }
    private:
        ObjectGuid _ulthokTriggerGUID;
        ObjectGuid _ozumatChestGUID;
        ObjectGuid _tentacle1GUID;
        ObjectGuid _tentacle2GUID;
        ObjectGuid _ozumatCinematicGUID;
        ObjectGuid _nazjarGrauntletGUID;
        ObjectGuid _nazjarDoorGUID;
        ObjectGuid _erunakDoorGUID;
        ObjectGuid _ozumatDoorGUID;
        ObjectGuid _ulthokDoorGUID;
        ObjectGuid _invisDoorGUID[2];
        ObjectGuid _teleporterGUID[2];
        ObjectGuid _defenseGUID;
        bool _ulthokSpawn;
        uint16 sentryCnt;
        GuidList _triggerGUIDList;
    };
};

// Shorten definition
typedef instance_throne_of_the_tides::instance_throne_of_the_tides_InstanceMapScript MapAI;

class GoHelloThroneDefenseSystem : public GameObjectScript
{
public:

    GoHelloThroneDefenseSystem()
        : GameObjectScript("go_throne_of_tides_defence_system")
    {
    }

    bool OnGossipHello(Player* player, GameObject* go)
    {
        InstanceScript* instance = player->GetInstanceScript();
        if (!instance)
            return false;

        instance->SetData(DATA_OZUMAT_CINEMATIC, IN_PROGRESS);
        go->Delete();
        return true;

        Map::PlayerList const &PlList = player->GetMap()->GetPlayers();

        if (PlList.isEmpty())
            return false;

        for (Map::PlayerList::const_iterator i = PlList.begin(); i != PlList.end(); ++i)
        {
            if (Player* player = i->GetSource())
            {
                if (player->IsGameMaster())
                    continue;

                if (player->IsAlive())
                    player->SendCinematicStart(INSTANCE_CINEMATIC);
            }
        }
        if (instance->GetBossState(DATA_LADY_NAZJAR_EVENT) == DONE)
        {
            instance->HandleGameObject(instance->GetGuidData(GO_LADY_NAZJAR_DOOR), true);
            if (Creature * commander = Unit::GetCreature(*player, instance->GetGuidData(DATA_COMMANDER_ULTHOK)))
            {
                commander->SetVisible(true);
                commander->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
                commander->SetReactState(REACT_AGGRESSIVE);
            }

            if (MapAI * pInstanceAI = CAST_AI(MapAI, instance))
            {
                for(GuidList::iterator itr = pInstanceAI->tunnelObjects.begin(); itr != pInstanceAI->tunnelObjects.end(); ++itr)
                {
                    //instance->HandleGameObject(*itr), true);
                    if(GameObject * gob = instance->instance->GetGameObject((*itr)))
                        gob->Delete();
                }
            }
        }
        return true;
    }
};

/*
static Position MoveLoc[3]=
{
    {-133.32f, 802.56f, 796.81f, 3.164f},
    {-101.49f, 802.29f, 796.19f, 3.164f},
    {-71.26f, 802.43f, 797.79f, 3.164f},
};
*/

enum eNazjarTexts
{
    SAY_EVENT_START  = 0,
    SAY_EVENT_END    = 1,
};

static const Position murlocPos[10] = {
    { -29.20486f,  799.5851f,   803.6364f,   3.141593f },
    { -30.29688f,  794.8941f,   803.2464f,   3.106686f },
    { -32.35243f,  798.1597f,   801.7277f,   3.124139f },
    { -25.83854f,  796.2708f,   805.673f,    3.124139f },
    { -25.75174f,  799.0087f,   805.7594f,   3.141593f },
    { -29.51736f,  810.2552f,   803.2809f,   3.193953f },
    { -27.95139f,  805.7361f,   804.0556f,   3.159046f },
    { -31.125f,    807.9219f,   802.3655f,   3.176499f },
    { -34.05556f,  810.4774f,   801.454f,    3.193953f },
    { -25.79167f,  809.467f,    805.1479f,   3.176499f }};

class lady_nazjar_gauntlet : public CreatureScript
{
public:
    lady_nazjar_gauntlet() : CreatureScript("lady_nazjar_gauntlet") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new lady_nazjar_gauntletAI (creature);
    }

    struct lady_nazjar_gauntletAI : public ScriptedAI
    {
        lady_nazjar_gauntletAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = creature->GetInstanceScript();
        }

        InstanceScript* instance;
        uint8 m_phaseCounter;
        uint32 waveTimer;
        uint32 checkTimer;
        uint32 respawnTimer;
        bool right;
        ObjectGuid murlocsLeft[5];
        ObjectGuid murlocsRight[5];

        void Reset()
        {
            m_phaseCounter = 0;
            waveTimer = 15000;
            checkTimer = 5000;
            respawnTimer = 37500;
            right = false;
            SetCombatMovement(false);
            me->SetReactState(REACT_PASSIVE);
            for (int i=0; i<5; ++i)
            {
                murlocsLeft[i].Clear();
                murlocsRight[i].Clear();
            }
        }

        void DoAction(int32 action)
        {
            if (action == ACTION_NAZJAR_AREATRIGGER)
            {
                Talk(SAY_EVENT_START);
                ++m_phaseCounter;
                DoZoneInCombat();
            }
        }

        void ReleasePack()
        {
            if (m_phaseCounter <= 2) // use static spawns
            {
                Map::PlayerList const &players = instance->instance->GetPlayers();
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    // We need to relase pack on first alive person.
                    if(!itr->GetSource() || !itr->GetSource()->IsAlive())
                        continue;

                    std::list<Creature*> clist;
                    GetCreatureListWithEntryInGrid(clist, me, NPC_DEEP_MURLOC_DRUDGE, 30.0f);

                    uint8 counter = 0;
                    for (std::list<Creature*>::iterator citr = clist.begin(); citr != clist.end(); ++citr)
                    {
                        if (!(*citr)->IsAlive() || (*citr)->IsInCombat())
                            continue;
                        (*citr)->SetReactState(REACT_AGGRESSIVE);
                        (*citr)->RemoveUnitMovementFlag(MOVEMENTFLAG_WALKING);
                        (*citr)->GetMotionMaster()->MovePoint(0, -144.25f, 802.33f, 796.51f);
                        (*citr)->SetInCombatWithZone();
                        // send pack by 5
                        if(++counter == 5)
                            break;
                    }
                }
            }
            else
            {
                for (int i = 0; i < 5; ++i)
                {
                    if (Creature* creature = me->GetCreature(*me, !right ? murlocsRight[i] : murlocsLeft[i]))
                    {
                        creature->SetReactState(REACT_AGGRESSIVE);
                        creature->GetMotionMaster()->MovePoint(0, -144.25f, 802.33f, 796.51f);
                        creature->SetInCombatWithZone();
                    }
                }
            }
        }

        void UpdateAI(uint32 diff)
        {
            if (!m_phaseCounter || m_phaseCounter > 7)
                return;

            if (waveTimer <= diff)
            {
                ReleasePack();
                waveTimer = 15000;
                ++m_phaseCounter;
            }
            else waveTimer -= diff;

            if (respawnTimer <= diff)
            {
                if (m_phaseCounter < 2) // use static spawns
                {
                    return;
                }
                else
                {
                    const Position * pos = right ? &murlocPos[0] : &murlocPos[5];
                    for (int i = 0; i < 5; ++i, ++pos)
                    {
                        if (Creature* creature = me->SummonCreature(NPC_DEEP_MURLOC_DRUDGE, *pos, TEMPSUMMON_MANUAL_DESPAWN))
                        {
                            if (right)
                            {
                                creature->CastSpell(creature, 74568, true);
                                murlocsRight[i] = creature->GetGUID();
                            }
                            else
                            {
                                creature->CastSpell(creature, 74563, true);
                                murlocsLeft[i] = creature->GetGUID();
                            }
                        }
                    }
                }

                right = !right;
                respawnTimer = 15000;
            }else respawnTimer -= diff;

            if (m_phaseCounter == 7)
            {
                ++m_phaseCounter;
                Talk(SAY_EVENT_END);

                if (instance)
                {
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    instance->SetData(DATA_NAZJAR_GAUNTLET, DONE);
                    me->GetMotionMaster()->MovePoint(0, 27.748363f, 802.079346f, 806.317139f);
                    me->DespawnOrUnsummon(6000);
                    //instance->HandleGameObject(instance->GetGuidData(GO_LADY_NAZJAR_DOOR), true);
                    //instance->HandleGameObject(instance->GetGuidData(GO_COMMANDER_ULTHOK_DOOR), true);
                }
                //me->ForcedDespawn();
            }
        }
    };
};

class npc_tott_nazjar_spiritmender : public CreatureScript
{
    enum
    {
        SPELL_HEALING_WAVE      = 76813,
        SPELL_HEX               = 76820,
        SPELL_WRATH             = 76815,

        EVENT_HEALING_WAVE      = 1,
        EVENT_HEX,
        EVENT_WRATH
    };

    struct npc_tott_nazjar_spiritmenderAI : public npc_tott_trash_genericAI
    {
        npc_tott_nazjar_spiritmenderAI(Creature* creature) : npc_tott_trash_genericAI(creature) { }

        void Reset() override
        {
            events.Reset();

            //me->m_CombatDistance = 40.0f;
            me->m_SightDistance = 40.0f;

            npc_tott_trash_genericAI::Reset();
        }

        void AttackStart(Unit* victim)
        {
            AttackStartCaster(victim, 40.0f);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_HEALING_WAVE, urand(8000, 10000));
            events.ScheduleEvent(EVENT_HEX, urand(12000, 15000));
            for (int i = 0; i < 4; ++i)
                events.ScheduleEvent(EVENT_WRATH, 2000);
        }

        void UpdateAI(uint32 diff) override
        {
            npc_tott_trash_genericAI::UpdateAI(diff);
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_HEALING_WAVE: // continue to spam wrath if there are no damaged friendlies nearby
                    if (Unit* friendly = DoSelectLowestHpFriendly(40, 10))
                        DoCast(friendly, SPELL_HEALING_WAVE, false);
                    else
                        DoCastVictim(SPELL_WRATH, false);
                    events.ScheduleEvent(EVENT_HEALING_WAVE, 2000);
                    break;
                case EVENT_HEX:
                    DoCast(SELECT_TARGET_RANDOM, SPELL_HEX, false);
                    events.ScheduleEvent(EVENT_HEX, urand(12000, 15000));
                    break;
                case EVENT_WRATH:
                    DoCastVictim(SPELL_WRATH, false);
                    //events.ScheduleEvent(EVENT_WRATH, 2000);
                default:
                    break;
                }

                DoMeleeAttackIfReady();
            }
        }

    private:
        EventMap events;
    };

public:
    npc_tott_nazjar_spiritmender() : CreatureScript("npc_tott_nazjar_spiritmender") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_tott_nazjar_spiritmenderAI(creature);
    }
};

class npc_tott_nazjar_invader : public CreatureScript
{
    enum
    {
        SPELL_BUBBLE_SHIELD         = 76790,
        SPELL_LACERATE              = 76807
    };

    struct npc_tott_nazjar_invaderAI : public npc_tott_trash_genericAI
    {
        npc_tott_nazjar_invaderAI(Creature* creature) : npc_tott_trash_genericAI(creature) { }

        void Reset() override
        {
            shieldTimer = urand(8000, 10000);
            lacerateTimer = urand(5000, 8000);
            npc_tott_trash_genericAI::Reset();
        }

        void UpdateAI(uint32 diff) override
        {
            npc_tott_trash_genericAI::UpdateAI(diff);

            if (!UpdateVictim())
                return;

            if (shieldTimer <= diff)
            {
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
                DoCast(me, SPELL_BUBBLE_SHIELD, false);
                shieldTimer = urand(18000, 20000);
            }else shieldTimer -= diff;

            if (lacerateTimer <= diff)
            {
                DoCastVictim(SPELL_LACERATE, false);
                lacerateTimer = urand(5000, 8000);
            }else lacerateTimer -= diff;

            DoMeleeAttackIfReady();
        }

    private:
        uint32 shieldTimer;
        uint32 lacerateTimer;
    };

public:
    npc_tott_nazjar_invader() : CreatureScript("npc_tott_nazjar_invader") { }

    CreatureAI * GetAI(Creature* creature) const
    {
        return new npc_tott_nazjar_invaderAI(creature);
    }
};

void AddSC_instance_throne_of_the_tides()
{
    new instance_throne_of_the_tides();
    new lady_nazjar_gauntlet();
    new GoHelloThroneDefenseSystem();
    new npc_tott_nazjar_spiritmender();
    new npc_tott_nazjar_invader();
}
