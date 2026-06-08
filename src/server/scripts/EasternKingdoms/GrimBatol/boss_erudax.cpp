#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "ScriptedSmoothEscortAI.h"
#include "grim_batol.h"
#include "Util.h"

enum eEvents
{
    // Erudax
    EVENT_SHADOW_GALE                  = 1,
    EVENT_RETURN_TO_FIGHT              = 2,
    EVENT_FACELESS_CORRUPTOR           = 3,
    EVENT_BINDING_SHADOWS              = 4,
    EVENT_ENFEEBLING_BLOW              = 5,
    EVENT_SHIELD_OF_NIGHTMARES         = 6,
    // Faceless Corruptor
    EVENT_SIPHON_ESSENCE               = 2,
};

const float FacelessWP[6][3]=
{
    {-628.761f, -830.557f, 236.532f},{-704.892f, -836.697f, 232.413f},
    {-729.477f, -863.740f, 232.435f},{-628.282f, -825.302f, 236.833f},
    {-706.375f, -821.860f, 232.413f},{-729.028f, -791.093f, 232.446f},
};

class boss_erudax: public CreatureScript
{
public:
    boss_erudax() : CreatureScript("boss_erudax") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_erudaxAI (creature);
    }

    struct boss_erudaxAI : public ScriptedAI
    {
        boss_erudaxAI(Creature* creature) : ScriptedAI(creature), summons(me)
        {
            instance = me->GetInstanceScript();
        }

        InstanceScript* instance;
        SummonList summons;
        GuidList EggGUID;
        EventMap events;

        void Reset()
        {
            if (instance)
                instance->SetData(DATA_ERUDAX_EVENT, NOT_STARTED);

            if (!EggGUID.empty())
                for (GuidList::const_iterator itr = EggGUID.begin(); itr != EggGUID.end(); ++itr)
                    if (Creature* egg = Unit::GetCreature(*me, *itr))
                        egg->Respawn();

            me->SetReactState(REACT_AGGRESSIVE);
            events.Reset();
            summons.DespawnAll();
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

        void EnterCombat(Unit* /*who*/)
        {
            if (instance)
            {
                instance->SetData(DATA_ERUDAX_EVENT, IN_PROGRESS);
                instance->SetData(DATA_OMELET, IN_PROGRESS);
            }

            if (Creature* portal = me->SummonCreature(44314, -624.135f, -826.972f, 239.507f, 3.1765f))
                portal->setActive(true);

            Talk(2);
            events.ScheduleEvent(EVENT_SHADOW_GALE, urand(15000, 30000));
            events.ScheduleEvent(EVENT_BINDING_SHADOWS, urand(3000, 7000));
            events.ScheduleEvent(EVENT_ENFEEBLING_BLOW, urand(7000, 12000));
        }

        void JustSummoned(Creature* summoned)
        {
            switch (summoned->GetEntry())
            {
                case 40486:
                    EggGUID.push_back(summoned->GetGUID());
                    return;
                case 40567:
                    {
                        summoned->SetReactState(REACT_PASSIVE);
                        summoned->SetInCombatWithZone();
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        me->CastSpell(me, 91086, false);
                        summoned->CastSpell(summoned, 92296, false);
                        float x, y, z = summoned->GetPositionZ();
                        float dist = me->GetDistance2d(summoned);

                        if (dist > 14.0f)
                        {
                            me->GetNearPoint2D(x, y, dist - 14.0f, me->GetAngle(summoned));
                            me->GetMotionMaster()->MovePoint(0, x, y, z);
                        }
                        else
                            me->SetFacingTo(me->GetAngle(summoned));
                    }
                    break;
                case 39388:
                    summoned->SetInCombatWithZone();
                    break;
            }

            summons.Summon(summoned);
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(1);
        }

        void JustDied(Unit* /*killer*/)
        {
            if (instance)
                instance->SetData(DATA_ERUDAX_EVENT, DONE);

            Talk(3);
            events.Reset();
            summons.DespawnAll();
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
                    case EVENT_SHADOW_GALE:
                        Talk(4);
                        Talk(5);
                        me->CastSpell((Unit*)NULL, 75656, false);
                        events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
                        events.ScheduleEvent(EVENT_SHADOW_GALE, urand(50000, 75000));
                        events.ScheduleEvent(EVENT_FACELESS_CORRUPTOR, 17000);
                        break;
                    case EVENT_RETURN_TO_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case EVENT_FACELESS_CORRUPTOR:
                        {
                            Talk(0);
                            Talk(6);

                            me->CastSpell((Unit*)NULL, 75704, false);

                            if (IsHeroic())
                                events.ScheduleEvent(EVENT_SHIELD_OF_NIGHTMARES, urand(14000, 21000));
                        }
                        break;
                    case EVENT_SHIELD_OF_NIGHTMARES:
                        me->CastSpell(me, 75809, false);
                        break;
                    case EVENT_BINDING_SHADOWS:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 60.0f, true))
                                me->CastSpell(target, 79466, false);

                            events.ScheduleEvent(EVENT_BINDING_SHADOWS, urand(11000, 33000));
                        }
                        break;
                    case EVENT_ENFEEBLING_BLOW:
                        me->CastSpell(me->GetVictim(), 75789, false);
                        events.ScheduleEvent(EVENT_ENFEEBLING_BLOW, urand(10000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_faceless_corruptor : public CreatureScript
{
public:
    npc_faceless_corruptor() : CreatureScript("npc_faceless_corruptor") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_faceless_corruptorAI (creature);
    }

    struct npc_faceless_corruptorAI : public SmoothEscortAI
    {
        npc_faceless_corruptorAI(Creature* creature) : SmoothEscortAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->setActive(true);
            int path_id;

            if (IsHeroic())
                path_id = me->GetEntry() == 40600 ? 0 : 3;
            else
                path_id = RAND(0, 3);

            for (int i = path_id; i < path_id + 3; ++i)
                AddWaypoint(i - path_id, FacelessWP[i][0], FacelessWP[i][1], FacelessWP[i][2]);

            Start(true);
        }

        EventMap events;

        void Reset()
        {
            events.Reset();
        }

        void DoAction(int32 action)
        {
            if (action == 7)
            {
                me->SetReactState(REACT_AGGRESSIVE);
                me->SetInCombatWithZone();
                me->CastSpell((Unit*)NULL, 75763, false);
                events.ScheduleEvent(EVENT_SIPHON_ESSENCE, urand(5000, 7000));
            }
        }

        void WaypointReached(uint32 point)
        {
            if (point == 2)
                me->CastSpell((Unit*)NULL, 75520, false);
        }

        void UpdateAI(uint32 diff)
        {
            SmoothEscortAI::UpdateAI(diff);

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SIPHON_ESSENCE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 20.0f, true))
                                me->CastSpell(target, 75755, false);

                            events.ScheduleEvent(EVENT_SIPHON_ESSENCE, urand(5000, 7000));
                        }
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_alexstraszas_egg : public CreatureScript
{
public:
    npc_alexstraszas_egg() : CreatureScript("npc_alexstraszas_egg") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_alexstraszas_eggAI (creature);
    }

    struct npc_alexstraszas_eggAI : public ScriptedAI
    {
        npc_alexstraszas_eggAI(Creature* creature) : ScriptedAI(creature)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* erudax = Unit::GetCreature(*me, instance->GetGuidData(DATA_ERUDAX)))
                    if (erudax->IsAIEnabled())
                        erudax->AI()->JustSummoned(me);
        }

        bool done;

        void Reset()
        {
            done = false;
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealth() <= damage)
            {
                damage = 0;

                if (!done)
                {
                    if (InstanceScript* instance = me->GetInstanceScript())
                    {
                        instance->SetData(DATA_OMELET, FAIL);

                        if (Creature* erudax = Unit::GetCreature(*me, instance->GetGuidData(DATA_ERUDAX)))
                        {
                            me->CastSpell(me, 75723, true, NULL, NULL, erudax->GetGUID());
                            me->CastSpell(me, 91058, true, NULL, NULL, erudax->GetGUID());
                        }
                    }

                    if (Creature* faseless = attacker->ToCreature())
                        if (faseless->IsAIEnabled())
                            faseless->AI()->DoAction(7);

                    done = true;
                    me->SetDisplayId(11686);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE|UNIT_FLAG_NOT_SELECTABLE);
                    me->DespawnOrUnsummon(3000);
                }
            }
        }
    };
};

class npc_twilight_hatchling : public CreatureScript
{
public:
    npc_twilight_hatchling() : CreatureScript("npc_twilight_hatchling") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_hatchlingAI (creature);
    }

    struct npc_twilight_hatchlingAI : public ScriptedAI
    {
        npc_twilight_hatchlingAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset()
        {
        }

        void UpdateAI(uint32 /*diff*/)
        {
            if (!UpdateVictim())
                return;

            DoMeleeAttackIfReady();
        }
    };
};

class spell_shadow_gale_trigger : public SpellScriptLoader
{
    public:
        spell_shadow_gale_trigger() : SpellScriptLoader("spell_shadow_gale_trigger") { }

        class spell_shadow_gale_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shadow_gale_trigger_SpellScript)

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetHitUnit()->CastSpell((Unit*)NULL, 75655, true, NULL, NULL, GetCaster()->GetGUID());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_shadow_gale_trigger_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_shadow_gale_trigger_SpellScript();
        }
};

class spell_shadow_gale : public SpellScriptLoader
{
    public:
        spell_shadow_gale() : SpellScriptLoader("spell_shadow_gale") { }

        class spell_shadow_galeSpellScript : public SpellScript
        {
            PrepareSpellScript(spell_shadow_galeSpellScript)

            void SelectTargets(WorldObjectList& targetList)
            {
                if (!targetList.empty())
                    for (WorldObjectList::iterator itr = targetList.begin() ; itr != targetList.end();)
                    {
                        if (GetCaster()->GetExactDist2d(*itr) <= 7.0f)
                            itr = targetList.erase(itr);
                        else
                            ++itr;
                    }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_shadow_galeSpellScript::SelectTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_shadow_galeSpellScript();
        }
};

class spell_twilight_corruption : public SpellScriptLoader
{
    public:
        spell_twilight_corruption() : SpellScriptLoader("spell_twilight_corruption") { }

        class spell_twilight_corruption_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_twilight_corruption_SpellScript)

            void SetDamage(SpellEffIndex effIndex)
            {
                SetHitDamage(int32(GetHitUnit()->GetMaxHealth() / 100 * GetSpellInfo()->Effects[effIndex].BasePoints));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_twilight_corruption_SpellScript::SetDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_twilight_corruption_SpellScript();
        }
};

void AddSC_boss_erudax()
{
    new boss_erudax();
    new npc_faceless_corruptor();
    new npc_alexstraszas_egg();
    new npc_twilight_hatchling();

    new spell_shadow_gale_trigger();
    new spell_shadow_gale();
    new spell_twilight_corruption();
}
