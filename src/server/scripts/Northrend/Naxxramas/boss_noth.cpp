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
#include "naxxramas.h"

Position const SummonPos[5] =
{
    { 2728.12f, -3544.43f, 261.91f, 6.04f },
    { 2729.05f, -3544.47f, 261.91f, 5.58f },
    { 2728.24f, -3465.08f, 264.20f, 3.56f },
    { 2704.11f, -3456.81f, 265.53f, 4.51f },
    { 2663.56f, -3464.43f, 262.66f, 5.20f }
};

class boss_noth : public CreatureScript
{
    public:
        boss_noth() : CreatureScript("boss_noth") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_nothAI>(creature);
        }

        struct boss_nothAI : public BossAI
        {
            boss_nothAI(Creature* creature) : BossAI(creature, BOSS_NOTH) { }

            enum
            {
                EVENT_CURSE                 = 2,
                EVENT_BLINK                 = 3,
                EVENT_SUMMON_WARRIOR        = 4,
                EVENT_BALCONY_PHASE         = 5,
                EVENT_WAVE                  = 6,
                EVENT_GROUND_PHASE          = 7,
                EVENT_RESET_ANTISPAM        = 8,

                SPELL_CURSE_PLAGUEBRINGER   = 29213, // 25-man: 54835
                SPELL_CRIPPLE               = 29212, // 25-man: 54814
                SPELL_TELEPORT              = 29216,
                SPELL_TELEPORT_RETURN       = 29231,
                SPELL_BERSERK               = 27680,

                SAY_AGGRO                   = 0,
                SAY_SUMMON                  = 1,
                SAY_SLAY                    = 2,
                SAY_DEATH                   = 3,
                WARNING_SUMMON_WARRIORS     = 4,
                WARNING_BALCONY             = 5,
                WARNING_RAISE_SKELETONS     = 6,
                WARNING_GROUND              = 7,
            };

            uint8 waveCount;
            uint8 balconyCount;
            bool slayAntiSpam;

            void Reset() override
            {
                _Reset();
                waveCount = 0;
                balconyCount = 0;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);

                events.ScheduleEvent(EVENT_CURSE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SUMMON_WARRIOR, 30000);
                events.ScheduleEvent(EVENT_BALCONY_PHASE, 90000);

                if (GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL)
                    events.ScheduleEvent(EVENT_BLINK, urand(20000, 40000));

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CURSE:
                            DoCastAOE(SPELL_CURSE_PLAGUEBRINGER);
                            events.ScheduleEvent(EVENT_CURSE, urand(20000, 30000));
                            break;
                        case EVENT_SUMMON_WARRIOR:
                            {
                                Talk(SAY_SUMMON);
                                Talk(WARNING_SUMMON_WARRIORS, ObjectGuid::Empty, false, 200.f);

                                static const uint32 SummonWarriorSpellEntry[3]=
                                {
                                    29247,
                                    29248,
                                    29249,
                                };

                                if (Is25ManRaid())
                                {
                                    for (uint8 i = 0; i < 3; ++i)
                                        DoCast(SummonWarriorSpellEntry[i]);
                                }
                                else
                                {
                                    uint8 index[] = { 0, 1, 2 };
                                    std::random_shuffle(index, index + 3);

                                    for (uint8 i = 0; i < 2; ++i)
                                        DoCast(SummonWarriorSpellEntry[index[i]]);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_WARRIOR, 30000);
                            }
                            break;
                        case EVENT_BLINK:
                            {
                                DoResetThreat();
                                DoCastAOE(SPELL_CRIPPLE, true);

                                static const uint32 BlinkSpellEntry[4] =
                                {
                                    29208,
                                    29209,
                                    29210,
                                    29211,
                                };

                                DoCast(BlinkSpellEntry[urand(0, 3)]);
                                events.ScheduleEvent(EVENT_BLINK, 30000);
                            }
                            break;
                        case EVENT_BALCONY_PHASE:
                            Talk(WARNING_BALCONY, ObjectGuid::Empty, false, 200.f);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->SetReactState(REACT_PASSIVE);
                            me->RemoveAllAurasOnEvade();
                            AttackStop();
                            DoCast(SPELL_TELEPORT);
                            waveCount = 0;
                            events.Reset();
                            events.ScheduleEvent(EVENT_WAVE, 2000);
                            break;
                        case EVENT_WAVE:
                            {
                                Talk(WARNING_RAISE_SKELETONS, ObjectGuid::Empty, false, 200.f);

                                static const uint32 SummonChampionSpellEntry[10] =
                                {
                                    29217,
                                    29224,
                                    29225,
                                    29227,
                                    29238,
                                    29255,
                                    29257,
                                    29258,
                                    29262,
                                    29267,
                                };

                                static const uint32 SummonGuardianSpellEntry[4] =
                                {
                                    29226,
                                    29239,
                                    29256,
                                    29268,
                                };

                                switch (balconyCount)
                                {
                                    case 0:
                                        {
                                            uint8 championIndex[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                            std::random_shuffle(championIndex, championIndex + 10);

                                            for (uint8 i = 0; i < RAID_MODE(2, 4); ++i)
                                                DoCast(SummonChampionSpellEntry[championIndex[i]]);
                                        }
                                        break;
                                    case 1:
                                        {
                                            if (Is25ManRaid())
                                            {
                                                uint8 championIndex[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
                                                std::random_shuffle(championIndex, championIndex + 10);

                                                uint8 guardianIndex[] = { 0, 1, 2, 3 };
                                                std::random_shuffle(guardianIndex, guardianIndex + 4);

                                                for (uint8 i = 0; i < 2; ++i)
                                                    DoCast(SummonChampionSpellEntry[championIndex[i]]);

                                                for (uint8 i = 0; i < 2; ++i)
                                                    DoCast(SummonGuardianSpellEntry[guardianIndex[i]]);
                                            }
                                            else
                                            {
                                                DoCast(SummonChampionSpellEntry[urand(0, 9)]);
                                                DoCast(SummonGuardianSpellEntry[urand(0, 3)]);
                                            }
                                        }
                                        break;
                                    case 2:
                                        {
                                            if (Is25ManRaid())
                                            {
                                                for (uint8 i = 0; i < 4; ++i)
                                                    DoCast(SummonGuardianSpellEntry[i]);
                                            }
                                            else
                                            {
                                                uint8 guardianIndex[] = { 0, 1, 2, 3 };
                                                std::random_shuffle(guardianIndex, guardianIndex + 4);

                                                for (uint8 i = 0; i < 2; ++i)
                                                    DoCast(SummonGuardianSpellEntry[guardianIndex[i]]);
                                            }
                                        }
                                        break;
                                    default:
                                        {
                                            for (uint8 i = 0; i < 10; ++i)
                                                DoCast(SummonChampionSpellEntry[i]);

                                            for (uint8 i = 0; i < 4; ++i)
                                                DoCast(SummonGuardianSpellEntry[i]);
                                        }
                                        break;
                                }

                                ++waveCount;
                                events.ScheduleEvent(waveCount < 2 ? EVENT_WAVE : EVENT_GROUND_PHASE, 34000);
                            }
                            break;
                        case EVENT_GROUND_PHASE:
                            {
                                Talk(WARNING_GROUND, ObjectGuid::Empty, false, 200.f);
                                ++balconyCount;

                                if (balconyCount == 3)
                                    DoCast(SPELL_BERSERK);

                                DoCast(SPELL_TELEPORT_RETURN);
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

                                events.ScheduleEvent(EVENT_CURSE, urand(10000, 20000));
                                events.ScheduleEvent(EVENT_SUMMON_WARRIOR, 30000);
                                events.ScheduleEvent(EVENT_BALCONY_PHASE, 110000);

                                if (GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL)
                                    events.ScheduleEvent(EVENT_BLINK, urand(20000, 40000));
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_noth_plagued_warrior : public CreatureScript
{
    public:
        npc_noth_plagued_warrior() : CreatureScript("npc_noth_plagued_warrior") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CLEAVE    = 1,

                SPELL_CLEAVE    = 15496,

                ACTION_EMERGED  = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGED), me->m_Events.CalculateTime(6000));
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode() override
            {
                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* noth = summoner->ToCreature())
                            if (noth->IsAIEnabled())
                                noth->AI()->EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_CLEAVE, urand(3000, 7000));
            }

            void JustDied(Unit* killer)
            {
                events.Reset();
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

class npc_noth_plagued_champion : public CreatureScript
{
    public:
        npc_noth_plagued_champion() : CreatureScript("npc_noth_plagued_champion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SHADOW_SHOCK  = 1,
                EVENT_MORTAL_STRIKE = 2,

                SPELL_SHADOW_SHOCK  = 30138,
                SPELL_MORTAL_STRIKE = 32736,

                ACTION_EMERGED      = 1,
            };

            EventMap events;

            void InitializeAI()
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGED), me->m_Events.CalculateTime(6000));
                Reset();
            }

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode() override
            {
                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* noth = summoner->ToCreature())
                            if (noth->IsAIEnabled())
                                noth->AI()->EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGED)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2000, 4000));
                events.ScheduleEvent(EVENT_SHADOW_SHOCK, urand(3000, 6000));
            }

            void JustDied(Unit* killer)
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
                        case EVENT_MORTAL_STRIKE:
                            DoCastVictim(SPELL_MORTAL_STRIKE);
                            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2500, 5000));
                            break;
                        case EVENT_SHADOW_SHOCK:
                            DoCastAOE(SPELL_SHADOW_SHOCK);
                            events.ScheduleEvent(EVENT_SHADOW_SHOCK, urand(2500, 5000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_noth_plagued_guardian : public CreatureScript
{
    public:
        npc_noth_plagued_guardian() : CreatureScript("npc_noth_plagued_guardian") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_ARCANE_EXPLOSION = 1,

                SPELL_ARCANE_EXPLOSION = 54890,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode() override
            {
                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* noth = summoner->ToCreature())
                            if (noth->IsAIEnabled())
                                noth->AI()->EnterEvadeMode();
            }

            void EnterCombat(Unit* who)
            {
                events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(2000, 4000));
            }

            void JustDied(Unit* killer)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_EXPLOSION)
                {
                    DoCastAOE(SPELL_ARCANE_EXPLOSION);
                    events.ScheduleEvent(EVENT_ARCANE_EXPLOSION, urand(2000, 4000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_noth()
{
    new boss_noth();
    new npc_noth_plagued_warrior();
    new npc_noth_plagued_champion();
    new npc_noth_plagued_guardian();
}
