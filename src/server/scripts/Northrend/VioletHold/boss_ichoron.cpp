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

#include "ScriptedCreature.h"
#include "violet_hold.h"

enum
{
    ACTION_WATER_GLOBULE_HIT            = 1,
    ACTION_PROTECTIVE_BUBBLE_SHATTERED  = 2,
    ACTION_DRAINED                      = 3,

    DATA_DEHYDRATION                    = 1
};

class boss_ichoron : public CreatureScript
{
    public:
        boss_ichoron() : CreatureScript("boss_ichoron") { }

    private:
        struct boss_ichoronAI : public BossAI
        {
            boss_ichoronAI(Creature* creature) : BossAI(creature, DATA_ICHORON) { }

            enum
            {
                EVENT_WATER_BOLT_VOLLEY     = 1,
                EVENT_WATER_BLAST           = 2,

                SPELL_WATER_BLAST           = 54237,
                SPELL_WATER_BOLT_VOLLEY     = 54241,
                SPELL_SPLATTER              = 54259,
                SPELL_PROTECTIVE_BUBBLE     = 54306,
                SPELL_FRENZY                = 54312,
                SPELL_BURST                 = 54379,
                SPELL_DRAINED               = 59820,
                SPELL_THREAT_PROC           = 61732,
                SPELL_SHRINK                = 54297,

                SPELL_WATER_GLOBULE_VISUAL  = 54260,

                SAY_AGGRO                   = 0,
                SAY_SLAY                    = 1,
                SAY_DEATH                   = 2,
                SAY_SPAWN                   = 3,
                SAY_ENRAGE                  = 4,
                SAY_SHATTER                 = 5,
                SAY_BUBBLE                  = 6,
                EMOTE_SHATTER               = 7,
            };

            bool isFrenzy;
            bool dehydration;

            void Reset() override
            {
                _Reset();
                isFrenzy = false;
                dehydration = true;
                DoCast(me, SPELL_THREAT_PROC, true);
            }

            void JustReachedHome() override
            {
                instance->SetData(DATA_HANDLE_CELLS, DATA_ICHORON);
            }

            void DoAction(int32 actionId) override
            {
                switch (actionId)
                {
                    case ACTION_WATER_GLOBULE_HIT:
                        {
                            if (!me->IsAlive())
                                break;

                            me->ModifyHealth(int32(me->CountPctFromMaxHealth(3)));
                            dehydration = false;
                        }
                        break;
                    case ACTION_PROTECTIVE_BUBBLE_SHATTERED:
                        {
                            Talk(SAY_SHATTER);
                            Talk(EMOTE_SHATTER);

                            DoCastAOE(SPELL_SPLATTER, true);
                            DoCastAOE(SPELL_BURST, true);
                            DoCast(me, SPELL_DRAINED, true);

                            uint32 damage = me->CountPctFromMaxHealth(30);
                            me->LowerPlayerDamageReq(damage);
                            me->ModifyHealth(-std::min<int32>(damage, me->GetHealth() - 1));

                            events.DelayEvents(15000);
                        }
                        break;
                    case ACTION_DRAINED:
                        {
                            if (HealthAbovePct(30))
                            {
                                Talk(SAY_BUBBLE);
                                DoCast(me, SPELL_PROTECTIVE_BUBBLE, true);
                            }
                        }
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_DEHYDRATION)
                    return dehydration ? 1 : 0;

                return 0;
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);

                if (summon->GetEntry() == NPC_ICHOR_GLOBULE)
                    DoCast(summon, SPELL_WATER_GLOBULE_VISUAL);
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                BossAI::SummonedCreatureDespawn(summon);

                if (summons.empty())
                    me->RemoveAurasDueToSpell(SPELL_DRAINED, ObjectGuid::Empty, 0, AURA_REMOVE_BY_EXPIRE);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                DoCast(me, SPELL_SHRINK);
                DoCast(me, SPELL_PROTECTIVE_BUBBLE);
                events.ScheduleEvent(EVENT_WATER_BOLT_VOLLEY, urand(10000, 15000));
                events.ScheduleEvent(EVENT_WATER_BLAST, urand(6000, 9000));
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (!isFrenzy && HealthBelowPct(25) && !me->HasAura(SPELL_DRAINED))
                {
                    Talk(SAY_ENRAGE);
                    DoCast(me, SPELL_FRENZY, true);
                    isFrenzy = true;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WATER_BOLT_VOLLEY:
                            DoCastAOE(SPELL_WATER_BOLT_VOLLEY);
                            events.Repeat(10000, 15000);
                            break;
                        case EVENT_WATER_BLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f))
                                    DoCast(target, SPELL_WATER_BLAST);

                                events.Repeat(6000, 9000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<boss_ichoronAI>(creature);
        }
};

class npc_ichor_globule : public CreatureScript
{
    public:
        npc_ichor_globule() : CreatureScript("npc_ichor_globule") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_WATER_GLOBULE_VISUAL      = 54260,
                SPELL_WATER_GLOBULE_TRANSFORM   = 54268,

                SPELL_MERGE                     = 54269,
                SPELL_SPLASH                    = 59516,
            };

            bool splashed;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                splashed = false;
            }

            void SpellHit(Unit* caster, SpellInfo const* spellInfo) override
            {
                if (spellInfo->Id == SPELL_WATER_GLOBULE_VISUAL)
                {
                    DoCast(me, SPELL_WATER_GLOBULE_TRANSFORM);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->GetMotionMaster()->MoveFollow(caster, 0.0f, 0.0f);
                }
            }

            void MovementInform(uint32 type, uint32 id) override
            {
                if (type != FOLLOW_MOTION_TYPE)
                    return;

                InstanceScript* instance = me->GetInstanceScript();

                if (!instance || instance->GetObjectGuid(DATA_ICHORON).GetCounter() != id)
                    return;

                me->CastSpell(me, SPELL_MERGE);
                me->DespawnOrUnsummon(1);
            }

            // on retail spell casted on a creature's death are not casted after death but keeping mob at 1 health, casting it and then letting the mob die.
            // this feature should be still implemented
            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!splashed && damage >= me->GetHealth())
                {
                    DoCastAOE(SPELL_SPLASH);
                    splashed = true;
                }
            }

            void UpdateAI(uint32 /*diff*/) override { }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

// 59820 - Drained
class spell_ichoron_drained : public SpellScriptLoader
{
    public:
        spell_ichoron_drained() : SpellScriptLoader("spell_ichoron_drained") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                return GetOwner()->GetEntry() == NPC_ICHORON || GetOwner()->GetEntry() == NPC_DUMMY_ICHORON;
            }

            void HandleApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_UNK_31);
                GetTarget()->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                GetTarget()->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_UNK_31);
                GetTarget()->RemoveFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);

                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (GetTarget()->IsAIEnabled())
                        GetTarget()->GetAI()->DoAction(ACTION_DRAINED);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::HandleApply, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 54269 - Merge
class spell_ichoron_merge : public SpellScriptLoader
{
    public:
        spell_ichoron_merge() : SpellScriptLoader("spell_ichoron_merge") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SHRINK = 54297,
            };

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Creature* target = GetHitCreature())
                {
                    if (Aura* aura = target->GetAura(SPELL_SHRINK))
                        aura->ModStackAmount(-1);

                    target->AI()->DoAction(ACTION_WATER_GLOBULE_HIT);
                }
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

// 54306 - Protective Bubble
class spell_ichoron_protective_bubble : public SpellScriptLoader
{
    public:
        spell_ichoron_protective_bubble() : SpellScriptLoader("spell_ichoron_protective_bubble") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            bool Load() override
            {
                return GetOwner()->GetEntry() == NPC_ICHORON || GetOwner()->GetEntry() == NPC_DUMMY_ICHORON;
            }

            void HandleShatter(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                //if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_ENEMY_SPELL)
                if (GetAura()->GetCharges() <= 1)
                    if (GetTarget()->IsAIEnabled())
                        GetTarget()->GetAI()->DoAction(ACTION_PROTECTIVE_BUBBLE_SHATTERED);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleShatter, EFFECT_0, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 54259 - Splatter
class spell_ichoron_splatter : public SpellScriptLoader
{
    public:
        spell_ichoron_splatter() : SpellScriptLoader("spell_ichoron_splatter") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SHRINK                    = 54297,

                SPELL_WATER_GLOBULE_SUMMON_1    = 54258,
                SPELL_WATER_GLOBULE_SUMMON_2    = 54264,
                SPELL_WATER_GLOBULE_SUMMON_3    = 54265,
                SPELL_WATER_GLOBULE_SUMMON_4    = 54266,
                SPELL_WATER_GLOBULE_SUMMON_5    = 54267,
            };

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                GetTarget()->CastSpell((Unit*)0, RAND(SPELL_WATER_GLOBULE_SUMMON_1, SPELL_WATER_GLOBULE_SUMMON_2, SPELL_WATER_GLOBULE_SUMMON_3, SPELL_WATER_GLOBULE_SUMMON_4, SPELL_WATER_GLOBULE_SUMMON_5), true);
            }

            void HandleRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                    if (Aura* aura = GetTarget()->GetAura(SPELL_SHRINK))
                        aura->ModStackAmount(10);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::HandleRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievementdehydration : public AchievementCriteriaScript
{
    public:
        achievementdehydration() : AchievementCriteriaScript("achievementdehydration") { }

    private:
        bool OnCheck(uint32 criteriaId, uint64 miscValue1, Player* source, Unit* target) override
        {
            if (!target)
                return false;

            if (Creature* Ichoron = target->ToCreature())
                if (Ichoron->AI()->GetData(DATA_DEHYDRATION))
                    return true;

            return false;
        }
};

void AddSC_boss_ichoron()
{
    new boss_ichoron();
    new npc_ichor_globule();

    new spell_ichoron_drained();
    new spell_ichoron_merge();
    new spell_ichoron_protective_bubble();
    new spell_ichoron_splatter();

    new achievementdehydration();
}
