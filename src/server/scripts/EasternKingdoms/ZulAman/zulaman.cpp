/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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
#include "zulaman.h"

const Position GatePoint = {120.392f, 1639.02f, 42.2171f, 0.0f};

class npc_zulaman_voljin : public CreatureScript
{
    public:
        npc_zulaman_voljin() : CreatureScript("npc_zulaman_voljin") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(me->GetInstanceScript())
            { }

            enum
            {
                EVENT_MOVE_GONG         = 1,
                EVENT_FAIL_GONG_EVENT   = 2,
                EVENT_GONG_DONE         = 3,
                EVENT_MOVE_TO_GATE      = 4,
                EVENT_TALK_TO_GATE      = 5,
                EVENT_OPEN_GATE         = 6,
                EVENT_TALK_ATTACK       = 7,
                EVENT_GO_HOME           = 8,

                ACTION_START_EVENT      = 1,
                ACTION_AT_GONG          = 2,
                ACTION_GONG_EVENT       = 15897,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 53835);
                me->SetByteValue(UNIT_FIELD_BYTES_2, 0, SHEATH_STATE_UNARMED);
                me->SetFlag(UNIT_NPC_FLAGS, instance->GetData(DATE_GATE_EVENT) == NOT_STARTED ? UNIT_NPC_FLAG_QUESTGIVER | UNIT_NPC_FLAG_GOSSIP : UNIT_NPC_FLAG_QUESTGIVER);
            }

            void sGossipSelect(Player* player, uint32 /*sender*/, uint32 action)
            {
                if (action == ACTION_START_EVENT)
                {
                    Talk(1, player->GetGUID());

                    if (instance->GetData(DATE_GATE_EVENT) != DONE)
                    {
                        me->Dismount();
                        me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
                        me->GetMotionMaster()->MoveSplinePath(0, false, true);
                        events.ScheduleEvent(EVENT_MOVE_GONG, me->GetSplineDuration());
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_GONG_EVENT:
                        events.CancelEvent(EVENT_FAIL_GONG_EVENT);
                        events.ScheduleEvent(EVENT_GONG_DONE, 20000);
                        me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 5301);
                        me->SetByteValue(UNIT_FIELD_BYTES_2, 0, SHEATH_STATE_MELEE);
                        me->CastSpell(me, 45225, false);
                        instance->SetData(DATE_GATE_EVENT, IN_PROGRESS);
                        break;
                    case ACTION_AT_GONG:
                        me->SetFacingTo(4.747295f);
                        events.ScheduleEvent(EVENT_TALK_TO_GATE, 500);
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_GONG:
                            {
                                if (GameObject* gong = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GONG)))
                                {
                                    me->SetFacingTo(me->GetAngle(gong));
                                    gong->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                                }

                                Talk(2);
                                events.ScheduleEvent(EVENT_FAIL_GONG_EVENT, 30000);
                            }
                            break;
                        case EVENT_FAIL_GONG_EVENT:
                            {
                                if (GameObject* gong = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GONG)))
                                    gong->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                Talk(5);
                                EnterEvadeMode();
                            }
                            break;
                        case EVENT_GONG_DONE:
                            {
                                if (GameObject* gong = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_GONG)))
                                    gong->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                me->RemoveAllAuras();
                                events.ScheduleEvent(EVENT_MOVE_TO_GATE, 3000);
                            }
                            break;
                        case EVENT_MOVE_TO_GATE:
                            me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                            me->GetMotionMaster()->MoveSplinePoint(GatePoint);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_GONG), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                            break;
                        case EVENT_TALK_TO_GATE:
                            Talk(3);
                            events.ScheduleEvent(EVENT_OPEN_GATE, 20000);
                            break;
                        case EVENT_OPEN_GATE:
                            instance->SetData(DATE_GATE_EVENT, DONE);
                            events.ScheduleEvent(EVENT_TALK_ATTACK, 5000);
                            break;
                        case EVENT_TALK_ATTACK:
                            Talk(4);
                            events.ScheduleEvent(EVENT_GO_HOME, 5000);
                            break;
                        case EVENT_GO_HOME:
                            EnterEvadeMode();
                            break;
                    }
                }
            }
        };
};

class go_strange_gong : public GameObjectScript
{
    public:
        go_strange_gong() : GameObjectScript("go_strange_gong") { }

    private:
        bool OnGossipHello(Player* player, GameObject* /*go*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (instance->GetData(DATE_GATE_EVENT) == NOT_STARTED)
                    return false;

            if (!player->HasAura(45222))
                player->CastSpell(player, 45222, true);

            return true;
        }
};

class npc_amanishi_savage : public CreatureScript
{
    public:
        npc_amanishi_savage() : CreatureScript("npc_amanishi_savage") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ENTER_COMBAT      = 1,
                EVENT_HAMSTRING         = 2,
                EVENT_REND              = 3,
                EVENT_SUNDER_ARMOR      = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_HAMSTRING, urand(3000, 5000));
                events.ScheduleEvent(EVENT_REND, urand(1000, 3000));
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(3000, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HAMSTRING:
                            me->CastSpell(me->GetVictim(), 9080, false);
                            events.ScheduleEvent(EVENT_HAMSTRING, urand(5000, 15000));
                            break;
                        case EVENT_REND:
                            me->CastSpell(me->GetVictim(), 12054, false);
                            events.ScheduleEvent(EVENT_REND, urand(7500, 15000));
                            break;
                        case EVENT_SUNDER_ARMOR:
                            me->CastSpell(me->GetVictim(), 11971, false);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 15000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};
class npc_amanishi_guardian : public CreatureScript
{
    public:
        npc_amanishi_guardian() : CreatureScript("npc_amanishi_guardian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_REND                  = 1,

                ACTION_MOVING_DONE          = 1,
                ACTION_TALK_ALARM           = 2,
                ACTION_START_COMBAT         = 3,
            };

            EventMap events;
            bool enrage;

            void Reset()
            {
                events.Reset();
                enrage = false;
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!enrage && me->GetHealthPct() <= 30.0f)
                {
                    enrage = true;
                    Talk(1);
                    me->CastSpell(me, 8599, false);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVING_DONE), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case ACTION_START_ENCOUNTER_EXTRA:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TALK_ALARM), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
                        break;
                    case ACTION_TALK_ALARM:
                        Talk(0);
                        break;
                    case ACTION_MOVING_DONE:
                        me->SetHomePosition(*me);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_COMBAT), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_START_COMBAT:
                        me->SetInCombatWithZone();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_REND, urand(1000, 3000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_REND)
                {
                    me->CastSpell(me->GetVictim(), 97489, false);
                    events.ScheduleEvent(EVENT_REND, urand(4000, 8000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

const float EagleWP[12][3] =
{
    { 334.913f, 1395.14f, 74.5551f },
    { 314.112f, 1388.93f, 57.5563f },
    { 301.364f, 1385.05f, 57.6606f },
    { 284.799f, 1380.24f, 49.3221f },
    { 260.053f, 1376.07f, 49.3221f },
    { 240.808f, 1375.60f, 47.5710f },
    { 232.378f, 1379.63f, 46.0387f },
    { 227.188f, 1388.32f, 42.3790f },
    { 227.825f, 1415.34f, 33.5435f },
    { 228.621f, 1430.48f, 28.0269f },
    { 228.575f, 1444.44f, 25.9963f },
    { 230.748f, 1476.39f, 25.9177f },
};

const float WarriorWP[27][3] =
{
    { 194.172f, 1438.03f, 15.1036f },
    { 195.835f, 1448.66f, 16.3625f },
    { 198.943f, 1456.07f, 19.0182f },
    { 203.208f, 1462.32f, 22.4262f },
    { 208.696f, 1466.66f, 25.9168f },
    { 216.688f, 1468.45f, 25.9168f },
    { 222.566f, 1463.69f, 25.9168f },
    { 227.593f, 1457.75f, 25.9168f },
    { 229.151f, 1444.56f, 25.9492f },
    { 228.841f, 1430.80f, 27.9391f },
    { 228.507f, 1418.04f, 32.5399f },
    { 227.631f, 1404.67f, 36.9334f },
    { 227.691f, 1390.11f, 41.6752f },
    { 229.977f, 1384.73f, 43.9970f },
    { 233.510f, 1380.08f, 46.0664f },
    { 237.784f, 1378.15f, 47.1873f },
    { 242.038f, 1376.17f, 47.7213f },
    { 247.777f, 1375.06f, 49.3218f },
    { 255.967f, 1375.10f, 49.3218f },
    { 261.801f, 1375.46f, 49.3218f },
    { 269.164f, 1377.17f, 49.3218f },
    { 276.571f, 1378.85f, 49.3218f },
    { 282.728f, 1380.61f, 49.3218f },
    { 298.906f, 1385.63f, 57.8192f },
    { 307.350f, 1387.90f, 57.1365f },
    { 311.567f, 1388.73f, 57.1385f },
    { 305.388f, 1386.30f, 57.1385f },
};

const float AkilzonSP[3] = { 376.353f, 1407.34f, 75.5312f };

class npc_eagle_trash_aggro_trigger : public CreatureScript
{
    public:
        npc_eagle_trash_aggro_trigger() : CreatureScript("npc_eagle_trash_aggro_trigger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!instance->GetData(DATA_SCOUT_EVENT_CAN_SUMMON) && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDistSq(who) <= 400)
                    instance->SetData(DATA_SCOUT_EVENT_CAN_SUMMON, 1);
            }
        };
};

class npc_amanishi_tempest : public CreatureScript
{
    public:
        npc_amanishi_tempest() : CreatureScript("npc_amanishi_tempest") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_SUMMON_WARRIORS  = 1,
                ACTION_SUMMON_EAGLES    = 2,

                EVENT_CHAIN_LIGHTNING   = 3,
                EVENT_THUNDERCLAP       = 4,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_WARRIORS), me->m_Events.CalculateTime(urand(20000, 30000)), true, DEFAULT_BASIC_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_EAGLES), me->m_Events.CalculateTime(urand(10000, 20000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SUMMON_EAGLES:
                        {
                            if (instance->GetData(DATA_SCOUT_EVENT_CAN_SUMMON))
                            {
                                for (int i = 0; i < 5; ++i)
                                    me->CastSpell((Unit*)NULL, 43487, false);

                                instance->SetData(DATA_SCOUT_EVENT_CAN_SUMMON, 0);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_EAGLES), me->m_Events.CalculateTime(urand(30000, 60000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_WARRIORS:
                        {
                            if (instance->GetData(DATA_SCOUT_EVENT_CAN_SUMMON))
                            {
                                me->CastSpell((Unit*)NULL, 43486, false);
                                instance->SetData(DATA_SCOUT_EVENT_CAN_SUMMON, 0);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_WARRIORS), me->m_Events.CalculateTime(urand(30000, 60000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 24159:
                        {
                            Movement::MoveSplineInit init(summoned);
                            G3D::Vector3 vertice(0.0f, 0.0f, 0.0f);
                            init.Path().push_back(vertice);
                            float x, y, z, angle, dist;
                            angle = frand(-M_PI, M_PI);
                            dist = frand(2.5f, 5.0f);

                            for (int i = 0; i < 12; ++i)
                            {
                                x = EagleWP[i][0] + std::cos(angle) * dist;
                                y = EagleWP[i][1] + std::sin(angle) * dist;
                                z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, MAX_HEIGHT);
                                G3D::Vector3 vertice(x, y, z);
                                init.Path().push_back(vertice);
                            }

                            summoned->SetHomePosition(x, y, z, frand(-M_PI, M_PI));
                            init.SetSmooth();
                            init.SetUncompressed();
                            init.SetVelocity(10.0f);
                            init.Launch();
                        }
                        break;
                    case 24225:
                        {
                            Movement::MoveSplineInit init(summoned);
                            G3D::Vector3 vertice(0.0f, 0.0f, 0.0f);
                            init.Path().push_back(vertice);
                            float x, y, angle, dist;
                            angle = frand(-M_PI, M_PI);
                            dist = frand(1.5f, 2.5f);

                            for (int i = 0; i < 27; ++i)
                            {
                                x = WarriorWP[i][0] + std::cos(angle) * dist;
                                y = WarriorWP[i][1] + std::sin(angle) * dist;
                                G3D::Vector3 vertice(x, y, WarriorWP[i][2]);
                                init.Path().push_back(vertice);
                            }

                            summoned->SetHomePosition(x, y, WarriorWP[26][2], 3.46f);
                            init.SetSmooth();
                            init.SetUncompressed();
                            init.SetVelocity(10.0f);
                            init.Launch();
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(4000, 8000));
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(4000, 8000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CHAIN_LIGHTNING:
                            me->CastSpell(me->GetVictim(), 97496, false);
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(4000, 8000));
                            break;
                        case EVENT_THUNDERCLAP:
                            me->CastSpell((Unit*)NULL, 44033, false);
                            events.ScheduleEvent(EVENT_THUNDERCLAP, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amani_eagle : public CreatureScript
{
    public:
        npc_amani_eagle() : CreatureScript("npc_amani_eagle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_TALON = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->SetHomePosition(*me);
                events.ScheduleEvent(EVENT_TALON, urand(3000, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TALON)
                {
                    me->CastSpell(me->GetVictim(), 43517, false);
                    events.ScheduleEvent(EVENT_TALON, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_warrior : public CreatureScript
{
    public:
        npc_amanishi_warrior() : CreatureScript("npc_amanishi_warrior") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_KICK = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* who)
            {
                me->SetHomePosition(*me);
                me->CastSpell(who, 43519, false);
                events.ScheduleEvent(EVENT_KICK, urand(3000, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_KICK)
                {
                    if (me->GetVictim()->HasUnitState(UNIT_STATE_CASTING))
                    {
                        me->CastSpell(me->GetVictim(), 43518, false);
                        events.ScheduleEvent(EVENT_KICK, urand(3000, 7000));
                    }
                    else
                        events.ScheduleEvent(EVENT_KICK, 500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_lookout : public CreatureScript
{
    public:
        npc_amanishi_lookout() : CreatureScript("npc_amanishi_lookout") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void MoveInLineOfSight(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER && me->IsWithinLOSInMap(who) && me->GetExactDistSq(who) <= 900.f)
                {
                    Talk(0);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->GetMotionMaster()->MoveSplinePath(0, false, false, 7.5f);
                    me->DespawnOrUnsummon(me->GetSplineDuration());

                    if (InstanceScript* instance = me->GetInstanceScript())
                        instance->SetData(DATA_LOOKOUT_EVENT, IN_PROGRESS);
                }
            }
        };
};

class npc_amanishi_scout : public CreatureScript
{
    public:
        npc_amanishi_scout() : CreatureScript("npc_amanishi_scout") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , lookoutId(0)
                , lookout(false)
            { }

            enum
            {
                ACTION_ON_POSITION              = 1,
                ACTION_SUMMON_AMANISHI_SENTRIES = 2,
            };

            InstanceScript* instance;
            uint8 lookoutId;
            bool lookout;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();
            }

            void Reset()
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_LOOKOUT_ID)
                {
                    lookout = true;
                    lookoutId = data;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ON_POSITION:
                        {
                            if (Creature* trigger = me->FindNearestCreature(22515, 10.0f))
                                me->SetFacingTo(me->GetAngle(trigger));

                            me->SetHomePosition(*me);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_AMANISHI_SENTRIES), me->m_Events.CalculateTime(250), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_AMANISHI_SENTRIES:
                        me->CastSpell(me, 42177, false);
                        instance->SetData(DATA_SCOUT_EVENT, lookoutId);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_AMANISHI_SENTRIES), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (lookout && lookoutId < 4 && who->GetTypeId() == TYPEID_PLAYER && me->GetExactDist2dSq(who) < 900.f)
                {
                    static const float ScoutPath[4][3] =
                    {
                        { -196.279f, 1357.96f, 0.3284f },
                        { -186.751f, 1294.32f, 2.0204f },
                        { -172.047f, 1213.33f, 0.0548f },
                        { -128.774f, 1168.25f, 0.6085f },
                    };

                    Talk(0);
                    lookout = false;
                    me->SetReactState(REACT_PASSIVE);
                    me->CombatStart(who);
                    me->AddThreat(who, 0.0f);
                    me->GetMotionMaster()->MoveSplinePoint(ScoutPath[lookoutId][0], ScoutPath[lookoutId][1], ScoutPath[lookoutId][2],0.f, false);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_sentrie : public CreatureScript
{
    public:
        npc_amanishi_sentrie() : CreatureScript("npc_amanishi_sentrie") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_STRIKE = 1,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode()
            {
                me->DespawnOrUnsummon(10000);

                ScriptedAI::EnterEvadeMode();
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_STRIKE, 3000, 7000);
                events.ScheduleEvent(EVENT_CHARGE, 500);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_STRIKE:
                            me->CastSpell(me->GetVictim(), 43298, false);
                            events.ScheduleEvent(EVENT_STRIKE, 2500, 5000);
                            break;
                        case EVENT_CHARGE:
                            me->CastSpell(me->GetVictim(), 32323, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_summon_amanishi_sentries : public SpellScriptLoader
{
    public:
        spell_summon_amanishi_sentries() : SpellScriptLoader("spell_summon_amanishi_sentries") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    caster->CastSpell((Unit*)NULL, 42182, true);
                    caster->CastSpell((Unit*)NULL, 42183, true);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CastSpell, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_call_of_the_beast : public SpellScriptLoader
{
    public:
        spell_call_of_the_beast() : SpellScriptLoader("spell_call_of_the_beast") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void EffectApply(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                {
                    std::list<Creature*> crocLis_1;
                    std::list<Creature*> crocLis_2;
                    target->GetCreatureListWithEntryInGrid(crocLis_1, 24138, 30.0f);
                    target->GetCreatureListWithEntryInGrid(crocLis_2, 24047, 30.0f);

                    for (auto croc : crocLis_1)
                    {
                        if (croc->IsAIEnabled())
                            croc->AI()->AttackStart(target);

                        croc->getThreatManager().resetAllAggro();
                        croc->AddThreat(target, std::numeric_limits<float>::max());
                    }

                    for (auto croc : crocLis_2)
                    {
                        if (croc->IsAIEnabled())
                            croc->AI()->AttackStart(target);

                        croc->getThreatManager().resetAllAggro();
                        croc->AddThreat(target, std::numeric_limits<float>::max());
                    }
                }
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::EffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_zulaman_charge_targeting : public SpellScriptLoader
{
    public:
        spell_zulaman_charge_targeting() : SpellScriptLoader("spell_zulaman_charge_targeting") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_forest_frog : public CreatureScript
{
    public:
        npc_forest_frog() : CreatureScript("npc_forest_frog") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void SpellHit(Unit* caster, const SpellInfo* spell)
            {
                if (spell->Id == 43732)
                {
                    if (!urand(0, 99))
                    {
                        me->CastSpell(caster, 43923, true);
                        Talk(1, caster->GetGUID());
                        me->ForcedDespawn(500);
                    }
                    else
                    {
                        static const uint32 spawnEntry[10]=
                        {
                            24397,
                            24403,
                            24404,
                            24405,
                            24406,
                            24407,
                            24445,
                            24448,
                            24453,
                            24455,
                        };

                        Talk(0);
                        me->UpdateEntry(spawnEntry[urand(0, 9)]);
                        me->ForcedDespawn(30000);
                    }
                }
            }
        };
};

enum
{
    EVENT_OPEN_CAGE             = 1,
    EVENT_SACRIFICE_KILL        = 2,
    EVENT_SACRIFICE_FIRE        = 3,
    EVENT_FREE_GIFT             = 4,
    EVENT_SAY_HERE_GIFT         = 5,
    EVENT_START_PICKLOCKING     = 6,
    EVENT_PICKLOCKING_1         = 7,
    EVENT_PICKLOCKING_2         = 8,
    EVENT_PICKLOCKING_3         = 9,
    EVENT_MOVE_TO_VASE_1        = 10,
    EVENT_MOVE_TO_VASE_2        = 11,
    EVENT_MOVE_TO_VASE_3        = 12,
    EVENT_MOVE_TO_VASE_4        = 13,
    EVENT_BROKE_VASE_1          = 14,
    EVENT_BROKE_VASE_2          = 15,
    EVENT_BROKE_VASE_3          = 16,

    ACTION_FREE                 = 1,
    ACTION_SACRIFICE            = 2,
};

class npc_bakkalzu : public CreatureScript
{
    public:
        npc_bakkalzu() : CreatureScript("npc_bakkalzu") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == ACTION_FREE)
                if (creature->IsAIEnabled())
                    creature->AI()->DoAction(ACTION_FREE);

            player->PlayerTalkClass->ClearMenus();
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool released;

            void Reset()
            {
                events.Reset();
                released = false;
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FREE:
                        {
                            if (!released)
                            {
                                Talk(1);
                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                events.ScheduleEvent(EVENT_OPEN_CAGE, 2000);
                            }
                        }
                        break;
                    case ACTION_SACRIFICE:
                        {
                            if (!released)
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187378, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                me->GetMotionMaster()->MoveSplinePath(1);
                                events.ScheduleEvent(EVENT_SACRIFICE_KILL, me->GetSplineDuration());
                            }
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SACRIFICE_KILL:
                            me->CastSpell(me, 43541, false);
                            events.ScheduleEvent(EVENT_SACRIFICE_FIRE, 500);
                            break;
                        case EVENT_SACRIFICE_FIRE:
                            me->CastSpell(me, 42726, false);
                            me->Kill(me);
                            me->ForcedDespawn(15000);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SummonCreature(52942, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                            break;
                        case EVENT_OPEN_CAGE:
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187378, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                me->GetMotionMaster()->MoveSplinePath(0, false, true);
                                events.ScheduleEvent(EVENT_FREE_GIFT, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_FREE_GIFT:
                            {
                                Talk(2);
                                me->ForcedDespawn(15000);

                                if (GameObject* go = me->FindNearestGameObject(186622, 10.f))
                                    go->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                                if (GameObject* go = me->FindNearestGameObject(187021, 10.f))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                    if (InstanceScript* instance = me->GetInstanceScript())
                                    {
                                        uint8 giftCount = instance->GetData(DATA_RELEASED_GIFT_COUNT);

                                        switch (giftCount)
                                        {
                                            case 1:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_1);
                                                break;
                                            case 2:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_2);
                                                break;
                                            case 3:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_3);
                                                break;
                                        }

                                        ++giftCount;
                                        instance->SetData(DATA_RELEASED_GIFT_COUNT, giftCount);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_hazlek : public CreatureScript
{
    public:
        npc_hazlek() : CreatureScript("npc_hazlek") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == ACTION_FREE)
                if (creature->IsAIEnabled())
                    creature->AI()->DoAction(ACTION_FREE);

            player->PlayerTalkClass->ClearMenus();
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool released;

            void Reset()
            {
                events.Reset();
                released = false;
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FREE:
                        {
                            if (!released)
                            {
                                Talk(1);
                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                events.ScheduleEvent(EVENT_OPEN_CAGE, 2000);
                            }
                        }
                        break;
                    case ACTION_SACRIFICE:
                        {
                            if (!released)
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187377, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                me->GetMotionMaster()->MoveSplinePath(1);
                                events.ScheduleEvent(EVENT_SACRIFICE_KILL, me->GetSplineDuration());
                            }
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SACRIFICE_KILL:
                            me->CastSpell(me, 43541, false);
                            events.ScheduleEvent(EVENT_SACRIFICE_FIRE, 500);
                            break;
                        case EVENT_SACRIFICE_FIRE:
                            me->CastSpell(me, 42726, false);
                            me->Kill(me);
                            me->ForcedDespawn(15000);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SummonCreature(52940, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                            break;
                        case EVENT_OPEN_CAGE:
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187377, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                me->GetMotionMaster()->MoveSplinePath(0, false, true);
                                events.ScheduleEvent(EVENT_SAY_HERE_GIFT, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_SAY_HERE_GIFT:
                            Talk(2);
                            events.ScheduleEvent(EVENT_START_PICKLOCKING, 3000);
                            break;
                        case EVENT_START_PICKLOCKING:
                            Talk(3);
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_PICKLOCKING_1, 3000);
                            break;
                        case EVENT_PICKLOCKING_1:
                            Talk(4);
                            events.ScheduleEvent(EVENT_PICKLOCKING_2, 3000);
                            break;
                        case EVENT_PICKLOCKING_2:
                            Talk(5);
                            events.ScheduleEvent(EVENT_PICKLOCKING_3, 3000);
                            break;
                        case EVENT_PICKLOCKING_3:
                            Talk(6);
                            events.ScheduleEvent(EVENT_FREE_GIFT, 3000);
                            break;
                        case EVENT_FREE_GIFT:
                            {
                                Talk(7);
                                me->SetStandState(UNIT_STAND_STATE_STAND);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                me->ForcedDespawn(15000);

                                if (GameObject* go = me->FindNearestGameObject(186648, 10.f))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                    if (InstanceScript* instance = me->GetInstanceScript())
                                    {
                                        uint8 giftCount = instance->GetData(DATA_RELEASED_GIFT_COUNT);

                                        switch (giftCount)
                                        {
                                            case 1:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_1);
                                                break;
                                            case 2:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_2);
                                                break;
                                            case 3:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_3);
                                                break;
                                        }

                                        ++giftCount;
                                        instance->SetData(DATA_RELEASED_GIFT_COUNT, giftCount);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_norkani : public CreatureScript
{
    public:
        npc_norkani() : CreatureScript("npc_norkani") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == ACTION_FREE)
                if (creature->IsAIEnabled())
                    creature->AI()->DoAction(ACTION_FREE);

            player->PlayerTalkClass->ClearMenus();
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool released;

            void Reset()
            {
                events.Reset();
                released = false;
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FREE:
                        {
                            if (!released)
                            {
                                Talk(1);
                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                events.ScheduleEvent(EVENT_OPEN_CAGE, 2000);
                            }
                        }
                        break;
                    case ACTION_SACRIFICE:
                        {
                            if (!released)
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187379, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                me->GetMotionMaster()->MoveSplinePath(0);
                                events.ScheduleEvent(EVENT_SACRIFICE_KILL, me->GetSplineDuration());
                            }
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SACRIFICE_KILL:
                            me->CastSpell(me, 43541, false);
                            events.ScheduleEvent(EVENT_SACRIFICE_FIRE, 500);
                            break;
                        case EVENT_SACRIFICE_FIRE:
                            me->CastSpell(me, 42726, false);
                            me->Kill(me);
                            me->ForcedDespawn(15000);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SummonCreature(52944, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                            break;
                        case EVENT_OPEN_CAGE:
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187379, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                me->GetMotionMaster()->MoveSplinePath(0, false, true);
                                events.ScheduleEvent(EVENT_SAY_HERE_GIFT, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_SAY_HERE_GIFT:
                            Talk(2);
                            events.ScheduleEvent(EVENT_START_PICKLOCKING, 3000);
                            break;
                        case EVENT_START_PICKLOCKING:
                            me->SetStandState(UNIT_STAND_STATE_KNEEL);
                            me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                            events.ScheduleEvent(EVENT_FREE_GIFT, 5000);
                            break;
                        case EVENT_FREE_GIFT:
                            {
                                Talk(3);
                                me->SetStandState(UNIT_STAND_STATE_STAND);
                                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                me->ForcedDespawn(15000);

                                if (GameObject* go = me->FindNearestGameObject(186658, 10.f))
                                    go->Delete();

                                if (GameObject* go = me->FindNearestGameObject(186667, 10.f))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                    if (InstanceScript* instance = me->GetInstanceScript())
                                    {
                                        uint8 giftCount = instance->GetData(DATA_RELEASED_GIFT_COUNT);

                                        switch (giftCount)
                                        {
                                            case 1:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_1);
                                                break;
                                            case 2:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_2);
                                                break;
                                            case 3:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_3);
                                                break;
                                        }

                                        ++giftCount;
                                        instance->SetData(DATA_RELEASED_GIFT_COUNT, giftCount);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_kasha : public CreatureScript
{
    public:
        npc_kasha() : CreatureScript("npc_kasha") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            if (action == ACTION_FREE)
                if (creature->IsAIEnabled())
                    creature->AI()->DoAction(ACTION_FREE);

            player->PlayerTalkClass->ClearMenus();
            return true;
        }

        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            bool released;

            void Reset()
            {
                events.Reset();
                released = false;
                me->SetUInt32Value(UNIT_NPC_FLAGS, 0);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FREE:
                        {
                            if (!released)
                            {
                                Talk(1);
                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                events.ScheduleEvent(EVENT_OPEN_CAGE, 2000);
                            }
                        }
                        break;
                    case ACTION_SACRIFICE:
                        {
                            if (!released)
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187380, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                released = true;
                                me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                me->GetMotionMaster()->MoveSplinePath(1);
                                events.ScheduleEvent(EVENT_SACRIFICE_KILL, me->GetSplineDuration());
                            }
                        }
                        break;
                }
            }

            void BrokeVase()
            {
                Talk(2);

                if (GameObject* go = me->FindNearestGameObject(186671, 10.f))
                    go->Delete();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SACRIFICE_KILL:
                            me->CastSpell(me, 43541, false);
                            events.ScheduleEvent(EVENT_SACRIFICE_FIRE, 500);
                            break;
                        case EVENT_SACRIFICE_FIRE:
                            me->CastSpell(me, 42726, false);
                            me->Kill(me);
                            me->ForcedDespawn(15000);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->SummonCreature(52946, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                            break;
                        case EVENT_OPEN_CAGE:
                            {
                                if (GameObject* cage = me->FindNearestGameObject(187380, 10.f))
                                    cage->SetGoState(GO_STATE_ACTIVE);

                                me->GetMotionMaster()->MoveSplinePath(0, false, true);
                                events.ScheduleEvent(EVENT_MOVE_TO_VASE_1, 3000);
                            }
                            break;
                        case EVENT_MOVE_TO_VASE_1:
                            me->GetMotionMaster()->MoveSplinePath(1, false);
                            events.ScheduleEvent(EVENT_BROKE_VASE_1, me->GetSplineDuration());
                            break;
                        case EVENT_BROKE_VASE_1:
                            BrokeVase();
                            events.ScheduleEvent(EVENT_MOVE_TO_VASE_2, 3000);
                            break;
                        case EVENT_MOVE_TO_VASE_2:
                            me->GetMotionMaster()->MoveSplinePath(2, false);
                            events.ScheduleEvent(EVENT_BROKE_VASE_2, me->GetSplineDuration());
                            break;
                        case EVENT_BROKE_VASE_2:
                            BrokeVase();
                            events.ScheduleEvent(EVENT_MOVE_TO_VASE_3, 3000);
                            break;
                        case EVENT_MOVE_TO_VASE_3:
                            me->GetMotionMaster()->MoveSplinePath(3, false);
                            events.ScheduleEvent(EVENT_BROKE_VASE_3, me->GetSplineDuration());
                            break;
                        case EVENT_BROKE_VASE_3:
                            BrokeVase();
                            events.ScheduleEvent(EVENT_MOVE_TO_VASE_4, 3000);
                            break;
                        case EVENT_MOVE_TO_VASE_4:
                            me->GetMotionMaster()->MoveSplinePath(4, false);
                            events.ScheduleEvent(EVENT_FREE_GIFT, me->GetSplineDuration());
                            break;
                        case EVENT_FREE_GIFT:
                            {
                                Talk(3);
                                me->ForcedDespawn(15000);

                                if (GameObject* go = me->FindNearestGameObject(186671, 10.f))
                                    go->Delete();

                                if (GameObject* go = me->FindNearestGameObject(186672, 10.f))
                                {
                                    go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                    if (InstanceScript* instance = me->GetInstanceScript())
                                    {
                                        uint8 giftCount = instance->GetData(DATA_RELEASED_GIFT_COUNT);

                                        switch (giftCount)
                                        {
                                            case 1:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_1);
                                                break;
                                            case 2:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_2);
                                                break;
                                            case 3:
                                                go->AddLootMode(LOOT_MODE_HARD_MODE_3);
                                                break;
                                        }

                                        ++giftCount;
                                        instance->SetData(DATA_RELEASED_GIFT_COUNT, giftCount);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class npc_zandalari_juggernaut : public CreatureScript
{
    public:
        npc_zandalari_juggernaut() : CreatureScript("npc_zandalari_juggernaut") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ANCESTRAL_CALL = 1,
            };

            EventMap events;
            bool Glory;

            void Reset()
            {
                events.Reset();
                Glory = false;

                switch (me->GetMap()->GetEntry()->MapID)
                {
                    case 859:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_1);
                        break;
                    case 568:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_2);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!Glory && me->GetHealthPct() <= 50.0f)
                {
                    Glory = true;
                    me->CastSpell(me, 97977, false);
                    me->CastSpell(me, 97970, false);
                    events.ScheduleEvent(EVENT_ANCESTRAL_CALL, 2500);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->CastSpell(me, 97987, false);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ANCESTRAL_CALL)
                {
                    me->CastSpell((Unit*)NULL, 98000, false);
                    events.ScheduleEvent(EVENT_ANCESTRAL_CALL, 5000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_zandalari_hierophant : public CreatureScript
{
    public:
        npc_zandalari_hierophant() : CreatureScript("npc_zandalari_hierophant") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SANCTIFY          = 1,
                EVENT_ANCIENT_POWER     = 2,
                EVENT_ANCIENT_GUARDIAN  = 3,
            };

            EventMap events;
            bool Glory;

            void Reset()
            {
                events.Reset();
                Glory = false;

                switch (me->GetMap()->GetEntry()->MapID)
                {
                    case 859:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_1);
                        break;
                    case 568:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_2);
                        break;
                }
            }

            Creature* SelectRandomFriendlyMissingBuff(uint32 spell)
            {
                std::list<Creature*> friends = DoFindFriendlyMissingBuff(40.0f, spell);
                return (friends.empty() ? NULL : Trinity::Containers::SelectRandomContainerElement(friends));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!Glory && me->GetHealthPct() <= 50.0f)
                {
                    Glory = true;
                    me->CastSpell(me, 97977, false);
                    me->CastSpell(me, 97969, false);
                    events.ScheduleEvent(EVENT_ANCIENT_GUARDIAN, 2500);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SANCTIFY, urand(5000, 10000));
                events.ScheduleEvent(EVENT_ANCIENT_POWER, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SANCTIFY:
                            {
                                if (Creature* target = SelectRandomFriendlyMissingBuff(97974))
                                    me->CastSpell(target, 97973, false);

                                events.ScheduleEvent(EVENT_SANCTIFY, urand(10000, 20000));
                            }
                            break;
                        case EVENT_ANCIENT_GUARDIAN:
                            {
                                if (Creature* target = SelectRandomFriendlyMissingBuff(97978))
                                    me->CastSpell(target, 97978, false);

                                events.ScheduleEvent(EVENT_ANCIENT_GUARDIAN, urand(5000, 10000));
                            }
                            break;
                        case EVENT_ANCIENT_POWER:
                            events.ScheduleEvent(EVENT_ANCIENT_POWER, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_zandalari_archon : public CreatureScript
{
    public:
        npc_zandalari_archon() : CreatureScript("npc_zandalari_archon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SIGIL_OF_FLAME    = 1,
                EVENT_SIGIL_OF_FROST    = 2,
                EVENT_SIGIL_OF_DEATH    = 3,
                EVENT_SIGIL_SHATTER     = 4,
            };

            EventMap events;
            bool Glory;

            void Reset()
            {
                events.Reset();
                Glory = false;

                switch (me->GetMap()->GetEntry()->MapID)
                {
                    case 859:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_1);
                        break;
                    case 568:
                        me->AddLootMode(LOOT_MODE_HARD_MODE_2);
                        break;
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!Glory && me->GetHealthPct() <= 50.0f)
                {
                    Glory = true;
                    me->CastSpell(me, 97977, false);
                    me->CastSpell(me, 97972, false);
                    events.ScheduleEvent(EVENT_SIGIL_OF_DEATH, 2500);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SIGIL_OF_FLAME, urand(3000, 7000));
                events.ScheduleEvent(EVENT_SIGIL_OF_FROST, urand(3000, 7000));
                events.ScheduleEvent(EVENT_SIGIL_SHATTER, urand(10000, 40000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SIGIL_OF_FLAME:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true, -98014))
                                    me->CastSpell(target, 98014, false);

                                events.ScheduleEvent(EVENT_SIGIL_OF_FLAME, urand(3000, 7000));
                            }
                            break;
                        case EVENT_SIGIL_OF_FROST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true, -98016))
                                    me->CastSpell(target, 98016, false);

                                events.ScheduleEvent(EVENT_SIGIL_OF_FROST, urand(3000, 7000));
                            }
                            break;
                        case EVENT_SIGIL_OF_DEATH:
                            me->CastSpell((Unit*)NULL, 98019, false);
                            events.ScheduleEvent(EVENT_SIGIL_OF_FROST, urand(20000, 30000));
                            break;
                        case EVENT_SIGIL_SHATTER:
                            me->CastSpell((Unit*)NULL, 98024, false);
                            events.ScheduleEvent(EVENT_SIGIL_SHATTER, urand(10000, 40000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_zulaman()
{
    new npc_zulaman_voljin;
    new npc_amanishi_savage();
    new npc_amanishi_guardian();
    new npc_eagle_trash_aggro_trigger();
    new npc_amanishi_tempest();
    new npc_amani_eagle();
    new npc_amanishi_warrior();
    new npc_amanishi_lookout();
    new npc_amanishi_scout();
    new npc_amanishi_sentrie();
    new npc_forest_frog();
    new npc_bakkalzu();
    new npc_hazlek();
    new npc_norkani();
    new npc_kasha();
    new npc_zandalari_juggernaut();
    new npc_zandalari_hierophant();
    new npc_zandalari_archon();

    new go_strange_gong();

    new spell_summon_amanishi_sentries();
    new spell_call_of_the_beast();
    new spell_zulaman_charge_targeting();
}
