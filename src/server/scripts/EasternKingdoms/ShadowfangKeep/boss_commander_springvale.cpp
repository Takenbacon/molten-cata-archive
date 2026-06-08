#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "shadowfang_keep.h"

enum
{
    ACTION_UNHOLY_POWER = -1,
};

class boss_commander_springvale : public CreatureScript
{
    public:
        boss_commander_springvale() : CreatureScript("boss_commander_springvale") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_COMMANDER_SPRINGVALE) { }

            enum
            {
                EVENT_MALEFIC_STRIKE                = 1,
                EVENT_DESECRATION                   = 2,
                EVENT_SHIELD_OF_THE_PERFIDIOUS      = 3,
                EVENT_WORD_OF_SHAME                 = 4,
                EVENT_SUMMON_MINION                 = 5,

                SPELL_DESECRATION                   = 67804,
                SPELL_DESECRATION_ARM               = 67803,
                SPELL_DESECRATION_TRIGGER           = 93690,
                SPELL_SHIELD_OF_THE_PERFIDIOUS      = 93693,
                SPELL_UNHOLY_POWER_VISUAL_N         = 93686,
                SPELL_UNHOLY_POWER_VISUAL_H         = 93735,
                SPELL_WORD_OF_SHAME                 = 93852,
                SPELL_DESECRATION_TRIGGER_MISSILE   = 93687,
                SPELL_MALEFIC_STRIKE                = 93685,

                NPC_DESECRATION_STALKER             = 50503,
                NPC_SHIELD_OF_THE_PERFIDIOUS_FOCUS  = 50547,
                NPC_WAILING_GUARDSMAN               = 50613,
                NPC_TORMENTED_OFFICER               = 50615,

                YELL_START                          = 0,
                YELL_DIED                           = 1,
                YELL_SUMMON_MINION                  = 2,
                YELL_KILL_PLAYER                    = 3,
            };

            void Reset()
            {
                _Reset();
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case NPC_DESECRATION_STALKER:
                        summoned->CastSpell(summoned, SPELL_DESECRATION, false);
                        summoned->CastSpell(summoned, SPELL_DESECRATION_ARM, false);
                        summoned->CastSpell(summoned, SPELL_DESECRATION_TRIGGER, false);
                        return;
                    case NPC_SHIELD_OF_THE_PERFIDIOUS_FOCUS:
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->SetInCombatWithZone();
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_UNHOLY_POWER)
                {
                    if (IsHeroic())
                    {
                        if (SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true, -SPELL_WORD_OF_SHAME))
                            events.ScheduleEvent(IsHeroic() ? urand(EVENT_SHIELD_OF_THE_PERFIDIOUS, EVENT_WORD_OF_SHAME) : EVENT_SHIELD_OF_THE_PERFIDIOUS, urand(4000, 8000));
                        else
                            events.ScheduleEvent(EVENT_SHIELD_OF_THE_PERFIDIOUS, urand(4000, 8000));
                    }
                    else
                        events.ScheduleEvent(EVENT_SHIELD_OF_THE_PERFIDIOUS, urand(4000, 8000));
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_START);
                events.ScheduleEvent(EVENT_DESECRATION, urand(2000, 12000));
                events.ScheduleEvent(EVENT_MALEFIC_STRIKE, urand(2000, 12000));
                events.ScheduleEvent(EVENT_SUMMON_MINION, urand(10000, 30000));
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(YELL_KILL_PLAYER);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(YELL_DIED);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WORD_OF_SHAME);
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
                        case EVENT_SHIELD_OF_THE_PERFIDIOUS:
                            {
                                me->RemoveAura(IsHeroic() ? SPELL_UNHOLY_POWER_VISUAL_H : SPELL_UNHOLY_POWER_VISUAL_N);

                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0, true);
                                float angle = target ? me->GetAngle(target) : me->GetOrientation();

                                Position pos;
                                me->GetNearPosition(pos, 0.0f, angle);

                                if (Creature* shield = me->SummonCreature(NPC_SHIELD_OF_THE_PERFIDIOUS_FOCUS, pos, TEMPSUMMON_TIMED_DESPAWN, 5000))
                                    me->CastSpell(shield, SPELL_SHIELD_OF_THE_PERFIDIOUS, false);
                            }
                            break;
                        case EVENT_WORD_OF_SHAME:
                            {
                                me->RemoveAura(IsHeroic() ? SPELL_UNHOLY_POWER_VISUAL_H : SPELL_UNHOLY_POWER_VISUAL_N);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true, -SPELL_WORD_OF_SHAME))
                                    me->CastSpell(target, SPELL_WORD_OF_SHAME, false);
                            }
                            break;
                        case EVENT_DESECRATION:
                            me->CastSpell(me, SPELL_DESECRATION_TRIGGER_MISSILE, false);
                            events.ScheduleEvent(EVENT_DESECRATION, urand(10000, 20000));
                            break;
                        case EVENT_MALEFIC_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_MALEFIC_STRIKE, false);
                            events.ScheduleEvent(EVENT_MALEFIC_STRIKE, 9500);
                            break;
                        case EVENT_SUMMON_MINION:
                            Talk(YELL_SUMMON_MINION);
                            Position pos;
                            me->GetRandomNearPosition(pos, 5.0f);
                            me->SummonCreature(NPC_WAILING_GUARDSMAN, pos);
                            me->GetRandomNearPosition(pos, 5.0f);
                            me->SummonCreature(NPC_TORMENTED_OFFICER, pos);
                            events.ScheduleEvent(EVENT_SUMMON_MINION, 30000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_springvale_wailing_guardsman : public CreatureScript
{
    public:
        npc_springvale_wailing_guardsman() : CreatureScript("npc_springvale_wailing_guardsman") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_SCREAMS_OF_THE_PAST   = 1,
                EVENT_MORTAL_STRIKE         = 2,

                SPELL_SCREAMS_OF_THE_PAST   = 7074,
                SPELL_MORTAL_STRIKE         = 91801,
                SPELL_UNHOLY_EMPOWERMENT    = 93844,
            };

            EventMap events;
            bool enrage;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                enrage = false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_SCREAMS_OF_THE_PAST, urand(2000, 10000));
                events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2000, 7000));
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

                if (!enrage && me->GetHealthPct() <= 30.0f)
                {
                    enrage = true;

                    if (IsHeroic())
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            me->CastSpell(summoner, SPELL_UNHOLY_EMPOWERMENT, false, NULL, NULL, summoner->GetGUID());
                            return;
                        }
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SCREAMS_OF_THE_PAST:
                            me->CastSpell(me, SPELL_SCREAMS_OF_THE_PAST, false);
                            events.ScheduleEvent(EVENT_SCREAMS_OF_THE_PAST, urand(5000, 15000));
                            break;
                        case EVENT_MORTAL_STRIKE:
                            me->CastSpell(me->GetVictim(), SPELL_MORTAL_STRIKE, false);
                            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_springvale_tormented_officer : public CreatureScript
{
    public:
        npc_springvale_tormented_officer() : CreatureScript("npc_springvale_tormented_officer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_FORSAKEN_ABILITY      = 1,

                SPELL_UNHOLY_EMPOWERMENT    = 93844,
                SPELL_FORSAKEN_ABILITY      = 7054,
            };

            EventMap events;
            bool enrage;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset()
            {
                events.Reset();
                enrage = false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FORSAKEN_ABILITY, 2000);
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

                if (!enrage && me->GetHealthPct() <= 30.0f)
                {
                    enrage = true;

                    if (IsHeroic())
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            me->CastSpell(summoner, SPELL_UNHOLY_EMPOWERMENT, false, NULL, NULL, summoner->GetGUID());
                            return;
                        }
                    }
                }

                if (events.ExecuteEvent() == EVENT_FORSAKEN_ABILITY)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30, true))
                        me->CastSpell(target, SPELL_FORSAKEN_ABILITY, false);

                    events.ScheduleEvent(EVENT_FORSAKEN_ABILITY, 30000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_springvale_forsaken_ability : public SpellScriptLoader
{
    public:
        spell_springvale_forsaken_ability() : SpellScriptLoader("spell_springvale_forsaken_ability") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            enum
            {
                SPELL_FORSAKEN_ABILITY_DAMAGE   = 7038,
                SPELL_FORSAKEN_ABILITY_ARMOR    = 7039,
                SPELL_FORSAKEN_ABILITY_HEALTH   = 7040,
                SPELL_FORSAKEN_ABILITY_HEALING  = 7041,
                SPELL_FORSAKEN_ABILITY_MOVEMENT = 7042,
            };

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                static const uint32 ForsakenSpellEntry[5] =
                {
                    SPELL_FORSAKEN_ABILITY_DAMAGE,
                    SPELL_FORSAKEN_ABILITY_ARMOR,
                    SPELL_FORSAKEN_ABILITY_HEALTH,
                    SPELL_FORSAKEN_ABILITY_HEALING,
                    SPELL_FORSAKEN_ABILITY_MOVEMENT,
                };

                if (Unit* target = GetTarget())
                    target->CastSpell(target, ForsakenSpellEntry[urand(0, 4)], true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_springvale_unholy_power : public SpellScriptLoader
{
    public:
        spell_springvale_unholy_power() : SpellScriptLoader("spell_springvale_unholy_power") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            enum
            {
                SPELL_UNHOLY_POWER = 93730,
            };

            void OnPeriodic(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (GetStackAmount() == 3)
                {
                    if (Unit* target = GetTarget())
                    {
                        if (!target->HasAura(SPELL_UNHOLY_POWER))
                        {
                            target->CastSpell(target, SPELL_UNHOLY_POWER, false);

                            if (target->IsAIEnabled())
                                target->GetAI()->DoAction(ACTION_UNHOLY_POWER);
                        }
                    }
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::OnPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_springvale_unholy_empowerment : public SpellScriptLoader
{
    public:
        spell_springvale_unholy_empowerment() : SpellScriptLoader("spell_springvale_unholy_empowerment") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterHit()
            {
                if (Unit* caster = GetCaster())
                    caster->Kill(caster);
            }

            void Register()
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleAfterHit);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_commander_springvale()
{
    new boss_commander_springvale();
    new npc_springvale_wailing_guardsman();
    new npc_springvale_tormented_officer();

    new spell_springvale_forsaken_ability();
    new spell_springvale_unholy_power();
    new spell_springvale_unholy_empowerment();
}
