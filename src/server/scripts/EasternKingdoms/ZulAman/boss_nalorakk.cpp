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

enum
{
    ACTION_EMOTE_STATE = -1,
};

struct NalorakkTrash
{
    uint32 entry;
    Position spawnPos;
    Position homePos;
};

const NalorakkTrash Minions[13] =
{
    // wave 1
    { 23542, { 14.5413f, 1411.64f, 11.982f, 0.0174f }, { 28.14200f, 1409.14f, 2.83114f, 0.0034f } },
    { 23542, { 19.0948f, 1420.57f, 11.973f, 5.8294f }, { 29.15640f, 1415.43f, 3.02196f, 0.0034f } },
    { 23582, { 17.3455f, 1418.60f, 11.947f, 6.0213f }, { 26.71790f, 1412.65f, 3.36360f, 0.0034f } },
    // wave 2
    { 23582, { -50.776f, 1415.72f, 27.453f, 0.0000f }, { -14.9708f, 1416.51f, 12.3642f, 0.0000f } },
    { 23582, { -50.709f, 1423.47f, 27.489f, 6.1784f }, { -15.0428f, 1422.68f, 12.3480f, 0.0174f } },
    { 23542, { -53.390f, 1422.76f, 27.367f, 6.1784f }, { -18.6792f, 1422.12f, 12.7417f, 6.1784f } },
    { 23581, { -53.328f, 1416.59f, 27.366f, 0.0174f }, { -18.6763f, 1417.75f, 12.7323f, 6.1784f } },
    // wave 3
    { 23580, { -84.611f, 1375.88f, 40.883f, 1.5955f }, { -84.9656f, 1397.49f, 27.1785f, 1.5955f } },
    { 23580, { -76.197f, 1375.83f, 40.847f, 1.5955f }, { -75.4089f, 1397.13f, 27.1874f, 1.5955f } },
    // wave 4
    { 23580, { -71.770f, 1314.77f, 41.301f, 4.7647f }, { -72.0089f, 1345.40f, 40.7724f, 1.4137f } },
    { 23580, { -88.543f, 1314.73f, 41.109f, 4.6076f }, { -87.5741f, 1344.99f, 40.7880f, 1.4137f } },
    { 23581, { -83.034f, 1314.79f, 41.236f, 4.7472f }, { -83.6344f, 1340.02f, 40.7845f, 1.4137f } },
    { 23542, { -77.100f, 1314.84f, 41.301f, 4.6600f }, { -76.2451f, 1340.17f, 40.7719f, 1.4137f } },
};

const float RoomCenter[2] = { -80.1999f, 1343.54f };

class boss_nalorakk : public CreatureScript
{
    public:
        boss_nalorakk() : CreatureScript("boss_nalorakk") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_NALORAKK_EVENT) { }

            enum
            {
                EVENT_CHANGE_FORM_TO_BEAR       = 4,
                EVENT_CHANGE_FORM_TO_TROLL      = 5,
                EVENT_SURGE                     = 6,
                EVENT_BRUTAL_STRIKE             = 7,
                EVENT_LACERATING_SLASH          = 8,
                EVENT_REND_FLESH                = 9,
                EVENT_DEAFENING_ROAR            = 10,
                EVENT_CHECK_ROOM_POSITION       = 11,

                ACTION_REACHED_POSITION_1       = 1,
                ACTION_REACHED_POSITION_2       = 2,
                ACTION_REACHED_POSITION_3       = 3,

                NALORAKK_YELL_GUARD_1          = 2,
                NALORAKK_YELL_GUARD_2          = 3,
                NALORAKK_YELL_GUARD_3          = 4,
                NALORAKK_YELL_GUARD_4          = 5,
                NALORAKK_YELL_HAHA             = 6,
                NALORAKK_YELL_START            = 7,
                NALORAKK_YELL_SURGE            = 8,
                NALORAKK_EMOTE_SURGE           = 9,
                NALORAKK_EMOTE_TO_BEAR         = 10,
                NALORAKK_YELL_TO_BEAR          = 11,
                NALORAKK_YELL_TO_TROLL         = 12,
                NALORAKK_YELL_DIED             = 13,
                NALORAKK_YELL_KILL_PLAYER      = 14,

                NALORAKK_STATE_INTRO_EVENT      = 0x1,
                NALORAKK_STATE_RUNING           = 0x2,
                NALORAKK_STATE_CAN_CHECK        = 0x4,

                WAVE_0                          = 0,
                WAVE_1                          = 3,
                WAVE_2                          = 7,
                WAVE_3                          = 9,
                WAVE_4                          = 13,
            };

            ObjectGuid minionGUID[13];
            uint8 minionsCount;
            uint8 positionId;
            uint8 eventState;
            float reactDist;

            void InitializeAI()
            {
                positionId = 0;
                reactDist = 30.0f;
                minionsCount = 13;
                eventState = NALORAKK_STATE_INTRO_EVENT | NALORAKK_STATE_CAN_CHECK;
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                Reset();

                if (me->IsAlive())
                    for (int i = 0; i < 13; ++i)
                        if (Creature* minion = me->SummonCreature(Minions[i].entry, Minions[i].spawnPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                            minionGUID[i] = minion->GetGUID();
            }

            void Reset()
            {
                _Reset();
            }

            void AddEventState(uint32 state)
            {
                eventState |= state;
            }

            bool HasEventState(const uint32 state) const
            {
                return (eventState & state);
            }

            void ClearEventState(uint32 state)
            {
                eventState &= ~state;
            }

            void MoveNextPosition()
            {
                Talk(NALORAKK_YELL_HAHA);
                AddEventState(NALORAKK_STATE_RUNING);
                me->GetMotionMaster()->MoveSplinePath(positionId + 1, false, false, 0.0f, false, false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, positionId + 1), me->m_Events.CalculateTime(me->GetSplineDuration()));
            }

            void MinionJoinEvent(uint8 b_range, uint8 e_range, uint8 text_id, bool jump = false)
            {
                for (int i = b_range; i < e_range; ++i)
                {
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, minionGUID[i]))
                    {
                        minion->SetHomePosition(Minions[i].homePos);

                        if (minion->IsAIEnabled())
                            minion->AI()->DoAction(ACTION_EMOTE_STATE);

                        if (jump)
                            minion->GetMotionMaster()->MoveJump(Minions[i].homePos, 10.0f, 15.0f);
                        else
                            minion->GetMotionMaster()->MoveTargetedHome();
                    }
                }

                Talk(text_id);
                ClearEventState(NALORAKK_STATE_CAN_CHECK);
            }

            void ReachedEventPosition(float dist, float orientation)
            {
                AddEventState(NALORAKK_STATE_CAN_CHECK);
                ClearEventState(NALORAKK_STATE_RUNING);
                ++positionId;
                reactDist = dist;
                me->SetFacingTo(orientation);
                me->SetOrientation(orientation);
                me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), orientation);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_REACHED_POSITION_1:
                        ReachedEventPosition(50.0f, 0.0f);
                        break;
                    case ACTION_REACHED_POSITION_2:
                        ReachedEventPosition(55.0f, 1.5f);
                        break;
                    case ACTION_REACHED_POSITION_3:
                        ReachedEventPosition(80.0f, 1.5f);
                        break;
                }
            }

            void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/)
            {
                --minionsCount;

                if (HasEventState(NALORAKK_STATE_RUNING) && minionsCount > 0)
                    return;

                switch (minionsCount)
                {
                    case 10:
                        {
                            if (positionId == 0)
                                MoveNextPosition();
                        }
                        break;
                    case 6:
                        {
                            if (positionId == 1)
                                MoveNextPosition();
                        }
                        break;
                    case 4:
                        {
                            if (positionId == 2)
                                MoveNextPosition();
                        }
                        break;
                    case 0:
                        eventState = 0;
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (who->GetTypeId() != TYPEID_PLAYER)
                    return;

                if (!HasEventState(NALORAKK_STATE_INTRO_EVENT) && me->GetExactDist(who) <= reactDist)
                    return;

                if (me->GetExactDist(who) <= 5.0f && !HasEventState(NALORAKK_STATE_RUNING))
                    if (positionId != 3)
                        MoveNextPosition();

                if (HasEventState(NALORAKK_STATE_CAN_CHECK))
                {
                    switch (positionId)
                    {
                        case 0:
                            MinionJoinEvent(WAVE_0, WAVE_1, NALORAKK_YELL_GUARD_1, true);
                            break;
                        case 1:
                            MinionJoinEvent(WAVE_1, WAVE_2, NALORAKK_YELL_GUARD_2);
                            break;
                        case 2:
                            MinionJoinEvent(WAVE_2, WAVE_3, NALORAKK_YELL_GUARD_3);
                            break;
                        case 3:
                            MinionJoinEvent(WAVE_3, WAVE_4, NALORAKK_YELL_GUARD_4);
                            break;
                    }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(NALORAKK_YELL_START);
                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                events.ScheduleEvent(EVENT_SURGE, urand(6000, 12000));
                events.ScheduleEvent(EVENT_BRUTAL_STRIKE, urand(10000, 18000));
                events.ScheduleEvent(EVENT_CHANGE_FORM_TO_BEAR, 30000);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(NALORAKK_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(NALORAKK_YELL_DIED);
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
                        case EVENT_CHANGE_FORM_TO_BEAR:
                            Talk(NALORAKK_EMOTE_TO_BEAR);
                            Talk(NALORAKK_YELL_TO_BEAR);
                            me->CastSpell(me, 42377, false);
                            events.Reset();
                            events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            events.ScheduleEvent(EVENT_REND_FLESH, urand(6000, 12000));
                            events.ScheduleEvent(EVENT_LACERATING_SLASH, urand(10000, 16000));
                            events.ScheduleEvent(EVENT_DEAFENING_ROAR, urand(10000, 20000));
                            events.ScheduleEvent(EVENT_CHANGE_FORM_TO_TROLL, 30000);
                            break;
                        case EVENT_CHANGE_FORM_TO_TROLL:
                            Talk(NALORAKK_YELL_TO_TROLL);
                            me->RemoveAura(42377);
                            events.Reset();
                            events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            events.ScheduleEvent(EVENT_SURGE, urand(6000, 12000));
                            events.ScheduleEvent(EVENT_BRUTAL_STRIKE, urand(10000, 18000));
                            events.ScheduleEvent(EVENT_CHANGE_FORM_TO_BEAR, 30000);
                            break;
                        case EVENT_SURGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 80.0f, true, -42402))
                                {
                                    Talk(NALORAKK_YELL_SURGE);
                                    Talk(NALORAKK_EMOTE_SURGE);
                                    me->CastSpell(target, 42402, false);
                                }

                                events.ScheduleEvent(EVENT_SURGE, urand(7000, 21000));
                            }
                            break;
                        case EVENT_BRUTAL_STRIKE:
                            me->CastSpell(me->GetVictim(), 42384, false);
                            events.ScheduleEvent(EVENT_BRUTAL_STRIKE, urand(7000, 21000));
                            break;
                        case EVENT_LACERATING_SLASH:
                            me->CastSpell(me->GetVictim(), 97811, false);
                            events.ScheduleEvent(EVENT_LACERATING_SLASH, urand(7000, 21000));
                            break;
                        case EVENT_REND_FLESH:
                            me->CastSpell(me->GetVictim(), 97810, false);
                            events.ScheduleEvent(EVENT_REND_FLESH, urand(7000, 21000));
                            break;
                        case EVENT_DEAFENING_ROAR:
                            me->CastSpell((Unit*)NULL, 42398, false);
                            events.ScheduleEvent(EVENT_DEAFENING_ROAR, urand(10000, 30000));
                            break;
                        case EVENT_CHECK_ROOM_POSITION:
                            {
                                if (me->GetExactDist2dSq(RoomCenter[0], RoomCenter[1]) > 3600.0f)
                                {
                                    ScriptedAI::EnterEvadeMode();
                                    return;
                                }

                                events.ScheduleEvent(EVENT_CHECK_ROOM_POSITION, 1000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_warbringer : public CreatureScript
{
    public:
        npc_amanishi_warbringer() : CreatureScript("npc_amanishi_warbringer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature), summons(creature) { }

            enum
            {
                EVENT_FURIOUS_ROAR  = 1,
                EVENT_FRENZY        = 2,
                EVENT_CLEAVE        = 3,
            };

            EventMap events;
            SummonList summons;
            bool dismount;

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
                dismount = false;
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMOTE_STATE)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H_ALLOW_MOVEMENT);
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!dismount && me->GetHealthPct() <= 35.0f)
                {
                    dismount = true;
                    me->Dismount();
                    me->CastSpell(me, 43274, false);
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CLEAVE, 2000, 5000);
                events.ScheduleEvent(EVENT_FURIOUS_ROAR, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FRENZY, urand(7000, 14000));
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
                        case EVENT_FURIOUS_ROAR:
                            me->CastSpell(me, 42496, false);
                            events.ScheduleEvent(EVENT_FURIOUS_ROAR, urand(10000, 20000));
                            break;
                        case EVENT_FRENZY:
                            me->CastSpell(me, 40743, false);
                            events.ScheduleEvent(EVENT_FRENZY, urand(30000, 45000));
                            break;
                        case EVENT_CLEAVE:
                            me->CastSpell(me->GetVictim(), 43273);
                            events.ScheduleEvent(EVENT_CLEAVE, 3000, 7000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_medicine_man : public CreatureScript
{
    public:
        npc_amanishi_medicine_man() : CreatureScript("npc_amanishi_medicine_man") { }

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
                EVENT_HEALING_WARD      = 1,
                EVENT_PROTECTIVE_WARD   = 2,
                EVENT_CHAIN_HEAL        = 3,
                EVENT_LIGHTNING_BOLT    = 4,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMOTE_STATE)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY2H_ALLOW_MOVEMENT);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/)
            {
                if (summoned->GetEntry() == 23822)
                    summoned->CastSpell((Unit*)NULL, 42481, true);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_HEALING_WARD, urand(3000, 7000));
                events.ScheduleEvent(EVENT_PROTECTIVE_WARD, urand(3000, 7000));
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
                        case EVENT_HEALING_WARD:
                            me->CastSpell(me, 42376, false);
                            events.ScheduleEvent(EVENT_HEALING_WARD, urand(15000, 30000));
                            break;
                        case EVENT_PROTECTIVE_WARD:
                            me->CastSpell(me, 97477, false);
                            events.ScheduleEvent(EVENT_PROTECTIVE_WARD, urand(15000, 30000));
                            break;
                        case EVENT_LIGHTNING_BOLT:
                            me->CastSpell(me->GetVictim(), 45075, false);
                            events.ScheduleEvent(EVENT_LIGHTNING_BOLT, urand(2000, 3000));
                            break;
                        case EVENT_CHAIN_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, 42477);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_axe_thrower : public CreatureScript
{
    public:
        npc_amanishi_axe_thrower() : CreatureScript("npc_amanishi_axe_thrower") { }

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
                EVENT_RAPTOR_STRIKE = 1,
                EVENT_KNOCKDOWN     = 2,
                EVENT_AXE_VOLLEY    = 3,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMOTE_STATE)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H_ALLOW_MOVEMENT);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RAPTOR_STRIKE, urand(3000, 7000));
                events.ScheduleEvent(EVENT_KNOCKDOWN, urand(3000, 7000));
                events.ScheduleEvent(EVENT_AXE_VOLLEY, urand(7000, 12000));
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
                        case EVENT_RAPTOR_STRIKE:
                            me->CastSpell(me->GetVictim(), 31566, false);
                            events.ScheduleEvent(EVENT_RAPTOR_STRIKE, urand(3000, 7000));
                            break;
                        case EVENT_KNOCKDOWN:
                            me->CastSpell(me->GetVictim(), 35011, false);
                            events.ScheduleEvent(EVENT_KNOCKDOWN, urand(5000, 10000));
                            break;
                        case EVENT_AXE_VOLLEY:
                            me->CastSpell(me, 42359, false);
                            events.ScheduleEvent(EVENT_AXE_VOLLEY, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_amanishi_tribesman : public CreatureScript
{
    public:
        npc_amanishi_tribesman() : CreatureScript("npc_amanishi_tribesman") { }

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
                EVENT_KICK              = 1,
                EVENT_CYCLONE_STRIKE    = 2,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            bool ShouldResetEmoteStateOnCombat() const { return false; }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMOTE_STATE)
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_READY1H_ALLOW_MOVEMENT);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_KICK, urand(2000, 5000));
                events.ScheduleEvent(EVENT_CYCLONE_STRIKE, urand(3000, 7000));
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
                        case EVENT_KICK:
                            {
                                if (me->GetVictim()->HasUnitState(UNIT_STATE_CASTING))
                                {
                                    me->CastSpell(me->GetVictim(), 36033, false);
                                    events.ScheduleEvent(EVENT_KICK, urand(3000, 7000));
                                }
                                else
                                    events.ScheduleEvent(EVENT_KICK, 500);
                            }
                            break;
                        case EVENT_CYCLONE_STRIKE:
                            me->CastSpell(me->GetVictim(), 42495, false);
                            events.ScheduleEvent(EVENT_CYCLONE_STRIKE, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_protective_ward_remove_trigger : public SpellScriptLoader
{
    public:
        spell_protective_ward_remove_trigger() : SpellScriptLoader("spell_protective_ward_remove_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CastSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->RemoveAura(GetSpellInfo()->Effects[effIndex].BasePoints);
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

void AddSC_boss_nalorakk()
{
    new boss_nalorakk();
    new npc_amanishi_warbringer();
    new npc_amanishi_medicine_man();
    new npc_amanishi_axe_thrower();
    new npc_amanishi_tribesman();

    new spell_protective_ward_remove_trigger();
}
