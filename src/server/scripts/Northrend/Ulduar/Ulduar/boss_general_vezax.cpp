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
    ACTION_VAPORS_DIE   = -1,
    ACTION_ANIMUS_DIE   = -2,

    DATA_SMELL_SARONITE = 31813188,
    DATA_SHADOWDODGER   = 29962997
};

const Position BunnySP[2]=
{
    { 1839.449951f, 124.246002f, 341.787994f },
    { 1848.839966f, 79.6938020f, 342.462006f },
};

class boss_general_vezax : public CreatureScript
{
    public:
        boss_general_vezax() : CreatureScript("boss_general_vezax") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_VEZAX)
                , vapors(creature)
            { }

            enum
            {
                EVENT_SHADOW_CRASH_START            = 1,
                EVENT_SHADOW_CRASH_DONE             = 2,
                EVENT_SEARING_FLAMES                = 3,
                EVENT_SURGE_OF_DARKNESS             = 4,
                EVENT_MARK_OF_THE_FACELESS          = 5,
                EVENT_SARONITE_VAPORS               = 6,
                EVENT_SUMMON_SARONITE_ANIMUS_1      = 7,
                EVENT_SUMMON_SARONITE_ANIMUS_2      = 8,
                EVENT_SUMMON_SARONITE_ANIMUS_3      = 9,
                EVENT_SUMMON_SARONITE_ANIMUS_4      = 10,

                EVENT_BERSERK                       = 11,

                SPELL_AURA_OF_DESPAIR               = 62692,
                SPELL_MARK_OF_THE_FACELESS          = 63276,
                SPELL_SARONITE_BARRIER              = 63364,
                SPELL_SEARING_FLAMES                = 62661,
                SPELL_SHADOW_CRASH                  = 62660,
                SPELL_SHADOW_CRASH_HIT              = 62659,
                SPELL_SURGE_OF_DARKNESS             = 62662,
                SPELL_SUMMON_SARONITE_VAPORS        = 63081,
                SPELL_BERSERK                       = 26662,
                SPELL_SUMMON_SARONITE_ANIMUS        = 63145,
                SPELL_SUMMON_SARONITE_ANIMUS_VISUAL = 63319,
                SPELL_CORRUPTED_RAGE                = 68415,
                SPELL_CORRUPTED_WISDOM              = 64646,
                SPELL_SHAMANTIC_RAGE                = 30823,

                NPC_BUNNY                           = 33500,
                NPC_SARONITE_VAPORS                 = 33488,

                SAY_AGGRO                           = 0,
                SAY_SLAY                            = 1,
                SAY_SURGE_OF_DARKNESS               = 2,
                SAY_DEATH                           = 3,
                SAY_BERSERK                         = 4,
                SAY_HARDMODE                        = 5,
                EMOTE_SURGE_OF_DARKNESS             = 6,

                EMOTE_ANIMUS                        = 1,
                EMOTE_BARRIER                       = 2,
            };

            SummonList vapors;
            ObjectGuid bunnyGUID[2];
            uint8 vaporCount;
            bool shadowDodger;
            bool smellSaronite;
            bool animusSpawned;
            bool animusDead;

            void InitializeAI() override
            {
                Reset();

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* bunny = me->SummonCreature(NPC_BUNNY, BunnySP[i]))
                        bunnyGUID[i] = bunny->GetGUID();
            }

            void Reset() override
            {
                _Reset();
                vapors.DespawnAll();
                shadowDodger = true;
                smellSaronite = true;
                animusSpawned = false;
                animusDead = false;
                vaporCount = 0;
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTED_RAGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_AURA_OF_DESPAIR);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTED_WISDOM);

                for (uint8 i = 0; i < 2; ++i)
                {
                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[i]))
                    {
                        bunny->RemoveAllAurasOnEvade();
                        bunny->CastStop();
                    }
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_BUNNY:
                        return;
                    case NPC_SARONITE_VAPORS:
                        vapors.Summon(summoned);
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SpellHitTarget(Unit* who, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_SHADOW_CRASH_HIT && who && who->GetTypeId() == TYPEID_PLAYER)
                    shadowDodger = false;
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_SHADOWDODGER:
                        return shadowDodger ? 1 : 0;
                    case DATA_SMELL_SARONITE:
                        return animusDead ? 1 : 0;
                }

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_VAPORS_DIE:
                        smellSaronite = false;
                        break;
                    case ACTION_ANIMUS_DIE:
                        me->RemoveAurasDueToSpell(SPELL_SARONITE_BARRIER);
                        events.ScheduleEvent(EVENT_SEARING_FLAMES, urand(7000, 12000));
                        animusDead = true;
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();

                Talk(SAY_AGGRO);
                DoCast(me, SPELL_AURA_OF_DESPAIR);

                events.ScheduleEvent(EVENT_SHADOW_CRASH_START, urand(8000, 10000));
                events.ScheduleEvent(EVENT_SEARING_FLAMES, 12000);
                events.ScheduleEvent(EVENT_MARK_OF_THE_FACELESS, urand(35000, 40000));
                events.ScheduleEvent(EVENT_SARONITE_VAPORS, 30000);
                events.ScheduleEvent(EVENT_SURGE_OF_DARKNESS, 60000);
                events.ScheduleEvent(EVENT_BERSERK, 600000);

                auto const& players = me->GetMap()->GetPlayers();

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        if (player->HasSpell(SPELL_SHAMANTIC_RAGE))
                            me->CastSpell(player, SPELL_CORRUPTED_RAGE, false);
                        else if (player->getClass() == CLASS_PALADIN &&
                            (   player->HasTalent(31876, player->GetActiveSpec()) ||
                                player->HasTalent(31877, player->GetActiveSpec()) ||
                                player->HasTalent(31878, player->GetActiveSpec())
                            ))
                            me->CastSpell(player, SPELL_CORRUPTED_WISDOM, false);
                    }
                }
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                vapors.DespawnAll();
                Talk(SAY_DEATH);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_AURA_OF_DESPAIR);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTED_RAGE);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CORRUPTED_WISDOM);

                for (uint8 i = 0; i < 2; ++i)
                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[i]))
                        bunny->DespawnOrUnsummon();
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
                        case EVENT_SHADOW_CRASH_START:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, NULL, -20.f);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true);

                                if (target)
                                {
                                    me->SetTarget(target->GetGUID());
                                    DoCast(target, SPELL_SHADOW_CRASH);
                                    events.ScheduleEvent(EVENT_SHADOW_CRASH_DONE, 750);
                                }

                                events.ScheduleEvent(EVENT_SHADOW_CRASH_START, urand(8000, 12000));
                            }
                            break;
                        case EVENT_SHADOW_CRASH_DONE:
                            {
                                if (Unit* victim = me->GetVictim())
                                    me->SetTarget(victim->GetGUID());
                            }
                            break;
                        case EVENT_MARK_OF_THE_FACELESS:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true, NULL, -20.f);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.0f, true);

                                if (target)
                                    DoCast(target, SPELL_MARK_OF_THE_FACELESS);

                                events.ScheduleEvent(EVENT_MARK_OF_THE_FACELESS, urand(35000, 45000));
                            }
                            break;
                        case EVENT_SURGE_OF_DARKNESS:
                            Talk(EMOTE_SURGE_OF_DARKNESS);
                            Talk(SAY_SURGE_OF_DARKNESS);
                            DoCast(me, SPELL_SURGE_OF_DARKNESS);
                            events.ScheduleEvent(EVENT_SURGE_OF_DARKNESS, urand(50000, 70000));
                            break;
                        case EVENT_SEARING_FLAMES:
                            DoCastAOE(SPELL_SEARING_FLAMES);
                            events.ScheduleEvent(EVENT_SEARING_FLAMES, urand(14000, 17500));
                            break;
                        case EVENT_SARONITE_VAPORS:
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[0]))
                                    bunny->CastSpell((Unit*)NULL, SPELL_SUMMON_SARONITE_VAPORS, false, NULL, NULL, me->GetGUID());

                                ++vaporCount;

                                if (vaporCount == 6 && smellSaronite && !animusSpawned)
                                    events.ScheduleEvent(EVENT_SUMMON_SARONITE_ANIMUS_1, 1000);

                                if (vaporCount < 8)
                                    events.ScheduleEvent(EVENT_SARONITE_VAPORS, urand(30000, 35000));
                            }
                            break;
                        case EVENT_SUMMON_SARONITE_ANIMUS_1:
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[1]))
                                {
                                    for (auto guid : vapors)
                                    {
                                        if (Creature* vapor = ObjectAccessor::GetCreature(*me, guid))
                                        {
                                            float dist = vapor->GetExactDist(bunny);
                                            float speed = dist / 1.5f;
                                            vapor->StopMovingAndDisableMovementGenerators();
                                            vapor->GetMotionMaster()->MoveSplinePoint(*bunny, speed);
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_SUMMON_SARONITE_ANIMUS_2, 5000);
                            }
                            break;
                        case EVENT_SUMMON_SARONITE_ANIMUS_2:
                            {
                                if (!smellSaronite)
                                    return;

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[1]))
                                {
                                    if (bunny->IsAIEnabled())
                                        bunny->AI()->Talk(EMOTE_ANIMUS, ObjectGuid::Empty, false, 350);

                                    bunny->CastSpell(bunny, SPELL_SUMMON_SARONITE_ANIMUS_VISUAL, false);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_SARONITE_ANIMUS_3, 4000);
                            }
                            break;
                        case EVENT_SUMMON_SARONITE_ANIMUS_3:
                            {
                                if (!smellSaronite)
                                    return;

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[1]))
                                {
                                    if (bunny->IsAIEnabled())
                                        bunny->AI()->Talk(EMOTE_BARRIER, ObjectGuid::Empty, false, 350);

                                    bunny->CastSpell(bunny, SPELL_SUMMON_SARONITE_ANIMUS, false, NULL, NULL, me->GetGUID());
                                }

                                Talk(SAY_HARDMODE);
                                vapors.DespawnAll();
                                DoCast(me, SPELL_SARONITE_BARRIER);
                                me->AddLootMode(LOOT_MODE_HARD_MODE_1);
                                events.CancelEvent(EVENT_SEARING_FLAMES);
                                events.ScheduleEvent(EVENT_SUMMON_SARONITE_ANIMUS_4, 2000);
                            }
                            break;
                        case EVENT_SUMMON_SARONITE_ANIMUS_4:
                            {
                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, bunnyGUID[1]))
                                    bunny->RemoveAllAurasOnEvade();
                            }
                            break;
                        case EVENT_BERSERK:
                            Talk(SAY_BERSERK);
                            DoCast(me, SPELL_BERSERK);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_saronite_animus : public CreatureScript
{
    public:
        npc_saronite_animus() : CreatureScript("npc_saronite_animus") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_PROFOUND_OF_DARKNESS  = 1,

                SPELL_PROFOUND_OF_DARKNESS  = 63420,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_PROFOUND_OF_DARKNESS, 3000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (Unit* vezax = me->ToTempSummon()->GetSummoner())
                    if (vezax->IsAIEnabled())
                        vezax->GetAI()->DoAction(ACTION_ANIMUS_DIE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_PROFOUND_OF_DARKNESS)
                {
                    DoCastAOE(SPELL_PROFOUND_OF_DARKNESS, true);
                    events.ScheduleEvent(EVENT_PROFOUND_OF_DARKNESS, 3000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_saronite_vapors : public CreatureScript
{
    public:
        npc_saronite_vapors() : CreatureScript("npc_saronite_vapors") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RANDOM_MOVE       = 1,

                SPELL_SARONITE_VAPORS   = 63323,

                EMOTE_VAPORS            = 0
            };

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                SetImmuneToPullPushEffects(true);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                Talk(EMOTE_VAPORS);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                me->GetMotionMaster()->MoveRandom(30.0f);
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                DoCast(me, SPELL_SARONITE_VAPORS);
                me->DespawnOrUnsummon(35000);

                if (Unit* vezax = me->ToTempSummon()->GetSummoner())
                    if (vezax->IsAIEnabled())
                        vezax->GetAI()->DoAction(ACTION_VAPORS_DIE);
            }

            void UpdateAI(uint32 diff) override { }
        };
};

class spell_general_vezax_mark_of_the_faceless : public SpellScriptLoader
{
    public:
        spell_general_vezax_mark_of_the_faceless() : SpellScriptLoader("spell_general_vezax_mark_of_the_faceless") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_MARK_OF_THE_FACELESS_DAMAGE = 63278,
            };

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                if (Unit* caster = GetCaster())
                    caster->CastCustomSpell(SPELL_MARK_OF_THE_FACELESS_DAMAGE, SPELLVALUE_BASE_POINT1, aurEff->GetAmount(), GetTarget(), true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_general_vezax_mark_of_the_faceless_leech : public SpellScriptLoader
{
    public:
        spell_general_vezax_mark_of_the_faceless_leech() : SpellScriptLoader("spell_general_vezax_mark_of_the_faceless_leech") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove(GetExplTargetWorldObject());

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_1, TARGET_UNIT_DEST_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_general_vezax_saronite_vapors : public SpellScriptLoader
{
    public:
        spell_general_vezax_saronite_vapors() : SpellScriptLoader("spell_general_vezax_saronite_vapors") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SARONITE_VAPORS_ENERGIZE  = 63337,
                SPELL_SARONITE_VAPORS_DAMAGE    = 63338,
            };

            void HandleEffectApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                {
                    int32 mana = int32(aurEff->GetAmount() * std::pow(2.0f, GetStackAmount())); // mana restore - bp * 2^stackamount
                    int32 damage = mana * 2;
                    caster->CastCustomSpell(GetTarget(), SPELL_SARONITE_VAPORS_ENERGIZE, &mana, NULL, NULL, true);
                    caster->CastCustomSpell(GetTarget(), SPELL_SARONITE_VAPORS_DAMAGE, &damage, NULL, NULL, true);
                }
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleEffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_shadowdodger : public AchievementCriteriaScript
{
    public:
        achievement_shadowdodger() : AchievementCriteriaScript("achievement_shadowdodger") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_SHADOWDODGER);
        }
};

class achievement_smell_saronite : public AchievementCriteriaScript
{
    public:
        achievement_smell_saronite() : AchievementCriteriaScript("achievement_smell_saronite") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(DATA_SMELL_SARONITE);
        }
};

void AddSC_boss_general_vezax()
{
    new boss_general_vezax();
    new npc_saronite_animus();
    new npc_saronite_vapors();

    new spell_general_vezax_mark_of_the_faceless();
    new spell_general_vezax_mark_of_the_faceless_leech();
    new spell_general_vezax_saronite_vapors();

    new achievement_shadowdodger();
    new achievement_smell_saronite();
}
