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
#include "ulduar.h"

enum
{
    SPELL_ROOTS_AURA_IRONBRANCH     = 62283,
    SPELL_ROOTS_AURA_FREYA          = 62438,

    ACTION_REVIVE_MINION            = -1,
    ACTION_ELDER_FREYA_KILLED       = -2,

    TYPE_TRIO_WAVE_ID               = 1,
    TYPE_TRIO_WAVE_ID_MINION_DIED   = 2,
    TYPE_TRIO_WAVE_ID_REVIVE        = 3,
    TYPE_GETTING_BACK_TO_NATURE     = 4,
    TYPE_KNOCK_ON_WOOD              = 5,
};

class boss_freya : public CreatureScript
{
    public:
        boss_freya() : CreatureScript("boss_freya") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_FREYA) { }

            enum
            {
                EVENT_SUMMON_WAVE                   = 1,
                EVENT_EONAR_GIFT                    = 2,
                EVENT_NATURE_BOMB                   = 3,
                EVENT_UNSTABLE_ENERGY               = 4,
                EVENT_STRENGTHENED_IRON_ROOTS       = 5,
                EVENT_GROUND_TREMOR                 = 6,
                EVENT_SUNBEAM                       = 7,
                EVENT_ENRAGE                        = 8,
                EVENT_ENGAGE                        = 9,

                SPELL_SUMMON_LASHERS                = 62688,
                SPELL_SUMMON_TRIO                   = 62686,
                SPELL_SUMMON_ANCIENT_CONSERVATOR    = 62685,
                SPELL_REMOVE_10STACK                = 62525,
                SPELL_STONEBARK_ESSENCE             = 62483,
                SPELL_IRONBRANCH_ESSENCE            = 62484,
                SPELL_BRIGHTLEAF_ESSENCE            = 62485,
                SPELL_DRAINED_OF_POWER              = 62467,
                SPELL_DEFORESTATION_CREDIT          = 65015,
                SPELL_KNOCK_ON_WOOD_CREDIT          = 65074,
                SPELL_SUMMON_NATURE_BOMB            = 64604,
                SPELL_FREYA_UNSTABLE_SUNBEAM        = 62450,
                SPELL_ATTUNED_TO_NATURE             = 62519,
                SPELL_TOUCH_OF_EONAR                = 62528,
                SPELL_SUNBEAM                       = 62623,
                SPELL_ENRAGE                        = 47008,
                SPELL_FREYA_GROUND_TREMOR           = 62437,
                SPELL_ROOTS_FREYA                   = 62439,
                SPELL_SUMMON_EONAR_GIFT             = 62572,
                SPELL_PERMANENT_FEIGN_DEATH         = 65985,

                NPC_ANCIENT_WATER_SPIRIT            = 33202,
                NPC_STORM_LASHER                    = 32919,
                NPC_SNAPLASHER                      = 32916,

                SAY_AGGRO                           = 0,
                SAY_AGGRO_WITH_ELDER                = 1,
                SAY_SLAY                            = 2,
                SAY_DEATH                           = 3,
                SAY_BERSERK                         = 4,
                SAY_SUMMON_CONSERVATOR              = 5,
                SAY_SUMMON_TRIO                     = 6,
                SAY_SUMMON_LASHERS                  = 7,
                EMOTE_LIFEBINDERS_GIFT              = 8,
                EMOTE_ALLIES_OF_NATURE              = 9,
                EMOTE_GROUND_TREMOR                 = 10,
                EMOTE_IRON_ROOTS                    = 11,

                ACTION_RESET_TRIO_WAVE_ACHIEVEMENT  = 1,
                ACTION_OUNTRO_TELEPORT              = 2,

                TRIO_WAVE_EVENT_ID                  = 2000000,
                TRIO_WAVE_ACHIEVEMENT_EVENT_ID      = 3000000,

                WAVE_TYPE_NONE                      = 0,
                WAVE_TYPE_LASHERS                   = 1,
                WAVE_TYPE_TRIO                      = 2,
                WAVE_TYPE_CONSERVATOR               = 3,
            };

            struct TrioWave
            {
                GuidList minions;
                uint8 defeatedMinionsCount;

                TrioWave()
                    : defeatedMinionsCount(0)
                { }
            };

            typedef std::map<uint8, TrioWave> TrioWaveContainer;

            TrioWaveContainer trioWave;
            bool trioWaveDefeated;
            uint8 trioWaveId;
            std::vector<uint8> waves;
            uint8 eldersCount;
            uint8 attunedToNature;

            void Reset() override
            {
                _Reset();
                waves.clear();
                trioWaveId = 0;
                eldersCount = 0;
                attunedToNature = 0;
                trioWaveDefeated = false;
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.DeleteEventId(TRIO_WAVE_ACHIEVEMENT_EVENT_ID);

                for (auto wave = trioWave.begin(); wave != trioWave.end(); ++wave)
                {
                    me->m_Events.DeleteEventId(TRIO_WAVE_EVENT_ID + wave->first);
                    DespawnCreatureContainer(wave->second.minions);
                }

                trioWave.clear();

                uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_ROOTS_AURA_FREYA, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
                instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_RESET_TRIO_WAVE_ACHIEVEMENT:
                        trioWaveDefeated = false;
                        break;
                    case ACTION_OUNTRO_TELEPORT:
                        me->CastSpell(me, 62940, false);
                        me->DespawnOrUnsummon(1500);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_TRIO_WAVE_ID_MINION_DIED:
                        {
                            if (!trioWave[data].defeatedMinionsCount)
                                me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_TRIO_WAVE_ID_REVIVE, data), me->m_Events.CalculateTime(12000), true, TRIO_WAVE_EVENT_ID + data);

                            ++trioWave[data].defeatedMinionsCount;

                            if (trioWave[data].defeatedMinionsCount == 3)
                            {
                                me->m_Events.DeleteEventId(TRIO_WAVE_EVENT_ID + data);

                                for (auto itr = trioWave[data].minions.begin(); itr != trioWave[data].minions.end(); ++itr)
                                {
                                    if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                    {
                                        minion->CastSpell((Unit*)NULL, SPELL_REMOVE_10STACK, false);
                                        minion->DespawnOrUnsummon(10000);
                                    }
                                }

                                if (trioWaveDefeated)
                                {
                                    me->CastSpell((Unit*)NULL, SPELL_DEFORESTATION_CREDIT, true);
                                    me->m_Events.DeleteEventId(TRIO_WAVE_ACHIEVEMENT_EVENT_ID);
                                }
                                else
                                {
                                    trioWaveDefeated = true;
                                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RESET_TRIO_WAVE_ACHIEVEMENT), me->m_Events.CalculateTime(10000), true, TRIO_WAVE_ACHIEVEMENT_EVENT_ID);
                                }
                            }
                        }
                        break;
                    case TYPE_TRIO_WAVE_ID_REVIVE:
                        {
                            trioWave[data].defeatedMinionsCount = 0;

                            for (auto itr = trioWave[data].minions.begin(); itr != trioWave[data].minions.end(); ++itr)
                                if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                    if (minion->IsAIEnabled())
                                        minion->AI()->DoAction(ACTION_REVIVE_MINION);
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_GETTING_BACK_TO_NATURE:
                        return attunedToNature;
                    case TYPE_KNOCK_ON_WOOD:
                        return eldersCount;
                }

                return 0;
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                switch (summoned->GetEntry())
                {
                    case NPC_SNAPLASHER:
                    case NPC_ANCIENT_WATER_SPIRIT:
                    case NPC_STORM_LASHER:
                        {
                            trioWave[trioWaveId].minions.push_back(summoned->GetGUID());

                            if (summoned->IsAIEnabled())
                                summoned->AI()->SetData(TYPE_TRIO_WAVE_ID, trioWaveId);
                        }
                        return;
                }

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();

                if (Creature* brightleaf = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_BRIGHTLEAF)))
                {
                    if (brightleaf->IsAlive())
                    {
                        ++eldersCount;
                        brightleaf->CastSpell(brightleaf, SPELL_DRAINED_OF_POWER, false);
                        brightleaf->CastSpell(me, SPELL_BRIGHTLEAF_ESSENCE, true);
                        brightleaf->RemoveLootMode(LOOT_MODE_DEFAULT);
                        brightleaf->SetInCombatWithZone();
                        events.ScheduleEvent(EVENT_UNSTABLE_ENERGY, urand(10000, 20000));
                    }
                }

                if (Creature* ironbranch = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_IRONBRANCH)))
                {
                    if (ironbranch->IsAlive())
                    {
                        ++eldersCount;
                        ironbranch->CastSpell(ironbranch, SPELL_DRAINED_OF_POWER, false);
                        ironbranch->CastSpell(me, SPELL_IRONBRANCH_ESSENCE, true);
                        ironbranch->RemoveLootMode(LOOT_MODE_DEFAULT);
                        ironbranch->SetInCombatWithZone();
                        events.ScheduleEvent(EVENT_STRENGTHENED_IRON_ROOTS, urand(10000, 20000));
                    }
                }

                if (Creature* stonebark = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_STONEBARK)))
                {
                    if (stonebark->IsAlive())
                    {
                        ++eldersCount;
                        stonebark->CastSpell(stonebark, SPELL_DRAINED_OF_POWER, false);
                        stonebark->CastSpell(me, SPELL_STONEBARK_ESSENCE, true);
                        stonebark->RemoveLootMode(LOOT_MODE_DEFAULT);
                        stonebark->SetInCombatWithZone();
                        events.ScheduleEvent(EVENT_GROUND_TREMOR, urand(10000, 20000));
                    }
                }

                if (!eldersCount)
                {
                    Talk(SAY_AGGRO);
                    me->SetReactState(REACT_AGGRESSIVE);
                }
                else
                {
                    Talk(SAY_AGGRO_WITH_ELDER);
                    me->StopMovingAndDisableMovementGenerators();
                    events.ScheduleEvent(EVENT_ENGAGE, 5500);
                }

                for (uint8 j = 0; j < 2; ++j)
                    for (uint8 i = WAVE_TYPE_LASHERS; i <= WAVE_TYPE_CONSERVATOR; ++i)
                        waves.push_back(i);

                std::random_shuffle(waves.begin(), waves.end());

                me->CastSpell(me, SPELL_TOUCH_OF_EONAR, false);
                me->CastCustomSpell(SPELL_ATTUNED_TO_NATURE, SPELLVALUE_AURA_STACK, 150, me, true);
                events.ScheduleEvent(EVENT_SUNBEAM, urand(7500, 15000));
                events.ScheduleEvent(EVENT_SUMMON_WAVE, 10000);
                events.ScheduleEvent(EVENT_EONAR_GIFT, 25000);
                events.ScheduleEvent(EVENT_ENRAGE, 600000);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;

                    if (instance->GetBossState(BOSS_FREYA) != DONE)
                    {
                        // For achievement check
                        if (Aura* aura = me->GetAura(SPELL_ATTUNED_TO_NATURE))
                            attunedToNature = aura->GetStackAmount();

                        JustDied(attacker);
                    }
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                waves.clear();
                me->SetReactState(REACT_PASSIVE);
                me->RemoveAllAurasOnEvade();
                me->setFaction(35);
                me->DeleteThreatList();
                me->CombatStop(true);
                me->CastSpell(me, SPELL_KNOCK_ON_WOOD_CREDIT, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_OUNTRO_TELEPORT), me->m_Events.CalculateTime(7500));

                if (Player* player = instance->GetValidLootRecipient())
                    player->RewardPlayerAndGroupAtKill(me, false);

                for (uint8 i = BOSS_BRIGHTLEAF; i <= BOSS_STONEBARK; ++i)
                {
                    Creature* elder = ObjectAccessor::GetCreature(*me, instance->GetGuidData(i));

                    if (elder && elder->IsAlive())
                    {
                        elder->RemoveAllAurasOnEvade();
                        elder->DeleteThreatList();
                        elder->CombatStop(true);
                        elder->setFaction(35);
                        elder->GetAI()->DoAction(ACTION_ELDER_FREYA_KILLED);
                    }
                }

                //! Freya's chest is dynamically spawned on death by different spells.
                const uint32 summonSpell[2][4] =
                {
                    { 62950, 62952, 62953, 62954 },
                    { 62955, 62956, 62957, 62958 },
                };

                me->CastSpell((Unit*)NULL, summonSpell[me->GetMap()->GetDifficulty()][eldersCount], true);

                uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(SPELL_ROOTS_AURA_FREYA, me);
                instance->DoRemoveAurasDueToSpellOnPlayers(spellId);
                instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_ENRAGE:
                            Talk(SAY_BERSERK);
                            DoCast(me, SPELL_ENRAGE);
                            break;
                        case EVENT_ENGAGE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_SUNBEAM:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                    DoCast(target, SPELL_SUNBEAM);

                                events.ScheduleEvent(EVENT_SUNBEAM, urand(10000, 15000));
                            }
                            break;
                        case EVENT_NATURE_BOMB:
                            DoCastAOE(SPELL_SUMMON_NATURE_BOMB, true);
                            events.ScheduleEvent(EVENT_NATURE_BOMB, urand(10000, 12000));
                            break;
                        case EVENT_UNSTABLE_ENERGY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                    DoCast(target, SPELL_FREYA_UNSTABLE_SUNBEAM, true);

                                events.ScheduleEvent(EVENT_UNSTABLE_ENERGY, urand(15000, 20000));
                            }
                            break;
                        case EVENT_SUMMON_WAVE:
                            {
                                uint8 waveIndex = waves.back();
                                waves.pop_back();

                                switch (waveIndex)
                                {
                                    case WAVE_TYPE_LASHERS:
                                        Talk(SAY_SUMMON_LASHERS);
                                        DoCast(SPELL_SUMMON_LASHERS);
                                        break;
                                    case WAVE_TYPE_TRIO:
                                        ++trioWaveId;
                                        Talk(SAY_SUMMON_TRIO);
                                        DoCast(SPELL_SUMMON_TRIO);
                                        break;
                                    case WAVE_TYPE_CONSERVATOR:
                                        Talk(SAY_SUMMON_CONSERVATOR);
                                        DoCast(SPELL_SUMMON_ANCIENT_CONSERVATOR);
                                        break;
                                }

                                Talk(EMOTE_ALLIES_OF_NATURE);

                                if (!waves.empty()) // If set to 6 The Bombs appear during the Final Add wave
                                    events.ScheduleEvent(EVENT_SUMMON_WAVE, 60000);
                                else
                                    events.ScheduleEvent(EVENT_NATURE_BOMB, urand(10000, 20000));
                            }
                            break;
                        case EVENT_EONAR_GIFT:
                            Talk(EMOTE_LIFEBINDERS_GIFT);
                            DoCast(me, SPELL_SUMMON_EONAR_GIFT);
                            events.ScheduleEvent(EVENT_EONAR_GIFT, urand(40000, 50000));
                            break;
                        case EVENT_STRENGTHENED_IRON_ROOTS:
                            Talk(EMOTE_IRON_ROOTS);
                            DoCastAOE(SPELL_ROOTS_FREYA);
                            events.ScheduleEvent(EVENT_STRENGTHENED_IRON_ROOTS, urand(12000, 20000));
                            break;
                        case EVENT_GROUND_TREMOR:
                            Talk(EMOTE_GROUND_TREMOR);
                            DoCastAOE(SPELL_FREYA_GROUND_TREMOR);
                            events.ScheduleEvent(EVENT_GROUND_TREMOR, urand(25000, 28000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_elder_brightleaf : public CreatureScript
{
    public:
        boss_elder_brightleaf() : CreatureScript("boss_elder_brightleaf") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_BRIGHTLEAF) { }

            enum
            {
                EVENT_SOLAR_FLARE               = 1,
                EVENT_UNSTABLE_SUN_BEAM         = 2,
                EVENT_FLUX                      = 3,

                SPELL_DRAINED_OF_POWER          = 62467,
                SPELL_FLUX                      = 62239,
                SPELL_SOLAR_FLARE               = 62240,
                SPELL_UNSTABLE_SUN_BEAM_SUMMON  = 62207,

                SAY_ELDER_AGGRO                 = 0,
                SAY_ELDER_SLAY                  = 1,
                SAY_ELDER_DEATH                 = 2
            };

            void Reset() override
            {
                _Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ELDER_FREYA_KILLED)
                {
                    events.Reset();
                    me->DespawnOrUnsummon(30000);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (!me->HasAura(SPELL_DRAINED_OF_POWER))
                {
                    _EnterCombat();
                    Talk(SAY_ELDER_AGGRO);
                    events.ScheduleEvent(EVENT_SOLAR_FLARE, urand(5000, 7000));
                    events.ScheduleEvent(EVENT_UNSTABLE_SUN_BEAM, urand(7000, 12000));
                    events.ScheduleEvent(EVENT_FLUX, 5000);
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_ELDER_SLAY);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_ELDER_DEATH);
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_UNSTABLE_SUN_BEAM:
                            me->CastSpell((Unit*)NULL, SPELL_UNSTABLE_SUN_BEAM_SUMMON, true);
                            events.ScheduleEvent(EVENT_UNSTABLE_SUN_BEAM, urand(10000, 15000));
                            break;

                        case EVENT_SOLAR_FLARE:
                            {
                                uint8 stackAmount = 1;

                                if (me->GetAura(SPELL_FLUX))
                                    stackAmount = me->GetAura(SPELL_FLUX)->GetStackAmount();

                                me->CastCustomSpell(SPELL_SOLAR_FLARE, SPELLVALUE_MAX_TARGETS, stackAmount, me, false);
                                events.ScheduleEvent(EVENT_SOLAR_FLARE, urand(5000, 10000));
                            }
                            break;
                        case EVENT_FLUX:
                            me->RemoveAurasDueToSpell(SPELL_FLUX);
                            me->CastCustomSpell(SPELL_FLUX, SPELLVALUE_AURA_STACK, urand(1, 8), me, true);
                            events.ScheduleEvent(EVENT_FLUX, 7500);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_elder_stonebark : public CreatureScript
{
    public:
        boss_elder_stonebark() : CreatureScript("boss_elder_stonebark") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_STONEBARK) { }

            enum
            {
                EVENT_TREMOR            = 1,
                EVENT_BARK              = 2,
                EVENT_FISTS             = 3,

                SPELL_FISTS_OF_STONE    = 62344,
                SPELL_GROUND_TREMOR     = 62325,
                SPELL_DRAINED_OF_POWER  = 62467,
                SPELL_PETRIFIED_BARK    = 62337,

                SAY_ELDER_AGGRO         = 0,
                SAY_ELDER_SLAY          = 1,
                SAY_ELDER_DEATH         = 2,
            };

            void Reset() override
            {
                _Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ELDER_FREYA_KILLED)
                {
                    events.Reset();
                    me->DespawnOrUnsummon(30000);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (!me->HasAura(SPELL_DRAINED_OF_POWER))
                {
                    _EnterCombat();
                    Talk(SAY_ELDER_AGGRO);
                    events.ScheduleEvent(EVENT_TREMOR, urand(10000, 12000));
                    events.ScheduleEvent(EVENT_FISTS, urand(25000, 35000));
                    events.ScheduleEvent(EVENT_BARK, urand(37500, 40000));
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_ELDER_SLAY);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_ELDER_DEATH);
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_BARK:
                            DoCast(me, SPELL_PETRIFIED_BARK);
                            events.ScheduleEvent(EVENT_BARK, urand(30000, 50000));
                            break;
                        case EVENT_FISTS:
                            DoCastVictim(SPELL_FISTS_OF_STONE);
                            events.ScheduleEvent(EVENT_FISTS, urand(20000, 30000));
                            break;
                        case EVENT_TREMOR:
                            {
                                if (!me->HasAura(SPELL_FISTS_OF_STONE))
                                    DoCastAOE(SPELL_GROUND_TREMOR);

                                events.ScheduleEvent(EVENT_TREMOR, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_elder_ironbranch : public CreatureScript
{
    public:
        boss_elder_ironbranch() : CreatureScript("boss_elder_ironbranch") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_IRONBRANCH) { }

            enum
            {
                EVENT_IMPALE            = 1,
                EVENT_IRON_ROOTS        = 2,
                EVENT_THORN_SWARM       = 3,

                SPELL_IMPALE            = 62310,
                SPELL_ROOTS             = 62275,
                SPELL_THORN_SWARM       = 62285,
                SPELL_DRAINED_OF_POWER  = 62467,

                SAY_ELDER_AGGRO         = 0,
                SAY_ELDER_SLAY          = 1,
                SAY_ELDER_DEATH         = 2
            };

            void Reset() override
            {
                _Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_ELDER_FREYA_KILLED)
                {
                    events.Reset();
                    me->DespawnOrUnsummon(30000);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (!me->HasAura(SPELL_DRAINED_OF_POWER))
                {
                    _EnterCombat();
                    Talk(SAY_ELDER_AGGRO);
                    events.ScheduleEvent(EVENT_IMPALE, urand(18000, 22000));
                    events.ScheduleEvent(EVENT_IRON_ROOTS, urand(12000, 17000));
                    events.ScheduleEvent(EVENT_THORN_SWARM, urand(7500, 12500));
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_ELDER_SLAY);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_ELDER_DEATH);
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_IMPALE:
                            DoCastVictim(SPELL_IMPALE);
                            events.ScheduleEvent(EVENT_IMPALE, urand(15000, 25000));
                            break;
                        case EVENT_IRON_ROOTS:
                            DoCastAOE(SPELL_ROOTS);
                            events.ScheduleEvent(EVENT_IRON_ROOTS, urand(10000, 20000));
                            break;
                        case EVENT_THORN_SWARM:
                            DoCastVictim(SPELL_THORN_SWARM);
                            events.ScheduleEvent(EVENT_THORN_SWARM, urand(8000, 13000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_ancient_water_spirit : public CreatureScript
{
    public:
        npc_freya_ancient_water_spirit() : CreatureScript("npc_freya_ancient_water_spirit") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_TIDAL_WAVE            = 1,

                SPELL_CLEARALLDEBUFFS       = 34098,
                SPELL_TIDAL_WAVE            = 62653,
                SPELL_TIDAL_WAVE_EFFECT     = 62654,
                SPELL_PERMANENT_FEIGN_DEATH = 65985,
                SPELL_REVIVE_VISUAL         = 62849,
                SPELL_HALF_HEAL             = 64188,

                SAY_FEIGN_DEATH             = 1,
                SAY_REVIVED                 = 2,
            };

            EventMap events;
            uint8 trioWaveId;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                died = false;
                events.Reset();
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_TRIO_WAVE_ID)
                    trioWaveId = data;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_REVIVE_MINION)
                {
                    died = false;
                    Talk(SAY_REVIVED);
                    me->CastSpell(me, SPELL_HALF_HEAL, false);
                    me->CastSpell(me, SPELL_REVIVE_VISUAL, false);
                    me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                    events.ScheduleEvent(EVENT_TIDAL_WAVE, 10000);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_TIDAL_WAVE, 10000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;

                    if (!died)
                    {
                        died = true;
                        events.Reset();
                        Talk(SAY_FEIGN_DEATH);
                        me->CastSpell(me, SPELL_CLEARALLDEBUFFS, false);
                        me->CastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, false);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_TRIO_WAVE_ID_MINION_DIED, trioWaveId);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TIDAL_WAVE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                    {
                        DoCast(target, SPELL_TIDAL_WAVE);
                        DoCast(target, SPELL_TIDAL_WAVE_EFFECT, true);
                    }

                    events.RescheduleEvent(EVENT_TIDAL_WAVE, urand(12000, 25000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_storm_lasher : public CreatureScript
{
    public:
        npc_freya_storm_lasher() : CreatureScript("npc_freya_storm_lasher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_LIGHTNING_LASH        = 1,
                EVENT_STORMBOLT             = 2,

                SPELL_STORM_LASHER_VISUAL   = 62639,
                SPELL_LIGHTNING_VISUAL_ARC  = 62641,

                SPELL_CLEARALLDEBUFFS       = 34098,
                SPELL_LIGHTNING_LASH        = 62648,
                SPELL_STORMBOLT             = 62649,
                SPELL_PERMANENT_FEIGN_DEATH = 65985,
                SPELL_REVIVE_VISUAL         = 62851,
                SPELL_HALF_HEAL             = 64188,

                SAY_FEIGN_DEATH             = 1,
                SAY_REVIVED                 = 2,
            };

            EventMap events;
            uint8 trioWaveId;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                died = false;
                events.Reset();
                me->CastSpell(me, SPELL_STORM_LASHER_VISUAL, false);
                me->CastSpell(me, SPELL_LIGHTNING_VISUAL_ARC, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_TRIO_WAVE_ID)
                    trioWaveId = data;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_REVIVE_MINION)
                {
                    died = false;
                    Talk(SAY_REVIVED);
                    me->CastSpell(me, SPELL_HALF_HEAL, false);
                    me->CastSpell(me, SPELL_REVIVE_VISUAL, false);
                    me->CastSpell(me, SPELL_STORM_LASHER_VISUAL, false);
                    me->CastSpell(me, SPELL_LIGHTNING_VISUAL_ARC, false);
                    me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                    events.ScheduleEvent(EVENT_STORMBOLT, 5000);
                    events.ScheduleEvent(EVENT_LIGHTNING_LASH, 10000);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_STORMBOLT, 5000);
                events.ScheduleEvent(EVENT_LIGHTNING_LASH, 10000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;

                    if (!died)
                    {
                        died = true;
                        Talk(SAY_FEIGN_DEATH);
                        events.Reset();
                        me->RemoveAura(SPELL_STORM_LASHER_VISUAL);
                        me->RemoveAura(SPELL_LIGHTNING_VISUAL_ARC);
                        me->CastSpell(me, SPELL_CLEARALLDEBUFFS, false);
                        me->CastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, false);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_TRIO_WAVE_ID_MINION_DIED, trioWaveId);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_STORMBOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                    DoCast(target, SPELL_STORMBOLT);

                                events.ScheduleEvent(EVENT_STORMBOLT, urand(8000, 12000));
                            }
                            break;
                        case EVENT_LIGHTNING_LASH:
                            DoCast(SPELL_LIGHTNING_LASH);
                            events.ScheduleEvent(EVENT_LIGHTNING_LASH, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_snaplasher : public CreatureScript
{
    public:
        npc_freya_snaplasher() : CreatureScript("npc_freya_snaplasher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_HARDENED_BARK         = 62664,
                SPELL_CLEARALLDEBUFFS       = 34098,
                SPELL_PERMANENT_FEIGN_DEATH = 65985,
                SPELL_REVIVE_VISUAL         = 62848,
                SPELL_HALF_HEAL             = 64188,

                SAY_FEIGN_DEATH             = 1,
                SAY_REVIVED                 = 2,
            };

            uint8 trioWaveId;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                died = false;
                me->CastSpell(me, SPELL_HARDENED_BARK, false);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_TRIO_WAVE_ID)
                    trioWaveId = data;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_REVIVE_MINION)
                {
                    died = false;
                    Talk(SAY_REVIVED);
                    me->CastSpell(me, SPELL_HALF_HEAL, false);
                    me->CastSpell(me, SPELL_REVIVE_VISUAL, false);
                    me->CastSpell(me, SPELL_HARDENED_BARK, false);
                    me->RemoveAura(SPELL_PERMANENT_FEIGN_DEATH);
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;

                    if (!died)
                    {
                        died = true;
                        Talk(SAY_FEIGN_DEATH);
                        me->CastSpell(me, SPELL_CLEARALLDEBUFFS, false);
                        me->CastSpell(me, SPELL_PERMANENT_FEIGN_DEATH, false);

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                            if (summoner->IsAIEnabled())
                                summoner->GetAI()->SetData(TYPE_TRIO_WAVE_ID_MINION_DIED, trioWaveId);
                    }
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_ancient_conservator : public CreatureScript
{
    public:
        npc_freya_ancient_conservator() : CreatureScript("npc_freya_ancient_conservator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_NATURE_FURY       = 1,
                EVENT_HEALTHY_SPORE     = 2,

                SPELL_CONSERVATOR_GRIP  = 62532,
                SPELL_NATURE_FURY       = 62589,
                SPELL_SPORE_SUMMON_NW   = 62582,
                SPELL_SPORE_SUMMON_NE   = 62591,
                SPELL_SPORE_SUMMON_SE   = 62592,
                SPELL_SPORE_SUMMON_SW   = 62593,
                SPELL_REMOVE_25STACK    = 62521,
            };

            EventMap events;
            SummonList summons;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                SummonHealthySpores(2);
                DoCast(SPELL_CONSERVATOR_GRIP);
            }

            void SummonHealthySpores(uint8 sporesCount)
            {
                for (uint8 i = 0; i < sporesCount; ++i)
                {
                    DoCast(SPELL_SPORE_SUMMON_NW);
                    DoCast(SPELL_SPORE_SUMMON_NE);
                    DoCast(SPELL_SPORE_SUMMON_SE);
                    DoCast(SPELL_SPORE_SUMMON_SW);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_NATURE_FURY, urand(2500, 5000));
                events.ScheduleEvent(EVENT_HEALTHY_SPORE, urand(7500, 15000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_REMOVE_25STACK), me->m_Events.CalculateTime(50));
            }

            void UpdateAI(uint32 diff) override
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
                        case EVENT_HEALTHY_SPORE:
                            SummonHealthySpores(1);
                            events.ScheduleEvent(EVENT_HEALTHY_SPORE, urand(7500, 15000));
                            break;
                        case EVENT_NATURE_FURY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, -SPELL_NATURE_FURY))
                                    DoCast(target, SPELL_NATURE_FURY);

                                events.ScheduleEvent(EVENT_NATURE_FURY, urand(7500, 15000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_healthy_spore : public CreatureScript
{
    public:
        npc_freya_healthy_spore() : CreatureScript("npc_freya_healthy_spore") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_HEALTHY_SPORE_VISUAL  = 62538,
                SPELL_POTENT_PHEROMONES     = 62541,
                SPELL_GROW                  = 62559,

                ACTION_GROW_STOPPED         = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                DoCast(me, SPELL_HEALTHY_SPORE_VISUAL);
                DoCast(me, SPELL_POTENT_PHEROMONES);
                DoCast(me, SPELL_GROW);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GROW_STOPPED), me->m_Events.CalculateTime(urand(22000, 30000)));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_GROW_STOPPED)
                {
                    me->RemoveAurasDueToSpell(SPELL_GROW);
                    me->DespawnOrUnsummon(2500);
                }
            }
        };
};

class npc_freya_detonating_lasher : public CreatureScript
{
    public:
        npc_freya_detonating_lasher() : CreatureScript("npc_freya_detonating_lasher") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_LASH          = 1,
                EVENT_CHANGE_TARGET = 2,

                SPELL_DETONATE      = 62598,
                SPELL_FLAME_LASH    = 62608,
                SPELL_REMOVE_2STACK = 62524,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_LASH, 5000);
                events.ScheduleEvent(EVENT_CHANGE_TARGET, 7500);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_DETONATE), me->m_Events.CalculateTime(50));
                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_REMOVE_2STACK), me->m_Events.CalculateTime(50));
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
                        case EVENT_LASH:
                            DoCast(SPELL_FLAME_LASH);
                            events.ScheduleEvent(EVENT_LASH, urand(5000, 10000));
                            break;
                        case EVENT_CHANGE_TARGET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true))
                                {
                                    // Switching to other target - modify aggro of new target by 20% from current target's aggro
                                    me->AddThreat(target, me->getThreatManager().getThreat(me->GetVictim(), false) * 1.2f);
                                    AttackStart(target);
                                }

                                events.ScheduleEvent(EVENT_CHANGE_TARGET, 7500);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_freya_eonars_gift : public CreatureScript
{
    public:
        npc_freya_eonars_gift() : CreatureScript("npc_freya_eonars_gift") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_LIFEBINDERS_GIFT  = 62584,
                SPELL_PHEROMONES        = 62619,
                SPELL_EONAR_VISUAL      = 62579,
                SPELL_GROW              = 62559,

                ACTION_GROW_STOPPED     = 1,
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                DoCast(me, SPELL_GROW);
                DoCast(me, SPELL_PHEROMONES, true);
                DoCast(me, SPELL_EONAR_VISUAL, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_GROW_STOPPED), me->m_Events.CalculateTime(12000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_GROW_STOPPED)
                {
                    me->RemoveAurasDueToSpell(SPELL_GROW);
                    DoCast(SPELL_LIFEBINDERS_GIFT);
                    me->DespawnOrUnsummon(2500);
                }
            }
        };
};

class npc_freya_nature_bomb : public CreatureScript
{
    public:
        npc_freya_nature_bomb() : CreatureScript("npc_freya_nature_bomb") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_NATURE_BOMB   = 64587,
                SPELL_OBJECT_BOMB   = 64600,

                OBJECT_NATURE_BOMB  = 194902,

                ACTION_BOOM         = 1,
            };

            ObjectGuid bombGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                DoCast(SPELL_OBJECT_BOMB);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOOM), me->m_Events.CalculateTime(urand(8000, 10000)));
            }

            void JustSummonedGO(GameObject* go)
            {
                if (go->GetEntry() == OBJECT_NATURE_BOMB)
                    bombGUID = go->GetGUID();
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BOOM)
                {
                    DespawnGO(bombGUID);
                    DoCast(me, SPELL_NATURE_BOMB);
                    me->DespawnOrUnsummon(2000);
                }
            }

            void OnDespawn() override
            {
                DespawnGO(bombGUID);
            }
        };
};

class npc_freya_unstable_sun_beam : public CreatureScript
{
    public:
        npc_freya_unstable_sun_beam() : CreatureScript("npc_freya_unstable_sun_beam") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_UNSTABLE_ENERGY   = 62217,
                SPELL_PHOTOSYNTHESIS    = 62209,
                SPELL_UNSTABLE_SUN_BEAM = 62211,

                ACTION_DESPAWN          = 1,
            };

            uint32 despawnTimer;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                DoCast(me, SPELL_PHOTOSYNTHESIS);
                DoCast(me, SPELL_UNSTABLE_SUN_BEAM);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(urand(7000, 12000)));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_DESPAWN)
                {
                    me->RemoveAllAurasOnEvade();
                    DoCastAOE(SPELL_UNSTABLE_ENERGY, true);
                    me->DespawnOrUnsummon(2000);
                }
            }
        };
};

class npc_freya_iron_roots : public CreatureScript
{
    public:
        npc_freya_iron_roots(const char* scriptName, uint8 encounterId, uint32 spellId)
            : CreatureScript(scriptName)
            , m_encounterId(encounterId)
            , m_spellId(spellId)
        { }

    private:
        uint8 m_encounterId;
        uint32 m_spellId;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature, m_encounterId, m_spellId);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint8 encounterId, uint32 spellId)
                : ScriptedAI(creature)
                , m_encounterId(encounterId)
                , m_spellId(spellId)
                , died(false)
            { }

            uint8 m_encounterId;
            uint32 m_spellId;
            bool died;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                SetImmuneToPullPushEffects(true);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* boss = ObjectAccessor::GetCreature(*me, instance->GetGuidData(m_encounterId)))
                        if (boss->IsAIEnabled())
                            boss->AI()->JustSummoned(me);
            }

            void ClearRootsOnPlayer()
            {
                if (!died)
                {
                    died = true;

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        uint32 spellId = sSpellMgr->GetSpellIdForDifficulty(m_spellId, me);
                        summoner->RemoveAurasDueToSpell(spellId);
                    }
                }
            }

            void JustDied(Unit* /*who*/)
            {
                ClearRootsOnPlayer();
            }

            void OnDespawn() override
            {
                ClearRootsOnPlayer();
            }
        };
};

class spell_freya_attuned_to_nature_dose_reduction : public SpellScriptLoader
{
    public:
        spell_freya_attuned_to_nature_dose_reduction(const char* scriptName, int32 doseReduction)
            : SpellScriptLoader(scriptName)
            , m_doseReduction(doseReduction)
        { }

    private:
        uint32 m_doseReduction;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(int32 doseReduction)
                : m_doseReduction(doseReduction)
            { }

        private:
            int32 m_doseReduction;

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (Aura* aura = target->GetAura(GetEffectValue()))
                        aura->ModStackAmount(m_doseReduction);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_doseReduction);
        }
};

class spell_freya_random_lightning_visual_arc_up_effect : public SpellScriptLoader
{
    public:
        spell_freya_random_lightning_visual_arc_up_effect() : SpellScriptLoader("spell_freya_random_lightning_visual_arc_up_effect") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 8.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_freya_summon_wave_10_mob : public SpellScriptLoader
{
    public:
        spell_freya_summon_wave_10_mob() : SpellScriptLoader("spell_freya_summon_wave_10_mob") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    for (uint8 i = 0; i < 10; ++i)
                        caster->CastSpell(caster, GetSpellInfo()->Effects[effIndex].CalcValue(), true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_freya_unstable_energy : public SpellScriptLoader
{
    public:
        spell_freya_unstable_energy() : SpellScriptLoader("spell_freya_unstable_energy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                if (Unit* target = GetHitUnit())
                    target->RemoveAurasDueToSpell(GetSpellInfo()->Effects[effIndex].CalcValue());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_freya_petrified_bark : public SpellScriptLoader
{
    public:
        spell_freya_petrified_bark() : SpellScriptLoader("spell_freya_petrified_bark") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_PETRIFIED_BARK_DMG = 62379,
            };

            void HandleProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* target = eventInfo.GetActor();
                Unit* caster = eventInfo.GetActionTarget();

                int32 damage = int32(eventInfo.GetDamageInfo()->GetDamage());
                caster->CastCustomSpell(SPELL_PETRIFIED_BARK_DMG, SPELLVALUE_BASE_POINT0, damage, target, true);
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::HandleProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_getting_back_to_nature : public AchievementCriteriaScript
{
    public:
        achievement_getting_back_to_nature() : AchievementCriteriaScript("achievement_getting_back_to_nature") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_GETTING_BACK_TO_NATURE) >= 25;
        }
};

class achievement_knock_on_wood : public AchievementCriteriaScript
{
   public:
       achievement_knock_on_wood() : AchievementCriteriaScript("achievement_knock_on_wood") { }

    private:
       bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
       {
           return target && target->GetAI()->GetData(TYPE_KNOCK_ON_WOOD) >= 1;
       }
};

class achievement_knock_knock_on_wood : public AchievementCriteriaScript
{
   public:
       achievement_knock_knock_on_wood() : AchievementCriteriaScript("achievement_knock_knock_on_wood") { }

    private:
       bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
       {
           return target && target->GetAI()->GetData(TYPE_KNOCK_ON_WOOD) >= 2;
       }
};

class achievement_knock_knock_knock_on_wood : public AchievementCriteriaScript
{
   public:
       achievement_knock_knock_knock_on_wood() : AchievementCriteriaScript("achievement_knock_knock_knock_on_wood") { }

    private:
       bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
       {
           return target && target->GetAI()->GetData(TYPE_KNOCK_ON_WOOD) == 3;
       }
};

void AddSC_boss_freya()
{
    new boss_freya();
    new boss_elder_brightleaf();
    new boss_elder_ironbranch();
    new boss_elder_stonebark();
    new npc_freya_ancient_water_spirit();
    new npc_freya_storm_lasher();
    new npc_freya_snaplasher();
    new npc_freya_ancient_conservator();
    new npc_freya_healthy_spore();
    new npc_freya_detonating_lasher();
    new npc_freya_eonars_gift();
    new npc_freya_nature_bomb();
    new npc_freya_unstable_sun_beam();
    new npc_freya_iron_roots("npc_freya_iron_roots_ironbranch", BOSS_IRONBRANCH, SPELL_ROOTS_AURA_IRONBRANCH);
    new npc_freya_iron_roots("npc_freya_iron_roots_freya", BOSS_FREYA, SPELL_ROOTS_AURA_FREYA);

    new spell_freya_attuned_to_nature_dose_reduction("spell_attuned_to_nature_2_dose_reduction", -2);
    new spell_freya_attuned_to_nature_dose_reduction("spell_attuned_to_nature_10_dose_reduction", -10);
    new spell_freya_attuned_to_nature_dose_reduction("spell_attuned_to_nature_25_dose_reduction", -25);
    new spell_freya_random_lightning_visual_arc_up_effect();
    new spell_freya_summon_wave_10_mob();
    new spell_freya_petrified_bark();

    new achievement_getting_back_to_nature();
    new achievement_knock_on_wood();
    new achievement_knock_knock_on_wood();
    new achievement_knock_knock_knock_on_wood();
}
