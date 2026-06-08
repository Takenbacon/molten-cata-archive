#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "SpellAuraEffects.h"
#include "CreatureTextMgr.h"
#include "shadowfang_keep.h"

class boss_baron_ashbury : public CreatureScript
{
    public:
        boss_baron_ashbury() : CreatureScript("boss_baron_ashbury") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetShadowfangAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_BARON_ASHBURY) { }

            enum
            {
                EVENT_ASPHYXIATE            = 1,
                EVENT_STAY_OF_EXECUTION     = 2,
                EVENT_PAIN_AND_SUFFERING    = 3,
                EVENT_WRACKING_PAIN         = 4,
                EVENT_PRISONER_SAY_1        = 5,
                EVENT_PRISONER_SAY_2        = 6,
                EVENT_ASPHYXIATE_DONE       = 7,
                EVENT_CALAMITY              = 8,

                SPELL_DARK_ARCHANGEL_FORM   = 93757,
                SPELL_ASPHYXIATE            = 93423,
                SPELL_STAY_OF_EXECUTION     = 93468,
                SPELL_PAIN_AND_SUFFERING    = 93581,
                SPELL_WRACKING_PAIN         = 93720,
                SPELL_CALAMITY              = 93812,

                YELL_START                  = 0,
                YELL_DIED                   = 1,
                YELL_STAY_OF_EXECUTION      = 2,
                YELL_ASPHYXIATE             = 3,
                YELL_KILL_PLAYER            = 4,
                YELL_enrage                 = 5,
                EMOTE_STAY_OF_EXECUTION     = 6,

                PRISONER_SAY_KILL_HIM       = 1,
            };

            bool enrage;

            void Reset()
            {
                _Reset();
                me->SetReactState(REACT_AGGRESSIVE);
                enrage = false;
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(YELL_START);
                events.ScheduleEvent(EVENT_ASPHYXIATE, urand(15000, 30000));
                events.ScheduleEvent(EVENT_PAIN_AND_SUFFERING, urand(5000, 15000));

                if (IsHeroic())
                    events.ScheduleEvent(EVENT_WRACKING_PAIN, urand(10000, 20000));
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
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_WRACKING_PAIN);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!enrage && me->GetHealthPct() <= 25.f)
                {
                    enrage = true;

                    if (IsHeroic())
                    {
                        Talk(YELL_enrage);
                        me->CastSpell(me, SPELL_DARK_ARCHANGEL_FORM, false);
                        events.Reset();
                        events.ScheduleEvent(EVENT_CALAMITY, 3000);
                    }

                    events.ScheduleEvent(EVENT_PRISONER_SAY_1, 5000);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ASPHYXIATE:
                            Talk(YELL_ASPHYXIATE);
                            me->SetReactState(REACT_PASSIVE);
                            AttackStop();
                            me->CastSpell((Unit*)NULL, SPELL_ASPHYXIATE, false);
                            events.ScheduleEvent(EVENT_STAY_OF_EXECUTION, 100);
                            break;
                        case EVENT_STAY_OF_EXECUTION:
                            Talk(YELL_STAY_OF_EXECUTION);
                            Talk(EMOTE_STAY_OF_EXECUTION);
                            me->CastSpell((Unit*)NULL, SPELL_STAY_OF_EXECUTION, false);
                            events.ScheduleEvent(EVENT_ASPHYXIATE_DONE, 100);
                            break;
                        case EVENT_ASPHYXIATE_DONE:
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_ASPHYXIATE, urand(20000, 40000));
                            break;
                        case EVENT_PAIN_AND_SUFFERING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    me->CastSpell(target, SPELL_PAIN_AND_SUFFERING, false);

                                events.ScheduleEvent(EVENT_PAIN_AND_SUFFERING, urand(10000, 30000));
                            }
                            break;
                        case EVENT_WRACKING_PAIN:
                            me->CastSpell((Unit*)NULL, SPELL_WRACKING_PAIN, false);
                            events.ScheduleEvent(EVENT_WRACKING_PAIN, urand(10000, 30000));
                            break;
                        case EVENT_PRISONER_SAY_1:
                            {
                                if (Creature* maleb = me->FindNearestCreature(47862, 50.0f))
                                    sCreatureTextMgr->SendChat(maleb, PRISONER_SAY_KILL_HIM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);

                                events.ScheduleEvent(EVENT_PRISONER_SAY_2, 3000);
                            }
                            break;
                        case EVENT_PRISONER_SAY_2:
                            {
                                if (Creature* soldier = me->FindNearestCreature(47865, 50.0f))
                                    sCreatureTextMgr->SendChat(soldier, PRISONER_SAY_KILL_HIM, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_CUSTOM, 0, TEAM_OTHER, false, NULL, false, 350.f);
                            }
                            break;
                        case EVENT_CALAMITY:
                            me->CastSpell(me, SPELL_CALAMITY, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_ashbury_dark_archangel_form : public SpellScriptLoader
{
    public:
        spell_ashbury_dark_archangel_form() : SpellScriptLoader("spell_ashbury_dark_archangel_form") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void EffectApply(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->AddAura(GetSpellInfo()->Effects[EFFECT_0].BasePoints, target);
            }

            void EffectRemove(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAura(GetSpellInfo()->Effects[EFFECT_0].BasePoints);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::EffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::EffectRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ashbury_pain_and_suffering : public SpellScriptLoader
{
    public:
        spell_ashbury_pain_and_suffering() : SpellScriptLoader("spell_ashbury_pain_and_suffering") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void HandleTick(AuraEffect* aurEff)
            {
                int32 amount = aurEff->GetAmount();
                amount += int(amount * 0.15f);
                aurEff->SetAmount(amount);
            }

            void Register()
            {
                OnEffectUpdatePeriodic += AuraEffectUpdatePeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_ashbury_asphyxiate : public SpellScriptLoader
{
    public:
        spell_ashbury_asphyxiate() : SpellScriptLoader("spell_ashbury_asphyxiate") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void HandleAfterHit()
            {
                if (Unit* target = GetHitUnit())
                    target->m_Events.AddEvent(new DelayEventCastSpell(target, 93422, target->GetGUID()), target->m_Events.CalculateTime(1000));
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

class spell_ashbury_asphyxiate_damage : public SpellScriptLoader
{
    public:
        spell_ashbury_asphyxiate_damage() : SpellScriptLoader("spell_ashbury_asphyxiate_damage") {}

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    int32 damage = target->GetMaxHealth() / 6;

                    if (damage >= int32(target->GetHealth()))
                        damage = target->GetHealth() - 1;

                    SetHitDamage(damage);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_baron_ashbury()
{
    new boss_baron_ashbury();

    new spell_ashbury_dark_archangel_form();
    new spell_ashbury_pain_and_suffering();
    new spell_ashbury_asphyxiate();
    new spell_ashbury_asphyxiate_damage();
}
