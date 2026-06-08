#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include "grim_batol.h"

enum eSpells
{
};

enum eScriptTexts
{
};

enum eEvents
{
    // Drahga Shadowburner
    EVENT_BURNING_SHADOWBOLT          = 1,
    EVENT_INVOCATION_OF_FLAME         = 2,
    EVENT_SUMMON_VALIONA              = 3,
    EVENT_YELL_INVOCATION_OF_FLAME    = 4,
    EVENT_YELL_VALIONA                = 5,
    // Valiona
    EVENT_FLYING                      = 1,
    EVENT_VALIONAS_FLAME              = 2,
    EVENT_SHREDDING_SWIPE             = 3,
    EVENT_DEVOURING_FLAMES            = 4,
    EVENT_RETURN_TO_FIGHT             = 5,
    EVENT_LAND                        = 6,
    EVENT_AIR                         = 7,
    EVENT_TO_AIR                       = 8,
};

enum ePoints
{
    POINT_LAND                        = 1,
    POINT_AIR                         = 2,
};

class boss_drahga_shadowburner : public CreatureScript
{
public:
    boss_drahga_shadowburner() : CreatureScript("boss_drahga_shadowburner") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new boss_drahga_shadowburnerAI (creature);
    }

    struct boss_drahga_shadowburnerAI : public ScriptedAI
    {
        boss_drahga_shadowburnerAI(Creature* creature) : ScriptedAI(creature)
        {
            instance = me->GetInstanceScript();
        }

        InstanceScript* instance;
        EventMap events;
        bool ValionaTime;

        void Reset()
        {
            if (instance)
                instance->SetData(DATA_DRAHGA_SHADOWBURNER_EVENT, NOT_STARTED);

            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_AGGRESSIVE);
            events.Reset();
            ValionaTime = false;
        }

        void EnterCombat(Unit* who)
        {
            if (instance)
                instance->SetData(DATA_DRAHGA_SHADOWBURNER_EVENT, IN_PROGRESS);

            if (who->GetTypeId() != TYPEID_UNIT)
                Talk(3);

            events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, urand(5000, 15000));
            events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, urand(5000, 15000));
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealthPct() <= 30.0f && !ValionaTime && !me->IsInEvadeMode())
            {
                ValionaTime = true;
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->CastSpell(me, 76303, false);
                me->GetMotionMaster()->MovePoint(1, -388.941f, -681.956f, 265.875f);
            }
        }

        void MovementInform(uint32 type, uint32 id)
        {
            if (type != POINT_MOTION_TYPE)
                return;

            if (id == 1)
            {
                Talk(5);
                events.ScheduleEvent(EVENT_SUMMON_VALIONA, 1000);
            }
        }

        void JustDied(Unit* /*victim*/)
        {
            if (instance)
                instance->SetData(DATA_DRAHGA_SHADOWBURNER_EVENT, DONE);

            Talk(4);
            events.Reset();
        }

        void DoAction(int32 action)
        {
            if (action == 1)
            {
                events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, urand(5000, 15000));
                events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, urand(5000, 15000));
            }
        }

        void KilledUnit(Unit* victim)
        {
            if (victim->GetTypeId() == TYPEID_PLAYER)
                Talk(2);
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
                    case EVENT_SUMMON_VALIONA:
                        {
                            if (Creature* valiona = me->SummonCreature(40320, -375.139f, -679.175f, 195.07f, 3.41072f))
                            {
                                me->EnterVehicle(valiona);

                                if (valiona->IsAIEnabled())
                                    valiona->AI()->DoAction(1);

                                valiona->SetInCombatWithZone();
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                events.ScheduleEvent(EVENT_YELL_VALIONA, 7000);
                            }
                        }
                        break;
                    case EVENT_YELL_VALIONA:
                        {
                            if (Creature* valiona = me->GetVehicleCreatureBase())
                                if (valiona->IsAIEnabled())
                                    valiona->AI()->Talk(1);
                        }
                        break;
                    case EVENT_BURNING_SHADOWBOLT:
                        me->CastSpell(me, 75245, false);
                        events.ScheduleEvent(EVENT_BURNING_SHADOWBOLT, urand(5000, 15000));
                        break;
                    case EVENT_INVOCATION_OF_FLAME:
                        Talk(0);
                        me->CastSpell((Unit*)NULL, 75218, false);
                        events.ScheduleEvent(EVENT_INVOCATION_OF_FLAME, urand(15000, 30000));
                        events.ScheduleEvent(EVENT_YELL_INVOCATION_OF_FLAME, 5500);
                        break;
                    case EVENT_YELL_INVOCATION_OF_FLAME:
                        Talk(1);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_grim_batol_valiona : public CreatureScript
{
public:
    npc_grim_batol_valiona() : CreatureScript("npc_grim_batol_valiona") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_grim_batol_valionaAI (creature);
    }

    struct npc_grim_batol_valionaAI : public ScriptedAI
    {
        npc_grim_batol_valionaAI(Creature* creature) : ScriptedAI(creature)
        {
            Fight = false;
        }

        EventMap events;
        bool Fight;

        void Reset()
        {
            me->SetReactState(REACT_PASSIVE);
            events.Reset();

            if (Fight)
            {
                if (Vehicle* vehicle = me->GetVehicleKit())
                    if (Unit* passenger = vehicle->GetPassenger(0))
                        if (Creature* drahga = passenger->ToCreature())
                        {
                            drahga->ExitVehicle();

                            if (drahga->IsAIEnabled())
                                drahga->AI()->EnterEvadeMode();
                        }

                me->DespawnOrUnsummon();
            }
        }

        void DoAction(int32 action)
        {
            if (action == 1)
            {
                Fight = true;
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->GetMotionMaster()->MoveSplinePath(0, true, true, 12.0f);
                events.ScheduleEvent(EVENT_FLYING, me->GetSplineDuration());
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealthPct() <= 20.0f && Fight && !me->IsInEvadeMode())
            {
                if (Vehicle* vehicle = me->GetVehicleKit())
                    if (Unit* passenger = vehicle->GetPassenger(0))
                        if (Creature* drahga = passenger->ToCreature())
                        {
                            drahga->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            drahga->SetReactState(REACT_AGGRESSIVE);
                        }

                Talk(0);
                Fight = false;
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->PlayOneShotAnimKit(1009);
                me->CastSpell(me, 75328, false);
                me->CastSpell(me, 50630, false);
                me->SetDisableGravity(true);
                events.ScheduleEvent(EVENT_TO_AIR, 2000);
            }
        }

        void JustSummoned(Creature* summoned)
        {
            if (summoned->GetEntry() == 48798)
            {
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->SetFacingTo(me->GetAngle(summoned));
                me->CastSpell(me, 90950, false);
                events.ScheduleEvent(EVENT_RETURN_TO_FIGHT, 250);
            }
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
                    case EVENT_FLYING:
                        me->GetMotionMaster()->MoveLand(POINT_LAND, -434.099f, -702.906f, 268.767f);
                        events.ScheduleEvent(EVENT_LAND, me->GetSplineDuration());
                        break;
                    case EVENT_LAND:
                        {
                            me->SetCanFly(false);
                            me->SetDisableGravity(false);
                            me->SendSetPlayHoverAnim(false);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                            me->SendMovementSetSplineAnim(Movement::ToGround);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_VALIONAS_FLAME, urand(5000, 10000));
                            events.ScheduleEvent(EVENT_SHREDDING_SWIPE, urand(1000, 15000));

                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    if (Creature* drahga = passenger->ToCreature())
                                        if (drahga->IsAIEnabled())
                                            drahga->AI()->DoAction(1);

                            if (IsHeroic())
                                events.ScheduleEvent(EVENT_DEVOURING_FLAMES, urand(15000, 25000));
                        }
                        break;
                    case EVENT_TO_AIR:
                        me->GetMotionMaster()->MoveTakeoff(POINT_AIR, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 5.0f);
                        events.ScheduleEvent(EVENT_AIR, me->GetSplineDuration());
                        break;
                    case EVENT_AIR:
                        me->SetCanFly(true);
                        me->SendSetPlayHoverAnim(true);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        me->SendMovementSetSplineAnim(Movement::FlyToGround);
                        me->DeleteThreatList();
                        me->CombatStop();
                        me->GetMotionMaster()->MoveSplinePath(1, true, true, 12.0f);
                        me->DespawnOrUnsummon(30000);
                        break;
                    case EVENT_VALIONAS_FLAME:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                me->CastSpell(target, 75321, false);

                            events.ScheduleEvent(EVENT_VALIONAS_FLAME, urand(15000, 35000));
                        }
                        break;
                    case EVENT_SHREDDING_SWIPE:
                        me->CastSpell(me->GetVictim(), 75271, false);
                        events.ScheduleEvent(EVENT_SHREDDING_SWIPE, urand(15000, 35000));
                        break;
                    case EVENT_DEVOURING_FLAMES:
                        me->CastSpell((Unit*)NULL, 90945, true);
                        events.ScheduleEvent(EVENT_DEVOURING_FLAMES, urand(15000, 35000));
                        break;
                    case EVENT_RETURN_TO_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_invoked_flaming_spirit : public CreatureScript
{
public:
    npc_invoked_flaming_spirit() : CreatureScript("npc_invoked_flaming_spirit") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_invoked_flaming_spiritAI (creature);
    }

    struct npc_invoked_flaming_spiritAI : public ScriptedAI
    {
        npc_invoked_flaming_spiritAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetInCombatWithZone();

            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
            {
                me->CastSpell(me, 75235, false);
                me->CastSpell(target, 82850, false);
                me->ClearUnitState(UNIT_STATE_CASTING);
                AttackStart(target);
                me->AddThreat(target, 100.f);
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

class spell_burning_shadowbolt : public SpellScriptLoader
{
    public:
        spell_burning_shadowbolt() : SpellScriptLoader("spell_burning_shadowbolt") { }

        class spell_burning_shadowbolt_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_burning_shadowbolt_SpellScript)

            void SelectTarget(WorldObjectList& unitList)
            {
                // for visual effect
                if (!unitList.empty())
                    if (Unit* target = unitList.front()->ToUnit())
                        GetCaster()->CastSpell(target, 75246, true);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_burning_shadowbolt_SpellScript::SelectTarget, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_burning_shadowbolt_SpellScript();
        }
};

class spell_grim_batol_supernova : public SpellScriptLoader
{
    public:
        spell_grim_batol_supernova() : SpellScriptLoader("spell_grim_batol_supernova") { }

        class spell_grim_batol_supernova_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_grim_batol_supernova_SpellScript)

            void Function(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                {
                    target->SetDisplayId(11686);
                    target->Kill(target);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_grim_batol_supernova_SpellScript::Function, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_grim_batol_supernova_SpellScript();
        }
};

class spell_eject_all_passengers_script_effect : public SpellScriptLoader
{
    public:
        spell_eject_all_passengers_script_effect() : SpellScriptLoader("spell_eject_all_passengers_script_effect") { }

        class spell_eject_all_passengers_script_effect_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_eject_all_passengers_script_effect_SpellScript)

            bool Load()
            {
                return GetCaster()->IsVehicle();
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                GetCaster()->GetVehicleKit()->RemoveAllPassengers();
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_eject_all_passengers_script_effect_SpellScript::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_eject_all_passengers_script_effect_SpellScript();
        }
};

class spell_devouring_flames : public SpellScriptLoader
{
    public:
        spell_devouring_flames() : SpellScriptLoader("spell_devouring_flames") { }

        class spell_devouring_flames_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_devouring_flames_SpellScript)

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                float dist = 1.0f - GetCaster()->GetDistance(GetHitUnit()) / 100;
                SetHitDamage(int32(GetHitDamage() * dist));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_devouring_flames_SpellScript::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_devouring_flames_SpellScript();
        }
};

void AddSC_boss_drahga_shadowburner()
{
    new boss_drahga_shadowburner();
    new npc_invoked_flaming_spirit();
    new npc_grim_batol_valiona();

    new spell_burning_shadowbolt();
    new spell_grim_batol_supernova();
    new spell_eject_all_passengers_script_effect();
    new spell_devouring_flames();
}
