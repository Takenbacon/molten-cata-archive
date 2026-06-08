#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "grim_batol.h"

enum eSpells
{
};

enum eCreatures
{
};

enum eScriptTexts
{
};

enum eEvents
{
    // Umbriss
    EVENT_SUMMON_SKARDYN                  = 1,
    EVENT_BLITZ                           = 2,
    EVENT_GROUND_SIEGE                    = 3,
    EVENT_BLEEDING_WOUND                  = 4,
    EVENT_RETURN_TO_FIGHT                 = 5,
    // Skardyn
    EVENT_CLAW_PUNCTURE                   = 1,
};

class boss_general_umbriss : public CreatureScript
{
public:
    boss_general_umbriss() : CreatureScript("boss_general_umbriss") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_general_umbrissAI(creature);
    }

    struct boss_general_umbrissAI : public ScriptedAI
    {
        boss_general_umbrissAI(Creature* creature) : ScriptedAI(creature), summons(me)
        {
            instance = me->GetInstanceScript();
        }

        InstanceScript* instance;
        SummonList summons;
        EventMap events;
        bool Enrage;

        void Reset()
        {
            if (instance)
                instance->SetData(DATA_GENERAL_UMBRISS, NOT_STARTED);

            Enrage = false;
            events.Reset();
            summons.DespawnAll();
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void EnterCombat(Unit* who)
        {
            if (instance)
                instance->SetData(DATA_GENERAL_UMBRISS, IN_PROGRESS);

            if (who->GetTypeId() != TYPEID_UNIT)
                Talk(0);

            events.ScheduleEvent(EVENT_BLITZ, urand(10000, 25000));
            events.ScheduleEvent(EVENT_GROUND_SIEGE, urand(10000, 25000));
            events.ScheduleEvent(EVENT_BLEEDING_WOUND, urand(2000, 10000));
            events.ScheduleEvent(EVENT_SUMMON_SKARDYN, urand(2000, 10000));
        }

        void SpellHitTarget(Unit* target, const SpellInfo * spell)
        {
            switch (spell->Id)
            {
                case 74668:
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetFacingTo(me->GetAngle(target));
                    me->CastSpell((Unit*)NULL, 74670, false);
                    Talk(6, target->GetGUID());
                    events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
                    break;
                case 74640:
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->SetFacingTo(me->GetAngle(target));
                    me->CastSpell((Unit*)NULL, 74634, false);
                    Talk(7);
                    events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
                    break;
            }
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

        void JustSummoned(Creature* summoned)
        {
            summons.Summon(summoned);

            if (summoned->GetEntry() == 39984)
                summoned->CastSpell(summoned, 74699, true);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(1);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealthPct() <= 30.0f && !Enrage && !me->IsInEvadeMode())
            {
                Enrage = true;
                Talk(8);
                me->CastSpell(me, 74853, false);
            }
        }

        void JustDied(Unit* /*killer*/)
        {
            if (instance)
                instance->SetData(DATA_GENERAL_UMBRISS, DONE);

            Talk(2);
            summons.DespawnAll();
            events.Reset();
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
                    case EVENT_BLITZ:
                        me->CastSpell((Unit*)NULL, 74668, false);
                        events.ScheduleEvent(EVENT_BLITZ, urand(20000, 30000));
                        break;
                    case EVENT_GROUND_SIEGE:
                        me->CastSpell((Unit*)NULL, 74640, false);
                        events.ScheduleEvent(EVENT_GROUND_SIEGE, urand(20000, 30000));
                        break;
                    case EVENT_RETURN_TO_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case EVENT_SUMMON_SKARDYN:
                        Talk(3);
                        me->CastSpell(me, 74859, false);
                        events.ScheduleEvent(EVENT_SUMMON_SKARDYN, urand(25000, 50000));
                        break;
                    case EVENT_BLEEDING_WOUND:
                        me->CastSpell(me->GetVictim(), 74846, false);
                        events.ScheduleEvent(EVENT_BLEEDING_WOUND, 21000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_skardyn_trogg : public CreatureScript
{
public:
    npc_skardyn_trogg() : CreatureScript("npc_skardyn_trogg") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_skardyn_troggAI (creature);
    }

    struct npc_skardyn_troggAI : public ScriptedAI
    {
        npc_skardyn_troggAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;

        void Reset()
        {
            events.Reset();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_CLAW_PUNCTURE, urand(2000, 5000));
        }

        void JustDied(Unit* /*killer*/)
        {
            events.Reset();

            if (me->GetEntry() == 39984)
                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_MALIGNANT_TROGG, DONE);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CLAW_PUNCTURE)
            {
                me->CastSpell(me->GetVictim(), 76507, false);
                events.ScheduleEvent(EVENT_CLAW_PUNCTURE, 6000);
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_modguds_malice : public SpellScriptLoader
{
    public:
        spell_modguds_malice() : SpellScriptLoader("spell_modguds_malice") { }

        class spell_modguds_malice_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_modguds_malice_AuraScript);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTarget()->GetEntry() == 45467 && GetTarget()->GetTypeId() == TYPEID_UNIT)
                {
                    GetTarget()->ToCreature()->UpdateEntry(39984);

                    if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                        instance->SetData(DATA_MALIGNANT_TROGG, IN_PROGRESS);
                }
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (InstanceScript* instance = GetTarget()->GetInstanceScript())
                {
                    GetTarget()->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[1].BasePoints, true, NULL, NULL, instance->GetGuidData(DATA_GENERAL_UMBRISS));
                    GetTarget()->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[2].BasePoints, true, NULL, NULL, instance->GetGuidData(DATA_GENERAL_UMBRISS));
                }
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_modguds_malice_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_MOD_SCALE, AURA_EFFECT_HANDLE_REAL);
                OnEffectApply += AuraEffectApplyFn(spell_modguds_malice_AuraScript::OnApply, EFFECT_0, SPELL_AURA_MOD_SCALE, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_modguds_malice_AuraScript();
        }
};

class spell_bleeding_wound : public SpellScriptLoader
{
    public:
        spell_bleeding_wound() : SpellScriptLoader("spell_bleeding_wound") { }

        class spell_bleeding_wound_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_bleeding_wound_AuraScript)

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                Unit* target = GetTarget();

                if (!target)
                    return;

                if (target->GetHealthPct() >= 90.0f)
                {
                    PreventDefaultAction();
                    Remove(AURA_REMOVE_BY_DEFAULT);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_bleeding_wound_AuraScript::HandlePeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_DAMAGE);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_bleeding_wound_AuraScript();
        }
};

void AddSC_boss_general_umbriss()
{
    new boss_general_umbriss();
    new npc_skardyn_trogg();

    new spell_modguds_malice();
    new spell_bleeding_wound();
}
