#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "shadowfang_keep.h"

const Position BelmontSP = {-171.564f, 2181.05f, 129.283f, 1.06933f};

const float WaldenWP[6][3]=
{
    {-141.926f, 2184.20f, 128.696f},
    {-146.176f, 2173.15f, 127.953f},
    {-160.027f, 2172.11f, 128.944f},
    {-133.424f, 2173.80f, 128.944f},
    {-146.343f, 2172.80f, 127.953f},
    {-150.544f, 2161.78f, 128.690f},
};

class boss_lord_walden : public CreatureScript
{
    public:
        boss_lord_walden() : CreatureScript("boss_lord_walden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, TYPE_LORD_WALDEN)
                , intro(NOT_STARTED)
            { }

            enum
            {
                EVENT_MYSTERY_TOXIN             = 1,
                EVENT_ICE_SHARDS                = 2,
                EVENT_CONJURE_MIXTURE           = 3,

                SPELL_TOXIC_CATALYST            = 93573,
                SPELL_TOXIC_COAGULANT           = 93572,
                SPELL_CONJURE_COAGULENT         = 93695,
                SPELL_CONJURE_CATALYST          = 93563,
                SPELL_CONJURE_FROST_MIXTURE     = 93505,
                SPELL_CONJURE_POISONOUS_MIXTURE = 93697,
                SPELL_ICE_SHARDS                = 93527,

                NPC_MYSTERY_TOXIN_CATALYST      = 50439,
                NPC_MYSTERY_TOXIN_COAGULENT     = 50522,

                WALDEN_YELL_START               = 0,
                WALDEN_YELL_DIED                = 1,
                WALDEN_YELL_KILL_PLAYER         = 2,
                WALDEN_SAY_INTRO_1              = 3,
                WALDEN_SAY_INTRO_2              = 4,
                WALDEN_SAY_INTRO_3              = 5,
                WALDEN_SAY_INTRO_4              = 6,

                ACTION_REACHED_POINT            = 100,
                ACTION_MOVE_POINT               = 200,
            };

            uint8 intro;

            void Reset()
            {
                _Reset();
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_MYSTERY_TOXIN_CATALYST:
                        summoned->CastSpell(summoned, SPELL_TOXIC_CATALYST, false);
                        break;
                    case NPC_MYSTERY_TOXIN_COAGULENT:
                        summoned->CastSpell(summoned, SPELL_TOXIC_COAGULANT, false);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void ActionReachedPoint(int32 action)
            {
                int32 pointId = action - ACTION_REACHED_POINT;
                ++pointId;
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_POINT + pointId), me->m_Events.CalculateTime(5000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_REACHED_POINT + 0:
                        Talk(WALDEN_SAY_INTRO_1);
                        ActionReachedPoint(action);
                        break;
                    case ACTION_REACHED_POINT + 1:
                    case ACTION_REACHED_POINT + 4:
                        ActionReachedPoint(action);
                        break;
                    case ACTION_REACHED_POINT + 2:
                        Talk(WALDEN_SAY_INTRO_2);
                        ActionReachedPoint(action);
                        break;
                    case ACTION_REACHED_POINT + 3:
                        Talk(WALDEN_SAY_INTRO_3);
                        ActionReachedPoint(action);
                        break;
                    case ACTION_REACHED_POINT + 5:
                        Talk(WALDEN_SAY_INTRO_4);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                        break;
                    case ACTION_MOVE_POINT + 1:
                    case ACTION_MOVE_POINT + 2:
                    case ACTION_MOVE_POINT + 3:
                    case ACTION_MOVE_POINT + 4:
                    case ACTION_MOVE_POINT + 5:
                        {
                            int32 pointId = action - ACTION_MOVE_POINT;
                            me->GetMotionMaster()->MoveSplinePoint(WaldenWP[pointId][0], WaldenWP[pointId][1], WaldenWP[pointId][2]);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_POINT + pointId), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        }
                        break;
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (intro == DONE)
                {
                    BossAI::MoveInLineOfSight(who);
                    return;
                }

                if (intro == NOT_STARTED && who->GetTypeId() == TYPEID_PLAYER && (who->GetExactDist(&BelmontSP) <= 30.f || who->GetExactDist(me) <= 30.f))
                {
                    intro = IN_PROGRESS;
                    instance->SetData(TYPE_SHADOWFANG_EVENT, SHADOWFANG_EVENT_WALDEN_INTRO);
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                    me->GetMotionMaster()->MoveSplinePoint(WaldenWP[0][0], WaldenWP[0][1], WaldenWP[0][2]);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_POINT + 0), me->m_Events.CalculateTime(me->GetSplineDuration()));
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(WALDEN_YELL_START);
                intro = DONE;
                me->StopMoving();
                me->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                events.ScheduleEvent(EVENT_MYSTERY_TOXIN, urand(2000, 20000));
                events.ScheduleEvent(EVENT_CONJURE_MIXTURE, urand(2000, 10000));
                events.ScheduleEvent(EVENT_ICE_SHARDS, urand(2000, 10000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(WALDEN_YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(WALDEN_YELL_DIED);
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
                        case EVENT_MYSTERY_TOXIN:
                            {
                                me->StopMoving();

                                if (IsHeroic() && me->GetHealthPct() < 35.f)
                                    me->CastSpell(me, SPELL_CONJURE_CATALYST, false);
                                else
                                    me->CastSpell(me, SPELL_CONJURE_COAGULENT, false);

                                events.ScheduleEvent(EVENT_MYSTERY_TOXIN, urand(30000, 40000));
                            }
                            break;
                        case EVENT_CONJURE_MIXTURE:
                            {
                                if (urand(0, 1))
                                    me->CastSpell((Unit*)NULL, SPELL_CONJURE_FROST_MIXTURE, false);
                                else if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                    me->CastSpell(target, SPELL_CONJURE_POISONOUS_MIXTURE, false);

                                events.ScheduleEvent(EVENT_CONJURE_MIXTURE, urand(10000, 25000));
                            }
                            break;
                        case EVENT_ICE_SHARDS:
                            me->CastSpell(me, SPELL_ICE_SHARDS, false);
                            events.ScheduleEvent(EVENT_ICE_SHARDS, urand(10000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_walden_mystery_toxin_summon : public SpellScriptLoader
{
    public:
        spell_walden_mystery_toxin_summon() : SpellScriptLoader("spell_walden_mystery_toxin_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {0.0f, 0.0f, 5.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Trigger(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, GetSpellInfo()->Effects[effIndex].TriggerSpell, false);
            }

            void Register()
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::Trigger, EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_walden_toxic_catalyst_trigger : public SpellScriptLoader
{
    public:
        spell_walden_toxic_catalyst_trigger() : SpellScriptLoader("spell_walden_toxic_catalyst_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            enum
            {
                SPELL_TOXIC_CATALYST_DAMAGE = 93689,
            };

            void TriggerSpell(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, SPELL_TOXIC_CATALYST_DAMAGE, false);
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

class spell_walden_toxic_coagulent : public SpellScriptLoader
{
    public:
        spell_walden_toxic_coagulent() : SpellScriptLoader("spell_walden_toxic_coagulent") { }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAura(52656);
            }

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                if (Unit* target = GetTarget())
                {
                    if (GetStackAmount() == 3)
                    {
                        target->AddAura(52656, target);
                        return;
                    }

                    if (target->isMoving())
                        SetStackAmount(1);
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_walden_ice_shards : public SpellScriptLoader
{
    public:
        spell_walden_ice_shards() : SpellScriptLoader("spell_walden_ice_shards") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        if (Unit* target = caster->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true))
                            caster->CastSpell(target, 93542, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_lord_walden()
{
    new boss_lord_walden();

    new spell_walden_mystery_toxin_summon();
    new spell_walden_toxic_catalyst_trigger();
    new spell_walden_toxic_coagulent();
    new spell_walden_ice_shards();
}
