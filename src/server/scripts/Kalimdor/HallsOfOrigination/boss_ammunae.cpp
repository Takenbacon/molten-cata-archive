#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "halls_of_origination.h"

enum
{
    ACTION_GROW = 1,
};

class boss_ammunae : public CreatureScript
{
    public:
        boss_ammunae() : CreatureScript("boss_ammunae") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_AMMUNAE) { }

            enum
            {
                EVENT_SUMMON_SEEDLING_POD           = 1,
                EVENT_SUMMON_BLOODPETAL_BLOSSOM     = 2,
                EVENT_SUMMON_SPORE                  = 3,
                EVENT_CONSUME_LIFE_ENERGY           = 4,
                EVENT_WITHER                        = 5,

                SPELL_CONSUME_LIFE_ENERGY_SCRIPT    = 75725,
                SPELL_WITHER                        = 76043,
                SPELL_BLOODPETAL_BLOOM_STATE        = 75770,
                SPELL_SUMMON_BLOODPETAL_BLOSSOM     = 75774,
                SPELL_RAMPANT_GROWTH                = 75790,
                SPELL_ZERO_POWER                    = 87239,

                NPC_SEEDLING_POD                    = 40550,
                NPC_SPORE                           = 40585,

                AMMUNAE_YELL_DIED                   = 0,
                AMMUNAE_YELL_START                  = 1,
                AMMUNAE_YELL_EVENT                  = 2,
                AMMUNAE_YELL_KILL_PLAYER            = 3,
            };

            void Reset()
            {
                _Reset();
                me->CastSpell(me, SPELL_ZERO_POWER, false);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(AMMUNAE_YELL_START);
                events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, 2000);
                events.ScheduleEvent(EVENT_SUMMON_BLOODPETAL_BLOSSOM, urand(10000, 25000));
                events.ScheduleEvent(EVENT_SUMMON_SPORE, urand(10000, 30000));
                events.ScheduleEvent(EVENT_CONSUME_LIFE_ENERGY, 2000);
                events.ScheduleEvent(EVENT_WITHER, urand(5000, 10000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_GROW)
                {
                    me->CastSpell(me, SPELL_RAMPANT_GROWTH, false);
                    Talk(AMMUNAE_YELL_EVENT);
                }
            }

            void JustDied(Unit* /*who*/)
            {
                _JustDied();
                Talk(AMMUNAE_YELL_DIED);
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(AMMUNAE_YELL_KILL_PLAYER);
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
                        case EVENT_SUMMON_SEEDLING_POD:
                        {
                             events.ScheduleEvent(EVENT_SUMMON_SEEDLING_POD, urand(5000, 10000));
                             float x, y, z, angle, dist;
                             angle = frand(0.0f, M_PI);
                             dist = frand(3.0f, 14.0f);
                             z = me->GetPositionZ();
                             me->GetNearPoint2D(x, y, dist, angle);
                             me->SummonCreature(NPC_SEEDLING_POD, x, y, z, 0.0f, TEMPSUMMON_CORPSE_DESPAWN, 0);
                        }
                            break;
                        case EVENT_SUMMON_BLOODPETAL_BLOSSOM:
                            me->CastSpell(me, SPELL_SUMMON_BLOODPETAL_BLOSSOM, false);
                            events.ScheduleEvent(EVENT_SUMMON_BLOODPETAL_BLOSSOM, urand(15000, 45000));
                            break;
                        case EVENT_SUMMON_SPORE:
                        {
                             Position pos;
                             me->GetPosition(&pos);
                             me->SummonCreature(NPC_SPORE, pos);
                             events.ScheduleEvent(EVENT_SUMMON_SPORE, urand(10000, 30000));
                        }
                            break;
                        case EVENT_CONSUME_LIFE_ENERGY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_CONSUME_LIFE_ENERGY_SCRIPT, false);

                                events.ScheduleEvent(EVENT_CONSUME_LIFE_ENERGY, urand(15000, 21000));
                            }
                            break;
                        case EVENT_WITHER:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                    me->CastSpell(target, SPELL_WITHER, false);

                                events.ScheduleEvent(EVENT_WITHER, urand(15000, 21000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ammunae_seedling_pod : public CreatureScript
{
    public:
        npc_ammunae_seedling_pod() : CreatureScript("npc_ammunae_seedling_pod") { }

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
                SPELL_ENERGIZE              = 75657,
                SPELL_ENERGIZING_GROWTH     = 75624,
                SPELL_ENERGIZING_GROWTH_H   = 89123,
            };

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetInCombatWithZone();
                Reset();
            }

            void Reset()
            {
                me->CastSpell(me, SPELL_ENERGIZING_GROWTH, false);
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->SetUInt64Value(UNIT_FIELD_CHANNEL_OBJECT, summoner->GetGUID());
                me->SetUInt32Value(UNIT_CHANNEL_SPELL, SPELL_ENERGIZE);

                if (Aura* aur = summoner->GetAura(SPELL_ENERGIZE))
                    aur->ModStackAmount(1);
                else
                    summoner->AddAura(SPELL_ENERGIZE, summoner);
            }

            void JustDied(Unit* /*killer*/)
            {
                if (TempSummon* summon = me->ToTempSummon())
                    if (Unit* summoner = summon->GetSummoner())
                        summoner->RemoveAuraFromStack(SPELL_ENERGIZE);
            }
        };
};

class npc_ammunae_bloodpetal_blossom : public CreatureScript
{
    public:
        npc_ammunae_bloodpetal_blossom() : CreatureScript("npc_ammunae_bloodpetal_blossom") { }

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
                EVENT_GROWTH                    = 1,
                EVENT_EMERGE                    = 2,
                EVENT_THORN_SLASH               = 3,

                SPELL_BLOODPETAL_BLOSSOM        = 75768,
                SPELL_SUBMERGE                  = 76486,
                SPELL_EMERGE                    = 76485,
                SPELL_THORN_SLASH               = 76044,

                NPC_BLOODPETAL_BLOSSOM_VISUAL   = 40622,
            };

            EventMap events;

            void InitializeAI()
            {
                if (Creature* blossom = me->SummonCreature(NPC_BLOODPETAL_BLOSSOM_VISUAL, *me, TEMPSUMMON_TIMED_DESPAWN, 2000))
                    blossom->CastSpell(blossom, 75770, false);

                me->SetInCombatWithZone();
                me->SetFloatValue(OBJECT_FIELD_SCALE_X, 0.1f);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, SPELL_BLOODPETAL_BLOSSOM, false);
                me->CastSpell(me, SPELL_SUBMERGE, false);
                events.ScheduleEvent(EVENT_GROWTH, 1000);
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
                        case EVENT_GROWTH:
                            me->SetFloatValue(OBJECT_FIELD_SCALE_X, 1.0f);
                            events.ScheduleEvent(EVENT_EMERGE, 2000);
                            break;
                        case EVENT_EMERGE:
                            me->RemoveAura(SPELL_SUBMERGE);
                            me->CastSpell(me, SPELL_EMERGE, false);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_THORN_SLASH, 3000);
                            break;
                        case EVENT_THORN_SLASH:
                            me->CastSpell(me->GetVictim(), SPELL_THORN_SLASH, false);
                            events.ScheduleEvent(EVENT_THORN_SLASH, urand(3000, 5000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ammunae_bloodpetal_sprout : public CreatureScript
{
    public:
        npc_ammunae_bloodpetal_sprout() : CreatureScript("npc_ammunae_bloodpetal_sprout") { }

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
                EVENT_CHANGE_TARGET             = 1,
                EVENT_EMERGE                    = 2,

                SPELL_BLOODPETAL_BLOSSOM        = 75768,
                SPELL_SUBMERGE                  = 76486,
                SPELL_EMERGE                    = 76485,
                SPELL_SUMMON_BLOODPETAL_SPROUT  = 75795,
                SPELL_FIXATE                    = 73686,

                NPC_BLOODPETAL_BLOSSOM_VISUAL   = 40622,
            };

            EventMap events;

            void InitializeAI()
            {
                if (Creature* blossom = me->SummonCreature(NPC_BLOODPETAL_BLOSSOM_VISUAL, *me, TEMPSUMMON_TIMED_DESPAWN, 2000))
                    blossom->CastSpell(blossom, 75770, false);

                me->SetInCombatWithZone();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->CastSpell(me, SPELL_SUMMON_BLOODPETAL_SPROUT, false);
                me->CastSpell(me, SPELL_SUBMERGE, false);
                events.ScheduleEvent(EVENT_EMERGE, 1500);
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
                        case EVENT_EMERGE:
                            me->RemoveAura(SPELL_SUBMERGE);
                            me->CastSpell(me, SPELL_EMERGE, false);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_CHANGE_TARGET, 3000);
                            break;
                        case EVENT_CHANGE_TARGET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 40.0f, true))
                                    me->CastSpell(target, SPELL_FIXATE, false);

                                events.ScheduleEvent(EVENT_CHANGE_TARGET, urand(3000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ammunae_spore : public CreatureScript
{
    public:
        npc_ammunae_spore() : CreatureScript("npc_ammunae_spore") { }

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
                SPELL_SPORE_CLOUD = 75701,
            };

            void InitializeAI()
            {
                me->SetInCombatWithZone();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = 0;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->SetReactState(REACT_PASSIVE);
                    me->RemoveAllAuras();
                    AttackStop();
                    me->SetHealth(0);
                    me->CastSpell(me, SPELL_SPORE_CLOUD, false);
                }
            }

            void UpdateAI(uint32 /*diff*/)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class spell_ammunae_summon_blossom : public SpellScriptLoader
{
    public:
        spell_ammunae_summon_blossom() : SpellScriptLoader("spell_ammunae_summon_blossom") { }

    private:
        enum
        {
            SPELL_ENERGIZING_GROWTH     = 75624,
            SPELL_ENERGIZING_GROWTH_H   = 89123,

            NPC_BLOODPETAL_BLOSSOM      = 40620,
            NPC_BLOODPETAL_SPROUT       = 40630,
        };

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void FilterTargets(WorldObjectList& targetList)
            {
                for (WorldObjectList::iterator itr = targetList.begin() ; itr != targetList.end(); )
                {
                    if (Unit* target = (*itr)->ToUnit())
                    {
                        if (target->HasAura(SPELL_ENERGIZING_GROWTH) || target->HasAura(SPELL_ENERGIZING_GROWTH_H))
                        {
                            ++itr;
                            continue;
                        }
                    }

                    itr = targetList.erase(itr);
                }
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                if (Creature* pod = target->ToCreature())
                {
                    Position pos;
                    pod->GetPosition(&pos);
                    pod->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    pod->Kill(pod);
                    caster->SummonCreature(GetSpellInfo()->Id == 75774 ? NPC_BLOODPETAL_BLOSSOM : NPC_BLOODPETAL_SPROUT, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT);
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ammunae_fixate : public SpellScriptLoader
{
    public:
        spell_ammunae_fixate() : SpellScriptLoader("spell_ammunae_fixate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TauntCaster(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[0].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::TauntCaster, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ammunae_consume_life_energy : public SpellScriptLoader
{
    public:
        spell_ammunae_consume_life_energy() : SpellScriptLoader("spell_ammunae_consume_life_energy") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                enum
                {
                    SPELL_CONSUME_LIFE_ENERGY           = 75718,
                    SPELL_CONSUME_LIFE_ENERGY_DAMAGE    = 79767,
                    SPELL_CONSUME_LIFE_ENERGY_PERIODIC  = 75665,
                };

                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                uint32 spell_entry = target->getPowerType() == POWER_MANA ? SPELL_CONSUME_LIFE_ENERGY : SPELL_CONSUME_LIFE_ENERGY_DAMAGE;
                caster->CastSpell(caster, SPELL_CONSUME_LIFE_ENERGY_PERIODIC, false);
                caster->CastSpell(target, spell_entry, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_ammunae_consume_life_energy_aura : public SpellScriptLoader
{
    public:
        spell_ammunae_consume_life_energy_aura() : SpellScriptLoader("spell_ammunae_consume_life_energy_aura") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void ExtraEffect(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_GROW);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::ExtraEffect, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_ammunae()
{
    new boss_ammunae();
    new npc_ammunae_seedling_pod();
    new npc_ammunae_bloodpetal_blossom();
    new npc_ammunae_bloodpetal_sprout();
    new npc_ammunae_spore();

    new spell_ammunae_summon_blossom();
    new spell_ammunae_fixate();
    new spell_ammunae_consume_life_energy();
    new spell_ammunae_consume_life_energy_aura();
}
