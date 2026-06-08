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
#include "serpent_shrine.h"

const Position OlumSP = { 451.0988f, -544.9838f, -7.463268f, 0.1745329f };

class instance_serpent_shrine : public InstanceMapScript
{
    public:
        instance_serpent_shrine() : InstanceMapScript("instance_serpent_shrine", 548) { }

    private:
        InstanceScript* GetInstanceScript(InstanceMap* map) const override
        {
            return new instance_script_impl(map);
        }

        class SummonFrenzyEvent : public BasicEvent
        {
            public:
                SummonFrenzyEvent(Player* owner) : BasicEvent(), m_owner(owner) { }

            private:
                enum
                {
                    NPC_COILFANG_FRENZY = 21508,
                };

                bool Execute(uint64 time, uint32 /*diff*/)
                {
                    if (m_owner->GetMapId() != 548)
                        return true;

                    float dist = frand(10.f, 20.f);
                    float angle = frand(0, float(M_PI) * 2);
                    float x, y, z = m_owner->GetPositionZ();
                    m_owner->GetNearPoint2D(x, y, dist, angle);

                    if (z > -21.f)
                        z = -21.f;

                    if (Creature* frenzy = m_owner->SummonCreature(NPC_COILFANG_FRENZY, x, y, z, 0.f, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 5000))
                    {
                        frenzy->CombatStart(m_owner);
                        frenzy->AddThreat(m_owner, 0.f);
                    }

                    m_owner->m_Events.AddEvent(this, time + urand(1000, 2000), true, DEFAULT_BASIC_EVENT_ID);
                    return false;
                }

            private:
                Player* m_owner;
        };

        struct instance_script_impl : public InstanceScript
        {
            instance_script_impl(Map* map) : InstanceScript(map)
            {
                SetHeaders(DataHeader);
                SetBossNumber(MAX_BOSS_DATA);
            }

            enum
            {
                SPELL_SCALDINGWATER     = 37284,

                NPC_COILFANG_PRIESTESS  = 21220,
                NPC_COILFANG_SHATTERER  = 21301,
                NPC_SEER_OLUM           = 22820,

                WATERSTATE_NONE         = 0,
                WATERSTATE_FRENZY       = 1,
                WATERSTATE_SCALDING     = 2,
            };

            std::map<ObjectGuid, bool> playersInWater;
            ObjectGuid lurkerBelowGUID;
            ObjectGuid ladyVashjGUID;
            ObjectGuid karathressGUID;
            ObjectGuid leotherasTheBlindGUID;
            ObjectGuid consoleGUID;
            ObjectGuid bridgeGUID[3];
            uint32 waterTimer;
            uint8 platformWardensCount;

            void Initialize() override
            {
                platformWardensCount = 0;
                waterTimer = 500;
            }

            void InitializeAfterLoad() override
            {
                if (GetBossState(BOSS_FATHOM_LORD_KARATHRESS) == DONE)
                    instance->SummonCreature(NPC_SEER_OLUM, OlumSP);
            }

            bool SetBossState(uint32 type, EncounterState state) override
            {
                if (!InstanceScript::SetBossState(type, state))
                    return false;

                if (type == BOSS_FATHOM_LORD_KARATHRESS && state == DONE)
                    instance->SummonCreature(NPC_SEER_OLUM, OlumSP);

                return true;
            }

            void ProcessEvent(WorldObject* /*object*/, uint32 eventId, WorldObject* /*invoker*/) override
            {
                if (eventId == 13891)
                    if (Creature* lurker = instance->GetCreature(lurkerBelowGUID))
                        if (lurker->IsAIEnabled())
                            lurker->m_Events.AddEvent(new DelayEventDoAction(lurker, ACTION_START_ENCOUNTER), lurker->m_Events.CalculateTime(1000));
            }

            void OnPlayerEnter(Player* player) override
            {
                playersInWater[player->GetGUID()] = false;
            }

            void Update(uint32 diff) override
            {
                if (waterTimer <= diff)
                {
                    auto const &players = instance->GetPlayers();

                    for (auto i = players.begin(); i != players.end(); ++i)
                    {
                        if (Player* player = i->GetSource())
                        {
                            if (player->IsInWorld())
                            {
                                if (player->IsAlive() && player->IsInWater() && instance->GetWaterLevel(player->GetPositionX(), player->GetPositionY()) < -19.f)
                                {
                                    if (!playersInWater[player->GetGUID()])
                                    {
                                        playersInWater[player->GetGUID()] = true;

                                        if (platformWardensCount)
                                            player->m_Events.AddEvent(new SummonFrenzyEvent(player), player->m_Events.CalculateTime(urand(1000, 2000)), true, DEFAULT_BASIC_EVENT_ID);
                                        else
                                            player->CastSpell(player, SPELL_SCALDINGWATER, true);
                                    }
                                }
                                else if (playersInWater[player->GetGUID()])
                                {
                                    playersInWater[player->GetGUID()] = false;
                                    player->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                                }
                            }
                        }
                    }

                    waterTimer = 500;
                }
                else
                    waterTimer -= diff;
            }

            void OnGameObjectCreate(GameObject* go) override
            {
                switch (go->GetEntry())
                {
                    case 184568:
                        consoleGUID = go->GetGUID();
                        go->setActive(true);
                        break;
                    case 184203:
                        bridgeGUID[0] = go->GetGUID();
                        go->setActive(true);
                        break;
                    case 184204:
                        bridgeGUID[1] = go->GetGUID();
                        go->setActive(true);
                        break;
                    case 184205:
                        bridgeGUID[2] = go->GetGUID();
                        go->setActive(true);
                        break;
                }
            }

            void OnCreatureCreate(Creature* creature) override
            {
                switch (creature->GetEntry())
                {
                    case 21212:
                        ladyVashjGUID = creature->GetGUID();
                        break;
                    case 21214:
                        karathressGUID = creature->GetGUID();
                        break;
                    case 21217:
                        lurkerBelowGUID = creature->GetGUID();
                        break;
                    case 21215:
                        leotherasTheBlindGUID = creature->GetGUID();
                        break;
                    case NPC_COILFANG_PRIESTESS:
                    case NPC_COILFANG_SHATTERER:
                        {
                            if (creature->IsAlive())
                                ++platformWardensCount;
                        }
                        break;
                }
            }

            void OnUnitDeath(Unit* unit) override
            {
                switch (unit->GetEntry())
                {
                    case NPC_COILFANG_PRIESTESS:
                    case NPC_COILFANG_SHATTERER:
                        {
                            if (platformWardensCount)
                                --platformWardensCount;
                        }
                        break;
                }
            }

            ObjectGuid GetGuidData(uint32 type) const override
            {
                switch (type)
                {
                    case BOSS_THE_LURKER_BELOW:
                        return lurkerBelowGUID;
                    case BOSS_LADY_VASHJ:
                        return ladyVashjGUID;
                    case BOSS_FATHOM_LORD_KARATHRESS:
                        return karathressGUID;
                    case BOSS_LEOTHERAS_THE_BLIND:
                        return leotherasTheBlindGUID;
                }

                return ObjectGuid::Empty;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == DATA_CONTROL_CONSOLE && data == DONE)
                    for (uint8 i = 0; i < 3; ++i)
                        HandleGameObject(bridgeGUID[i], true);
            }
        };
};

void AddSC_instance_serpentshrine_cavern()
{
    new instance_serpent_shrine();
}
