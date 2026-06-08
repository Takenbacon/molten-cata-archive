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
#include "zulfarrak.h"
#include "Player.h"

enum Misc
{
    // Creatures
    NPC_GAHZRILLA       = 7273
};

uint8 const pyramidSpawnTotal = 50;
/* list of wave spawns: 0 = wave ID, 1 = creature id, 2 = x, 3 = y
no z coordinat b/c they're all the same */
float pyramidSpawns[pyramidSpawnTotal][4] = {
    {1, 7789, 1894.64f, 1206.29f},
    {1, 7787, 1890.08f, 1218.68f},
    {1, 8876, 1883.76f, 1222.3f},
    {1, 7789, 1874.18f, 1221.24f},
    {1, 7787, 1892.28f, 1225.49f},
    {1, 7788, 1889.94f, 1212.21f},
    {1, 7787, 1879.02f, 1223.06f},
    {1, 7789, 1874.45f, 1204.44f},
    {1, 8876, 1898.23f, 1217.97f},
    {1, 7787, 1882.07f, 1225.7f},
    {1, 8877, 1896.46f, 1205.62f},
    {1, 7787, 1886.97f, 1225.86f},
    {1, 7787, 1894.72f, 1221.91f},
    {1, 7787, 1883.5f, 1218.25f},
    {1, 7787, 1886.93f, 1221.4f},
    {1, 8876, 1889.82f, 1222.51f},
    {1, 7788, 1893.07f, 1215.26f},
    {1, 7788, 1878.57f, 1214.16f},
    {1, 7788, 1883.74f, 1212.35f},
    {1, 8877, 1877, 1207.27f},
    {1, 8877, 1873.63f, 1204.65f},
    {1, 8876, 1877.4f, 1216.41f},
    {1, 8877, 1899.63f, 1202.52f},
    {2, 7789, 1902.83f, 1223.41f},
    {2, 8876, 1889.82f, 1222.51f},
    {2, 7787, 1883.5f, 1218.25f},
    {2, 7788, 1883.74f, 1212.35f},
    {2, 8877, 1877, 1207.27f},
    {2, 7787, 1890.08f, 1218.68f},
    {2, 7789, 1894.64f, 1206.29f},
    {2, 8876, 1877.4f, 1216.41f},
    {2, 7787, 1892.28f, 1225.49f},
    {2, 7788, 1893.07f, 1215.26f},
    {2, 8877, 1896.46f, 1205.62f},
    {2, 7789, 1874.45f, 1204.44f},
    {2, 7789, 1874.18f, 1221.24f},
    {2, 7787, 1879.02f, 1223.06f},
    {2, 8876, 1898.23f, 1217.97f},
    {2, 7787, 1882.07f, 1225.7f},
    {2, 8877, 1873.63f, 1204.65f},
    {2, 7787, 1886.97f, 1225.86f},
    {2, 7788, 1878.57f, 1214.16f},
    {2, 7787, 1894.72f, 1221.91f},
    {2, 7787, 1886.93f, 1221.4f},
    {2, 8876, 1883.76f, 1222.3f},
    {2, 7788, 1889.94f, 1212.21f},
    {2, 8877, 1899.63f, 1202.52f},
    {3, 7788, 1878.57f, 1214.16f},
    {3, 7789, 1874.45f, 1204.44f},
    {3, 8876, 1898.23f, 1217.97f}
};

Position const PyramidTop =
{ 1886.49475f, 1268.28894f, 41.60457f, 0.0f };

float Spawnsway[2][3] =
{
    {1884.86f, 1228.62f, 9},
    {1887.53f, 1263, 41}
};

class instance_zulfarrak : public InstanceMapScript
{
public:
    instance_zulfarrak() : InstanceMapScript("instance_zulfarrak", 209) { }

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_zulfarrak_InstanceMapScript(map);
    }

    struct instance_zulfarrak_InstanceMapScript : public InstanceScript
    {
        instance_zulfarrak_InstanceMapScript(Map* map) : InstanceScript(map)
        {
            SetHeaders(DataHeader);
            GahzRillaEncounter = NOT_STARTED;
            PyramidPhase = 0;
            minor_wave_Timer = 0;
            PyramidAddsSpawned = 0;
            PyramidAddsDead = 0;
            waypoint = 0;
            ShallowGravesGUIDs.clear();
        }

        uint32 GahzRillaEncounter;
        ObjectGuid ZumrahGUID;
        ObjectGuid BlyGUID;
        ObjectGuid WeegliGUID;
        ObjectGuid OroGUID;
        ObjectGuid RavenGUID;
        ObjectGuid MurtaGUID;
        ObjectGuid EndDoorGUID;
        ObjectGuid miniboss1GUID;
        ObjectGuid miniboss2GUID;
        GuidVector ShallowGravesGUIDs;
        uint8 PyramidPhase;
        uint32 minor_wave_Timer;
        uint8 PyramidAddsSpawned;
        uint8 PyramidAddsDead;
        uint32 waypoint;

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case ENTRY_ZUM_RAH:
                    ZumrahGUID = creature->GetGUID();
                    break;
                case ENTRY_BLY:
                    BlyGUID = creature->GetGUID();
                    creature->SetReactState(REACT_PASSIVE); // starts out passive (in a cage)
                    break;
                case ENTRY_RAVEN:
                    RavenGUID = creature->GetGUID();
                    creature->SetReactState(REACT_PASSIVE);// starts out passive (in a cage)
                    break;
                case ENTRY_ORO:
                    OroGUID = creature->GetGUID();
                    creature->SetReactState(REACT_PASSIVE);// starts out passive (in a cage)
                    break;
                case ENTRY_WEEGLI:
                    WeegliGUID = creature->GetGUID();
                    creature->SetReactState(REACT_PASSIVE);// starts out passive (in a cage)
                    break;
                case ENTRY_MURTA:
                    MurtaGUID = creature->GetGUID();
                    creature->SetReactState(REACT_PASSIVE);// starts out passive (in a cage)
                    break;
                case NPC_GAHZRILLA:
                    if (GahzRillaEncounter >= IN_PROGRESS)
                        creature->DisappearAndDie();
                    else
                        GahzRillaEncounter = IN_PROGRESS;
                    break;
            }
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            switch (go->GetEntry())
            {
                case GO_END_DOOR:
                    EndDoorGUID = go->GetGUID();
                    break;
                case GO_SHALLOW_GRAVE_1:
                case GO_SHALLOW_GRAVE_2:
                    ShallowGravesGUIDs.push_back(go->GetGUID());
                    break;
            }
        }

        uint32 GetData(uint32 type) const override
        {
            switch (type)
            {
                case EVENT_PYRAMID:
                    return PyramidPhase;
            }
            return 0;
        }

        ObjectGuid GetGuidData(uint32 data) const override
        {
            switch (data)
            {
                case ENTRY_ZUM_RAH:
                    return ZumrahGUID;
                case ENTRY_BLY:
                    return BlyGUID;
                case ENTRY_RAVEN:
                    return RavenGUID;
                case ENTRY_ORO:
                    return OroGUID;
                case ENTRY_WEEGLI:
                    return WeegliGUID;
                case ENTRY_MURTA:
                    return MurtaGUID;
                case GO_END_DOOR:
                    return EndDoorGUID;
            }
            return ObjectGuid::Empty;
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case EVENT_PYRAMID:
                    PyramidPhase=data;
                    break;
                case EVENT_ZUM_RAH_ZOMBIES:
                    for (GuidVector::const_iterator i = ShallowGravesGUIDs.begin(); i != ShallowGravesGUIDs.end(); ++i)
                    {
                        if (GameObject* go = instance->GetGameObject(*i))
                            if (go->GetUseCount() == 0)
                            {
                                if (Creature* zumrah = instance->GetCreature(ZumrahGUID))
                                    if (Unit* target = zumrah->GetVictim())
                                        if (Player* player = target->ToPlayer())
                                            sScriptMgr->OnGossipHello(player, go);
                                break;
                            }
                    }
                    break;
            };
        }

        virtual void Update(uint32 diff) override
        {
            switch (PyramidPhase)
            {
                case PYRAMID_NOT_STARTED:
                    break;
                case PYRAMID_ARRIVED_AT_STAIR:
                    SpawnPyramidWave(1);
                    minor_wave_Timer=0;
                    SetData(EVENT_PYRAMID, PYRAMID_WAVES);
                    break;
                case PYRAMID_WAVES:
                    if (minor_wave_Timer < diff)
                    {
                        if (CountDeadAdds() >= 85)
                        {
                            minor_wave_Timer = 3000;
                            SetData(EVENT_PYRAMID, PYRAMID_MOVING_DOWN);
                            if (Creature* bly = instance->GetCreature(GetGuidData(ENTRY_BLY)))
                                bly->AI()->Talk(2); // Let's Move Forward.
                        }
                        else
                        {
                            uint8 Adds = urand(1, 4);
                            SendAddsUpStairs(Adds);
                            minor_wave_Timer = Adds * 3500;
                        }
                    }
                    else minor_wave_Timer -= diff;
                    break;
                case PYRAMID_MOVING_DOWN:
                    CrewGoHomeIfNotIC();
                    if (minor_wave_Timer < diff)
                    {
                        if (CountDeadAdds() >= 100)
                        {
                            Position pos = { 1889.23f, 1207.72f, 8.87f, 1.32f };
                            if (Creature* miniboss_1 = instance->SummonCreature(7275, pos))
                                miniboss1GUID = miniboss_1->GetGUID();
                            pos = { 1879.77f, 1207.96f, 8.87f, 1.32f };
                            if (Creature* miniboss_2 = instance->SummonCreature(7796, pos))
                                miniboss2GUID = miniboss_2->GetGUID();
                            minor_wave_Timer = 5000;
                            SetData(EVENT_PYRAMID, PYRAMID_MINIBOSS);
                        }
                        else
                        {
                            uint8 Adds = urand(1, 4);
                            SendAddsUpStairs(Adds);
                            minor_wave_Timer = Adds * 3000;
                        }
                    }
                    else minor_wave_Timer -= diff;
                    break;
                case PYRAMID_MINIBOSS:
                    if (minor_wave_Timer < diff)
                    {
                        if (Creature* miniboss1 = instance->GetCreature(miniboss1GUID))
                            if (Creature* miniboss2 = instance->GetCreature(miniboss2GUID))
                                if (miniboss1->isDead() && miniboss2->isDead())
                                {
                                    SetData(EVENT_PYRAMID, PYRAMID_KILLED_ALL_TROLLS);
                                    CrewGoHomeIfNotIC();
                                }
                                else minor_wave_Timer = 5000;
                    }
                    else minor_wave_Timer -= diff;
                    break;
                case PYRAMID_KILLED_ALL_TROLLS:
                    break;
                case PYRAMID_FAILED:
                    break;
            };
        }

        void CrewGoHomeIfNotIC()
        {
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_BLY)))
            {
                if (npc->IsAlive() && !npc->IsInCombat())
                {
                    npc->SetHomePosition(1883.82f, 1200.83f, 8.87f, 1.32f);
                    npc->GetMotionMaster()->MoveTargetedHome(false);
                }
                else if (npc->IsAlive() && npc->IsInCombat()) return;
            }
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_MURTA)))
            {
                if (npc->IsAlive() && !npc->IsInCombat())
                {
                    npc->SetHomePosition(1891.83f, 1201.45f, 8.87f, 1.32f);
                    npc->GetMotionMaster()->MoveTargetedHome(false);
                }
                else if (npc->IsAlive() && npc->IsInCombat()) return;
            }
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_ORO)))
            {
                if (npc->IsAlive() && !npc->IsInCombat())
                {
                    npc->SetHomePosition(1894.50f, 1204.40f, 8.87f, 1.32f);
                    npc->GetMotionMaster()->MoveTargetedHome(false);
                }
                else if (npc->IsAlive() && npc->IsInCombat()) return;
            }
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_RAVEN)))
            {
                if (npc->IsAlive() && !npc->IsInCombat())
                {
                    npc->SetHomePosition(1874.11f, 1206.17f, 8.87f, 1.32f);
                    npc->GetMotionMaster()->MoveTargetedHome(false);
                }
                else if (npc->IsAlive() && npc->IsInCombat()) return;
            }
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_WEEGLI)))
            {
                if (npc->IsAlive() && !npc->IsInCombat())
                {
                    npc->SetHomePosition(1877.52f, 1199.63f, 8.87f, 1.32f);
                    npc->GetMotionMaster()->MoveTargetedHome(false);
                }
                else if (npc->IsAlive() && npc->IsInCombat()) return;
            }
        }

        GuidList addsAtBase, movedadds;

        void SpawnPyramidWave(uint32 wave)
        {
            for (int i = 0; i < pyramidSpawnTotal; i++)
            {
                if (pyramidSpawns[i][0] == (float)wave)
                {
                    Position pos = {pyramidSpawns[i][2], pyramidSpawns[i][3], 8.87f, 0};
                    if (Creature* ts = instance->SummonCreature(uint32(pyramidSpawns[i][1]), pos))
                    {
                        if (urand(0, 2) <= 1)
                            ts->GetMotionMaster()->MoveRandom(10.0f);   
                        else
                            ts->HandleEmoteCommand(EMOTE_STATE_DANCE);
                        addsAtBase.push_back(ts->GetGUID());
                        PyramidAddsSpawned++;
                    }
                }
            }
        }

        uint8 CountDeadAdds()
        {
            for (GuidList::iterator itr = addsAtBase.begin(); itr != addsAtBase.end(); ++itr)
            {
                if (Creature* add = instance->GetCreature(*itr))
                {
                    if (add->isDead())
                    {
                        PyramidAddsDead++;
                        if (PyramidAddsSpawned < (pyramidSpawnTotal * 2))
                        {
                            add->Respawn();
                            if (urand(0, 2) <= 1)
                                add->GetMotionMaster()->MoveRandom(10.0f);
                            else
                                add->HandleEmoteCommand(EMOTE_STATE_DANCE);
                            PyramidAddsSpawned++;
                        }
                    }
                }
            }
            for (GuidList::iterator itr = movedadds.begin(); itr != movedadds.end();)
            {
                bool isErased = false;
                if (Creature* add = instance->GetCreature(*itr))
                {
                    if (add->isDead())
                    {
                        isErased = true;
                        PyramidAddsDead++;
                        itr = movedadds.erase(itr);
                        if (PyramidAddsSpawned < (pyramidSpawnTotal * 2))
                        {
                            Position pos = { pyramidSpawns[urand(0, pyramidSpawnTotal - 1)][2], pyramidSpawns[urand(0, pyramidSpawnTotal - 1)][3], 8.87f, 0 };
                            if (Creature* ts = instance->SummonCreature(add->GetEntry(), pos))
                            {
                                if (urand(0, 2) <= 1)
                                    ts->GetMotionMaster()->MoveRandom(10.0f);
                                else
                                    ts->HandleEmoteCommand(EMOTE_STATE_DANCE);
                                PyramidAddsSpawned++;
                                addsAtBase.push_back(ts->GetGUID());
                            }
                        }
                    }
                }
                if (!isErased)
                    itr++;
            }
            return PyramidAddsDead;
        }

        void SendAddsUpStairs(uint32 count)
        {
            if (arePlayersAlive())
            {
                //pop an add from list, send him up the stairs...
                for (uint32 addCount = 0; (addCount < count) && !addsAtBase.empty(); addCount++)
                {
                    if (Creature* add = instance->GetCreature(*addsAtBase.begin()))
                    {
                        add->GetMotionMaster()->MovePoint(0, PyramidTop);
                        movedadds.push_back(add->GetGUID());
                        addsAtBase.erase(addsAtBase.begin());
                    }
                }
            }
            else HandleReset();
        }

        void HandleReset()
        {
            for (GuidList::iterator itr = movedadds.begin(); itr != movedadds.end(); ++itr)
                if (Creature* add = instance->GetCreature(*itr))
                    add->DespawnOrUnsummon();

            for (GuidList::iterator itr = addsAtBase.begin(); itr != addsAtBase.end(); ++itr)
                if (Creature* add = instance->GetCreature(*itr))
                    add->DespawnOrUnsummon();

            movedadds.clear();
            addsAtBase.clear();

            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_BLY)))
                npc->DespawnOrUnsummon();
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_MURTA)))
                npc->DespawnOrUnsummon();
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_ORO)))
                npc->DespawnOrUnsummon();
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_RAVEN)))
                npc->DespawnOrUnsummon();
            if (Creature* npc = instance->GetCreature(GetGuidData(ENTRY_WEEGLI)))
                npc->DespawnOrUnsummon();

            SetData(EVENT_PYRAMID, PYRAMID_FAILED);
        }

        bool arePlayersAlive()
        {
            bool alive = false;

            if (Creature* bly = instance->GetCreature(GetGuidData(ENTRY_BLY)))
            {
                std::list<Player*> players;
                GetPlayerListInGrid(players, bly, 100.0f);

                if (players.empty())
                    return false;

                for (Player* player : players)
                {
                    if (player->IsGameMaster() || player->HasAuraType(SPELL_AURA_FEIGN_DEATH) || player->HasAuraType(SPELL_AURA_MOD_STEALTH))
                        continue;

                    if (player->IsAlive())
                        alive = true;
                }
            }

            return alive;
        }
    };
};

void AddSC_instance_zulfarrak()
{
    new instance_zulfarrak();
}
