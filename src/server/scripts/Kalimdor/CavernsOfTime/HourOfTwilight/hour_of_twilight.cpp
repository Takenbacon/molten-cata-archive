#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedSmoothEscortAI.h"
#include "CreatureTextMgr.h"
#include "Vehicle.h"
#include "hour_of_twilight.h"

const Position TwilightDrakeSP[5] =
{
    { 4097.822f, 359.431f, 75.855f, 2.443f },
    { 4097.642f, 377.991f, 78.702f, 2.705f },
    { 4091.112f, 346.806f, 85.905f, 3.734f },
    { 4092.437f, 410.660f, 96.030f, 3.351f },
    { 4094.593f, 388.328f, 90.809f, 2.862f },
};

class npc_hot_life_warden : public CreatureScript
{
    public:
        npc_hot_life_warden() : CreatureScript("npc_hot_life_warden") { }

    private:

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , drakePathId(0)
                , drakeId(0)
            { }

            enum
            {
                ACTION_READY_FOR_PLAYERS    = 1,
                ACTION_FLY_TO_TEMPLE_1      = 2,
                ACTION_FLY_TO_TEMPLE_2      = 3,

                SAY_LOOK                    = 1,
            };

            InstanceScript* instance;
            uint8 drakePathId;
            uint8 drakeId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SUMMONED_TRASH_ID && data < 5)
                {
                    drakeId = data;
                    drakePathId = (data * 3) + 1;
                    me->GetMotionMaster()->MoveSplinePath(drakePathId, true, true, 10.f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_READY_FOR_PLAYERS), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_READY_FOR_PLAYERS:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        break;
                    case ACTION_FLY_TO_TEMPLE_1:
                        me->GetMotionMaster()->MoveSplinePath(drakePathId + 1, true, true, 10.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_TO_TEMPLE_2), me->m_Events.CalculateTime(me->GetSplineDuration() - 250));
                        break;
                    case ACTION_FLY_TO_TEMPLE_2:
                        {
                            me->GetMotionMaster()->MoveSplinePath(drakePathId + 2, true, true, 10.f);

                            if (Creature* drake = me->SummonCreature(55636, TwilightDrakeSP[drakeId]))
                                if (drake->IsAIEnabled())
                                    drake->AI()->SetData(TYPE_SUMMONED_TRASH_ID, drakeId);

                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    Talk(SAY_LOOK, passenger->GetGUID(), true);
                        }
                        break;
                }
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (apply)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_TO_TEMPLE_1), me->m_Events.CalculateTime(2000));
                else
                {
                    me->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_SPELLCLICK);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                    me->CastSpell(who, 45472, false);
                    me->StopMoving();
                    me->RemoveAllAuras();
                    me->CastSpell(me, 29266, false);
                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    me->SendSetPlayHoverAnim(false);
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                    me->SendMovementSetSplineAnim(Movement::ToGround);
                    me->GetMotionMaster()->MoveFall();
                    me->DespawnOrUnsummon(10000);
                }
            }
        };
};

class npc_hot_twilight_drake : public CreatureScript
{
    public:
        npc_hot_twilight_drake() : CreatureScript("npc_hot_twilight_drake") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetHourOfTwilightAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , drakePathId(0)
            { }

            enum
            {
                ACTION_FLY_AWAY = 1,
            };

            InstanceScript* instance;
            uint8 drakePathId;

            void InitializeAI()
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetCanFly(true);
                me->SetDisableGravity(true);
                me->SendSetPlayHoverAnim(true);
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_SUMMONED_TRASH_ID && data < 5)
                {
                    drakePathId = data + 1;
                    me->GetMotionMaster()->MoveSplinePath(drakePathId, true, true, 10.f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_AWAY), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));

                    static const uint32 spellEntry[5] =
                    {
                        104375,
                        104230,
                        104374,
                        104373,
                        104376,
                    };

                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        me->SetTarget(summoner->GetGUID());
                        me->m_Events.AddEvent(new DelayEventCastSpell(me, spellEntry[data], summoner->GetGUID()), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                    }
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FLY_AWAY)
                {
                    me->GetMotionMaster()->MoveSplinePath(drakePathId + 5, true, true, 10.f);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }
        };
};

class spell_hot_teleporter : public SpellScriptLoader
{
    public:
        spell_hot_teleporter() : SpellScriptLoader("spell_hot_teleporter") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ScriptEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    if (InstanceScript* instance = target->GetInstanceScript())
                    {
                        if (instance->GetData(TYPE_ARCHBISHOP_EVENT) >= ARCHBISHOP_EVENT_INTRO_DONE)
                            target->CastSpell(target, 108930, false);
                        else if (instance->GetData(TYPE_ASIRA_EVENT) == ASIRA_EVENT_DONE)
                            target->CastSpell(target, 108929, false);
                        else if (instance->GetData(TYPE_ARCURION_EVENT) == ARCURION_EVENT_DONE)
                            target->CastSpell(target, 108928, false);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ScriptEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_hour_of_twilight()
{
    new npc_hot_life_warden();
    new npc_hot_twilight_drake();

    new spell_hot_teleporter();
}
