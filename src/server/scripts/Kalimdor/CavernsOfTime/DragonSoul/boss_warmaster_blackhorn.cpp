#include "dragon_soul.h"
#include "CreatureTextMgr.h"
#include "MapEvents.h"
#include "MoveSpline.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "Vehicle.h"
#include <array>

enum
{
    TYPE_SWAYZE                         = 0,
    TYPE_REEVS                          = 1,
    TYPE_BLACKHORN                      = 2,
    TYPE_GORIONA                        = 3,
    TYPE_MAX_COUNT                      = 4,
    TYPE_ASSAULT_DRAKE_ID               = 5,
    TYPE_CANNON_SIDE_ID                 = 6,
    TYPE_CANNON_LEFT                    = 7,
    TYPE_CANNON_RIGHT                   = 8,

    ACTION_CANNON_ENABLE                = -1,
    ACTION_CANNON_DISABLE               = -2,
    ACTION_HARPOON_ON                   = -3,
    ACTION_HARPOON_OFF                  = -4,
    ACTION_SKYFIRE_DAMAGED              = -5,
    ACTION_DECK_FIRE_GROWTH             = -6,
    ACTION_DECK_FIRE_REMOVE             = -7,
    ACTION_START_PHASE_TWO              = -8,
    ACTION_BLADE_RUSH                   = -9,
    ACTION_INFORM_TWILIGHT_ONSLAUGHT    = -10,
    ACTION_INFORM_TWILIGHT_SAPPER       = -11,
    ACTION_ATTACK_GORIONA               = -12,
    ACTION_INFORM_GORIONA_MOVE_LAND     = -13,
    ACTION_INFORM_GORIONA_FLY_AWAY      = -14,
    ACTION_RESET_ENCOUNTER              = -15,
    ACTION_DRAKE_ON_POSITION_LEFT       = -16,
    ACTION_DRAKE_ON_POSITION_RIGHT      = -17,
    ACTION_INFORM_BLACKHORN_DIED        = -18,
};

struct CannonEntry
{
    uint32 entry;
    Position pos;
};

const CannonEntry CannonSP[6]=
{
    {57260, {13441.600f, -12155.300f, 152.099f, 4.625f}},
    {57260, {13418.680f, -12153.390f, 152.120f, 4.660f}},
    {57260, {13443.970f, -12110.690f, 152.099f, 1.571f}},
    {57260, {13421.180f, -12110.610f, 152.131f, 1.571f}},
    {56681, {13430.160f, -12154.450f, 152.083f, 4.625f}},
    {56681, {13432.340f, -12110.610f, 152.082f, 1.571f}},
};

const Position EngineSP[4]=
{
    {13475.06f, -12093.89f, 139.8782f, 0.f},
    {13397.67f, -12100.14f, 142.0599f, 0.f},
    {13397.64f, -12162.70f, 142.6209f, 0.f},
    {13472.72f, -12173.79f, 139.0960f, 0.f},
};

const Position CommandoSP[6]=
{
    {13493.336f, -12169.158f, 155.533f, 5.664f},
    {13486.570f, -12181.080f, 155.498f, 4.590f},
    {13496.446f, -12101.331f, 155.417f, 0.421f},
    {13491.210f, -12089.250f, 155.498f, 1.518f},
    {13505.650f, -12138.510f, 170.561f, 0.000f},
    {13506.090f, -12133.110f, 170.561f, 0.000f},
};

const Position DeckhandSP[6]=
{
    {13415.46f, -12135.19f, 150.9122f, 4.537856f},
    {13419.65f, -12152.45f, 152.1717f, 3.874631f},
    {13455.62f, -12110.89f, 152.1398f, 1.326450f},
    {13414.24f, -12128.38f, 150.9055f, 2.391101f},
    {13421.81f, -12111.97f, 151.9886f, 2.003739f},
    {13487.61f, -12113.62f, 155.4139f, 4.014257f},
};

const Position DrakesSP[6]=
{
    {13607.50f, -12171.00f, 155.4982f, 2.011963f},
    {13608.74f, -12162.41f, 163.3623f, 2.011963f},
    {13607.50f, -12171.00f, 155.4982f, 2.011963f},
    {13624.19f, -12066.98f, 157.8710f, 2.011963f},
    {13612.98f, -12097.91f, 157.8710f, 2.011963f},
    {13630.78f, -12103.63f, 166.6226f, 2.011963f},
};

const float DrakesFacingAngle[6]=
{
    1.361357f,
    1.029744f,
    2.076942f,
    4.625123f,
    5.183628f,
    4.171337f
};

const float DrakesFlightPos[6][3]=
{
    {13433.30f, -12205.20f, 176.183f},
    {13410.30f, -12205.20f, 176.183f},
    {13452.48f, -12201.66f, 175.997f},
    {13433.30f, -12060.70f, 176.183f},
    {13410.10f, -12060.70f, 176.183f},
    {13453.30f, -12060.70f, 176.183f},
};

const float DrakesHarpoonPos[6][3]=
{
    {13430.44f, -12158.96f, 158.749f},
    {13428.49f, -12158.71f, 158.755f},
    {13432.10f, -12158.56f, 158.744f},
    {13432.43f, -12106.11f, 158.746f},
    {13430.48f, -12106.43f, 158.755f},
    {13434.11f, -12106.40f, 158.737f},
};

const float SapperWP[5][3]=
{
    {13468.621f, -12134.082f, 150.797f},
    {13474.906f, -12134.312f, 150.807f},
    {13477.820f, -12134.498f, 151.936f},
    {13481.433f, -12134.729f, 153.567f},
    {13484.111f, -12134.953f, 153.791f},
};

const Position FireStalkerSP[5]=
{
    {13395.83f, -12144.88f, 161.4096f, 0.f},
    {13459.93f, -12105.18f, 155.1799f, 0.f},
    {13494.36f, -12156.25f, 155.4958f, 0.f},
    {13366.94f, -12129.88f, 163.1623f, 0.f},
    {13471.40f, -12136.87f, 163.3683f, 0.f},
};

const Position MassiveExplosionSP[6]=
{
    {13491.310f, -12137.500f, 170.550f, 2.374f},
    {13490.290f, -12107.850f, 155.496f, 0.000f},
    {13422.490f, -12123.280f, 150.946f, 0.000f},
    {13438.560f, -12128.250f, 150.905f, 0.000f},
    {13454.640f, -12143.740f, 150.922f, 0.000f},
    {13427.830f, -12142.540f, 150.925f, 0.000f},
};

const Position SwayzeSP = {13468.190f, -12139.110f, 150.899f, 3.054f};

const Position ReevsSP = {13468.200f, -12142.130f, 150.897f, 3.089f};

const Position BlackhornSP = {13611.91f, -12101.67f, 167.7338f, 2.783865f};

const Position DeckFireControllerSP = {13461.180f, -12134.100f, 151.111f, 0.000f};

const Position InfiltratorSP = {13630.61f, -12132.06f, 166.6226f, 1.99f};

const Position PursuitControllerSP = {13441.630f, -12133.100f, 151.239f, 0.000f};

class boss_warmaster_blackhorn : public CreatureScript
{
    public:
        boss_warmaster_blackhorn() : CreatureScript("boss_warmaster_blackhorn") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, TYPE_WARMASTER_BLACKHORN) { }

            enum
            {
                EVENT_DEVASTATE         = 1,
                EVENT_SHOCKWAVE         = 2,
                EVENT_DISRUPTING_ROAR   = 3,
                EVENT_BERSERK           = 4,

                ACTION_START_FIGHT      = 1,
            };

            EventMap events;
            bool gorionaActive;
            bool achievement;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                _Reset();
                gorionaActive = true;
                achievement = false;
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply && me->IsAlive())
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(2500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        Talk(4);
                        me->CastSpell(me, 63984, false);
                        me->CastSpell(me, 108045, false);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        events.ScheduleEvent(EVENT_DEVASTATE, 8500);
                        events.ScheduleEvent(EVENT_DISRUPTING_ROAR, 10000);
                        events.ScheduleEvent(EVENT_SHOCKWAVE, 20000);
                        events.ScheduleEvent(EVENT_BERSERK, 240000);
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
                        break;
                    case ACTION_INFORM_GORIONA_FLY_AWAY:
                        gorionaActive = false;
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    achievement = bool(data);
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_ACHIEVEMENT_DATA)
                    return uint8(achievement);

                return 0;
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (gorionaActive && IsHeroic() && me->HealthBelowPctDamaged(20, damage))
                    me->CastSpell((Unit*)NULL, 110312, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
            }

            void KilledUnit(Unit* victim)
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(8);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
                Talk(9);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_INFORM_BLACKHORN_DIED);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_RESET_ENCOUNTER);

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEVASTATE:
                            me->CastSpell(me->GetVictim(), 108042, false);
                            events.ScheduleEvent(EVENT_DEVASTATE, 8500);
                            break;
                        case EVENT_DISRUPTING_ROAR:
                            Talk(5);
                            me->CastSpell((Unit*)NULL, 108044, false);
                            events.ScheduleEvent(EVENT_DISRUPTING_ROAR, 19000);
                            break;
                        case EVENT_SHOCKWAVE:
                            Talk(6);
                            me->CastSpell((Unit*)NULL, 110137, false);
                            events.ScheduleEvent(EVENT_SHOCKWAVE, 23000);
                            break;
                        case EVENT_BERSERK:
                            Talk(7);
                            me->CastSpell(me, 64238, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_blackhorn_goriona : public CreatureScript
{
    public:
        npc_blackhorn_goriona() : CreatureScript("npc_blackhorn_goriona") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_ON_POSITION           = 1,
                EVENT_TWILIGHT_ONSLAUGHT    = 2,
                EVENT_REMOVE_PASSENGER      = 3,
                EVENT_SET_FACING            = 4,
                EVENT_LAND_SHIP             = 5,
                EVENT_AGGRESSIVE            = 6,
                EVENT_FLY_UP                = 7,
                EVENT_FLY_AWAY              = 8,
                EVENT_TWILIGHT_FLAMES       = 9,
                EVENT_TWILIGHT_BREATH       = 10,
                EVENT_CONSUMING_SHROUD      = 11,
                EVENT_BROADSIDE             = 12, // 12-14
            };

            InstanceScript* instance;
            EventMap events;
            uint8 eventHealthPct;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                ASSERT(instance);
                Reset();
                EnableFly();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                eventHealthPct = IsHeroic() ? 80 : 20;
            }

            void IsSummonedBy(Unit* summoner)
            {
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 20.f);
                events.ScheduleEvent(EVENT_ON_POSITION, me->GetSplineDuration());
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_PHASE_TWO:
                        events.Reset();
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                        me->GetMotionMaster()->MoveSplinePath(2, true, true, 20.f);
                        events.ScheduleEvent(EVENT_REMOVE_PASSENGER, me->GetSplineDuration() + 250);
                        break;
                    case ACTION_INFORM_BLACKHORN_DIED:
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                        eventHealthPct = 0;
                        events.Reset();
                        events.ScheduleEvent(me->IsFlying() ? EVENT_FLY_AWAY : EVENT_FLY_UP, 0);
                        break;
                }
            }

            void EnableFly()
            {
                me->SendSetPlayHoverAnim(true);
                me->SetDisableGravity(true);
                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            }

            void DisableFly()
            {
                me->SendSetPlayHoverAnim(false);
                me->SetDisableGravity(false);
                me->RemoveByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (eventHealthPct)
                {
                    if (me->HealthBelowPctDamaged(eventHealthPct, damage))
                    {
                        switch (eventHealthPct)
                        {
                            case 80:
                                {
                                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                        if (summoner->IsAIEnabled())
                                            summoner->GetAI()->DoAction(ACTION_INFORM_GORIONA_MOVE_LAND);

                                    eventHealthPct = 20;
                                    me->GetMotionMaster()->MoveSplinePath(4, true, true, 20.f);
                                    events.Reset();
                                    events.ScheduleEvent(EVENT_LAND_SHIP, me->GetSplineDuration() + 500);
                                }
                                break;
                            case 20:
                                {
                                    eventHealthPct = 0;
                                    events.Reset();
                                    events.ScheduleEvent(IsHeroic() ? EVENT_FLY_UP : EVENT_FLY_AWAY, 0);

                                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                        if (summoner->IsAIEnabled())
                                            summoner->GetAI()->DoAction(ACTION_INFORM_GORIONA_FLY_AWAY);
                                }
                                break;
                        }
                    }
                }

                if (damage > me->GetHealth())
                    damage = 0;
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ON_POSITION:
                            {
                                if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, instance->GetGuidData(TYPE_WARMASTER_BLACKHORN)))
                                    blackhorn->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                me->SetFacingTo(0.8203048f);
                                me->SendSetPlayHoverAnim(true);
                                events.ScheduleEvent(EVENT_TWILIGHT_ONSLAUGHT, 35000);
                                events.ScheduleEvent(EVENT_BROADSIDE, 45000);
                            }
                            break;
                        case EVENT_TWILIGHT_ONSLAUGHT:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(ACTION_INFORM_TWILIGHT_ONSLAUGHT);

                                sCreatureTextMgr->SendChat(me, 1, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                me->CastSpell((Unit*)NULL, 107586, false);
                                events.ScheduleEvent(EVENT_TWILIGHT_ONSLAUGHT, 35000);
                            }
                            break;
                        case EVENT_REMOVE_PASSENGER:
                            eventHealthPct = IsHeroic() ? 80 : 20;
                            me->CastSpell(me, 60603, false);
                            me->CastSpell(me, 56685, false);
                            me->GetMotionMaster()->MoveSplinePath(3, true, true, 20.f);
                            events.ScheduleEvent(EVENT_SET_FACING, me->GetSplineDuration());
                            break;
                        case EVENT_SET_FACING:
                            me->SetFacingTo(5.157681f);
                            events.ScheduleEvent(EVENT_TWILIGHT_FLAMES, 3000);
                            break;
                        case EVENT_LAND_SHIP:
                            {
                                me->SendMovementSetSplineAnim(Movement::FlyToGround);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(13426.459f, -12123.34f, 150.854f, false, true);
                                init.SetAnimation(Movement::FlyToGround);
                                init.SetSmooth();
                                init.SetWalk(false);
                                init.SetFly();
                                init.Launch();
                                events.ScheduleEvent(EVENT_AGGRESSIVE, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_AGGRESSIVE:
                            DisableFly();
                            me->RemoveUnitMovementFlag(MOVEMENTFLAG_CAN_FLY | MOVEMENTFLAG_MASK_MOVING_FLY);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_TWILIGHT_BREATH, urand(3000, 7000));
                            events.ScheduleEvent(EVENT_CONSUMING_SHROUD, urand(10000, 20000));
                            break;
                        case EVENT_FLY_UP:
                            {
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                EnableFly();
                                me->CastSpell(me, 92569, false);

                                me->SendMovementSetSplineAnim(Movement::ToFly);
                                Movement::MoveSplineInit init(me);
                                init.MoveTo(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 10.f, false, true);
                                init.SetAnimation(Movement::ToFly);
                                init.SetSmooth();
                                init.SetWalk(false);
                                init.SetFly();
                                init.Launch();

                                events.ScheduleEvent(EVENT_FLY_AWAY, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_FLY_AWAY:
                            sCreatureTextMgr->SendChat(me, 2, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                            me->GetMotionMaster()->MoveSplinePath(5, true, true, 20.f);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                            break;
                        case EVENT_TWILIGHT_FLAMES:
                            me->CastSpell((Unit*)NULL, 108049, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_FLAMES, 8000);
                            break;
                        case EVENT_TWILIGHT_BREATH:
                            me->CastSpell((Unit*)NULL, 110212, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BREATH, 20000);
                            break;
                        case EVENT_CONSUMING_SHROUD:
                            me->CastSpell((Unit*)NULL, 110214, false);
                            events.ScheduleEvent(EVENT_CONSUMING_SHROUD, 30000);
                            break;
                        case EVENT_BROADSIDE + 0:
                        case EVENT_BROADSIDE + 1:
                        case EVENT_BROADSIDE + 2:
                            {
                                sCreatureTextMgr->SendChat(me, 3, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
                                me->CastSpell((Unit*)NULL, 110153, false);
                                uint32 nextFactor = eventId - EVENT_BROADSIDE + 1;

                                if (nextFactor <= 2)
                                    events.ScheduleEvent(EVENT_BROADSIDE + nextFactor, 90000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_blackhorn_skyfire : public CreatureScript
{
    public:
        npc_blackhorn_skyfire() : CreatureScript("npc_blackhorn_skyfire") { }

    private:
        class CommandoEvent : public BasicEvent
        {
            public:
                CommandoEvent(Creature* commando, Creature* cannon)
                    : m_commando(commando)
                    , m_cannon(cannon)
                { }

            private:
                bool Execute(uint64 /*time*/, uint32 /*diff*/)
                {
                    m_commando->EnterVehicle(m_cannon, 0);
                    return true;
                }

                Creature* m_commando;
                Creature* m_cannon;
        };

        class BoomEvent : public BasicEvent
        {
            public:
                BoomEvent(Unit* caster)
                    : _caster(caster)
                { }

                bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
                {
                    _caster->CastSpell((Unit*)NULL, 108132, false);
                    return true;
                }

            private:
                Unit* _caster;
        };

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , drakesRight(creature)
                , drakesLeft(creature)
                , summons(creature)
                , sappers(creature)
                , instance(creature->GetInstanceScript())
                , eventCreatureGUID()
                , engineGUID()
                , commandoGUID()
                , deckhandGUID()
                , cannonGUID()
                , fireStalerGUID()
                , massiveExplosionGUID()
            { }

            enum
            {
                SWAYZE_YELL_INTRO_1                 = 1,
                SWAYZE_YELL_INTRO_2                 = 2,
                SWAYZE_YELL_INTRO_3                 = 3,
                SWAYZE_YELL_INTRO_4                 = 4,
                SWAYZE_YELL_SAPPER                  = 5,
                SWAYZE_YELL_LOW_HEALTH              = 6,
                SWAYZE_YELL_SHIP_DESTROYED          = 7,
                SWAYZE_YELL_PHASE_2                 = 8,
                SWAYZE_YELL_VICTORY                 = 9,

                BLACKHORN_YELL_INTRO_1              = 1,
                BLACKHORN_YELL_INTRO_2              = 2,
                BLACKHORN_YELL_TWILIGHT_ONSLAUGHT   = 3,

                EVENT_BLACKHORN_YELL_INTRO_1        = 1,
                EVENT_SWAYZE_YELL_INTRO_3           = 2,
                EVENT_BLACKHORN_YELL_INTRO_2        = 3,
                EVENT_SWAYZE_YELL_INTRO_4           = 4,
                EVENT_SUMMON_ASSAULT_DRAKES         = 5, // 5-7
                EVENT_SUMMON_INFILTRATORS           = 8,
                EVENT_ENGINE_BOOM_1                 = 9,
                EVENT_ENGINE_BOOM_2                 = 10,
                EVENT_ENGINE_BOOM_3                 = 11,
                EVENT_ENGINE_BOOM_4                 = 12,
                EVENT_SWAYZE_AT_POSITION            = 13,
                EVENT_REEVS_AT_POSITION             = 14,
                EVENT_SWAYZE_YELL_VICTORY           = 15,
                EVENT_START_ENGINE                  = 16,

                BATTLE_STATE_NOT_STARTED            = 0,
                BATTLE_STATE_DRAKES_ATTACK          = 1,
                BATTLE_STATE_DRAKES_AT_SHIP         = 2,
                BATTLE_STATE_BLACKHORN              = 4,
                BATTLE_STATE_DONE                   = 5,

                ACTION_START_ENCOUNTER              = 1,
            };

            InstanceScript* instance;
            EventMap events;
            SummonList drakesLeft;
            SummonList drakesRight;
            SummonList sappers;
            SummonList summons;
            std::array<ObjectGuid, TYPE_MAX_COUNT> eventCreatureGUID;
            std::array<ObjectGuid, 4> engineGUID;
            std::array<ObjectGuid, 6> commandoGUID;
            std::array<ObjectGuid, 6> deckhandGUID;
            std::array<ObjectGuid, 6> cannonGUID;
            std::array<ObjectGuid, 5> fireStalerGUID;
            std::array<ObjectGuid, 6> massiveExplosionGUID;
            ObjectGuid deckFireGUID;
            ObjectGuid pursuitControllerGUID;
            uint8 eventHealthPct;
            uint8 battleState;
            uint8 drakesReadyOnRightCount;
            uint8 drakesReadyOnLeftCount;
            bool achievement;

            void InitializeAI()
            {
                ASSERT(instance);

                for (int i = 0; i < 6; ++i)
                    if (Creature* explosion = me->SummonCreature(57297, MassiveExplosionSP[i]))
                        massiveExplosionGUID[i] = explosion->GetGUID();

                if (Creature* deckFire = me->SummonCreature(57920, DeckFireControllerSP))
                    deckFireGUID = deckFire->GetGUID();

                if (Creature* controller = me->SummonCreature(56599, PursuitControllerSP))
                    pursuitControllerGUID = controller->GetGUID();

                Reset();
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                sappers.DespawnAll();
                summons.DespawnAll();
                drakesLeft.DespawnAll();
                drakesRight.DespawnAll();
                DespawnEventCreatures(engineGUID);
                DespawnEventCreatures(cannonGUID);
                DespawnEventCreatures(commandoGUID);
                DespawnEventCreatures(deckhandGUID);
                DespawnEventCreatures(fireStalerGUID);
                DespawnEventCreatures(eventCreatureGUID);

                for (int i = 0; i < 4; ++i)
                    if (Creature* engine = me->SummonCreature(57190, EngineSP[i]))
                        engineGUID[i] = engine->GetGUID();

                for (int i = 0; i < 6; ++i)
                    if (Creature* commando = me->SummonCreature(57264, CommandoSP[i]))
                        commandoGUID[i] = commando->GetGUID();

                for (int i = 0; i < 6; ++i)
                {
                    if (Creature*  deckhand = me->SummonCreature(57265, DeckhandSP[i]))
                    {
                        deckhandGUID[i] = deckhand->GetGUID();
                        deckhand->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_USE_STANDING);
                    }
                }

                if (Creature* controller = ObjectAccessor::GetCreature(*me, pursuitControllerGUID))
                    controller->CastSpell(controller, 109654, false);

                if (Creature* commando = ObjectAccessor::GetCreature(*me, commandoGUID[0]))
                    commando->GetMotionMaster()->MoveSplinePath(6, false, true, 0.f, true, false);

                if (Creature* commando = ObjectAccessor::GetCreature(*me, commandoGUID[2]))
                    commando->GetMotionMaster()->MoveSplinePath(7, false, true, 0.f, true, false);

                for (int i = 0; i < 5; ++i)
                    if (Creature* staler = me->SummonCreature(57852, FireStalkerSP[i]))
                        fireStalerGUID[i] = staler->GetGUID();

                if (instance->GetBossState(TYPE_SPINE_OF_DEATHWING) != DONE)
                {
                    if (Creature* swayze = me->SummonCreature(55870, SwayzeSP))
                        eventCreatureGUID[TYPE_SWAYZE] = swayze->GetGUID();

                    if (Creature* reevs = me->SummonCreature(55891, ReevsSP))
                        eventCreatureGUID[TYPE_REEVS] = reevs->GetGUID();
                }

                if (IsHeroic())
                    if (Creature* deckFire = ObjectAccessor::GetCreature(*me, deckFireGUID))
                        if (deckFire->IsAIEnabled())
                            deckFire->GetAI()->DoAction(ACTION_DECK_FIRE_REMOVE);

                for (int i = 0; i < 6; ++i)
                {
                    if (Creature* cannon = me->SummonCreature(CannonSP[i].entry, CannonSP[i].pos))
                    {
                        cannonGUID[i] = cannon->GetGUID();

                        if (cannon->IsAIEnabled())
                        {
                            uint8 cannonSideId = TYPE_CANNON_LEFT;

                            switch (i)
                            {
                                case 0:
                                case 1:
                                case 4:
                                    cannonSideId = TYPE_CANNON_RIGHT;
                                    break;
                            }

                            cannon->GetAI()->SetData(TYPE_CANNON_SIDE_ID, cannonSideId);
                        }
                    }
                }

                battleState = BATTLE_STATE_NOT_STARTED;
                drakesReadyOnRightCount = 0;
                drakesReadyOnLeftCount = 0;
                eventHealthPct = 80;
                achievement = true;
            }

            void EnterEvadeMode()
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                instance->SetData(TYPE_WARMASTER_BLACKHORN, NOT_STARTED);
                instance->SetBossState(TYPE_WARMASTER_BLACKHORN, NOT_STARTED);
                ScriptedAI::EnterEvadeMode();
            }

            template <size_t N>
            void DespawnEventCreatures(std::array<ObjectGuid, N> &creatureGuids)
            {
                for (auto &guid : creatureGuids)
                {
                    if (Creature* creature = ObjectAccessor::GetCreature(*me, guid))
                        creature->DespawnOrUnsummon();

                    guid.Clear();
                }
            }

            void BlackhornStartFight()
            {
                if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                {
                    if (goriona->IsAIEnabled())
                        goriona->GetAI()->DoAction(ACTION_START_PHASE_TWO);

                    if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                        if (swayze->IsAIEnabled())
                            swayze->AI()->Talk(SWAYZE_YELL_PHASE_2);

                    for (int i = 0; i < 4; ++i)
                        if (Creature* cannon = ObjectAccessor::GetCreature(*me, cannonGUID[i]))
                            if (cannon->IsAIEnabled())
                                cannon->GetAI()->DoAction(ACTION_ATTACK_GORIONA);

                    if (IsHeroic())
                        if (Creature* deckFire = ObjectAccessor::GetCreature(*me, deckFireGUID))
                            if (deckFire->IsAIEnabled())
                                deckFire->GetAI()->DoAction(ACTION_START_PHASE_TWO);

                    sappers.SetDespawnLock(true);

                    for (SummonList::const_iterator itr = sappers.begin(); itr != sappers.end(); ++itr)
                        if(Creature* sapper = ObjectAccessor::GetCreature(*me, *itr))
                            if (sapper->IsAIEnabled())
                                sapper->GetAI()->DoAction(ACTION_START_PHASE_TWO);

                    sappers.SetDespawnLock(false);

                    battleState = BATTLE_STATE_BLACKHORN;
                }

                if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_BLACKHORN]))
                    if (blackhorn->IsAIEnabled())
                        blackhorn->GetAI()->SetData(TYPE_ACHIEVEMENT_DATA, uint8(achievement));
            }

            void SpellHit(Unit* /*caster*/, const SpellInfo* spell)
            {
                if (achievement && spell->Id == 107501)
                    achievement = false;
            }

            void SkyfireDamaged()
            {
                if (!(battleState & BATTLE_STATE_BLACKHORN))
                    if (IsHeroic())
                        if (Creature* deckFire = ObjectAccessor::GetCreature(*me, deckFireGUID))
                            if (deckFire->IsAIEnabled())
                                deckFire->GetAI()->DoAction(ACTION_SKYFIRE_DAMAGED);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (eventHealthPct)
                {
                    if (me->HealthBelowPctDamaged(eventHealthPct, damage))
                    {
                        switch (eventHealthPct)
                        {
                            case 80:
                                SkyfireDamaged();
                                eventHealthPct = 75;
                                break;
                            case 75:
                                {
                                    for (int i = 0; i < 2; ++i)
                                        if (Creature* stalker = ObjectAccessor::GetCreature(*me, fireStalerGUID[i]))
                                            stalker->CastSpell(stalker, 109245, false);

                                    eventHealthPct = 60;
                                }
                                break;
                            case 60:
                                SkyfireDamaged();
                                eventHealthPct = 50;
                                break;
                            case 50:
                                {
                                    for (int i = 2; i < 4; ++i)
                                        if (Creature* stalker = ObjectAccessor::GetCreature(*me, fireStalerGUID[i]))
                                            stalker->CastSpell(stalker, 109245, false);

                                    eventHealthPct = 40;
                                }
                                break;
                            case 40:
                                SkyfireDamaged();
                                eventHealthPct = 25;
                                break;
                            case 25:
                                {
                                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, fireStalerGUID[4]))
                                        stalker->CastSpell(stalker, 109245, false);

                                    if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                        if (swayze->IsAIEnabled())
                                            swayze->AI()->Talk(SWAYZE_YELL_LOW_HEALTH);

                                    eventHealthPct = 20;
                                }
                                break;
                            case 20:
                                SkyfireDamaged();
                                eventHealthPct = 3;
                                break;
                            case 3:
                                {
                                    if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                        if (swayze->IsAIEnabled())
                                            swayze->AI()->Talk(SWAYZE_YELL_SHIP_DESTROYED);

                                    eventHealthPct = 0;
                                }
                                break;
                        }
                    }
                }

                if (me->GetHealth() <= damage)
                {
                    for (int i = 0; i < 6; ++i)
                    {
                        if (Creature* explosion = ObjectAccessor::GetCreature(*me, massiveExplosionGUID[i]))
                        {
                            explosion->m_Events.AddEvent(new BoomEvent(explosion), explosion->m_Events.CalculateTime(urand(0, 500)));
                            explosion->m_Events.AddEvent(new BoomEvent(explosion), explosion->m_Events.CalculateTime(urand(1500, 2500)));
                            explosion->m_Events.AddEvent(new BoomEvent(explosion), explosion->m_Events.CalculateTime(urand(3000, 4500)));
                        }
                    }

                    damage = 0;
                    EnterEvadeMode();
                }
            }

            void StartEncounter()
            {
                if (Creature* blackhorn = me->SummonCreature(56427, BlackhornSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1200000))
                {
                    eventCreatureGUID[TYPE_BLACKHORN] = blackhorn->GetGUID();
                    blackhorn->SetInCombatWithZone();

                    if (Creature* goriona = me->SummonCreature(56781, *blackhorn))
                    {
                        eventCreatureGUID[TYPE_GORIONA] = goriona->GetGUID();
                        blackhorn->EnterVehicle(goriona, 0);
                    }
                }

                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                    if (swayze->IsAIEnabled())
                        swayze->AI()->Talk(SWAYZE_YELL_INTRO_2);

                battleState = BATTLE_STATE_DRAKES_ATTACK;
                events.ScheduleEvent(EVENT_ENGINE_BOOM_1, 4000);
                events.ScheduleEvent(EVENT_BLACKHORN_YELL_INTRO_1, 7000);
                events.ScheduleEvent(EVENT_SUMMON_ASSAULT_DRAKES, 11000);
                events.ScheduleEvent(EVENT_SUMMON_INFILTRATORS, urand(35000, 45000));
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_WARMASTER_BLACKHORN)
                {
                    switch (data)
                    {
                        case SPECIAL:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    swayze->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_ENCOUNTER), me->m_Events.CalculateTime(10000));
                            }
                            break;
                        case IN_PROGRESS:
                            StartEncounter();
                            break;
                    }
                }
                else if (type == TYPE_SPINE_OF_DEATHWING)
                {
                    switch (data)
                    {
                        case NOT_STARTED:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    swayze->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            }
                            break;
                        case DONE:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                {
                                    eventCreatureGUID[TYPE_SWAYZE].Clear();
                                    swayze->DespawnOrUnsummon();
                                }

                                if (Creature* reevs = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_REEVS]))
                                {
                                    eventCreatureGUID[TYPE_REEVS].Clear();
                                    reevs->DespawnOrUnsummon();
                                }
                            }
                            break;
                    }
                }
            }

            ObjectGuid GetGUID(int32 type) const
            {
                switch (type)
                {
                    case TYPE_CANNON_RIGHT:
                        {
                            if (!drakesRight.empty() && drakesReadyOnRightCount)
                                return *drakesRight.begin();
                        }
                        break;
                    case TYPE_CANNON_LEFT:
                        {
                            if (!drakesLeft.empty() && drakesReadyOnLeftCount)
                                return *drakesLeft.begin();
                        }
                        break;
                    case TYPE_GORIONA:
                        return eventCreatureGUID[TYPE_GORIONA];
                }

                return ObjectGuid::Empty;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        StartEncounter();
                        break;
                    case ACTION_DRAKE_ON_POSITION_RIGHT:
                        {
                            ++drakesReadyOnRightCount;

                            for (int i = 0; i < 2; ++i)
                                EnableCannon(cannonGUID[i]);

                            EnableCannon(cannonGUID[4]);
                        }
                        break;
                    case ACTION_DRAKE_ON_POSITION_LEFT:
                        {
                            ++drakesReadyOnLeftCount;

                            for (int i = 2; i < 4; ++i)
                                EnableCannon(cannonGUID[i]);

                            EnableCannon(cannonGUID[5]);
                        }
                        break;
                    case ACTION_INFORM_TWILIGHT_ONSLAUGHT:
                        {
                            if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_BLACKHORN]))
                                if (blackhorn->IsAIEnabled())
                                    blackhorn->AI()->Talk(BLACKHORN_YELL_TWILIGHT_ONSLAUGHT);
                        }
                        break;
                    case ACTION_INFORM_TWILIGHT_SAPPER:
                        {
                            if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                if (swayze->IsAIEnabled())
                                    swayze->AI()->Talk(SWAYZE_YELL_SAPPER);
                        }
                        break;
                    case ACTION_INFORM_GORIONA_MOVE_LAND:
                        {
                            for (uint8 i = 0; i < 6; ++i)
                                DisableCannon(cannonGUID[i]);
                        }
                        break;
                    case ACTION_INFORM_GORIONA_FLY_AWAY:
                        {
                            if (IsHeroic())
                            {
                                if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_BLACKHORN]))
                                    if (blackhorn->IsAIEnabled())
                                        blackhorn->GetAI()->DoAction(ACTION_INFORM_GORIONA_FLY_AWAY);
                            }
                            else
                            {
                                for (uint8 i = 0; i < 6; ++i)
                                    DisableCannon(cannonGUID[i]);
                            }
                        }
                        break;
                    case ACTION_RESET_ENCOUNTER:
                        EnterEvadeMode();
                        break;
                    case ACTION_INFORM_BLACKHORN_DIED:
                        {
                            events.Reset();
                            sappers.DespawnAll();
                            summons.DespawnAll();
                            drakesLeft.DespawnAll();
                            drakesRight.DespawnAll();
                            DespawnEventCreatures(deckhandGUID);
                            DespawnEventCreatures(fireStalerGUID);
                            me->DeleteThreatList();
                            me->CombatStop();

                            for (int i = 0; i < 6; ++i)
                            {
                                if (Creature* commando = ObjectAccessor::GetCreature(*me, commandoGUID[i]))
                                {
                                    commando->DeleteThreatList();
                                    commando->CombatStop();
                                }
                            }

                            for (uint8 i = 0; i < 6; ++i)
                            {
                                if (Creature* cannon = ObjectAccessor::GetCreature(*me, cannonGUID[i]))
                                {
                                    cannon->DeleteThreatList();
                                    cannon->CombatStop();
                                }

                                DisableCannon(cannonGUID[i]);
                            }

                            if (IsHeroic())
                                if (Creature* deckFire = ObjectAccessor::GetCreature(*me, deckFireGUID))
                                    if (deckFire->IsAIEnabled())
                                        deckFire->GetAI()->DoAction(ACTION_DECK_FIRE_REMOVE);

                            if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                                if (goriona->IsAIEnabled())
                                    goriona->GetAI()->DoAction(ACTION_INFORM_BLACKHORN_DIED);

                            if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                            {
                                swayze->GetMotionMaster()->MoveSplinePath(2, false, true, 3.f);
                                events.ScheduleEvent(EVENT_SWAYZE_AT_POSITION, swayze->GetSplineDuration() + 250);
                            }

                            if (Creature* reevs = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_REEVS]))
                            {
                                reevs->GetMotionMaster()->MoveSplinePath(2, false, true, 3.5f);
                                events.ScheduleEvent(EVENT_REEVS_AT_POSITION, reevs->GetSplineDuration() + 250);
                            }

                            battleState = BATTLE_STATE_DONE;
                            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
                            instance->SetData(TYPE_WARMASTER_BLACKHORN, DONE);
                        }
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56781:
                    case 56854:
                    case 56848:
                    case 57470:
                        summons.Summon(summoned);
                        break;
                    case 56922:
                    case 56923:
                        sappers.Summon(summoned);
                        break;
                }

                summoned->SetInCombatWithZone();
            }

            void DisableCannon(ObjectGuid & guid)
            {
                if (Creature* cannon = ObjectAccessor::GetCreature(*me, guid))
                    if (cannon->IsAIEnabled())
                        cannon->GetAI()->DoAction(ACTION_CANNON_DISABLE);
            }

            void EnableCannon(ObjectGuid & guid)
            {
                if (Creature* cannon = ObjectAccessor::GetCreature(*me, guid))
                    if (cannon->IsAIEnabled())
                        if (Vehicle* vehicle = cannon->GetVehicleKit())
                            if (vehicle->GetPassenger(0))
                                cannon->GetAI()->DoAction(ACTION_CANNON_ENABLE);
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*killer*/)
            {
                switch (summoned->GetEntry())
                {
                    case 56855:
                        {
                            drakesRight.Despawn(summoned);

                            if (drakesReadyOnRightCount)
                                --drakesReadyOnRightCount;

                            if (drakesRight.empty() || !drakesReadyOnRightCount)
                            {
                                for (int i = 0; i < 2; ++i)
                                    DisableCannon(cannonGUID[i]);

                                DisableCannon(cannonGUID[4]);

                                if (battleState & BATTLE_STATE_DRAKES_AT_SHIP && drakesLeft.empty())
                                {
                                    events.Reset();
                                    BlackhornStartFight();
                                }
                            }
                            else
                                EnableCannon(cannonGUID[4]);
                        }
                        break;
                    case 56587:
                        {
                            drakesLeft.Despawn(summoned);

                            if (drakesReadyOnLeftCount)
                                --drakesReadyOnLeftCount;

                            if (drakesLeft.empty() || drakesReadyOnLeftCount)
                            {
                                for (int i = 2; i < 4; ++i)
                                    DisableCannon(cannonGUID[i]);

                                DisableCannon(cannonGUID[5]);

                                if (battleState & BATTLE_STATE_DRAKES_AT_SHIP && drakesRight.empty())
                                {
                                    events.Reset();
                                    BlackhornStartFight();
                                }
                            }
                            else
                                EnableCannon(cannonGUID[5]);
                        }
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 56855:
                        drakesRight.Despawn(summoned);
                        break;
                    case 56587:
                        drakesLeft.Despawn(summoned);
                        break;
                    case 56781:
                    case 56854:
                    case 56848:
                    case 57470:
                        summons.Despawn(summoned);
                        break;
                    case 56922:
                    case 56923:
                        sappers.Despawn(summoned);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_ENGINE_BOOM_1:
                            {
                                if (Creature* engine = ObjectAccessor::GetCreature(*me, engineGUID[0]))
                                    if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                                        goriona->CastSpell(engine, 107583, false);

                                events.ScheduleEvent(EVENT_ENGINE_BOOM_2, 5000);
                            }
                            break;
                        case EVENT_ENGINE_BOOM_2:
                            {
                                if (Creature* engine = ObjectAccessor::GetCreature(*me, engineGUID[1]))
                                    if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                                        goriona->CastSpell(engine, 107583, false);

                                events.ScheduleEvent(EVENT_ENGINE_BOOM_3, 7000);
                            }
                            break;
                        case EVENT_ENGINE_BOOM_3:
                            {
                                if (Creature* engine = ObjectAccessor::GetCreature(*me, engineGUID[2]))
                                {
                                    if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                                    {
                                        goriona->CastSpell(engine, 107583, false);
                                        goriona->CastSpell((Unit*)NULL, 107513, false);
                                    }
                                }

                                if (Creature* controller = ObjectAccessor::GetCreature(*me, pursuitControllerGUID))
                                    controller->RemoveAura(109654);

                                events.ScheduleEvent(EVENT_ENGINE_BOOM_4, 3000);
                            }
                            break;
                        case EVENT_ENGINE_BOOM_4:
                            {
                                if (Creature* engine = ObjectAccessor::GetCreature(*me, engineGUID[3]))
                                    if (Creature* goriona = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_GORIONA]))
                                        goriona->CastSpell(engine, 107583, false);
                            }
                            break;
                        case EVENT_BLACKHORN_YELL_INTRO_1:
                            {
                                if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_BLACKHORN]))
                                    if (blackhorn->IsAIEnabled())
                                        blackhorn->AI()->Talk(BLACKHORN_YELL_INTRO_1);

                                events.ScheduleEvent(EVENT_SWAYZE_YELL_INTRO_3, 7000);
                            }
                            break;
                        case EVENT_SWAYZE_YELL_INTRO_3:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    if (swayze->IsAIEnabled())
                                        swayze->AI()->Talk(SWAYZE_YELL_INTRO_3);

                                events.ScheduleEvent(EVENT_BLACKHORN_YELL_INTRO_2, 6000);
                            }
                            break;
                        case EVENT_BLACKHORN_YELL_INTRO_2:
                            {
                                if (Creature* blackhorn = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_BLACKHORN]))
                                    if (blackhorn->IsAIEnabled())
                                        blackhorn->AI()->Talk(BLACKHORN_YELL_INTRO_2);

                                events.ScheduleEvent(EVENT_SWAYZE_YELL_INTRO_4, 7000);
                            }
                            break;
                        case EVENT_SWAYZE_YELL_INTRO_4:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                {
                                    if (swayze->IsAIEnabled())
                                        swayze->AI()->Talk(SWAYZE_YELL_INTRO_4);

                                    swayze->GetMotionMaster()->MoveSplinePath(1);
                                }

                                if (Creature* reevs = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_REEVS]))
                                    reevs->GetMotionMaster()->MoveSplinePath(1);

                                for (int i = 0; i < 6; ++i)
                                {
                                    if (Creature* commando = ObjectAccessor::GetCreature(*me, commandoGUID[i]))
                                    {
                                        if (Creature* cannon = ObjectAccessor::GetCreature(*me, cannonGUID[i]))
                                        {
                                            commando->GetMotionMaster()->MoveSplinePath(i, false, false, 0.f, false, false);
                                            commando->m_Events.AddEvent(new CommandoEvent(commando, cannon), commando->m_Events.CalculateTime(commando->GetSplineDuration()));
                                        }
                                    }
                                }

                                for (int i = 0; i < 6; ++i)
                                {
                                    if (Creature* deckhand = ObjectAccessor::GetCreature(*me, deckhandGUID[i]))
                                    {
                                        deckhand->SetUInt32Value(UNIT_NPC_EMOTESTATE, 0);
                                        deckhand->GetMotionMaster()->MoveSplinePath(i < 5 ? 1 : 2, false, false, 0.f, false, false);
                                        deckhand->DespawnOrUnsummon(deckhand->GetSplineDuration());
                                    }
                                }
                            }
                            break;
                        case EVENT_SUMMON_ASSAULT_DRAKES + 0:
                        case EVENT_SUMMON_ASSAULT_DRAKES + 1:
                        case EVENT_SUMMON_ASSAULT_DRAKES + 2:
                            {
                                uint8 drakesId = eventId - EVENT_SUMMON_ASSAULT_DRAKES;

                                if (Creature* drake = me->SummonCreature(56855, DrakesSP[drakesId], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                {
                                    if (drake->IsAIEnabled())
                                        drake->GetAI()->SetData(TYPE_ASSAULT_DRAKE_ID, drakesId);

                                    if (Creature* dragonrider = me->SummonCreature(56854, *drake, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                        dragonrider->EnterVehicle(drake, 0);

                                    drakesRight.Summon(drake);
                                }

                                if (Creature* drake = me->SummonCreature(56587, DrakesSP[drakesId + 3], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                {
                                    if (drake->IsAIEnabled())
                                        drake->GetAI()->SetData(TYPE_ASSAULT_DRAKE_ID, drakesId + 3);

                                    if (Creature* dragonrider = me->SummonCreature(56848, *drake, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                        dragonrider->EnterVehicle(drake, 0);

                                    drakesLeft.Summon(drake);
                                }

                                if (drakesId >= 2)
                                {
                                    battleState = BATTLE_STATE_DRAKES_AT_SHIP;
                                    return;
                                }

                                events.ScheduleEvent(eventId + 1, 60000);
                            }
                            break;
                        case EVENT_SUMMON_INFILTRATORS:
                            {
                                if (Creature* drake = me->SummonCreature(56922, InfiltratorSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                {
                                    if (Creature* sapper = me->SummonCreature(56923, *drake, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 60000))
                                    {
                                        sapper->EnterVehicle(drake, 0);

                                        if (Creature* bundle = me->SummonCreature(57470, *drake))
                                            bundle->EnterVehicle(sapper, 0);
                                    }
                                }

                                events.ScheduleEvent(EVENT_SUMMON_INFILTRATORS, urand(35000, 45000));
                            }
                            break;
                        case EVENT_SWAYZE_AT_POSITION:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    swayze->SetFacingTo(SwayzeSP.GetOrientation());

                                events.ScheduleEvent(EVENT_SWAYZE_YELL_VICTORY, 2000);
                            }
                            break;
                        case EVENT_REEVS_AT_POSITION:
                            {
                                if (Creature* reevs = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_REEVS]))
                                    reevs->SetFacingTo(ReevsSP.GetOrientation());
                            }
                            break;
                        case EVENT_SWAYZE_YELL_VICTORY:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    if (swayze->IsAIEnabled())
                                        swayze->AI()->Talk(SWAYZE_YELL_VICTORY);

                                events.ScheduleEvent(EVENT_START_ENGINE, 5000);
                            }
                            break;
                        case EVENT_START_ENGINE:
                            {
                                if (Creature* swayze = ObjectAccessor::GetCreature(*me, eventCreatureGUID[TYPE_SWAYZE]))
                                    swayze->SetFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);

                                if (Creature* controller = ObjectAccessor::GetCreature(*me, pursuitControllerGUID))
                                {
                                    controller->CastSpell(controller, 109654, false);
                                    controller->CastSpell((Unit*)NULL, 107514, false);
                                }

                                DespawnEventCreatures(engineGUID);
                            }
                            break;
                    }
                }
            }
        };
};

const Position BrigadeSP = {13467.136f, -12134.176f, 150.786f, 3.07f};

class npc_blackhorn_deck_fire_controller : public CreatureScript
{
    public:
        npc_blackhorn_deck_fire_controller() : CreatureScript("npc_blackhorn_deck_fire_controller") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

    public:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        public:
            enum
            {
                DECK_FIRE_INDEX_NULL            = -1,

                DECK_FIRE_STATE_NULL            = 0,
                DECK_FIRE_STATE_ACTIVE          = 1,

                DECK_FIRE_MAX_COUNT             = 96,

                SPELL_DECK_FIRE_SPAWN           = 109470,
                SPELL_DECK_FIRE_DAMAGE          = 110095,
                SPELL_DECK_FIRE_VISUAL_FLAME    = 109445,
                SPELL_DECK_FIRE_CONTROL_DAMAGE  = 110092,

                TYPE_SPAWN_FIRE_BRIGADE_ID      = 1,
                TYPE_MOVE_TO_DECK_FIRE_ID       = 4,
                TYPE_EXTINGUISH_DECK_FIRE_ID    = 5,
                TYPE_SELECT_NEXT_DECK_FIRE_ID   = 6,
                TYPE_DESPAWN_FIRE_BRIGADE_ID    = 7,

                DECKFIRE_EVENT_ID               = 1057920,
            };

            void CheckDeckFireTarget(Unit* target)
            {
                for (DeckFireType::iterator wave = deckFireWave.begin(); wave != deckFireWave.end(); ++wave)
                {
                    for (DeckFireWaveType::iterator flame = wave->begin(); flame != wave->end(); ++flame)
                    {
                        if (target->GetExactDist2dSq(deckFire[*flame].x, deckFire[*flame].y) <= 16)
                        {
                            me->CastSpell(target, SPELL_DECK_FIRE_DAMAGE, false);
                            return;
                        }
                    }
                }
            }

            void FindOnslaughtVortex(float & x, float & y)
            {
                // Don't use first row for onslaught
                int16 startIndex = urand(8, DECK_FIRE_MAX_COUNT - 1);
                int16 index = startIndex;

                do
                {
                    ++index;

                    if (index >= DECK_FIRE_MAX_COUNT)
                        index = 8;

                    if (deckFire[index].state == DECK_FIRE_STATE_NULL)
                    {
                        x = deckFire[index].x;
                        y = deckFire[index].y;
                        return;
                    }
                }
                while (index != startIndex);

                x = deckFire[startIndex].x;
                y = deckFire[startIndex].y;
                return;
            }

        private:
            typedef std::vector<int16> DeckFireWaveType;
            typedef std::list<DeckFireWaveType> DeckFireType;

            struct DeckFireVortex
            {
                uint8 state;
                int16 neighborIndex[8];
                float x, y;
            };

            struct DeckFireBrigade
            {
                ObjectGuid brigadeGUID;
                int16 extinguishIndex;
                DeckFireWaveType* wave;
            };

            typedef std::vector<DeckFireBrigade> BrigadeType;

            BrigadeType brigades;
            DeckFireType deckFireWave;
            DeckFireVortex deckFire[DECK_FIRE_MAX_COUNT];

            void InitializeAI()
            {
                InitDeckFire();
            }

            void InitDeckFire()
            {
                float centralY = -12116.9f;
                float centralX = 13412.4f;
                int16 rowLength = 8;
                int16 rowCount = 12;
                int16 lastRowIndex = 11;
                int16 currIndex = 0;

                for (int16 rowIndex = 0; rowIndex < rowCount; ++rowIndex)
                {
                    float currY = centralY;
                    float currX = centralX + 5 * rowIndex;

                    int16 nextStart = currIndex + rowLength;
                    int16 prevStart = currIndex - rowLength;

                    for (int16 vortexIndex = 0; vortexIndex < rowLength; ++vortexIndex)
                    {
                        if (vortexIndex < rowLength - 1)
                            deckFire[currIndex].neighborIndex[0] = currIndex + 1;
                        else deckFire[currIndex].neighborIndex[0] = DECK_FIRE_INDEX_NULL;

                        if (vortexIndex > 0)
                            deckFire[currIndex].neighborIndex[4] = currIndex - 1;
                        else deckFire[currIndex].neighborIndex[4] = DECK_FIRE_INDEX_NULL;

                        if (rowIndex < lastRowIndex)
                        {
                            int16 shift = vortexIndex - 1;

                            for (int16 i = 0; i < 3; ++i)
                            {
                                if (shift < 0 || shift >= rowLength)
                                    deckFire[currIndex].neighborIndex[5 + i] = DECK_FIRE_INDEX_NULL;
                                else deckFire[currIndex].neighborIndex[5 + i] = nextStart + shift;

                                ++shift;
                            }
                        }
                        else
                        {
                            for (int16 i = 0; i < 3; ++i)
                                deckFire[currIndex].neighborIndex[5 + i] = DECK_FIRE_INDEX_NULL;
                        }

                        if (rowIndex > 0)
                        {
                            int16 shift = vortexIndex - 1;

                            for (int16 i = 0; i < 3; ++i)
                            {
                                if (shift < 0 || shift >= rowLength)
                                    deckFire[currIndex].neighborIndex[3 - i] = DECK_FIRE_INDEX_NULL;
                                else deckFire[currIndex].neighborIndex[3 - i] = prevStart + shift;

                                ++shift;
                            }
                        }
                        else
                        {
                            for (int16 i = 0; i < 3; ++i)
                                deckFire[currIndex].neighborIndex[3 - i] = DECK_FIRE_INDEX_NULL;
                        }

                        deckFire[currIndex].x = currX;
                        deckFire[currIndex].y = currY;
                        deckFire[currIndex].state = DECK_FIRE_STATE_NULL;
                        currY -= 5;
                        ++currIndex;
                    }
                }
            }

            void DeckFireSpawn()
            {
                int16 startIndex = urand(0, DECK_FIRE_MAX_COUNT - 1);
                int16 index = startIndex;

                do
                {
                    if (deckFire[index].state == DECK_FIRE_STATE_NULL)
                    {
                        deckFire[index].state = DECK_FIRE_STATE_ACTIVE;
                        DeckFireWaveType newWave;
                        newWave.push_back(index);
                        deckFireWave.push_back(newWave);
                        float z = me->GetMap()->GetHeight(deckFire[index].x, deckFire[index].y, 175.f);
                        me->CastSpell(deckFire[index].x, deckFire[index].y, z, SPELL_DECK_FIRE_SPAWN, false);
                        DeckFireBrigade newBrigade;
                        newBrigade.extinguishIndex = index;
                        newBrigade.wave = &deckFireWave.back();
                        newBrigade.brigadeGUID.Clear();
                        brigades.push_back(newBrigade);
                        me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_SPAWN_FIRE_BRIGADE_ID, brigades.size() - 1), me->m_Events.CalculateTime(1000), true, DECKFIRE_EVENT_ID);
                        return;
                    }

                    ++index;

                    if (index >= DECK_FIRE_MAX_COUNT)
                        index = 0;
                }
                while (index != startIndex);
            }

            void DeckFireDespawnAll()
            {
                for (int i = 0; i < DECK_FIRE_MAX_COUNT; ++i)
                    deckFire[i].state = DECK_FIRE_STATE_NULL;

                for (BrigadeType::const_iterator itr = brigades.begin(); itr != brigades.end(); ++itr)
                    if (Creature* brigade = ObjectAccessor::GetCreature(*me, itr->brigadeGUID))
                        brigade->DespawnOrUnsummon();

                deckFireWave.clear();
                brigades.clear();
                DragonSoul::RemoveAllAurasFromCreature(me);
                me->RemoveDynObject(SPELL_DECK_FIRE_VISUAL_FLAME);
                me->RemoveDynObject(SPELL_DECK_FIRE_SPAWN);
                me->m_Events.DeleteEventId(DECKFIRE_EVENT_ID);
                me->m_Events.DeleteEventId(DECKFIRE_EVENT_ID + 1);
            }

            void DeckFireGrowth()
            {
                for (DeckFireType::iterator wave = deckFireWave.begin(); wave != deckFireWave.end(); ++wave)
                {
                    DeckFireWaveType temp_wave;

                    for (DeckFireWaveType::iterator flame = wave->begin(); flame != wave->end(); ++flame)
                    {
                        for (int i = 0; i < 8; ++i)
                        {
                            int16 currIndex = deckFire[*flame].neighborIndex[i];

                            if (currIndex != DECK_FIRE_INDEX_NULL)
                                if (deckFire[currIndex].state == DECK_FIRE_STATE_NULL)
                                    temp_wave.push_back(currIndex);
                        }
                    }

                    if (!temp_wave.empty())
                    {
                        std::random_shuffle(temp_wave.begin(), temp_wave.end());

                        if (temp_wave.size() > 2)
                            temp_wave.resize(2);

                        for (DeckFireWaveType::iterator flame = temp_wave.begin(); flame != temp_wave.end(); ++flame)
                        {
                            deckFire[*flame].state = DECK_FIRE_STATE_ACTIVE;
                            float z = me->GetMap()->GetHeight(deckFire[*flame].x, deckFire[*flame].y, 175.f);
                            me->CastSpell(deckFire[*flame].x, deckFire[*flame].y, z, SPELL_DECK_FIRE_VISUAL_FLAME, true);
                        }

                        wave->insert(wave->end(), temp_wave.begin(), temp_wave.end());
                    }
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SKYFIRE_DAMAGED:
                        me->CastSpell(me, SPELL_DECK_FIRE_CONTROL_DAMAGE, false);
                        me->m_Events.DeleteEventId(DECKFIRE_EVENT_ID + 1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DECK_FIRE_GROWTH), me->m_Events.CalculateTime(urand(2000, 6000)), true, DECKFIRE_EVENT_ID + 1);
                        DeckFireSpawn();
                        break;
                    case ACTION_DECK_FIRE_GROWTH:
                        DeckFireGrowth();
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DECK_FIRE_GROWTH), me->m_Events.CalculateTime(7500), true, DECKFIRE_EVENT_ID + 1);
                        break;
                    case ACTION_DECK_FIRE_REMOVE:
                        DeckFireDespawnAll();
                        break;
                    case ACTION_START_PHASE_TWO:
                        me->m_Events.DeleteEventId(DECKFIRE_EVENT_ID + 1);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                switch (type)
                {
                    case TYPE_SPAWN_FIRE_BRIGADE_ID:
                        {
                            if (Creature* brigade = me->SummonCreature(58174, BrigadeSP))
                            {
                                brigades[data].brigadeGUID = brigade->GetGUID();
                                brigade->SendSetPlayHoverAnim(true);
                                brigade->CastSpell(brigade, 41232, false);
                                me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_MOVE_TO_DECK_FIRE_ID, data), me->m_Events.CalculateTime(2500), true, DECKFIRE_EVENT_ID);
                            }
                        }
                        break;
                    case TYPE_MOVE_TO_DECK_FIRE_ID:
                        {
                            if (Creature* brigade = ObjectAccessor::GetCreature(*me, brigades[data].brigadeGUID))
                            {
                                brigade->GetMotionMaster()->MoveSplinePoint(deckFire[brigades[data].extinguishIndex].x, deckFire[brigades[data].extinguishIndex].y, 151.f, 5.f);
                                me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_EXTINGUISH_DECK_FIRE_ID, data), me->m_Events.CalculateTime(brigade->GetSplineDuration() + 250), true, DECKFIRE_EVENT_ID);
                            }
                        }
                        break;
                    case TYPE_EXTINGUISH_DECK_FIRE_ID:
                        {
                            if (Creature* brigade = ObjectAccessor::GetCreature(*me, brigades[data].brigadeGUID))
                                brigade->CastSpell(brigade, 110061, false);

                            me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_SELECT_NEXT_DECK_FIRE_ID, data), me->m_Events.CalculateTime(2500), true, DECKFIRE_EVENT_ID);
                        }
                        break;
                    case TYPE_SELECT_NEXT_DECK_FIRE_ID:
                        {
                            if (Creature* brigade = ObjectAccessor::GetCreature(*me, brigades[data].brigadeGUID))
                            {
                                if (brigades[data].wave->empty())
                                {
                                    me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_DESPAWN_FIRE_BRIGADE_ID, data), me->m_Events.CalculateTime(250), true, DECKFIRE_EVENT_ID);
                                    return;
                                }

                                int16 currIndex = brigades[data].extinguishIndex;
                                int16 nextIndex = -1;
                                uint8 i = 0;

                                while (i < 8 && nextIndex < 0)
                                {
                                   int16 neighborIndex = deckFire[currIndex].neighborIndex[i];

                                   if (deckFire[neighborIndex].state == DECK_FIRE_STATE_ACTIVE)
                                    {
                                        size_t j = 0;

                                        for (; j != brigades[data].wave->size(); ++j)
                                        {
                                            if ((*brigades[data].wave)[j] == neighborIndex)
                                            {
                                                nextIndex = neighborIndex;
                                                break;
                                            }
                                        }
                                    }

                                    ++i;
                                }

                                if (nextIndex < 0)
                                    nextIndex = Trinity::Containers::SelectRandomContainerElement(*brigades[data].wave);

                                brigades[data].extinguishIndex = nextIndex;

                                if (deckFire[currIndex].state == DECK_FIRE_STATE_ACTIVE)
                                {
                                    deckFire[currIndex].state = DECK_FIRE_STATE_NULL;

                                    const Unit::DynObjectList& dList = me->getDynObjectList();

                                    for (Unit::DynObjectList::const_iterator itr = dList.begin(); itr != dList.end(); ++itr)
                                    {
                                        DynamicObject* dynObj = *itr;

                                        if (dynObj->GetSpellId() == SPELL_DECK_FIRE_VISUAL_FLAME || dynObj->GetSpellId() == SPELL_DECK_FIRE_SPAWN)
                                        {
                                            float x, y;
                                            dynObj->GetPosition(x, y);

                                            if (G3D::fuzzyEq(x, deckFire[currIndex].x) && G3D::fuzzyEq(y, deckFire[currIndex].y))
                                                dynObj->SetDuration(500);
                                        }
                                    }

                                    for (auto itr = brigades[data].wave->begin(); itr != brigades[data].wave->end();)
                                    {
                                        if ((*itr) == currIndex)
                                            itr = brigades[data].wave->erase(itr);
                                        else
                                            ++itr;
                                    }

                                    if (brigades[data].wave->empty())
                                    {
                                        auto itr = std::find(deckFireWave.begin(), deckFireWave.end(), *brigades[data].wave);

                                        if (itr != deckFireWave.end())
                                            deckFireWave.erase(itr);

                                        me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_DESPAWN_FIRE_BRIGADE_ID, data), me->m_Events.CalculateTime(250), true, DECKFIRE_EVENT_ID);
                                        return;
                                    }
                                }

                                me->m_Events.AddEvent(new DelayEventSetData(me, TYPE_MOVE_TO_DECK_FIRE_ID, data), me->m_Events.CalculateTime(500), true, DECKFIRE_EVENT_ID);
                            }
                        }
                        break;
                    case TYPE_DESPAWN_FIRE_BRIGADE_ID:
                        {
                            if (Creature* brigade = ObjectAccessor::GetCreature(*me, brigades[data].brigadeGUID))
                            {
                                DragonSoul::RemoveAllAurasFromCreature(brigade);
                                brigade->CastSpell(brigade, 41232, false);
                                brigade->SetDisplayId(11686);
                                brigade->DespawnOrUnsummon(2000);
                            }
                        }
                        break;
                }
            }

            void UpdateAI(uint32 diff) { }
        };
};

class npc_blackhorn_skyfire_fire_brigade : public CreatureScript
{
    public:
        npc_blackhorn_skyfire_fire_brigade() : CreatureScript("npc_blackhorn_skyfire_fire_brigade") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetFloatValue(UNIT_FIELD_HOVERHEIGHT, 7.5f);
                me->SetHover(true);
                me->SetAnimKit(ANIM_KIT_2, 1173);
            }

            void UpdateAI(uint32 diff) { }
        };
};

typedef npc_blackhorn_deck_fire_controller::creature_script_impl deck_fire_controllerAI;

class spell_blackhorn_deck_fire_control_aura_damage : public SpellScriptLoader
{
    public:
        spell_blackhorn_deck_fire_control_aura_damage() : SpellScriptLoader("spell_blackhorn_deck_fire_control_aura_damage") { }

    private:
        class spell_blackhorn_deck_fire_control_aura_damage_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_blackhorn_deck_fire_control_aura_damage_SpellScript)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    if (deck_fire_controllerAI* controllerAI = dynamic_cast<deck_fire_controllerAI*>(caster->GetAI()))
                        controllerAI->CheckDeckFireTarget(target);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_blackhorn_deck_fire_control_aura_damage_SpellScript::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_blackhorn_deck_fire_control_aura_damage_SpellScript();
        }
};

class spell_blackhorn_twilight_onslaught : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_onslaught() : SpellScriptLoader("spell_blackhorn_twilight_onslaught") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (!(caster && target))
                    return;

                if (deck_fire_controllerAI* controllerAI = dynamic_cast<deck_fire_controllerAI*>(target->GetAI()))
                {
                    float x, y, z;
                    controllerAI->FindOnslaughtVortex(x, y);
                    z = caster->GetMap()->GetHeight(x, y, 175.f);

                    if (Creature* onslaught = caster->SummonCreature(57238, x, y, z, 0, TEMPSUMMON_TIMED_DESPAWN, 7500))
                    {
                        onslaught->CastSpell(onslaught, 107927, false);
                        caster->CastSpell(onslaught, 107588, false);
                    }
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_twilight_barrage : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_barrage() : SpellScriptLoader("spell_blackhorn_twilight_barrage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffect(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Creature* target = GetHitCreature();

                if (!(caster && target))
                    return;

                if (deck_fire_controllerAI* controllerAI = dynamic_cast<deck_fire_controllerAI*>(target->GetAI()))
                {
                    float x, y, z;
                    controllerAI->FindOnslaughtVortex(x, y);
                    z = caster->GetMap()->GetHeight(x, y, 175.f);
                    caster->CastSpell(x, y, z, 107286, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class npc_blackhorn_sky_captain_swayze : public CreatureScript
{
    public:
        npc_blackhorn_sky_captain_swayze() : CreatureScript("npc_blackhorn_sky_captain_swayze") { }

    private:
        enum
        {
            ACTION_BLACKHORN_FIGHT_INITIAL  = 1001,
            ACTION_BLACKHORN_FIGHT          = 1002,
            ACTION_SPINE_FIGHT              = 1003,
        };

        bool OnGossipSelect(Player* player, Creature* creature, uint32 /*sender*/, uint32 action)
        {
            player->CLOSE_GOSSIP_MENU();

            switch (action)
            {
                case ACTION_BLACKHORN_FIGHT_INITIAL:
                    {
                        if (InstanceScript* instance = creature->GetInstanceScript())
                        {
                            if (instance->GetData(TYPE_ULTRAXION_OUTRO_EVENT) == IN_PROGRESS)
                            {
                                creature->CastSpell((Unit*)NULL, 106051, false);
                                instance->SetData(TYPE_ULTRAXION_OUTRO_EVENT, DONE);

                                if (instance->GetData(TYPE_WARMASTER_BLACKHORN) == NOT_STARTED)
                                {
                                    instance->SetData(TYPE_WARMASTER_BLACKHORN, SPECIAL);
                                    creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                }
                            }
                        }
                    }
                    break;
                case ACTION_BLACKHORN_FIGHT:
                    {
                        if (InstanceScript* instance = creature->GetInstanceScript())
                        {
                            if (instance->GetData(TYPE_WARMASTER_BLACKHORN) == NOT_STARTED)
                            {
                                instance->SetData(TYPE_WARMASTER_BLACKHORN, IN_PROGRESS);
                                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            }
                        }
                    }
                    break;
                case ACTION_SPINE_FIGHT:
                    {
                        if (InstanceScript* instance = creature->GetInstanceScript())
                        {
                            if (instance->GetData(TYPE_SPINE_OF_DEATHWING) == NOT_STARTED)
                            {
                                instance->SetData(TYPE_SPINE_OF_DEATHWING, TO_BE_DECIDED);
                                creature->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                                creature->CastSpell((Unit*)NULL, 106085, false);
                            }
                        }
                    }
                    break;
            }

            return true;
        }

        bool OnGossipHello(Player* player, Creature* creature)
        {
            if (!player->IsInCombat())
            {
                if (InstanceScript* instance = creature->GetInstanceScript())
                {
                    if (instance->GetData(TYPE_ULTRAXION) == DONE)
                    {
                        if (instance->GetData(TYPE_ULTRAXION_OUTRO_EVENT) == IN_PROGRESS)
                        {
                            static const std::string teamGossip[2]=
                            {
                                "We are the Alliance. We are always ready.",
                                "We are the Horde. We are always ready.",
                            };

                            if (player->GetTeamId() < TEAM_NEUTRAL)
                                player->ADD_GOSSIP_ITEM_EXTENDED(0, teamGossip[player->GetTeamId()], GOSSIP_SENDER_MAIN, ACTION_BLACKHORN_FIGHT_INITIAL, "Do you want to start the encounter?", 0, false);
                        }
                        else if (instance->GetData(TYPE_WARMASTER_BLACKHORN) == NOT_STARTED)
                            player->ADD_GOSSIP_ITEM_EXTENDED(0, "Bring us in closer!", GOSSIP_SENDER_MAIN, ACTION_BLACKHORN_FIGHT, "Do you want to start the encounter?", 0, false);
                        else if (instance->GetData(TYPE_WARMASTER_BLACKHORN) == DONE && instance->GetData(TYPE_SPINE_OF_DEATHWING) == NOT_STARTED)
                        {
                            static const std::string teamGossip[2]=
                            {
                                "FOR THE ALLIANCE!",
                                "FOR THE HORDE!",
                            };

                            if (player->GetTeamId() < TEAM_NEUTRAL)
                                player->ADD_GOSSIP_ITEM_EXTENDED(0, teamGossip[player->GetTeamId()], GOSSIP_SENDER_MAIN, ACTION_SPINE_FIGHT, "Do you want to start the encounter?", 0, false);
                        }
                    }
                }
            }

            player->SEND_GOSSIP_MENU(player->GetGossipTextId(creature), creature->GetGUID());
            return true;
        }
};

class npc_blackhorn_twilight_assault_drake : public CreatureScript
{
    public:
        npc_blackhorn_twilight_assault_drake() : CreatureScript("npc_blackhorn_twilight_assault_drake") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , drakeId(0)
            { }

            enum
            {
                EVENT_EJECT_DRAGONRIDER     = 1,
                EVENT_SET_FACING            = 2,
                EVENT_SET_FACING_TO_HARPOON = 3,
                EVENT_TWILIGHT_BARRAGE      = 4,
                EVENT_INFORM_SKYFIRE        = 5,
                EVENT_FREE_FROM_HARPOON     = 6,
            };

            EventMap events;
            uint8 drakeId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_ASSAULT_DRAKE_ID)
                {
                    drakeId = data;
                    me->GetMotionMaster()->MoveSplinePath(drakeId, true, true, 20.f);
                    events.ScheduleEvent(EVENT_EJECT_DRAGONRIDER, me->GetSplineDuration());
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_HARPOON_ON:
                        me->GetMotionMaster()->MoveSplinePoint(DrakesHarpoonPos[drakeId][0], DrakesHarpoonPos[drakeId][1], DrakesHarpoonPos[drakeId][2], 0.f, false, true);
                        events.Reset();
                        events.ScheduleEvent(EVENT_SET_FACING_TO_HARPOON, me->GetSplineDuration());
                        break;
                    case ACTION_HARPOON_OFF:
                        {
                            if (me->IsAlive())
                            {
                                Talk(1);
                                me->CastSpell(me, 95691, false);
                                events.Reset();
                                events.ScheduleEvent(EVENT_FREE_FROM_HARPOON, 1000);
                            }
                        }
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_EJECT_DRAGONRIDER:
                            me->CastSpell(me, 60603, false);
                            me->CastSpell(me, 56685, false);
                            me->GetMotionMaster()->MoveSplinePoint(DrakesFlightPos[drakeId][0], DrakesFlightPos[drakeId][1], DrakesFlightPos[drakeId][2], 0.f, false, true);
                            events.ScheduleEvent(EVENT_SET_FACING, me->GetSplineDuration());
                            events.ScheduleEvent(EVENT_INFORM_SKYFIRE, me->GetSplineDuration());
                            break;
                        case EVENT_SET_FACING:
                            me->SetFacingTo(DrakesFacingAngle[drakeId]);
                            events.ScheduleEvent(EVENT_TWILIGHT_BARRAGE, urand(2000, 3000));
                            break;
                        case EVENT_SET_FACING_TO_HARPOON:
                            {
                                if (Aura* aura = me->GetAura(108038))
                                    if (Unit* harpoon = aura->GetCaster())
                                        me->SetFacingToObject(harpoon);

                                events.ScheduleEvent(EVENT_TWILIGHT_BARRAGE, urand(2000, 3000));
                            }
                            break;
                        case EVENT_TWILIGHT_BARRAGE:
                            me->CastSpell((Unit*)NULL, 107287, false);
                            events.ScheduleEvent(EVENT_TWILIGHT_BARRAGE, urand(10000, 20000));
                            break;
                        case EVENT_INFORM_SKYFIRE:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        summoner->GetAI()->DoAction(drakeId < 3 ? ACTION_DRAKE_ON_POSITION_RIGHT : ACTION_DRAKE_ON_POSITION_LEFT);
                            }
                            break;
                        case EVENT_FREE_FROM_HARPOON:
                            me->GetMotionMaster()->MoveSplinePoint(DrakesFlightPos[drakeId][0], DrakesFlightPos[drakeId][1], DrakesFlightPos[drakeId][2], 0.f, false, true);
                            events.ScheduleEvent(EVENT_SET_FACING, me->GetSplineDuration());
                            break;
                    }
                }
            }
        };
};

class npc_blackhorn_twilight_infiltrator : public CreatureScript
{
    public:
        npc_blackhorn_twilight_infiltrator() : CreatureScript("npc_blackhorn_twilight_infiltrator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_MOVE_STEP_1   = 1,
                EVENT_MOVE_STEP_2   = 2,
                EVENT_MOVE_STEP_3   = 3,
            };

            EventMap events;
            uint8 drakeId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                ASSERT(me->GetVehicleKit());
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void IsSummonedBy(Unit* /*summoner*/)
            {
                me->GetMotionMaster()->MoveSplinePath(1, true, true, 20.f);
                events.ScheduleEvent(EVENT_MOVE_STEP_1, me->GetSplineDuration());
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_PHASE_TWO)
                {
                    if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                        if (Creature* sapper = passenger->ToCreature())
                            sapper->DespawnOrUnsummon(me->GetSplineDuration());

                    events.Reset();
                    me->StopMoving();
                    me->GetMotionMaster()->MoveSplinePoint(13649.42f, -12249.72f, 176.1438f, 0.f, false, true);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_STEP_1:
                            me->GetMotionMaster()->MoveSplinePoint(13423.17f, -12126.81f, 166.0519f, 0.f, false, true);
                            events.ScheduleEvent(EVENT_MOVE_STEP_2, me->GetSplineDuration() + 500);
                            break;
                        case EVENT_MOVE_STEP_2:
                            Talk(1);
                            me->CastSpell(me, 60603, false);
                            me->CastSpell(me, 56685, false);
                            me->GetMotionMaster()->MoveSplinePoint(13649.42f, -12249.72f, 176.1438f, 0.f, false, true);
                            me->DespawnOrUnsummon(me->GetSplineDuration());
                            break;
                    }
                }
            }
        };
};

class npc_blackhorn_skyfire_cannon : public CreatureScript
{
    public:
        npc_blackhorn_skyfire_cannon() : CreatureScript("npc_blackhorn_skyfire_cannon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HEAVY_SLUG            = 1,
                EVENT_ARTILLERY_BARRAGE     = 2,
                EVENT_UPDATE_FACING         = 3,
                EVENT_UPDATE_FACING_GORIONA = 4,
                EVENT_ATTACK_GORIONA        = 5,
            };

            EventMap events;
            uint8 cannonSideId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->m_movementInfo.pitch = 0.55f;
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (apply)
                {
                    events.ScheduleEvent(EVENT_HEAVY_SLUG, urand(1000, 2000));
                    events.ScheduleEvent(EVENT_UPDATE_FACING, 500);
                }
                else
                    events.Reset();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CANNON_ENABLE:
                        events.RescheduleEvent(EVENT_HEAVY_SLUG, urand(1000, 2000));
                        events.RescheduleEvent(EVENT_UPDATE_FACING, 500);
                        break;
                    case ACTION_CANNON_DISABLE:
                        events.Reset();
                        me->CastStop();
                        me->SetFacingTo(me->GetHomePosition().GetOrientation());
                        break;
                    case ACTION_ATTACK_GORIONA:
                        events.ScheduleEvent(EVENT_ATTACK_GORIONA, urand(1000, 2000));
                        events.ScheduleEvent(EVENT_UPDATE_FACING_GORIONA, 500);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CANNON_SIDE_ID)
                    cannonSideId = data;
            }

            void UpdateFacing(uint32 type)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                {
                    if (summoner->IsAIEnabled())
                    {
                        if (Creature* target = ObjectAccessor::GetCreature(*me, summoner->GetAI()->GetGUID(type)))
                        {
                            float angle = me->GetAngle(target);

                            if (me->GetOrientation() != angle)
                                me->SetFacingTo(angle);
                        }
                    }
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HEAVY_SLUG:
                            {
                                UpdateFacing(cannonSideId);

                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        if (Creature* target = ObjectAccessor::GetCreature(*me, summoner->GetAI()->GetGUID(cannonSideId)))
                                            me->CastSpell(target, 108010, false);

                                events.ScheduleEvent(EVENT_HEAVY_SLUG, 2500);
                            }
                            break;
                        case EVENT_UPDATE_FACING:
                            UpdateFacing(cannonSideId);
                            events.ScheduleEvent(EVENT_UPDATE_FACING, 500);
                            break;
                        case EVENT_UPDATE_FACING_GORIONA:
                            UpdateFacing(TYPE_GORIONA);
                            events.ScheduleEvent(EVENT_UPDATE_FACING_GORIONA, 500);
                            break;
                        case EVENT_ATTACK_GORIONA:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        if (Creature* goriona = ObjectAccessor::GetCreature(*me, summoner->GetAI()->GetGUID(TYPE_GORIONA)))
                                            me->CastSpell(goriona, 108040, false);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_blackhorn_skyfire_harpoon_gun : public CreatureScript
{
    public:
        npc_blackhorn_skyfire_harpoon_gun() : CreatureScript("npc_blackhorn_skyfire_harpoon_gun") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HARPOON   = 1,
                EVENT_RELOADING = 2,
            };

            EventMap events;
            uint8 cannonSideId;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->m_movementInfo.pitch = 0.65f;
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (apply)
                    events.ScheduleEvent(EVENT_HARPOON, 1000);
                else
                    events.Reset();
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_CANNON_SIDE_ID)
                    cannonSideId = data;
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_CANNON_ENABLE:
                        events.Reset();
                        events.ScheduleEvent(EVENT_RELOADING, 500);
                        break;
                    case ACTION_CANNON_DISABLE:
                        events.Reset();
                        break;
                }
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HARPOON:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                    if (summoner->IsAIEnabled())
                                        if (Creature* target = ObjectAccessor::GetCreature(*me, summoner->GetAI()->GetGUID(cannonSideId)))
                                            me->CastSpell(target, 108038, false);

                                events.ScheduleEvent(EVENT_RELOADING, urand(30000, 40000));
                            }
                            break;
                        case EVENT_RELOADING:
                            me->CastSpell(me, 108039, false);
                            events.ScheduleEvent(EVENT_HARPOON, 10500);
                            break;
                    }
                }
            }
        };
};

class npc_blackhorn_twilight_elite_slayer : public CreatureScript
{
    public:
        npc_blackhorn_twilight_elite_slayer() : CreatureScript("npc_blackhorn_twilight_elite_slayer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BRUTAL_STRIKE     = 1,
                EVENT_BLADE_RUSH        = 2,

                ACTION_START_FIGHT      = 1,
                ACTION_BLADE_RUSH_DONE  = 2,

                BLADE_RUSH_EVENT_ID     = 10057264,
            };

            EventMap events;
            bool isRush;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                isRush = false;
                me->m_Events.DeleteEventId(BLADE_RUSH_EVENT_ID);
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply && me->IsAlive())
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(2500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_BRUTAL_STRIKE, urand(3500, 7000));
                        events.ScheduleEvent(EVENT_BLADE_RUSH, urand(7000, 14000));
                        break;
                    case ACTION_BLADE_RUSH:
                        me->m_Events.DeleteEventId(BLADE_RUSH_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BLADE_RUSH_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, BLADE_RUSH_EVENT_ID);
                        break;
                    case ACTION_BLADE_RUSH_DONE:
                        {
                            if (Unit* victim = me->GetVictim())
                                me->SetTarget(victim->GetGUID());

                            isRush = false;
                        }
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (isRush)
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (isRush)
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BRUTAL_STRIKE:
                            me->CastSpell(me->GetVictim(), 107567, false);
                            events.ScheduleEvent(EVENT_BRUTAL_STRIKE, urand(3500, 7000));
                            break;
                        case EVENT_BLADE_RUSH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                {
                                    isRush = true;
                                    me->SetTarget(ObjectGuid::Empty);
                                    me->StopMoving();
                                    me->SetFacingToObject(target);
                                    me->CastSpell(target, 107594, false);

                                    float dist = me->GetExactDist2d(target);
                                    float x, y, z;
                                    target->GetPosition(x, y, z);
                                    float angle = target->GetAngle(me);
                                    me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 3, 22474);

                                    while (dist > 3.5f)
                                    {
                                        x = x + 3.5f * std::cos(angle);
                                        y = y + 3.5f * std::sin(angle);
                                        z = me->GetMap()->GetHeight(x, y, 175.f);
                                        me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 3, 22474);
                                        dist -= 3.5f;
                                    }
                                }

                                // For case when spell 107594 fails
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BLADE_RUSH_DONE), me->m_Events.CalculateTime(3500), true, BLADE_RUSH_EVENT_ID);
                                events.ScheduleEvent(EVENT_BLADE_RUSH, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_blackhorn_twilight_elite_dreadblade : public CreatureScript
{
    public:
        npc_blackhorn_twilight_elite_dreadblade() : CreatureScript("npc_blackhorn_twilight_elite_dreadblade") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DEGENERATION      = 1,
                EVENT_BLADE_RUSH        = 2,

                ACTION_START_FIGHT      = 1,
                ACTION_BLADE_RUSH_DONE  = 2,

                BLADE_RUSH_EVENT_ID     = 10057264,
            };

            EventMap events;
            bool isRush;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                isRush = false;
                me->m_Events.DeleteEventId(BLADE_RUSH_EVENT_ID);
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply && me->IsAlive())
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(2500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_DEGENERATION, urand(3500, 7000));
                        events.ScheduleEvent(EVENT_BLADE_RUSH, urand(7000, 14000));
                        break;
                    case ACTION_BLADE_RUSH:
                        me->m_Events.DeleteEventId(BLADE_RUSH_EVENT_ID);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BLADE_RUSH_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, BLADE_RUSH_EVENT_ID);
                        break;
                    case ACTION_BLADE_RUSH_DONE:
                        {
                            if (Unit* victim = me->GetVictim())
                                me->SetTarget(victim->GetGUID());

                            isRush = false;
                        }
                        break;
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (isRush)
                    return;

                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DEGENERATION:
                            me->CastSpell(me->GetVictim(), 107558, false);
                            events.ScheduleEvent(EVENT_DEGENERATION, urand(3500, 7000));
                            break;
                        case EVENT_BLADE_RUSH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                {
                                    isRush = true;
                                    me->SetTarget(ObjectGuid::Empty);
                                    me->StopMoving();
                                    me->SetFacingToObject(target);
                                    me->CastSpell(target, 107594, false);

                                    float dist = me->GetExactDist2d(target);
                                    float x, y, z;
                                    target->GetPosition(x, y, z);
                                    float angle = target->GetAngle(me);
                                    me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 3, 22474);

                                    while (dist > 3.5f)
                                    {
                                        x = x + 3.5f * std::cos(angle);
                                        y = y + 3.5f * std::sin(angle);
                                        z = me->GetMap()->GetHeight(x, y, 175.f);
                                        me->SendPlaySpellVisual((Unit*)NULL, x, y, z, 3, 22474);
                                        dist -= 3.5f;
                                    }
                                }

                                // For case when spell 107594 fails
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BLADE_RUSH_DONE), me->m_Events.CalculateTime(3500), true, BLADE_RUSH_EVENT_ID);
                                events.ScheduleEvent(EVENT_BLADE_RUSH, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_blackhorn_twilight_sapper : public CreatureScript
{
    public:
        npc_blackhorn_twilight_sapper() : CreatureScript("npc_blackhorn_twilight_sapper") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetDragonSoulAI<creature_script_impl> (creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , hasBreached(false)
            { }

            enum
            {
                EVENT_SMOKE_BOMB        = 1,
                EVENT_UPDATE_MOVEMENT   = 2,
            };

            EventMap events;
            bool hasBreached;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->setActive(true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_PHASE_TWO)
                {
                    // On drake, so despawn will be called in drake's script
                    if (me->GetVehicle())
                    {
                        // Remove passenger bomb and despawn it in PassengerBoarded
                        me->CastSpell(me, 60603, false);
                        me->CastSpell(me, 56685, false);
                    }
                }
            }

            void OnControlVehicle(Unit* /*base*/, int8 /*seatId*/, bool apply)
            {
                if (!apply && me->IsAlive())
                    events.ScheduleEvent(EVENT_SMOKE_BOMB, 2000);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    if (Creature* creature = who->ToCreature())
                        creature->DespawnOrUnsummon();
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker == me && damage >= me->GetHealth())
                {
                    damage = 0;
                    events.Reset();
                    me->SetDisplayId(11686);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    me->DespawnOrUnsummon(2000);
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_STUNNED) || me->HasUnitState(UNIT_STATE_ROOT))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SMOKE_BOMB:
                            me->CastSpell(me, 34098, false);
                            me->CastSpell(me, 107752, false);
                            events.ScheduleEvent(EVENT_UPDATE_MOVEMENT, 250);
                            break;
                        case EVENT_UPDATE_MOVEMENT:
                            {
                                if (me->GetExactDistSq(13484.111f, -12134.953f, 153.791f) > 9.f)
                                {
                                    uint8 index = 0;
                                    float dist = me->GetExactDistSq(SapperWP[0][0], SapperWP[0][1], SapperWP[0][2]);

                                    for (uint8 i = 1; i < 5; ++i)
                                    {
                                        float _dist = me->GetExactDistSq(SapperWP[i][0], SapperWP[i][1], SapperWP[i][2]);

                                        if (dist > _dist)
                                        {
                                            dist = _dist;
                                            index = i;
                                        }
                                    }

                                    if (index > 0 && !hasBreached)
                                    {
                                        hasBreached = true;

                                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                            if (summoner->IsAIEnabled())
                                                summoner->GetAI()->DoAction(ACTION_INFORM_TWILIGHT_SAPPER);
                                    }

                                    if (index != 4)
                                    {
                                        float dotProd = SapperWP[index][0] * SapperWP[4][0] + SapperWP[index][1] * SapperWP[4][1];
                                        float absA = sqrt(SapperWP[index][0] * SapperWP[index][0] + SapperWP[index][1] * SapperWP[index][1]);
                                        float absB = sqrt(SapperWP[4][0] * SapperWP[4][0] + SapperWP[4][1] * SapperWP[4][1]);
                                        float cosA = dotProd / (absA * absB);

                                        if (cosA > 0)
                                            index += 1;
                                    }

                                    Movement::MoveSplineInit init(me);
                                    G3D::Vector3 vertice(0.f, 0.f, 0.f);
                                    init.Path().push_back(vertice);

                                    for (uint8 i = index; i < 5; ++i)
                                    {
                                        G3D::Vector3 vertice(SapperWP[i][0], SapperWP[i][1], SapperWP[i][2]);
                                        init.Path().push_back(vertice);
                                    }

                                    init.SetWalk(false);
                                    init.Launch();
                                    events.ScheduleEvent(EVENT_UPDATE_MOVEMENT, 500);
                                }
                                else
                                {
                                    me->CastSpell(me, 60603, false);
                                    me->CastSpell(me, 56685, false);
                                    me->CastSpell(me, 107518, false);
                                }
                            }
                            break;
                    }
                }
            }
        };
};

class spell_blackhorn_twilight_blast : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_blast() : SpellScriptLoader("spell_blackhorn_twilight_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ExtraEffectHit(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* engine = GetHitCreature())
                {
                    engine->CastSpell(engine, 84207, false);
                    engine->CastSpell(engine, 107799, false);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ExtraEffectHit, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_harpoon : public SpellScriptLoader
{
    public:
        spell_blackhorn_harpoon() : SpellScriptLoader("spell_blackhorn_harpoon") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl)

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_HARPOON_ON);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_HARPOON_OFF);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectApplyFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_blackhorn_twilight_barrage_damage : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_barrage_damage() : SpellScriptLoader("spell_blackhorn_twilight_barrage_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : targetsCount(1)
            { }

        private:
            uint8 targetsCount;

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    if (Unit* caster = GetCaster())
                        caster->CastCustomSpell(107501, SPELLVALUE_BASE_POINT0, GetSpellInfo()->Effects[EFFECT_0].BasePoints);
                }
                else
                    targetsCount = targets.size();
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                SetHitDamage(uint32(GetHitDamage() / targetsCount));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_twilight_onslaught_damage : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_onslaught_damage() : SpellScriptLoader("spell_blackhorn_twilight_onslaught_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : targetsCount(1)
            { }

        private:
            uint8 targetsCount;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    targetsCount += targets.size();
                    caster->CastCustomSpell(107589, SPELLVALUE_BASE_POINT0, uint32(GetSpellInfo()->Effects[EFFECT_0].BasePoints / targetsCount));
                }
            }

            void CorrectDamage(SpellEffIndex /*effIndex*/)
            {
                SetHitDamage(uint32(GetHitDamage() / targetsCount));
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::CorrectDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_vengeance : public SpellScriptLoader
{
    public:
        spell_blackhorn_vengeance() : SpellScriptLoader("spell_blackhorn_vengeance") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleEffectPeriodic(AuraEffect const* aurEff)
            {
                Unit* target = GetTarget();
                Aura* aura = aurEff->GetBase();

                if (target && aura)
                {
                    int32 amount = 100 - target->GetHealthPct();

                    if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                        if (effect->GetAmount() != amount)
                            effect->ChangeAmount(amount);
                }
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_blackhorn_shockwave : public SpellScriptLoader
{
    public:
        spell_blackhorn_shockwave() : SpellScriptLoader("spell_blackhorn_shockwave") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->StopMoving();
                caster->SetFacingTo(caster->GetAngle(target));

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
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

class spell_blackhorn_broadside : public SpellScriptLoader
{
    public:
        spell_blackhorn_broadside() : SpellScriptLoader("spell_blackhorn_broadside") { }

    private:
        class spell_script_impl : public SpellScript
        {
        public:
            spell_script_impl()
                : damage(0)
                , initialize(true)
            { }

        private:
            PrepareSpellScript(spell_script_impl)

            int32 damage;
            bool initialize;

            void OnHit(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    if (initialize)
                    {
                        if (InstanceScript* instance = caster->GetInstanceScript())
                        {
                            if (Unit* target = ObjectAccessor::GetUnit(*caster, instance->GetGuidData(TYPE_SKYFIRE_GUID)))
                            {
                                damage = int32(target->GetHealth() * 0.2f);
                                damage /= 10;
                                initialize = false;
                            }
                        }
                    }

                    if (damage)
                        caster->CastCustomSpell(110157, SPELLVALUE_BASE_POINT0, damage);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnHit, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_twilight_blade_rush : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_blade_rush() : SpellScriptLoader("spell_blackhorn_twilight_blade_rush") { }

    private:
        class spell_script_impl : public SpellScript
        {
            class BladeFilter
            {
                public:
                    BladeFilter(Unit* caster)
                        : _caster(caster)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (Movement::MoveSpline const * movespline = _caster->GetMoveSpline())
                        {
                            if (!movespline->Finalized())
                            {
                                float x, y, z;
                                x = movespline->FinalDestination().x;
                                y = movespline->FinalDestination().y;
                                z = movespline->FinalDestination().z;

                                return !(_caster->HasInLine(target, _caster->GetObjectSize()) &&
                                    (_caster->GetExactDist2dSq(x, y) - _caster->GetExactDist2dSq(target)) >= (_caster->GetObjectSize() + target->GetObjectSize()));
                            }
                        }

                        return false;
                    }

                private:
                    Unit* _caster;
            };

            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(BladeFilter(caster));
            }

            void HandleAfterCast()
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_BLADE_RUSH);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_twilight_flames : public SpellScriptLoader
{
    public:
        spell_blackhorn_twilight_flames() : SpellScriptLoader("spell_blackhorn_twilight_flames") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, 108050, true);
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

class spell_blackhorn_consuming_shroud : public SpellScriptLoader
{
    public:
        spell_blackhorn_consuming_shroud() : SpellScriptLoader("spell_blackhorn_consuming_shroud") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void Absorb(AuraEffect* /*effect*/, HealInfo &healInfo, int32 &absorbAmount)
            {
                if (Unit* target = GetTarget())
				{
					int32 damageAmount = int32(healInfo.GetHeal()) > absorbAmount ? absorbAmount : int32(healInfo.GetHeal());

					if (target && absorbAmount > 0)
						target->CastCustomSpell((Unit*)NULL, 110215, &damageAmount, NULL, NULL, true);
				}
            }

            void Register()
            {
                OnEffectAbsorbHeal += AuraEffectAbsorbHealFn(aura_script_impl::Absorb, EFFECT_0);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_blackhorn_send_map_object_events : public SpellScriptLoader
{
    public:
        spell_blackhorn_send_map_object_events() : SpellScriptLoader("spell_blackhorn_send_map_object_events") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Player* player = GetHitPlayer())
                {
                    auto const value = static_cast<uint8>(GetSpellInfo()->Effects[EFFECT_0].BasePoints);
                    uint8 data[6] = { 1, 1, value, 0, 0, 0 };
                    Trinity::SendMapObjectEvents(player, 6858573, data, data + 6);
                }
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_blackhorn_teleport : public SpellScriptLoader
{
    public:
        spell_blackhorn_teleport() : SpellScriptLoader("spell_blackhorn_teleport") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                Position offset = {frand(-5.f, 5.f), frand(-5.f, 5.f), 0.0f, 0.0f};
                const_cast<WorldLocation*>(GetExplTargetDest())->RelocateOffset(offset);
                GetHitDest()->RelocateOffset(offset);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_1, SPELL_EFFECT_TELEPORT_UNITS);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class achievement_blackhorn_deck_defender : public AchievementCriteriaScript
{
    public:
        achievement_blackhorn_deck_defender() : AchievementCriteriaScript("achievement_blackhorn_deck_defender") { }

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target)
        {
            if (target && target->IsAIEnabled())
                return bool(target->GetAI()->GetData(TYPE_ACHIEVEMENT_DATA));

            return false;
        }
};

class spell_blackhorn_siphon_vitality : public SpellScriptLoader
{
    public:
        spell_blackhorn_siphon_vitality() : SpellScriptLoader("spell_blackhorn_siphon_vitality") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl)

            void ChangeAmount(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!target || !caster)
                    return;

                uint32 damage = uint32(target->GetMaxHealth() * 0.2f);

                if (uint32(target->GetHealth()) <= damage)
                    damage = target->GetHealth() - 1;

                SetHitDamage(damage);
                caster->HealBySpell(caster, GetSpellInfo(), damage);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::ChangeAmount, EFFECT_0, SPELL_EFFECT_HEALTH_LEECH);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_warmaster_blackhorn()
{
    new boss_warmaster_blackhorn();
    new npc_blackhorn_goriona();
    new npc_blackhorn_skyfire();
    new npc_blackhorn_deck_fire_controller();
    new npc_blackhorn_skyfire_fire_brigade();
    new npc_blackhorn_sky_captain_swayze();
    new npc_blackhorn_twilight_assault_drake();
    new npc_blackhorn_twilight_infiltrator();
    new npc_blackhorn_skyfire_cannon();
    new npc_blackhorn_skyfire_harpoon_gun();
    new npc_blackhorn_twilight_elite_slayer();
    new npc_blackhorn_twilight_elite_dreadblade();
    new npc_blackhorn_twilight_sapper();

    new achievement_blackhorn_deck_defender();

    new spell_blackhorn_twilight_blast();
    new spell_blackhorn_harpoon();
    new spell_blackhorn_deck_fire_control_aura_damage();
    new spell_blackhorn_twilight_onslaught();
    new spell_blackhorn_twilight_barrage();
    new spell_blackhorn_twilight_barrage_damage();
    new spell_blackhorn_twilight_onslaught_damage();
    new spell_blackhorn_vengeance();
    new spell_blackhorn_shockwave();
    new spell_blackhorn_broadside();
    new spell_blackhorn_twilight_blade_rush();
    new spell_blackhorn_twilight_flames();
    new spell_blackhorn_consuming_shroud();
    new spell_blackhorn_send_map_object_events();
    new spell_blackhorn_teleport();
    new spell_blackhorn_siphon_vitality();
}
