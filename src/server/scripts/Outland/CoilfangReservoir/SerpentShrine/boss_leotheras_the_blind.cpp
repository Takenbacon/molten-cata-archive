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

enum
{
    TYPE_ATTACKER   = 100,
};

const Position SpellbinderSP[3] =
{
    { 385.1583f, -441.5967f, 29.61213f, 2.810055f },
    { 369.2343f, -446.4726f, 29.60204f, 0.820574f },
    { 373.2192f, -429.1478f, 29.60642f, 5.049488f },
};

class boss_leotheras_the_blind : public CreatureScript
{
    public:
        boss_leotheras_the_blind() : CreatureScript("boss_leotheras_the_blind") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_LEOTHERAS_THE_BLIND) { }

            enum
            {
                EVENT_WHIRLWIND                 = 1,
                EVENT_WHIRLWIND_CHANGE_TARGET   = 2,
                EVENT_WHIRLWIND_DONE            = 3,
                EVENT_ELF_FORM                  = 4,
                EVENT_DEMON_FORM                = 5,
                EVENT_CHAOS_BLAST               = 6,
                EVENT_INNER_DEMONS              = 7,

                SPELL_WHIRLWIND                 = 37640,
                SPELL_CHAOS_BLAST               = 37674,
                SPELL_BERSERK                   = 26662,
                SPELL_INSIDIOUS_WHISPER         = 37676,
                SPELL_BANISH_BEAM               = 37626,
                SPELL_BANISH                    = 32567,
                SPELL_CLEAR_CONSUMING_MADNESS   = 37750,

                SAY_AGGRO                       = 0,
                SAY_SWITCH_TO_DEMON             = 1,
                SAY_INNER_DEMONS                = 2,
                SAY_DEMON_SLAY                  = 3,
                SAY_NIGHTELF_SLAY               = 4,
                SAY_FINAL_FORM                  = 5,
                SAY_FREE                        = 6,
                SAY_DEATH                       = 7,

                MODEL_DEMON                     = 20125,
                MODEL_NIGHTELF                  = 20514,

                NPC_DEMON_FORM                  = 21875,
                NPC_SPELLBINDER                 = 21806,

                ACTION_START_FIGHT              = 1,
                ACTION_BERSERK                  = 2,
            };

            uint8 banishBreaked;
            bool demonForm;
            bool finalForm;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();

                banishBreaked = 0;
                demonForm = false;
                finalForm = false;

                SetCombatMovement(true);
                me->LoadEquipment();
                me->RestoreDisplayId();
                me->SetReactState(REACT_PASSIVE);
                me->SetStandState(UNIT_STAND_STATE_KNEEL);
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_ALL, false);
                me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 3; ++i)
                    if (Creature* binder = me->SummonCreature(NPC_SPELLBINDER, SpellbinderSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        binder->CastSpell(me, SPELL_BANISH_BEAM, false);

                me->CastSpell(me, SPELL_BANISH, false);
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_ALL, true);
            }

            void EnterEvadeMode() override
            {
                me->CastSpell((Unit*)NULL, SPELL_CLEAR_CONSUMING_MADNESS, false);
                BossAI::EnterEvadeMode();
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                if (summoned->GetEntry() == NPC_SPELLBINDER)
                {
                    ++banishBreaked;

                    if (banishBreaked == 3)
                    {
                        Talk(SAY_AGGRO);
                        me->RemoveAura(SPELL_BANISH);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_ALL, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_WHIRLWIND, 12000);
                        events.ScheduleEvent(EVENT_DEMON_FORM, 45000);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_BERSERK:
                        DoCast(me, SPELL_BERSERK);
                        break;
                }
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_ATTACKER)
                {
                    if (me->IsInCombat())
                        return;

                    me->SetInCombatWithZone();

                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        for (auto guid : summons)
                        {
                            if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                            {
                                minion->CombatStart(target);
                                minion->AddThreat(target, 0.f);
                            }
                        }
                    }
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(demonForm ? SAY_DEMON_SLAY : SAY_NIGHTELF_SLAY);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->CastSpell((Unit*)NULL, SPELL_CLEAR_CONSUMING_MADNESS, false);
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
                        case EVENT_ELF_FORM:
                            me->CastSpell(me, 24085, false);
                            me->RestoreDisplayId();
                            me->LoadEquipment();
                            SetCombatMovement(true);
                            demonForm = false;
                            AttackStart(me->GetVictim());
                            events.Reset();
                            events.ScheduleEvent(EVENT_WHIRLWIND, 12000);
                            events.ScheduleEvent(EVENT_DEMON_FORM, 45000);
                            break;
                        case EVENT_WHIRLWIND:
                            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                            DoCast(SPELL_WHIRLWIND);
                            events.ScheduleEvent(EVENT_WHIRLWIND_CHANGE_TARGET, 2000);
                            events.ScheduleEvent(EVENT_WHIRLWIND_DONE, 12000);
                            break;
                        case EVENT_WHIRLWIND_CHANGE_TARGET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100.f, true))
                                {
                                    me->getThreatManager().resetAllAggro();
                                    me->AddThreat(target, std::numeric_limits<float>::max());
                                    AttackStart(target);
                                }

                                events.ScheduleEvent(EVENT_WHIRLWIND_CHANGE_TARGET, 2000);
                            }
                            break;
                        case EVENT_WHIRLWIND_DONE:
                            me->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, false);
                            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, false);
                            me->getThreatManager().resetAllAggro();
                            events.CancelEvent(EVENT_WHIRLWIND_CHANGE_TARGET);
                            events.ScheduleEvent(EVENT_WHIRLWIND, 15000);
                            break;
                        case EVENT_DEMON_FORM:
                            {
                                if (Aura* aura = me->GetAura(SPELL_WHIRLWIND))
                                {
                                    events.ScheduleEvent(EVENT_DEMON_FORM, aura->GetDuration() + 1000);
                                    return;
                                }

                                Talk(SAY_SWITCH_TO_DEMON);
                                demonForm = true;
                                me->CastSpell(me, 24085, false);
                                me->SetDisplayId(MODEL_DEMON);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID, 0);
                                me->SetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID + 1, 0);
                                me->getThreatManager().resetAllAggro();
                                SetCombatMovement(false);
                                me->StopMovingAndDisableMovementGenerators();
                                events.Reset();
                                events.ScheduleEvent(EVENT_CHAOS_BLAST, 1000);
                                events.ScheduleEvent(EVENT_INNER_DEMONS, 30000);
                                events.ScheduleEvent(EVENT_ELF_FORM, 60000);
                            }
                            break;
                        case EVENT_CHAOS_BLAST:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (me->IsWithinDist(victim, 40.f))
                                    {
                                        if (me->isMoving())
                                            me->StopMoving();

                                        me->CastSpell(victim, SPELL_CHAOS_BLAST, false);
                                    }
                                    else
                                    {
                                        float x, y, z;
                                        victim->GetNearPoint2D(x, y, 10.f, victim->GetAngle(me));
                                        z = victim->GetMap()->GetHeight(x, y, victim->GetPositionZ());
                                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, victim);
                                        events.ScheduleEvent(EVENT_CHAOS_BLAST, 500);
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHAOS_BLAST, 2000);
                            }
                            break;
                        case EVENT_INNER_DEMONS:
                            Talk(SAY_INNER_DEMONS);
                            DoCastAOE(SPELL_INSIDIOUS_WHISPER);
                            break;
                    }
                }

                if (!demonForm)
                {
                    if (!finalForm && HealthBelowPct(15))
                    {
                        finalForm = true;
                        Talk(SAY_FINAL_FORM);
                        me->SummonCreature(NPC_DEMON_FORM, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 5000);
                    }

                    DoMeleeAttackIfReady();
                }
            }
        };
};

class boss_shadow_of_leotheras : public CreatureScript
{
    public:
        boss_shadow_of_leotheras() : CreatureScript("boss_shadow_of_leotheras") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHAOS_BLAST       = 1,

                SPELL_CHAOS_BLAST       = 37674,

                SAY_DEMON_SLAY          = 3,
                SAY_FREE                = 6,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
            }

            void Reset() override
            {
                events.Reset();
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_DEMON_SLAY);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_FREE);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_CHAOS_BLAST)
                {
                    if (Unit* victim = me->GetVictim())
                    {
                        if (me->IsWithinDist(victim, 40.f))
                        {
                            if (me->isMoving())
                                me->StopMoving();

                            me->CastSpell(victim, SPELL_CHAOS_BLAST, false);
                        }
                        else
                        {
                            float x, y, z;
                            victim->GetNearPoint2D(x, y, 10.f, victim->GetAngle(me));
                            z = victim->GetMap()->GetHeight(x, y, victim->GetPositionZ());
                            me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, victim);
                            events.ScheduleEvent(EVENT_CHAOS_BLAST, 500);
                            return;
                        }
                    }

                    events.ScheduleEvent(EVENT_CHAOS_BLAST, 2000);
                }
            }
        };
};

class npc_leotheras_greyheart_spellbinder : public CreatureScript
{
    public:
        npc_leotheras_greyheart_spellbinder() : CreatureScript("npc_leotheras_greyheart_spellbinder") { }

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
                EVENT_EARTHSHOCK    = 1,
                EVENT_MINDBLAST     = 2,

                SPELL_EARTHSHOCK    = 39076,
                SPELL_MINDBLAST     = 37531,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->SetGUID(who->GetGUID(), TYPE_ATTACKER);

                me->CastStop();
                events.ScheduleEvent(EVENT_EARTHSHOCK, urand(3000, 8000));
                events.ScheduleEvent(EVENT_MINDBLAST, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_EARTHSHOCK:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (victim->HasUnitState(UNIT_STATE_CASTING))
                                    {
                                        DoCast(victim, SPELL_EARTHSHOCK);
                                        events.ScheduleEvent(EVENT_EARTHSHOCK, urand(8000, 15000));
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_EARTHSHOCK, 1000);
                            }
                            break;
                        case EVENT_MINDBLAST:
                            DoCastVictim(SPELL_MINDBLAST);
                            events.ScheduleEvent(EVENT_MINDBLAST, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_leotheras_inner_demon : public CreatureScript
{
    public:
        npc_leotheras_inner_demon() : CreatureScript("npc_leotheras_inner_demon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_INSIDIOUS_WHISPER = 37676,
                SPELL_DEMONIC_ALIGNMENT = 37713,
                SPELL_SHADOWBOLT        = 39309,
                SPELL_SOUL_LINK         = 37716,
            };

            uint32 ShadowBolt_Timer;

            void Reset() override
            {
                ShadowBolt_Timer = 10000;
                DoCast(me, SPELL_SOUL_LINK);
                DoCast(me, SPELL_DEMONIC_ALIGNMENT);
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Unit* seer = ObjectAccessor::GetUnit(*me, me->GetSeerGUID()))
                    seer->RemoveAurasDueToSpell(SPELL_INSIDIOUS_WHISPER);
            }

            void EnterCombat(Unit* /*who*/) override
            {
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (ShadowBolt_Timer <= diff)
                {
                    DoCastVictim(SPELL_SHADOWBOLT, false);
                    ShadowBolt_Timer = 10000;
                } else ShadowBolt_Timer -= diff;

               DoMeleeAttackIfReady();
            }
        };
};

class spell_leotheras_chaos_blast : public SpellScriptLoader
{
    public:
        spell_leotheras_chaos_blast() : SpellScriptLoader("spell_leotheras_chaos_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_CHAOS_BLAST = 37675
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    int32 basepoints0 = 100;
                    caster->CastCustomSpell(target, SPELL_CHAOS_BLAST, &basepoints0, NULL, NULL, true);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_leotheras_insidious_whisper : public SpellScriptLoader
{
    public:
        spell_leotheras_insidious_whisper() : SpellScriptLoader("spell_leotheras_insidious_whisper") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void SelectTarget(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));

                if (targets.size() > 5)
                    Trinity::Containers::RandomResizeList(targets, 5);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_CONSUMING_MADNESS = 37749,

                NPC_INNER_DEMON         = 21857,
            };

            ObjectGuid demonGUID;

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    Position pos = target->GetRandomNearPosition(10.f);

                    if (Creature* demon = caster->SummonCreature(NPC_INNER_DEMON, pos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                    {
                        demonGUID = demon->GetGUID();
                        demon->SetCustomVisibility(CUSTOM_VISIBILITY_SEER, target->GetGUID());
                        demon->CombatStart(target);
                        demon->AddThreat(target, 0.f);
                    }
                }
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() == AURA_REMOVE_BY_EXPIRE)
                {
                    Unit* target = GetTarget();
                    Unit* caster = GetCaster();

                    if (target && caster)
                    {
                        caster->CastSpell(target, SPELL_CONSUMING_MADNESS, false);

                        if (Creature* demon = ObjectAccessor::GetCreature(*target, demonGUID))
                            demon->DespawnOrUnsummon();
                    }
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_leotheras_demon_link : public SpellScriptLoader
{
    public:
        spell_leotheras_demon_link() : SpellScriptLoader("spell_leotheras_demon_link") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                    if (Creature* demon = target->ToCreature())
                        if (Unit* seer = ObjectAccessor::GetUnit(*demon, demon->GetSeerGUID()))
                            demon->CastSpell(seer, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_leotheras_clear_consuming_madness : public SpellScriptLoader
{
    public:
        spell_leotheras_clear_consuming_madness() : SpellScriptLoader("spell_leotheras_clear_consuming_madness") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_CONSUMING_MADNESS = 37749,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->RemoveAura(SPELL_CONSUMING_MADNESS);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_leotheras_the_blind()
{
    new boss_leotheras_the_blind();
    new boss_shadow_of_leotheras();
    new npc_leotheras_greyheart_spellbinder();
    new npc_leotheras_inner_demon();

    new spell_leotheras_chaos_blast();
    new spell_leotheras_insidious_whisper();
    new spell_leotheras_demon_link();
    new spell_leotheras_clear_consuming_madness();
}
