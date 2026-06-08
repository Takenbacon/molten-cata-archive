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
#include "ruins_of_ahnqiraj.h"

enum
{
    NPC_QIRAJI_WARRIOR      = 15387,
    NPC_QIRAJI_SWARMGUARD   = 15344,
    NPC_CAPTAIN_DRENN       = 15389,
    NPC_CAPTAIN_QEEZ        = 15391,
    NPC_CAPTAIN_TUUBID      = 15392,
    NPC_CAPTAIN_XURREM      = 15390,
    NPC_MAJOR_PAKKON        = 15388,
    NPC_MAJOR_YEGGETH       = 15386,
    NPC_COLONEL_ZERRAN      = 15385,

    ACTION_START_ENCOUNTER  = -1,
    ACTION_ANDOROV_DIED     = -2,

    TYPE_WAVE_ID            = 1,
    TYPE_WAVE_ENGAGED       = 2,
    TYPE_WAVE_SOLDIER_DIED  = 3,
    TYPE_ATTACK_ORDER       = 4,
};

struct RajaxxWave
{
    uint32 entry;
    Position spawnPos;
};

static const RajaxxWave Waves[7][7] =
{
    {
        { NPC_QIRAJI_WARRIOR,    { -9002.679688f, 1566.316040f, 21.984426f, 2.941281f } },
        { NPC_QIRAJI_WARRIOR,    { -8995.777344f, 1546.422119f, 21.927252f, 2.941281f } },
        { NPC_QIRAJI_WARRIOR,    { -9007.102539f, 1545.819824f, 21.415068f, 2.941281f } },
        { NPC_QIRAJI_WARRIOR,    { -9002.724609f, 1551.914917f, 21.803320f, 2.941281f } },
        { NPC_QIRAJI_SWARMGUARD, { -8997.560547f, 1560.814575f, 22.003344f, 2.941281f } },
        { NPC_QIRAJI_SWARMGUARD, { -9001.752930f, 1540.004028f, 21.423756f, 2.941281f } },
        { NPC_CAPTAIN_QEEZ,      { -9007.009766f, 1560.281738f, 21.663801f, 2.941281f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9052.609375f, 1501.425049f, 21.683622f, 2.319073f } },
        { NPC_QIRAJI_WARRIOR,    { -9042.904297f, 1507.545044f, 21.448177f, 2.319073f } },
        { NPC_QIRAJI_WARRIOR,    { -9032.009766f, 1514.414917f, 21.386435f, 2.319073f } },
        { NPC_QIRAJI_SWARMGUARD, { -9047.259766f, 1495.585938f, 22.328278f, 2.319073f } },
        { NPC_QIRAJI_SWARMGUARD, { -9033.894531f, 1502.150269f, 21.659933f, 2.319073f } },
        { NPC_QIRAJI_SWARMGUARD, { -9024.214844f, 1508.322388f, 21.414429f, 2.319073f } },
        { NPC_CAPTAIN_TUUBID,    { -9041.258789f, 1514.086548f, 21.390711f, 2.319073f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9033.831055f, 1596.733398f, 21.385683f, 2.585683f } },
        { NPC_QIRAJI_SWARMGUARD, { -9038.159180f, 1589.755615f, 21.385683f, 2.585683f } },
        { NPC_QIRAJI_SWARMGUARD, { -9028.181641f, 1605.972186f, 21.385683f, 2.585683f } },
        { NPC_QIRAJI_SWARMGUARD, { -9029.458984f, 1580.136719f, 21.386642f, 2.585683f } },
        { NPC_QIRAJI_SWARMGUARD, { -9023.114258f, 1590.270020f, 21.386642f, 2.585683f } },
        { NPC_QIRAJI_SWARMGUARD, { -9017.392578f, 1599.334229f, 21.441536f, 2.585683f } },
        { NPC_CAPTAIN_DRENN,     { -9038.385742f, 1599.567139f, 21.385683f, 2.585683f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9089.663086f, 1512.867676f, 21.386353f, 2.309037f } },
        { NPC_QIRAJI_WARRIOR,    { -9079.608398f, 1519.393188f, 21.386353f, 2.309037f } },
        { NPC_QIRAJI_WARRIOR,    { -9073.996094f, 1524.499756f, 21.386353f, 2.309037f } },
        { NPC_QIRAJI_SWARMGUARD, { -9096.831055f, 1520.181152f, 22.386353f, 2.309037f } },
        { NPC_QIRAJI_SWARMGUARD, { -9086.594727f, 1527.071899f, 21.386353f, 2.309037f } },
        { NPC_QIRAJI_SWARMGUARD, { -9082.188477f, 1533.503540f, 21.386353f, 2.309037f } },
        { NPC_CAPTAIN_XURREM,    { -9089.749023f, 1530.538330f, 21.386353f, 2.309037f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9082.271484f, 1615.972534f, 21.386282f, 3.101853f } },
        { NPC_QIRAJI_WARRIOR,    { -9081.719727f, 1630.332397f, 21.386282f, 3.101853f } },
        { NPC_QIRAJI_SWARMGUARD, { -9081.964844f, 1623.687378f, 21.386282f, 3.101853f } },
        { NPC_QIRAJI_SWARMGUARD, { -9075.662109f, 1616.059448f, 21.386282f, 3.101853f } },
        { NPC_QIRAJI_SWARMGUARD, { -9075.404297f, 1623.468018f, 21.386282f, 3.101853f } },
        { NPC_QIRAJI_SWARMGUARD, { -9075.141602f, 1630.070801f, 21.386282f, 3.101853f } },
        { NPC_MAJOR_YEGGETH,     { -9087.999023f, 1623.927246f, 21.386282f, 3.101853f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9138.561523f, 1548.877808f, 21.387577f, 1.947753f } },
        { NPC_QIRAJI_WARRIOR,    { -9131.571289f, 1551.365112f, 21.287577f, 1.947753f } },
        { NPC_QIRAJI_WARRIOR,    { -9123.162109f, 1554.356934f, 21.386185f, 1.947753f } },
        { NPC_QIRAJI_WARRIOR,    { -9127.960938f, 1543.892456f, 21.386185f, 1.947753f } },
        { NPC_QIRAJI_SWARMGUARD, { -9134.958984f, 1541.203003f, 21.386185f, 1.947753f } },
        { NPC_QIRAJI_SWARMGUARD, { -9120.400391f, 1546.594116f, 21.386185f, 1.947753f } },
        { NPC_MAJOR_PAKKON,      { -9133.939453f, 1558.021362f, 21.387577f, 1.947753f } },
    },
    {
        { NPC_QIRAJI_WARRIOR,    { -9109.147461f, 1574.454956f, 21.404900f, 2.549893f } },
        { NPC_QIRAJI_WARRIOR,    { -9103.848633f, 1582.338989f, 21.387232f, 2.549893f } },
        { NPC_QIRAJI_WARRIOR,    { -9098.685547f, 1590.786377f, 21.387432f, 2.549893f } },
        { NPC_QIRAJI_SWARMGUARD, { -9100.000000f, 1569.383667f, 21.539856f, 2.549893f } },
        { NPC_QIRAJI_SWARMGUARD, { -9095.043945f, 1576.602539f, 21.387432f, 2.549893f } },
        { NPC_QIRAJI_SWARMGUARD, { -9089.580078f, 1584.466553f, 21.387432f, 2.549893f } },
        { NPC_COLONEL_ZERRAN,    { -9108.886719f, 1585.724976f, 21.387232f, 2.549893f } },
    },
};

class boss_rajaxx : public CreatureScript
{
    public:
        boss_rajaxx() : CreatureScript("boss_rajaxx") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_RAJAXX) { }

            enum
            {
                EVENT_DISARM            = 1,
                EVENT_THUNDERCRASH      = 2,
                EVENT_CHANGE_AGGRO      = 3,
                EVENT_CALL_NEXT_WAVE    = 4,

                SPELL_DISARM            = 6713,
                SPELL_FRENZY            = 8269,
                SPELL_THUNDERCRASH      = 25599,

                SAY_WAVE1                 = 0,
                SAY_WAVE2                 = 1,
                SAY_WAVE3                 = 2,
                SAY_WAVE4                 = 3,
                SAY_WAVE5                 = 4,
                SAY_WAVE6                 = 5,
                SAY_WAVE7                 = 6,
    
                // SAY_UNK                   = 7,
                SAY_DEATH                 = 8,
                SAY_AGGRO                 = 9,
                // SAY_DEAGGRO               = 10,
                SAY_KILLS_ANDOROV         = 11,
                SAY_COMPLETE_QUEST        = 12,

                ACTION_EMOTION            = 1,
            };

            GuidList waves[7];
            uint8 aliveWaveSoldiers[7];
            bool waveEngaged[7];
            bool joinedToFight;

            void InitializeAI()
            {
                if (!me->isDead()) // To prevent him from summoning the waves if he gets reinitialized after crash or whatever.
                {
                    Reset();
                    JustReachedHome();
                    SetImmuneToPullPushEffects(true);
                }
            }

            void Reset() override
            {
                _Reset();
                joinedToFight = false;
                memset(&waveEngaged, false, sizeof(waveEngaged));
                memset(&aliveWaveSoldiers, 7, sizeof(aliveWaveSoldiers));
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMOTION), me->m_Events.CalculateTime(2500), true, DEFAULT_BASIC_EVENT_ID);
            }

            void EnterEvadeMode() override
            {
                instance->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_FAILED);
                BossAI::EnterEvadeMode();
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 7; ++i)
                {
                    for (uint8 j = 0; j < 7; ++j)
                    {
                        if (Creature* minion = me->SummonCreature(Waves[i][j].entry, Waves[i][j].spawnPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000))
                        {
                            waves[i].push_back(minion->GetGUID());

                            if (minion->IsAIEnabled())
                                minion->AI()->SetData(TYPE_WAVE_ID, i);
                        }
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            if (!me->IsInCombat())
                            {
                                me->SetInCombatWithZone();
                                EngageWave(0);
                            }
                        }
                        break;
                    case ACTION_ANDOROV_DIED:
                        Talk(SAY_KILLS_ANDOROV);
                        break;
                    case ACTION_EMOTION:
                        {
                            for (uint8 i = 0; i < 7; ++i)
                                if (!waveEngaged[i])
                                    for (auto guid : waves[i])
                                        if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                                            minion->HandleEmoteCommand(EMOTE_ONESHOT_ATTACK_UNARMED);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMOTION), me->m_Events.CalculateTime(urand(1000, 5000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_WAVE_ENGAGED:
                        {
                            if (joinedToFight || waveEngaged[data])
                                return;

                            if (!me->IsInCombat())
                                me->SetInCombatWithZone();

                            EngageWave(data);
                        }
                        break;
                    case TYPE_WAVE_SOLDIER_DIED:
                        {
                            if (joinedToFight)
                                return;

                            --aliveWaveSoldiers[data];

                            if (!aliveWaveSoldiers[data])
                                CallNextFreeWave();
                        }
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_ATTACK_ORDER)
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        for (uint8 i = 0; i < 7; ++i)
                        {
                            if (waveEngaged[i])
                            {
                                for (auto guid : waves[i])
                                {
                                    if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                                    {
                                        if (minion->IsAlive())
                                        {
                                            minion->CombatStart(target);
                                            minion->getThreatManager().resetAllAggro();
                                            minion->AddThreat(target, std::numeric_limits<float>::max());
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            void CallNextFreeWave()
            {
                for (uint8 i = 0; i < 7; ++i)
                {
                    if (!waveEngaged[i])
                    {
                        EngageWave(i);
                        return;
                    }
                }

                StartFight();
            }

            void EngageWave(uint8 waveId)
            {
                waveEngaged[waveId] = true;

                static const uint8 waveSpeachId[7] =
                {
                    SAY_WAVE1,
                    SAY_WAVE2,
                    SAY_WAVE3,
                    SAY_WAVE4,
                    SAY_WAVE5,
                    SAY_WAVE6,
                    SAY_WAVE7,
                };

                Talk(waveSpeachId[waveId]);

                for (auto guid : waves[waveId])
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                        minion->SetInCombatWithZone();

                events.RescheduleEvent(EVENT_CALL_NEXT_WAVE, 180000);
            }

            void StartFight()
            {
                for (uint8 i = 0; i < 7; ++i)
                {
                    if (!waveEngaged[i])
                    {
                        waveEngaged[i] = true;

                        for (auto guid : waves[i])
                            if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                                minion->SetInCombatWithZone();
                    }
                }

                Talk(SAY_AGGRO);
                joinedToFight = true;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.Reset();
                events.ScheduleEvent(EVENT_DISARM, 10000);
                events.ScheduleEvent(EVENT_THUNDERCRASH, 12000);
            }

            void EnterCombat(Unit* /*victim*/) override
            {
                _EnterCombat();
                instance->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_IN_PROGRESS);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!joinedToFight)
                    StartFight();
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(JUST_DIED);
                instance->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_DONE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DISARM:
                            DoCastVictim(SPELL_DISARM);
                            events.ScheduleEvent(EVENT_DISARM, 22000);
                            break;
                        case EVENT_THUNDERCRASH:
                            DoCast(me, SPELL_THUNDERCRASH);
                            events.ScheduleEvent(EVENT_THUNDERCRASH, 21000);
                            break;
                        case EVENT_CALL_NEXT_WAVE:
                            CallNextFreeWave();
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

struct RajaxxSoldierAI : public ScriptedAI
{
    RajaxxSoldierAI(Creature* creature)
        : ScriptedAI(creature)
        , waveId(0)
    { }

    EventMap events;
    uint8 waveId;

    void Reset()
    {
        events.Reset();
    }

    void SetData(uint32 type, uint32 data) override
    {
        if (type == TYPE_WAVE_ID)
            waveId = data;
    }

    uint32 GetData(uint32 type) const override
    {
        if (type == TYPE_WAVE_ID)
            return waveId;

        return 0;
    }

    void EnterCombat(Unit* /*who*/)
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_WAVE_ENGAGED, waveId);
    }

    void JustDied(Unit* /*killer*/)
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_WAVE_SOLDIER_DIED, waveId);

        events.Reset();
    }
};

class npc_rajaxx_qiraji_warrior : public CreatureScript
{
    public:
        npc_rajaxx_qiraji_warrior() : CreatureScript("npc_rajaxx_qiraji_warrior") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_ENRAGE        = 1,
                EVENT_THUNDERCLAP   = 2,
                EVENT_UPPERCUT      = 3,

                SPELL_ENRAGE        = 8599,
                SPELL_THUNDERCLAP   = 15588,
                SPELL_UPPERCUT      = 10966,
            };

            bool enrage;

            void Reset()
            {
                RajaxxSoldierAI::Reset();
                enrage = false;
            }

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_THUNDERCLAP, urand(5000, 9000));
                events.ScheduleEvent(EVENT_UPPERCUT, urand(3000, 12000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                if (!enrage && HealthBelowPct(20))
                {
                    enrage = true;
                    DoCast(SPELL_ENRAGE);
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_THUNDERCLAP:
                            DoCast(SPELL_THUNDERCLAP);
                            events.ScheduleEvent(EVENT_THUNDERCLAP, urand(9000, 15000));
                            break;
                        case EVENT_UPPERCUT:
                            DoCast(SPELL_UPPERCUT);
                            events.ScheduleEvent(EVENT_UPPERCUT, urand(7000, 18000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_qiraji_swarmguard : public CreatureScript
{
    public:
        npc_rajaxx_qiraji_swarmguard() : CreatureScript("npc_rajaxx_qiraji_swarmguard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_CLEAVE = 1,

                SPELL_CLEAVE = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 7000));
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CLEAVE)
                {
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_captain_drenn : public CreatureScript
{
    public:
        npc_rajaxx_captain_drenn() : CreatureScript("npc_rajaxx_captain_drenn") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_LIGHTNING_CLOUD   = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_LIGHTNING_CLOUD   = 26550,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_LIGHTNING_CLOUD, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_LIGHTNING_CLOUD:
                            DoCast(SPELL_LIGHTNING_CLOUD);
                            events.ScheduleEvent(EVENT_LIGHTNING_CLOUD, urand(14000, 15000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_captain_qeez : public CreatureScript
{
    public:
        npc_rajaxx_captain_qeez() : CreatureScript("npc_rajaxx_captain_qeez") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_FRIGHTENING_SHOUT = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_FRIGHTENING_SHOUT = 19134,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_FRIGHTENING_SHOUT:
                            DoCastVictim(SPELL_FRIGHTENING_SHOUT);
                            events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, urand(14000, 15000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_captain_tuubid : public CreatureScript
{
    public:
        npc_rajaxx_captain_tuubid() : CreatureScript("npc_rajaxx_captain_tuubid") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_ATTACK_ORDER      = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_ATTACK_ORDER      = 25471,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_ATTACK_ORDER, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_ATTACK_ORDER:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_ATTACK_ORDER);

                                events.ScheduleEvent(EVENT_ATTACK_ORDER, 30000);
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_captain_xurrem : public CreatureScript
{
    public:
        npc_rajaxx_captain_xurrem() : CreatureScript("npc_rajaxx_captain_xurrem") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_SHOCKWAVE         = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_SHOCKWAVE         = 25425,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_SHOCKWAVE, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_SHOCKWAVE:
                            DoCastVictim(SPELL_SHOCKWAVE);
                            events.ScheduleEvent(EVENT_SHOCKWAVE, urand(14000, 15000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_major_pakkon : public CreatureScript
{
    public:
        npc_rajaxx_major_pakkon() : CreatureScript("npc_rajaxx_major_pakkon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_SWEEPING_SLAM     = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_SWEEPING_SLAM     = 25322,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_SWEEPING_SLAM, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_SWEEPING_SLAM:
                            DoCastVictim(SPELL_SWEEPING_SLAM);
                            events.ScheduleEvent(EVENT_SWEEPING_SLAM, urand(14000, 15000));
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_major_yeggeth : public CreatureScript
{
    public:
        npc_rajaxx_major_yeggeth() : CreatureScript("npc_rajaxx_major_yeggeth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_SHIELD_OF_RAJAXX  = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_SHIELD_OF_RAJAXX  = 25282,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_SHIELD_OF_RAJAXX, urand(12000, 13000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_SHIELD_OF_RAJAXX:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(100.f))
                                    DoCast(target, SPELL_SHIELD_OF_RAJAXX);

                                events.ScheduleEvent(EVENT_SHIELD_OF_RAJAXX, 6000);
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_rajaxx_colonel_zerran : public CreatureScript
{
    public:
        npc_rajaxx_colonel_zerran() : CreatureScript("npc_rajaxx_colonel_zerran") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public RajaxxSoldierAI
        {
            creature_script_impl(Creature* creature) : RajaxxSoldierAI(creature) { }

            enum
            {
                EVENT_SUNDER_ARMOR      = 1,
                EVENT_ENLARGE           = 2,
                EVENT_CLEAVE            = 3,

                SPELL_SUNDER_ARMOR      = 24317,
                SPELL_ENLARGE           = 25462,
                SPELL_CLEAVE            = 40504,
            };

            void EnterCombat(Unit* who)
            {
                RajaxxSoldierAI::EnterCombat(who);
                events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(5000, 9000));
                events.ScheduleEvent(EVENT_ENLARGE, urand(4000, 8000));
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 12000));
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
                        case EVENT_SUNDER_ARMOR:
                            DoCastVictim(EVENT_SUNDER_ARMOR);
                            events.ScheduleEvent(EVENT_SUNDER_ARMOR, urand(9000, 15000));
                            break;
                        case EVENT_ENLARGE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f, 1, -SPELL_ENLARGE))
                                    DoCast(target, SPELL_ENLARGE);

                                events.ScheduleEvent(EVENT_ENLARGE, urand(8000, 9000));
                            }
                            break;
                        case EVENT_CLEAVE:
                            DoCastVictim(SPELL_CLEAVE);
                            events.ScheduleEvent(EVENT_CLEAVE, urand(5000, 9000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    TEXT_START                  = 7883,
    TEXT_RAJAXX                 = 8304,
    TEXT_VENDOR                 = 8305,

    EVENT_AURA                  = 1,
    EVENT_BASH                  = 2,
    EVENT_STRIKE                = 3,
    EVENT_CHECK_DISTANCE        = 4,
};

#define START_TEXT "Let's find out."

class npc_lt_general_andorov : public CreatureScript
{
    public:
        npc_lt_general_andorov() : CreatureScript("npc_lt_general_andorov") { }

    private:
        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action) override
        {
            player->PlayerTalkClass->ClearMenus();

            if (action == GOSSIP_ACTION_INFO_DEF + 1)
            {
                player->PlayerTalkClass->SendCloseGossip();

                if (InstanceScript* instance = player->GetInstanceScript())
                    instance->SetData(TYPE_RAJAXX_EVENT, DATA_RAJAXX_EVENT_STARTED);
            }
            else if (action == GOSSIP_ACTION_TRADE)
                player->GetSession()->SendListInventory(creature->GetGUID());
        
            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (instance->GetData(TYPE_RAJAXX_EVENT) == DATA_RAJAXX_EVENT_NOT_STARTED)
                {
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_CHAT, START_TEXT, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
                    player->SEND_GOSSIP_MENU(TEXT_START, creature->GetGUID());
                }
                else if (instance->GetData(TYPE_RAJAXX_EVENT) == DATA_RAJAXX_EVENT_DONE)
                {
                    player->ADD_GOSSIP_ITEM(GOSSIP_ICON_VENDOR, GOSSIP_TEXT_BROWSE_GOODS, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRADE);
                    player->SEND_GOSSIP_MENU(TEXT_VENDOR, creature->GetGUID());
                }

                return true;
            }

            return false;
        }

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                SPELL_AURA_OF_COMMAND       = 25516,
                SPELL_BASH                  = 25515,
                SPELL_STRIKE                = 22591,

                SAY_ANDOROV_REMEMBER        = 0,
                SAY_ANDOROV_I_LIED          = 1,
                SAY_ANDOROV_INTRO           = 2,
                SAY_ANDOROV_GET_SOME        = 3,

                ACTION_SAY_REMEMBER         = 1,
                ACTION_SAY_I_LIED           = 2,
                ACTION_START_FIGHT          = 3,
                ACTION_SAY_THEY_COME        = 4,
                ACTION_ON_POSITION          = 5,
            };

            void InitializeAI() override
            {
                ASSERT(instance);
            }

            InstanceScript* instance;
            EventMap events;

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_RAJAXX_EVENT)
                {
                    switch (data)
                    {
                        case DATA_RAJAXX_EVENT_INTRO:
                            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_VENDOR);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ON_POSITION), me->m_Events.CalculateTime(me->GetSplineDuration()));
                            break;
                        case DATA_RAJAXX_EVENT_STARTED:
                            me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_VENDOR);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_REMEMBER), me->m_Events.CalculateTime(2500));
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(me->GetSplineDuration() + 2500));
                            break;
                        case DATA_RAJAXX_EVENT_DONE:
                            me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_VENDOR);
                            break;
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ON_POSITION:
                        me->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP | UNIT_NPC_FLAG_VENDOR);
                        break;
                    case ACTION_SAY_REMEMBER:
                        Talk(SAY_ANDOROV_REMEMBER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_I_LIED), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_SAY_I_LIED:
                        Talk(SAY_ANDOROV_I_LIED);
                        break;
                    case ACTION_START_FIGHT:
                        {
                            if (Creature* rajaxx = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RAJAXX)))
                                rajaxx->AI()->DoAction(ACTION_START_ENCOUNTER);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_THEY_COME), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_SAY_THEY_COME:
                        Talk(SAY_ANDOROV_INTRO);
                        break;
                }
            }

            void EnterCombat(Unit* /*victim*/) override
            {
                events.ScheduleEvent(EVENT_AURA, 1000);
                events.ScheduleEvent(EVENT_BASH, urand(9000, 12000));
                events.ScheduleEvent(EVENT_STRIKE, urand(3000, 5000));
                events.RescheduleEvent(EVENT_CHECK_DISTANCE, 5000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Creature* rajaxx = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_RAJAXX)))
                    rajaxx->AI()->DoAction(ACTION_ANDOROV_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_AURA:
                            DoCast(SPELL_AURA_OF_COMMAND);
                            events.ScheduleEvent(EVENT_AURA, 30000);
                            break;
                        case EVENT_BASH:
                            DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0), SPELL_BASH);
                            events.ScheduleEvent(EVENT_BASH, urand(12000, 19000));
                            break;
                        case EVENT_STRIKE:
                            {
                                if (roll_chance_i(25))
                                    Talk(SAY_ANDOROV_GET_SOME);

                                DoCastVictim(SPELL_STRIKE);
                                events.ScheduleEvent(EVENT_STRIKE, urand(3000, 7000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_tuubid_attack_order : public SpellScriptLoader
{
    public:
        spell_tuubid_attack_order() : SpellScriptLoader("spell_tuubid_attack_order") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleHit()
            {
                if (Unit* target = GetHitUnit())
                    if (InstanceScript* instance = target->GetInstanceScript())
                        if (Creature* rajaxx = ObjectAccessor::GetCreature(*target, instance->GetGuidData(DATA_RAJAXX)))
                            if (rajaxx->IsAIEnabled())
                                rajaxx->AI()->SetGUID(target->GetGUID(), TYPE_ATTACK_ORDER);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleHit);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_rajaxx_thundercrash : public SpellScriptLoader
{
    public:
        spell_rajaxx_thundercrash() : SpellScriptLoader("spell_rajaxx_thundercrash") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleEffectHitTarget(SpellEffIndex /*effIdx*/)
            {
                int32 hitDamage = std::max((uint32)200, GetHitUnit()->CountPctFromCurHealth(50));
                SetHitDamage(hitDamage);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleEffectHitTarget, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_rajaxx()
{
    new boss_rajaxx();
    new npc_rajaxx_qiraji_warrior();
    new npc_rajaxx_qiraji_swarmguard();
    new npc_rajaxx_captain_drenn();
    new npc_rajaxx_captain_qeez();
    new npc_rajaxx_captain_tuubid();
    new npc_rajaxx_captain_xurrem();
    new npc_rajaxx_major_pakkon();
    new npc_rajaxx_major_yeggeth();
    new npc_rajaxx_colonel_zerran();
    new npc_lt_general_andorov();

    new spell_tuubid_attack_order();
    new spell_rajaxx_thundercrash();
}
