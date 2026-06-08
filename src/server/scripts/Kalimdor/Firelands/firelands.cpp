#include "firelands.h"
#include "CombatAI.h"
#include "MoveSplineInit.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "Util.h"
#include "Vehicle.h"

/******************************************************************************************************/
/*                                   Alysrazor Trash Event                                            */
/******************************************************************************************************/

enum TrashEvent
{
    // Harbinger of Flame
    EVENT_HARBINGER_FIEROBLAST                                  = 1,
    EVENT_HARBINGER_FIEROCLAST_BARRAGE                          = 2,
    // Blazing Monstrosity & Vehicle
    EVENT_MONSTROSITY_VEHICLE_CHANGE_MODEL                      = 3,
    EVENT_MONSTROSITY_SUMMON_MOLTEN_BARRAGE                     = 4,
    EVENT_MONSTROSITY_CAST_MOLTEN_BARRAGE                       = 5,
    EVENT_MONSTROSITY_UPDATE_ORIENTATION                        = 6,
    // Molten Barrage
    EVENT_MOLTEN_BARRAGE_VISUAL                                 = 6,
    EVENT_MOLTEN_BARRAGE_CHANGE_HATED_TARGET                    = 7,
    EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET                     = 8,
    EVENT_MOLTEN_BARRAGE_TURN_CAST_SPELL                        = 9,
    // Pile & Egg
    EVENT_PILE_MOLTEN_EGG_TRASH_CALL                            = 10,
    // Harbinger of Flame
    SPELL_HARBINGER_FIEROBLAST                                  = 100094,
    SPELL_HARBINGER_FIEROCLAST_BARRAGE                          = 100095,
    SPELL_HARBINGER_FIRE_CHANNELING                             = 100109,
    // Blazing Monstrosity & Vehicle
    SPELL_MONSTROSITY_BURNOUT                                   = 100412,
    SPELL_MONSTROSITY_SLEEP_ULTRA_HIGH_PRIORITY                 = 99480,
    SPELL_MONSTROSITY_SHARE_HEALTH_LEFT                         = 101502,
    SPELL_MONSTROSITY_SHARE_HEALTH_RIGHT                        = 101503,
    SPELL_MONSTROSITY_MOLTEN_BARRAGE_LEFT                       = 100072,
    SPELL_MONSTROSITY_MOLTEN_BARRAGE_RIGHT                      = 100073,
    SPELL_MONSTROSITY_MOLTEN_BARRAGE_EFFECT_L                   = 100071,
    SPELL_MONSTROSITY_MOLTEN_BARRAGE_EFFECT_R                   = 100074,
    SPELL_MONSTROSITY_VEHICLE_RIDE_MONSTROSITY                  = 93970,
    SPELL_MONSTROSITY_VEHICLE_GENERIC_DUMMY_CAST                = 100088,
    // Molten Barrage
    SPELL_MOLTEN_BARRAGE_VISUAL                                 = 100075,
    SPELL_MOLTEN_BARRAGE_AGGRO_CLOSEST                          = 100462,
    SPELL_MOLTEN_BARRAGE_INVISIBILITY_AND_STEALTH_DETECTION     = 18950,
    SPELL_MOLTEN_BARRAGE_KNOCKBACK_RIGHT                        = 100084,
    SPELL_MOLTEN_BARRAGE_KNOCKBACK_LEFT                         = 100085,
    SPELL_MOLTEN_BARRAGE_KNOCKBACK_FORWARD                      = 100086,
    SPELL_MOLTEN_BARRAGE_KNOCKBACK_BACK                         = 100087,
    // Pile & Egg
    SPELL_PILE_SUMMON_SMOULDERING_HATCHLING                     = 100096,
    SPELL_PILE_MOLTEN_EGG_TRASH_CALL_L                          = 100097,
    SPELL_PILE_MOLTEN_EGG_TRASH_CALL_R                          = 100098,
    SPELL_PILE_ALYSRAZOR_COSMETIC_EGG_XPLOSION                  = 100099,
    // Misc
    TYPE_HATED_TARGET_GUID                                      = 1,

    ACTION_TURN_LEFT                                            = 1,
    ACTION_TURN_BONK                                            = 2,
    ACTION_TURN_RIGHT                                           = 3,
    ACTION_TURN_TICKLE                                          = 4,
    ACTION_RESET_EVENT                                          = 5,

    ANIM_KIT_MONSTROSITY_WAKE                                   = 1469,
    ANIM_KIT_MONSTROSITY_TURN                                   = 1473,

    MODEL_PILE_INVISIBLE                                        = 11686,
    MODEL_MONSTROSITY_PLAYER_RIDE_VEHICLE                       = 38657,

    EMOTE_PILE_CRACKING_EGGS                                    = 0,
};

class npc_alysrazor_trash_harbinger_of_flame : public CreatureScript
{
    class FireChannelingEvent : public BasicEvent
    {
        public:
            FireChannelingEvent(Unit* caster, Unit* target, uint32 spellId) : _caster(caster), _target(target), _spellId(spellId) { }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                if (!_caster->IsInCombat())
                    _caster->CastSpell(_target, _spellId, false);

                return true;
            }

        private:
            Unit* _caster;
            Unit* _target;
            uint32 _spellId;
    };

    public:
        npc_alysrazor_trash_harbinger_of_flame() : CreatureScript("npc_alysrazor_trash_harbinger_of_flame") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_harbinger_of_flameAI (creature);
        }

        struct npc_alysrazor_trash_harbinger_of_flameAI : public ScriptedAI
        {
            npc_alysrazor_trash_harbinger_of_flameAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            ObjectGuid birdGUID;

            void InitializeAI()
            {
                ASSERT(instance);
                SetCombatMovement(false);
                Reset();
            }

            void JustRespawned() { }

            void Reset()
            {
                events.Reset();

                if (Creature* bird = ObjectAccessor::GetCreature(*me, birdGUID))
                    me->m_Events.AddEvent(new FireChannelingEvent(me, bird, SPELL_HARBINGER_FIRE_CHANNELING), me->m_Events.CalculateTime(500));
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_ALYSRAZOR_TRASH_EVENT) != FAIL)
                {
                    instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, FAIL);
                    return;
                }

                ScriptedAI::EnterEvadeMode();
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_MONSTROSITY_GUID)
                    birdGUID = guid;
            }

            void EnterCombat(Unit* /*who*/)
            {
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, IN_PROGRESS);
                me->CastStop();
                events.ScheduleEvent(EVENT_HARBINGER_FIEROBLAST, 50);
                events.ScheduleEvent(EVENT_HARBINGER_FIEROCLAST_BARRAGE, 6000);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, DONE);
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
                        case EVENT_HARBINGER_FIEROBLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, false, -SPELL_MONSTROSITY_VEHICLE_RIDE_MONSTROSITY))
                                    me->CastSpell(target, SPELL_HARBINGER_FIEROBLAST, false);

                                events.RescheduleEvent(EVENT_HARBINGER_FIEROBLAST, 250);
                            }
                            break;
                        case EVENT_HARBINGER_FIEROCLAST_BARRAGE:
                            me->CastSpell((Unit*)NULL, SPELL_HARBINGER_FIEROCLAST_BARRAGE, false);
                            events.ScheduleEvent(EVENT_HARBINGER_FIEROCLAST_BARRAGE, urand(9000, 12000));
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_trash_blazing_monstrosity : public CreatureScript
{
    public:
        npc_alysrazor_trash_blazing_monstrosity() : CreatureScript("npc_alysrazor_trash_blazing_monstrosity") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_blazing_monstrosityAI(creature);
        }

        struct npc_alysrazor_trash_blazing_monstrosityAI : public ScriptedAI
        {
            npc_alysrazor_trash_blazing_monstrosityAI(Creature* creature) :
                ScriptedAI(creature), summons(creature), instance(creature->GetInstanceScript()) { }

            SummonList summons;
            EventMap events;
            InstanceScript* instance;
            uint32 shareHealthSpellEntry;
            uint32 moltenBarrageSummonSpellEntry;
            uint32 moltenBarrageSpellEntry;
            ObjectGuid moltenBarrageGUID;

            void InitializeAI()
            {
                ASSERT(instance);
                shareHealthSpellEntry = 0;
                moltenBarrageSummonSpellEntry = 0;
                moltenBarrageSpellEntry = 0;
                Reset();
            }

            void Reset()
            {
                me->SetReactState(REACT_PASSIVE);
                summons.DespawnAll();
                events.Reset();
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_ALYSRAZOR_TRASH_EVENT) != FAIL)
                {
                    instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, FAIL);
                    return;
                }

                ScriptedAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INIT_RIGHT:
                        shareHealthSpellEntry = SPELL_MONSTROSITY_SHARE_HEALTH_RIGHT;
                        moltenBarrageSummonSpellEntry = SPELL_MONSTROSITY_MOLTEN_BARRAGE_RIGHT;
                        moltenBarrageSpellEntry = SPELL_MONSTROSITY_MOLTEN_BARRAGE_EFFECT_R;
                        break;
                    case ACTION_INIT_LEFT:
                        shareHealthSpellEntry = SPELL_MONSTROSITY_SHARE_HEALTH_LEFT;
                        moltenBarrageSummonSpellEntry = SPELL_MONSTROSITY_MOLTEN_BARRAGE_LEFT;
                        moltenBarrageSpellEntry = SPELL_MONSTROSITY_MOLTEN_BARRAGE_EFFECT_L;
                        break;
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 /*seatId*/)
            {
                passenger->m_movementInfo.transport.pos.Relocate(0.6654003f, 0.0f, 1.9815f);
                enterPos.Relocate(0.6654003f, 0.0f, 1.9815f);
            }

            void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply)
            {
                if (apply)
                    passenger->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 53787:
                    case 53788:
                        moltenBarrageGUID = summoned->GetGUID();
                        me->SetTarget(moltenBarrageGUID);
                        events.ScheduleEvent(EVENT_MONSTROSITY_UPDATE_ORIENTATION, 250);
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*target*/)
            {
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, IN_PROGRESS);
                me->CastSpell((Unit*)NULL, shareHealthSpellEntry, false);
                me->RemoveAurasDueToSpell(SPELL_MONSTROSITY_SLEEP_ULTRA_HIGH_PRIORITY);
                me->PlayOneShotAnimKit(ANIM_KIT_MONSTROSITY_WAKE);
                events.ScheduleEvent(EVENT_MONSTROSITY_SUMMON_MOLTEN_BARRAGE, 6000);
            }

            void JustDied(Unit* /*killer*/)
            {
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, DONE);
                me->CastSpell(me, SPELL_MONSTROSITY_BURNOUT, false);
                summons.DespawnAll();
                events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MONSTROSITY_SUMMON_MOLTEN_BARRAGE:
                            {
                                if (Vehicle* vehicle = me->GetVehicleKit())
                                    if (Unit* passenger = vehicle->GetPassenger(0))
                                        passenger->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.0f, false, -SPELL_MONSTROSITY_VEHICLE_RIDE_MONSTROSITY))
                                    me->CastSpell(target, moltenBarrageSummonSpellEntry, false);

                                events.ScheduleEvent(EVENT_MONSTROSITY_CAST_MOLTEN_BARRAGE, 3000);
                            }
                            break;
                        case EVENT_MONSTROSITY_CAST_MOLTEN_BARRAGE:
                            me->CastSpell((Unit*)NULL, moltenBarrageSpellEntry, false);
                            break;
                        case EVENT_MONSTROSITY_UPDATE_ORIENTATION:
                            {
                                if (Creature* barrage = ObjectAccessor::GetCreature(*me, moltenBarrageGUID))
                                    me->SetFacingToObject(barrage);

                                events.ScheduleEvent(EVENT_MONSTROSITY_UPDATE_ORIENTATION, 250);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_trash_blazing_monstrosity_vehicle : public CreatureScript
{
    public:
        npc_alysrazor_trash_blazing_monstrosity_vehicle() : CreatureScript("npc_alysrazor_trash_blazing_monstrosity_vehicle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_blazing_monstrosity_vehicleAI (creature);
        }

        struct npc_alysrazor_trash_blazing_monstrosity_vehicleAI : public VehicleAI
        {
            npc_alysrazor_trash_blazing_monstrosity_vehicleAI(Creature* creature) : VehicleAI(creature) { }

            EventMap events;

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 /*seatId*/)
            {
                passenger->m_movementInfo.transport.pos.Relocate(18.44009f, -7.762161f, -1.494179f);
                enterPos.Relocate(0.0f, 0.0f, 20.0f);
            }

            void PassengerBoarded(Unit* /*passenger*/, int8 /*seat*/, bool apply)
            {
                if (apply)
                {
                    for (int i = 0; i < 2; ++i)
                    {
                        Movement::MoveSplineInit init(me);
                        init.DisableTransportPathTransformations();
                        init.MoveTo(0.6654003f, 0.0f, 1.9815f, false, true);
                        init.Launch();
                    }

                    events.ScheduleEvent(EVENT_MONSTROSITY_VEHICLE_CHANGE_MODEL, 1000);
                }
                else
                    me->SetDisplayId(me->GetNativeDisplayId());
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MONSTROSITY_VEHICLE_CHANGE_MODEL)
                    me->SetDisplayId(MODEL_MONSTROSITY_PLAYER_RIDE_VEHICLE);
            }
        };
};

class npc_alysrazor_trash_molten_barrage : public CreatureScript
{
    public:
        npc_alysrazor_trash_molten_barrage() : CreatureScript("npc_alysrazor_trash_molten_barrage") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_molten_barrageAI(creature);
        }

        struct npc_alysrazor_trash_molten_barrageAI : public ScriptedAI
        {
            npc_alysrazor_trash_molten_barrageAI(Creature* creature) : ScriptedAI(creature) { }

            ObjectGuid hatedTargetGUID;
            uint32 turnSpell;
            EventMap events;

            void InitializeAI()
            {
                me->CastSpell(me, SPELL_MOLTEN_BARRAGE_VISUAL, true);
                Reset();
            }

            void Reset()
            {
                events.Reset();
                turnSpell = 0;
                me->SetReactState(REACT_PASSIVE);
                me->CastSpell(me, SPELL_MOLTEN_BARRAGE_INVISIBILITY_AND_STEALTH_DETECTION, true);
            }

            void SetGUID(ObjectGuid guid, int32 type)
            {
                if (type == TYPE_HATED_TARGET_GUID)
                    hatedTargetGUID = guid;
            }

            void Turn(float angle, uint32 spellId)
            {
                turnSpell = spellId;
                me->StopMoving();
                events.CancelEvent(EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET);
                events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_TURN_CAST_SPELL, 500);

                if (me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        float turnAngle = summoner->GetAngle(me);
                        turnAngle += angle;
                        me->SetFacingTo(turnAngle);
                    }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_TURN_LEFT:
                        Turn(-M_PI / 2, SPELL_MOLTEN_BARRAGE_KNOCKBACK_LEFT);
                        break;
                    case ACTION_TURN_BONK:
                        Turn(M_PI, SPELL_MOLTEN_BARRAGE_KNOCKBACK_FORWARD);
                        break;
                    case ACTION_TURN_RIGHT:
                        Turn(M_PI / 2, SPELL_MOLTEN_BARRAGE_KNOCKBACK_RIGHT);
                        break;
                    case ACTION_TURN_TICKLE:
                        Turn(0, SPELL_MOLTEN_BARRAGE_KNOCKBACK_BACK);
                        break;
                    case ACTION_RESET_EVENT:
                        {
                            if (InstanceScript* instance = me->GetInstanceScript())
                                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, FAIL);
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHANGE_HATED_TARGET, 250);
                events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET, 5000);
                events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_VISUAL, 3000);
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
                        case EVENT_MOLTEN_BARRAGE_CHANGE_HATED_TARGET:
                            me->CastSpell((Unit*)NULL, SPELL_MOLTEN_BARRAGE_AGGRO_CLOSEST, false);
                            events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHANGE_HATED_TARGET, 6000);
                            break;
                        case EVENT_MOLTEN_BARRAGE_VISUAL:
                            me->CastSpell(me, SPELL_MOLTEN_BARRAGE_VISUAL, false);
                            break;
                        case EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, hatedTargetGUID))
                                {
                                    if (target->GetVehicle())
                                    {
                                        me->StopMoving();
                                        hatedTargetGUID.Clear();
                                        events.RescheduleEvent(EVENT_MOLTEN_BARRAGE_CHANGE_HATED_TARGET, 50);
                                        events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET, 500);
                                        return;
                                    }

                                    if (me->GetExactDist2dSq(target) >= 2.0f)
                                    {
                                        float x, y, z;
                                        target->GetPosition(x, y, z);
                                        Movement::MoveSplineInit init(me);
                                        init.MoveTo(x, y, z, false);
                                        init.SetFacing(target);
                                        init.Launch();
                                    }
                                }

                                events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET, 500);
                            }
                            break;
                        case EVENT_MOLTEN_BARRAGE_TURN_CAST_SPELL:
                            me->CastSpell(me, turnSpell, false);
                            events.ScheduleEvent(EVENT_MOLTEN_BARRAGE_CHASE_HATED_TARGET, me->GetSplineDuration() + 250);
                            break;
                    }
                }
            }
        };
};

class npc_alysrazor_trash_egg_pile : public CreatureScript
{
    public:
        npc_alysrazor_trash_egg_pile() : CreatureScript("npc_alysrazor_trash_egg_pile") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_egg_pileAI (creature);
        }

        struct npc_alysrazor_trash_egg_pileAI : public ScriptedAI
        {
            npc_alysrazor_trash_egg_pileAI(Creature* creature) : ScriptedAI(creature), instance(creature->GetInstanceScript()) { }

            InstanceScript* instance;
            EventMap events;
            uint32 callHatchlingSpellEntry;
            uint8 sideId;

            void InitializeAI()
            {
                ASSERT(instance);
                callHatchlingSpellEntry = 0;
                sideId = 0;
                Reset();
            }

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_PASSIVE);
            }

            void EnterEvadeMode()
            {
                if (instance->GetData(TYPE_ALYSRAZOR_TRASH_EVENT) != FAIL)
                {
                    instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, FAIL);
                    return;
                }

                ScriptedAI::EnterEvadeMode();
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INIT_RIGHT:
                        sideId = DATA_RIGHT;
                        callHatchlingSpellEntry = SPELL_PILE_MOLTEN_EGG_TRASH_CALL_R;
                        break;
                    case ACTION_INIT_LEFT:
                        sideId = DATA_LEFT;
                        callHatchlingSpellEntry = SPELL_PILE_MOLTEN_EGG_TRASH_CALL_L;
                        break;
                }
            }

            void AttackStart(Unit* /*who*/) { }

            void EnterCombat(Unit* /*who*/)
            {
                if (sideId == DATA_RIGHT)
                    Talk(EMOTE_PILE_CRACKING_EGGS);

                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, IN_PROGRESS);
                events.ScheduleEvent(EVENT_PILE_MOLTEN_EGG_TRASH_CALL, 6000);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->CastSpell(me, SPELL_PILE_ALYSRAZOR_COSMETIC_EGG_XPLOSION, false);
                me->SetDisplayId(MODEL_PILE_INVISIBLE);
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EGG, sideId);
                instance->SetData(TYPE_ALYSRAZOR_TRASH_EVENT, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_PILE_MOLTEN_EGG_TRASH_CALL)
                {
                    me->CastSpell((Unit*)NULL, callHatchlingSpellEntry, false);
                    events.ScheduleEvent(EVENT_PILE_MOLTEN_EGG_TRASH_CALL, 5500);
                }
            }
        };
};

class npc_alysrazor_trash_molten_egg : public CreatureScript
{
    class RespawnEggEvent : public BasicEvent
    {
        public:
            explicit RespawnEggEvent(Creature* egg)
                : m_egg(egg)
            { }

            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                m_egg->RestoreDisplayId();
                return true;
            }

        private:
            Creature* m_egg;
    };

    public:
        npc_alysrazor_trash_molten_egg() : CreatureScript("npc_alysrazor_trash_molten_egg") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_alysrazor_trash_molten_eggAI (creature);
        }

        struct npc_alysrazor_trash_molten_eggAI : public ScriptedAI
        {
            npc_alysrazor_trash_molten_eggAI(Creature* creature) : ScriptedAI(creature) { }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EGG_SUMMON:
                        me->SetDisplayId(MODEL_PILE_INVISIBLE);
                        me->CastSpell(me, SPELL_PILE_ALYSRAZOR_COSMETIC_EGG_XPLOSION, false);
                        me->CastSpell((Unit*)NULL, SPELL_PILE_SUMMON_SMOULDERING_HATCHLING, false);
                        me->m_Events.AddEvent(new RespawnEggEvent(me), me->m_Events.CalculateTime(5000));
                        break;
                    case ACTION_TRASH_DESPAWN:
                        me->m_Events.KillAllEvents(false);
                        me->CastSpell(me, SPELL_PILE_ALYSRAZOR_COSMETIC_EGG_XPLOSION, false);
                        me->SetDisplayId(MODEL_PILE_INVISIBLE);
                        break;
                }
            }

            void JustSummoned(Creature* summoned)
            {
                summoned->SetInCombatWithZone();
            }
        };
};

class spell_alysrazor_trash_aggro_closest : public SpellScriptLoader
{
    public:
        spell_alysrazor_trash_aggro_closest() : SpellScriptLoader("spell_alysrazor_trash_aggro_closest") { }

    private:
        class spell_alysrazor_trash_aggro_closest_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_trash_aggro_closest_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (targets.empty())
                    {
                        if (caster->IsAIEnabled())
                            caster->GetAI()->DoAction(ACTION_RESET_EVENT);

                        FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                        return;
                    }

                    targets.sort(Trinity::ObjectDistanceOrderPred(caster, false));
                    targets.resize(1);
                }
            }

            void ScriptEffect(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                if (caster->IsAIEnabled())
                    caster->GetAI()->SetGUID(target->GetGUID(), TYPE_HATED_TARGET_GUID);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_alysrazor_trash_aggro_closest_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_trash_aggro_closest_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_trash_aggro_closest_SpellScript();
        }
};

class spell_alysrazor_trash_turn_monstrosity : public SpellScriptLoader
{
    public:
        spell_alysrazor_trash_turn_monstrosity() : SpellScriptLoader("spell_alysrazor_trash_turn_monstrosity") { }

        class spell_alysrazor_trash_turn_monstrosity_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_trash_turn_monstrosity_SpellScript);

            void KnockBarrage(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    int32 bp = GetSpellInfo()->Effects[effIndex].BasePoints;
                    target->CastCustomSpell(target, SPELL_MONSTROSITY_VEHICLE_GENERIC_DUMMY_CAST, &bp, NULL, NULL, true);
                }
            }

            void TurnBird(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->PlayOneShotAnimKit(ANIM_KIT_MONSTROSITY_TURN);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_trash_turn_monstrosity_SpellScript::KnockBarrage, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_trash_turn_monstrosity_SpellScript::TurnBird, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_alysrazor_trash_turn_monstrosity_SpellScript();
        }
};

class spell_alysrazor_trash_generic_dummy_cast : public SpellScriptLoader
{
    public:
        spell_alysrazor_trash_generic_dummy_cast() : SpellScriptLoader("spell_alysrazor_trash_generic_dummy_cast") { }

    private:
        class spell_alysrazor_trash_generic_dummy_cast_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_alysrazor_trash_generic_dummy_cast_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(GetEffectValue());
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_alysrazor_trash_generic_dummy_cast_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_alysrazor_trash_generic_dummy_cast_SpellScript();
        }
};

/******************************************************************************************************/
/*                                   Firelands Trash Scripts                                          */
/******************************************************************************************************/

enum
{
    EVENT_DRONE_BOILING_SPATTER                     = 1,
    EVENT_DRONE_BURNING_ACID                        = 2,
    EVENT_DRONE_CONSUME                             = 3,
};

class npc_firelands_trash_cinderweb_drone : public CreatureScript
{
    public:
        npc_firelands_trash_cinderweb_drone() : CreatureScript("npc_firelands_trash_cinderweb_drone") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_cinderweb_droneAI (creature);
        }

        struct npc_firelands_trash_cinderweb_droneAI : public ScriptedAI
        {
            npc_firelands_trash_cinderweb_droneAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_DRONE_BOILING_SPATTER, urand(3000, 7000));
                events.ScheduleEvent(EVENT_DRONE_BURNING_ACID, urand(3000, 7000));
                events.ScheduleEvent(EVENT_DRONE_CONSUME, urand(3000, 7000));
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
                        case EVENT_DRONE_BOILING_SPATTER:
                            me->CastSpell(me->GetVictim(), 99463, false);
                            events.ScheduleEvent(EVENT_DRONE_BOILING_SPATTER, urand(5000, 10000));
                            break;
                        case EVENT_DRONE_BURNING_ACID:
                            me->CastSpell((Unit*)NULL, 99974, false);
                            events.ScheduleEvent(EVENT_DRONE_BURNING_ACID, urand(5000, 10000));
                            break;
                        case EVENT_DRONE_CONSUME:
                            {
                                if (Creature* spiderling = me->FindNearestCreature(53631, 10.0f))
                                    me->CastSpell(spiderling, 100642, true);

                                events.ScheduleEvent(EVENT_DRONE_CONSUME, urand(2500, 5000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_SPINNER_BURNING_ACID          = 1,

    ACTION_JUMP_TO_DONE                 = 2,
};

class npc_firelands_trash_cinderweb_spinner : public CreatureScript
{
    class SpinnerEvent : public BasicEvent
    {
        public:
            SpinnerEvent(Creature* me, uint32 spellId, uint32 targetEntry)
                : BasicEvent()
                , m_me(me)
                , m_spellId(spellId)
                , m_targetEntry(targetEntry)
            { }

            bool Execute(uint64 /*eventTime*/, uint32 /*diff*/)
            {
                if (Creature* target = m_me->FindNearestCreature(m_targetEntry, 100.0f))
                    m_me->CastSpell(target, m_spellId, false);

                return true;
            }

        private:
            Creature* m_me;
            uint32 m_spellId;
            uint32 m_targetEntry;
    };

    public:
        npc_firelands_trash_cinderweb_spinner() : CreatureScript("npc_firelands_trash_cinderweb_spinner") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_cinderweb_spinnerAI (creature);
        }

        struct npc_firelands_trash_cinderweb_spinnerAI : public ScriptedAI
        {
            npc_firelands_trash_cinderweb_spinnerAI(Creature* creature)
                : ScriptedAI(creature)
                , trashId(0)
            { }

            EventMap events;
            uint8 trashId;

            void Reset()
            {
                events.Reset();

                switch (trashId)
                {
                    case 0:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case 1:
                        me->SetReactState(REACT_PASSIVE);
                        me->m_Events.AddEvent(new SpinnerEvent(me, 99616, 53115), me->m_Events.CalculateTime(500));
                        break;
                    case 2:
                        me->SetReactState(REACT_PASSIVE);
                        me->m_Events.AddEvent(new SpinnerEvent(me, 99615, 53115), me->m_Events.CalculateTime(500));
                        break;
                    case 3:
                        me->SetReactState(REACT_PASSIVE);
                        me->m_Events.AddEvent(new SpinnerEvent(me, 99617, 53648), me->m_Events.CalculateTime(500));
                        break;
                    case 4:
                        me->SetReactState(REACT_PASSIVE);
                        me->m_Events.AddEvent(new SpinnerEvent(me, 99615, 53648), me->m_Events.CalculateTime(500));
                        break;
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                {
                    trashId = data;
                    Reset();
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_JUMP_TO_DONE)
                    me->Kill(me);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (!trashId)
                    events.ScheduleEvent(EVENT_SPINNER_BURNING_ACID, urand(3500, 7000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SPINNER_BURNING_ACID:
                            me->CastSpell(me->GetVictim(), 99647, false);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_MOLTEN_LORD_MELT_ARMOR            = 1,
    EVENT_MOLTEN_LORD_LAVA_JET              = 2,
    EVENT_MOLTEN_LORD_FLAME_STOMP           = 3,
    EVENT_MOLTEN_LORD_JUMP_TO               = 4,
};

class npc_firelands_trash_molten_lord : public CreatureScript
{
    public:
        npc_firelands_trash_molten_lord() : CreatureScript("npc_firelands_trash_molten_lord") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_molten_lordAI (creature);
        }

        struct npc_firelands_trash_molten_lordAI : public ScriptedAI
        {
            npc_firelands_trash_molten_lordAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 trashId;

            void Reset()
            {
                events.Reset();
            }

            void EnterEvadeMode()
            {
                me->SetControlled(false, UNIT_STATE_ROOT);
                ScriptedAI::EnterEvadeMode();
            }

            void JustReachedHome()
            {
                if (trashId == 1)
                {
                    me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_ATTACK_UNARMED);
                    me->SetControlled(true, UNIT_STATE_ROOT);
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                {
                    trashId = data;
                    JustReachedHome();
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (trashId == 1)
                    events.ScheduleEvent(EVENT_MOLTEN_LORD_JUMP_TO, 2000);

                events.ScheduleEvent(EVENT_MOLTEN_LORD_MELT_ARMOR, urand(5000, 10000));
                events.ScheduleEvent(EVENT_MOLTEN_LORD_LAVA_JET, urand(5000, 10000));
                events.ScheduleEvent(EVENT_MOLTEN_LORD_FLAME_STOMP, urand(5000, 10000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                me->CastSpell((Unit*)NULL, 101618, false);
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
                        case EVENT_MOLTEN_LORD_MELT_ARMOR:
                            me->CastSpell(me->GetVictim(), 99532, false);
                            events.ScheduleEvent(EVENT_MOLTEN_LORD_MELT_ARMOR, urand(3000, 7000));
                            break;
                        case EVENT_MOLTEN_LORD_LAVA_JET:
                            me->CastSpell((Unit*)NULL, 99555, false);
                            events.ScheduleEvent(EVENT_MOLTEN_LORD_LAVA_JET, urand(5000, 15000));
                            break;
                        case EVENT_MOLTEN_LORD_FLAME_STOMP:
                            me->CastSpell((Unit*)NULL, 99530, false);
                            events.ScheduleEvent(EVENT_MOLTEN_LORD_FLAME_STOMP, urand(5000, 15000));
                            break;
                        case EVENT_MOLTEN_LORD_JUMP_TO:
                            {
                                if (Aura* aura = me->GetAura(99615))
                                    if (Unit* caster = aura->GetCaster())
                                    {
                                        caster->Attack(me, true);
                                        me->CastSpell(caster, 99726, false);
                                    }

                                if (Aura* aura = me->GetAura(99616))
                                    if (Unit* caster = aura->GetCaster())
                                    {
                                        caster->Attack(me, true);
                                        me->CastSpell(caster, 99726, false);
                                    }

                                me->SetControlled(false, UNIT_STATE_ROOT);
                                trashId = 0;
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_firelands_trash_summon_lava_jets : public SpellScriptLoader
{
    public:
        spell_firelands_trash_summon_lava_jets() : SpellScriptLoader("spell_firelands_trash_summon_lava_jets") { }

        class spell_firelands_trash_summon_lava_jets_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_summon_lava_jets_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_summon_lava_jets_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_firelands_trash_summon_lava_jets_SpellScript();
        }
};

class spell_firelands_trash_jump_to_trigger : public SpellScriptLoader
{
    public:
        spell_firelands_trash_jump_to_trigger() : SpellScriptLoader("spell_firelands_trash_jump_to_trigger") { }

    private:
        class spell_firelands_trash_jump_to_trigger_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_jump_to_trigger_SpellScript)

            void OnEffect(SpellEffIndex effIndex)
            {
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, false);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_jump_to_trigger_SpellScript::OnEffect, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_firelands_trash_jump_to_trigger_SpellScript();
        }
};

class spell_firelands_trash_jump_to : public SpellScriptLoader
{
    public:
        spell_firelands_trash_jump_to() : SpellScriptLoader("spell_firelands_trash_jump_to") { }

    private:
        class spell_firelands_trash_jump_toAuraScript : public AuraScript
        {
            PrepareAuraScript(spell_firelands_trash_jump_toAuraScript)

            void InformJump(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_JUMP_TO_DONE);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_firelands_trash_jump_toAuraScript::InformJump, EFFECT_1, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_firelands_trash_jump_toAuraScript();
        }
};

enum
{
    EVENT_INFERNO_HAWK_EJECT_ALL_PASSENGERS     = 1,
    EVENT_INFERNO_HAWK_PHOENIX_DOWN             = 2,
    EVENT_INFERNO_HAWK_FLAMES_OF_THE_FIREHAWK   = 3,
    EVENT_INFERNO_HAWK_DIES                     = 4,
};

class npc_firelands_trash_inferno_hawk : public CreatureScript
{
    public:
        npc_firelands_trash_inferno_hawk() : CreatureScript("npc_firelands_trash_inferno_hawk") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_inferno_hawkAI (creature);
        }

        struct npc_firelands_trash_inferno_hawkAI : public ScriptedAI
        {
            npc_firelands_trash_inferno_hawkAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 trashId;

            void Reset()
            {
                events.Reset();
                me->SetReactState(REACT_AGGRESSIVE);
                me->CastSpell(me, 100144, false);
            }

            void EnterEvadeMode()
            {
                me->SetControlled(false, UNIT_STATE_ROOT);
                ScriptedAI::EnterEvadeMode();
            }

            void JustReachedHome()
            {
                if (trashId == 1)
                {
                    me->SetControlled(true, UNIT_STATE_ROOT);
                }
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                {
                    trashId = data;
                    JustReachedHome();

                    if (Creature* drone = me->SummonCreature(53635, *me))
                        drone->EnterVehicle(me);
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_PLAYER && me->GetDistance2d(who) < 50.0f)
                    AttackStart(who);
            }

            void EnterCombat(Unit* /*who*/)
            {
                me->SetReactState(REACT_PASSIVE);
                AttackStop();
                me->CastSpell(me, 99781, false);
                events.ScheduleEvent(EVENT_INFERNO_HAWK_EJECT_ALL_PASSENGERS, 14000);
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
                        case EVENT_INFERNO_HAWK_EJECT_ALL_PASSENGERS:
                            {
                                if (Vehicle* vehicle = me->GetVehicleKit())
                                    if (Unit* passenger = vehicle->GetPassenger(0))
                                    {
                                        if (Creature* drone = passenger->ToCreature())
                                            drone->SetInCombatWithZone();

                                        passenger->ExitVehicle();
                                        me->CastSpell(passenger, 99792, false);
                                    }

                                events.ScheduleEvent(EVENT_INFERNO_HAWK_PHOENIX_DOWN, 1000);
                            }
                            break;
                        case EVENT_INFERNO_HAWK_PHOENIX_DOWN:
                            me->CastSpell(me, 99738, false);
                            events.ScheduleEvent(EVENT_INFERNO_HAWK_FLAMES_OF_THE_FIREHAWK, 1000);
                            break;
                        case EVENT_INFERNO_HAWK_FLAMES_OF_THE_FIREHAWK:
                            me->CastSpell(me, 99762, false);
                            me->CastSpell(me, 99752, false);
                            events.ScheduleEvent(EVENT_INFERNO_HAWK_DIES, 2000);
                            break;
                        case EVENT_INFERNO_HAWK_DIES:
                            {
                                me->SetFlag(UNIT_FIELD_BYTES_1, UNIT_STAND_STATE_DEAD);
                                me->GetMotionMaster()->MoveFall();
                                me->DespawnOrUnsummon(3000);

                                if (Aura* aura = me->GetAura(99615))
                                {
                                    if (Unit* caster = aura->GetCaster())
                                    {
                                        if (Creature* spinner = caster->ToCreature())
                                            spinner->SetInCombatWithZone();

                                        me->RemoveAura(99615);

                                        if (caster->IsAIEnabled())
                                            caster->GetAI()->SetData(TYPE_FIRELANDS_TRASH_ID, 0);
                                    }
                                }

                                if (Aura* aura = me->GetAura(99617))
                                {
                                    if (Unit* caster = aura->GetCaster())
                                    {
                                        if (Creature* spinner = caster->ToCreature())
                                            spinner->SetInCombatWithZone();

                                        me->RemoveAura(99617);

                                        if (caster->IsAIEnabled())
                                            caster->GetAI()->SetData(TYPE_FIRELANDS_TRASH_ID, 0);
                                    }
                                }
                            }
                            break;
                    }
                }
            }
        };
};

enum
{
    EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION           = 1,
    EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD            = 2,
    EVENT_CAUTERIZER_CAUTERIZE                          = 3,
    EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD_DUMMY      = 4,
};

class npc_firelands_trash_flamewaker_cauterizer : public CreatureScript
{
    public:
        npc_firelands_trash_flamewaker_cauterizer() : CreatureScript("npc_firelands_trash_flamewaker_cauterizer") { }

    public:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_cauterizerAI(creature);
        }

        struct npc_firelands_trash_flamewaker_cauterizerAI: public ScriptedAI
        {
            npc_firelands_trash_flamewaker_cauterizerAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap intro_events;
            EventMap events;

            void Reset()
            {
                events.Reset();
                intro_events.Reset();
                intro_events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD_DUMMY, 1000);
            }

            void EnterCombat(Unit* /*who*/)
            {
                intro_events.Reset();
                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION, urand(3000, 5000));
                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD, urand(5000, 10000));
                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZE, urand(3000, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                intro_events.Reset();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                {
                    intro_events.Update(diff);

                    if (intro_events.ExecuteEvent() == EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD_DUMMY)
                    {
                        me->CastSpell(me, 100060, true);
                        intro_events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD_DUMMY, 14500);
                    }

                    return;
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    me->CastSpell(target, 99625, false);

                                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION, urand(3500, 7000));
                            }
                            break;
                        case EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD:
                            me->CastSpell(me, 100060, false);
                            events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_FLAME_SHIELD, urand(20000, 30000));
                            break;
                        case EVENT_CAUTERIZER_CAUTERIZE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40))
                                    me->CastSpell(target, 99618, false);

                                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZE, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_flamewaker_cauterizer_little : public CreatureScript
{
    public:
        npc_firelands_trash_flamewaker_cauterizer_little() : CreatureScript("npc_firelands_trash_flamewaker_cauterizer_little") { }

    public:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_cauterizer_littleAI(creature);
        }

        struct npc_firelands_trash_flamewaker_cauterizer_littleAI: public ScriptedAI
        {
            npc_firelands_trash_flamewaker_cauterizer_littleAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION, urand(3000, 5000));
                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZE, urand(3000, 5000));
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
                        case EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true))
                                    me->CastSpell(target, 99625, false);

                                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZER_CONFLAGRATION, urand(3500, 7000));
                            }
                            break;
                        case EVENT_CAUTERIZER_CAUTERIZE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40))
                                    me->CastSpell(target, 99618, false);

                                events.ScheduleEvent(EVENT_CAUTERIZER_CAUTERIZE, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_firelands_trash_slightly_warm_pincers_proc : public SpellScriptLoader
{
    public:
        spell_firelands_trash_slightly_warm_pincers_proc() : SpellScriptLoader("spell_firelands_trash_slightly_warm_pincers_proc") { }

    private:
        class spell_firelands_trash_slightly_warm_pincers_proc_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_firelands_trash_slightly_warm_pincers_proc_AuraScript)

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& eventInfo)
            {
                PreventDefaultAction();
                Unit* caster = eventInfo.GetActor();
                Unit* target = eventInfo.GetActionTarget();

                if (!(caster && target))
                    return;

                int32 damage = irand(14000, 15000);
                caster->CastCustomSpell(99987, SPELLVALUE_BASE_POINT0, damage);
            }

            void Register()
            {
                OnEffectProc += AuraEffectProcFn(spell_firelands_trash_slightly_warm_pincers_proc_AuraScript::OnProc, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_firelands_trash_slightly_warm_pincers_proc_AuraScript();
        }
};

class spell_firelands_trash_dinner_time : public SpellScriptLoader
{
    public:
        spell_firelands_trash_dinner_time() : SpellScriptLoader("spell_firelands_trash_dinner_time") { }

    private:
        class spell_firelands_trash_dinner_time_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_dinner_time_SpellScript)

            void CastSpell(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_dinner_time_SpellScript::CastSpell, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_firelands_trash_dinner_time_SpellScript();
        }
};

enum
{
    EVENT_KAR_CALL_ASSIST               = 1,
    EVENT_KAR_SUMMON_VOLCANO            = 2,
    EVENT_KAR_SUMMON_LAVA_SPAWN         = 3,
    EVENT_KAR_SUMMON_FIRE_ELEMENTALS    = 4,
    EVENT_KAR_SOUL_BURN                 = 5,
    EVENT_KAR_INCINERATE                = 6,

    EVENT_FIRESTORM_MOLTEN_BOULDER      = 1,

    EVENT_LAVA_SPAWN_FIREBALL           = 1,

    ACTION_FIRESTORM                    = 1,
};

const Position FirestormSP[6]=
{
    { -288.7118f, -416.5035f, 163.2142f, 0.0f },
    { -191.5521f, -326.3160f, 130.8027f, 0.0f },
    { -206.8090f, -344.8733f, 130.8027f, 0.0f },
    { -229.2431f, -367.2813f, 139.2658f, 0.0f },
    { -252.5139f, -396.9722f, 155.3398f, 0.0f },
    { -177.2674f, -311.2379f, 130.8027f, 0.0f },
};

class npc_firelands_trash_kar_the_everburning : public CreatureScript
{
    public:
        npc_firelands_trash_kar_the_everburning() : CreatureScript("npc_firelands_trash_kar_the_everburning") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_kar_the_everburningAI (creature);
        }

        struct npc_firelands_trash_kar_the_everburningAI : public ScriptedAI
        {
            npc_firelands_trash_kar_the_everburningAI(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
                , firestorms(creature)
                , firestorm(false)
            { }

            SummonList summons;
            SummonList firestorms;
            EventMap events;
            bool firestorm;
            bool callAssist;
            bool inRange;
            bool inMelee;

            void InitializeAI()
            {
                Reset();
                me->setActive(true);
            }

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
                SetCombatMovement(false);
                me->SetReactState(REACT_AGGRESSIVE);
                callAssist = false;
                inRange = false;
                inMelee = false;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FIRESTORM && !firestorm && me->IsAlive())
                {
                    firestorm = true;

                    for (int i = 0; i < 6; ++i)
                        if (Creature* firestorm = me->SummonCreature(53986, FirestormSP[i]))
                            if (firestorm->IsAIEnabled())
                                firestorm->AI()->SetData(TYPE_FIRELANDS_TRASH_ID, i);
                }
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                if (summon->GetEntry() == 53986)
                    firestorms.Despawn(summon);
                else
                    summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                switch (summoned->GetEntry())
                {
                    case 53986:
                        firestorms.Summon(summoned);
                        return;
                    case 52582:
                        summons.Summon(summoned);
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!callAssist && me->GetHealthPct() <= 40.0f)
                {
                    if (!inMelee)
                    {
                        inMelee = true;
                        SetCombatMovement(true);
                    }

                    Talk(1);
                    callAssist = true;
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->GetMotionMaster()->MovePoint(0, -325.706f, -432.888f, 102.576f);
                    events.Reset();
                    events.ScheduleEvent(EVENT_KAR_CALL_ASSIST, me->GetSplineDuration());
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (!inRange && who->GetTypeId() == TYPEID_PLAYER && me->GetDistance(who) <= 70.0f && me->IsValidAttackTarget(who))
                {
                    inRange = true;
                    me->SetInCombatWithZone();
                    events.ScheduleEvent(EVENT_KAR_SUMMON_FIRE_ELEMENTALS, urand(1000, 3000));
                }

                if (!inMelee && who->GetTypeId() == TYPEID_PLAYER && me->GetDistance(who) <= 10.0f && me->IsValidAttackTarget(who))
                {
                    inMelee = true;
                    SetCombatMovement(true);
                    me->GetMotionMaster()->MoveChase(who);
                    events.Reset();
                    events.ScheduleEvent(EVENT_KAR_SUMMON_VOLCANO, urand(7000, 14000));
                    events.ScheduleEvent(EVENT_KAR_SUMMON_LAVA_SPAWN, urand(3000, 7000));
                    events.ScheduleEvent(EVENT_KAR_SOUL_BURN, urand(5000, 10000));
                    events.ScheduleEvent(EVENT_KAR_INCINERATE, urand(5000, 10000));
                }
            }

            void JustDied(Unit* /*killer*/)
            {
                firestorms.DespawnAll();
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
                        case EVENT_KAR_CALL_ASSIST:
                            {
                                std::list<Creature*> assistList;
                                me->GetCreatureListWithEntryInGrid(assistList, 53167, 100.0f);

                                for (std::list<Creature*>::const_iterator itr = assistList.begin(); itr != assistList.end(); ++itr)
                                    if ((*itr) && (*itr)->IsAlive())
                                        (*itr)->SetInCombatWithZone();

                                assistList.clear();
                                me->GetCreatureListWithEntryInGrid(assistList, 53116, 100.0f);

                                for (std::list<Creature*>::const_iterator itr = assistList.begin(); itr != assistList.end(); ++itr)
                                    if ((*itr) && (*itr)->IsAlive())
                                        (*itr)->SetInCombatWithZone();

                                me->SetReactState(REACT_AGGRESSIVE);
                                events.Reset();
                                events.ScheduleEvent(EVENT_KAR_SUMMON_VOLCANO, urand(7000, 14000));
                                events.ScheduleEvent(EVENT_KAR_SUMMON_LAVA_SPAWN, urand(3000, 7000));
                                events.ScheduleEvent(EVENT_KAR_SOUL_BURN, urand(5000, 10000));
                                events.ScheduleEvent(EVENT_KAR_INCINERATE, urand(5000, 10000));
                            }
                            break;
                        case EVENT_KAR_SUMMON_VOLCANO:
                            me->CastSpell(me, 99571, false);
                            events.ScheduleEvent(EVENT_KAR_SUMMON_VOLCANO, urand(10000, 20000));
                            break;
                        case EVENT_KAR_SUMMON_FIRE_ELEMENTALS:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 70.0f, true))
                                    me->CastSpell(target, 99601, false);

                                events.ScheduleEvent(EVENT_KAR_SUMMON_FIRE_ELEMENTALS, urand(3000, 7000));
                            }
                            break;
                        case EVENT_KAR_SUMMON_LAVA_SPAWN:
                            me->CastSpell((Unit*)NULL, 99575, false);
                            events.ScheduleEvent(EVENT_KAR_SUMMON_LAVA_SPAWN, urand(7000, 14000));
                            break;
                        case EVENT_KAR_SOUL_BURN:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true, -99567))
                                    me->CastSpell(target, 99567, false);

                                events.ScheduleEvent(EVENT_KAR_SOUL_BURN, urand(5000, 10000));
                            }
                            break;
                        case EVENT_KAR_INCINERATE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 10.0f, true, -99569))
                                    me->CastSpell(target, 99569, false);

                                events.ScheduleEvent(EVENT_KAR_INCINERATE, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_lava_spawn : public CreatureScript
{
    public:
        npc_firelands_trash_lava_spawn() : CreatureScript("npc_firelands_trash_lava_spawn") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_lava_spawnAI (creature);
        }

        struct npc_firelands_trash_lava_spawnAI : public ScriptedAI
        {
            npc_firelands_trash_lava_spawnAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LAVA_SPAWN_FIREBALL, urand(1000, 3000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    me->CastSpell((Unit*)NULL, 101049, false);
                    me->CastSpell((Unit*)NULL, 101050, false);
                    events.Reset();
                }
            }

            void JustSummoned(Creature* summoned)
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LAVA_SPAWN_FIREBALL)
                {
                    me->CastSpell(me->GetVictim(), 99576, false);
                    events.ScheduleEvent(EVENT_LAVA_SPAWN_FIREBALL, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_firestorm_caster : public CreatureScript
{
    public:
        npc_firelands_trash_firestorm_caster() : CreatureScript("npc_firelands_trash_firestorm_caster") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_firestorm_casterAI (creature);
        }

        struct npc_firelands_trash_firestorm_casterAI : public ScriptedAI
        {
            npc_firelands_trash_firestorm_casterAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void InitializeAI()
            {
                me->setActive(true);
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                    events.ScheduleEvent(EVENT_FIRESTORM_MOLTEN_BOULDER + data, urand(1000, 3000));
            }

            void SelectFirestormId(uint8 eventId)
            {
                static Position const CastSP0[12]=
                {
                    { -277.9983f, -431.2621f, 103.7379f, 0.0f },
                    { -259.8507f, -415.4288f, 102.4722f, 0.0f },
                    { -294.2326f, -403.9045f, 101.2118f, 0.0f },
                    { -320.4896f, -421.0243f, 103.2257f, 0.0f },
                    { -283.1528f, -414.4236f, 101.4254f, 0.0f },
                    { -293.3559f, -423.1250f, 102.3403f, 0.0f },
                    { -285.3403f, -408.9462f, 100.9767f, 0.0f },
                    { -311.5972f, -426.0660f, 102.2639f, 0.0f },
                    { -286.8906f, -426.2205f, 102.9722f, 0.0f },
                    { -301.5226f, -408.4635f, 101.7483f, 0.0f },
                    { -245.7882f, -410.5469f, 101.3351f, 0.0f },
                    { -257.1840f, -409.2431f, 100.3819f, 0.0f },
                };

                static Position const CastSP1[12] =
                {
                    { -190.6406f, -306.3490f, 58.71085f, 0.0f },
                    { -177.7101f, -321.4462f, 59.20954f, 0.0f },
                    { -200.6979f, -330.1493f, 66.64584f, 0.0f },
                    { -186.9792f, -342.8767f, 64.67361f, 0.0f },
                    { -191.4097f, -327.0000f, 62.36363f, 0.0f },
                    { -184.2118f, -333.3507f, 61.69337f, 0.0f },
                    { -195.8715f, -337.8351f, 65.03993f, 0.0f },
                    { -186.6024f, -316.4045f, 59.69893f, 0.0f },
                    { -173.9705f, -308.2934f, 58.18403f, 0.0f },
                    { -176.9280f, -297.9230f, 57.36160f, 0.0f },
                    { -165.1830f, -307.9110f, 57.22440f, 0.0f },
                    { -181.1680f, -309.5700f, 58.79380f, 0.0f },
                };

                static Position const CastSP2[12] =
                {
                    { -215.5000f, -353.7760f, 74.69271f, 0.0f },
                    { -222.6129f, -358.9757f, 78.40689f, 0.0f },
                    { -233.5486f, -368.0451f, 84.91931f, 0.0f },
                    { -213.1042f, -337.2031f, 69.53125f, 0.0f },
                    { -207.5885f, -348.2396f, 70.61320f, 0.0f },
                    { -224.2587f, -346.2951f, 76.28646f, 0.0f },
                    { -204.2118f, -342.2448f, 68.31123f, 0.0f },
                    { -231.5052f, -353.9340f, 81.34028f, 0.0f },
                    { -206.6076f, -358.8177f, 76.02778f, 0.0f },
                    { -215.6070f, -345.9860f, 72.90100f, 0.0f },
                    { -195.3340f, -348.3200f, 68.11850f, 0.0f },
                    { -200.6600f, -353.9640f, 71.01110f, 0.0f },
                };

                static Position const CastSP3[12]=
                {
                    { -253.5833f, -371.4705f, 93.08681f, 0.0f },
                    { -235.6302f, -397.1875f, 96.30730f, 0.0f },
                    { -236.6892f, -385.6198f, 92.10155f, 0.0f },
                    { -224.1250f, -380.3976f, 88.02778f, 0.0f },
                    { -244.5226f, -392.1458f, 95.12403f, 0.0f },
                    { -233.0174f, -375.3559f, 87.43056f, 0.0f },
                    { -233.5486f, -368.0451f, 84.91931f, 0.0f },
                    { -244.5130f, -368.8690f, 90.10430f, 0.0f },
                    { -243.6130f, -377.4930f, 91.39740f, 0.0f },
                    { -235.3540f, -380.6000f, 90.00690f, 0.0f },
                    { -228.9890f, -386.7380f, 91.33310f, 0.0f },
                    { -227.5430f, -396.1350f, 94.49160f, 0.0f },
                };

                static Position const CastSP4[12]=
                {
                    { -245.7882f, -410.5469f, 101.3351f, 0.0f },
                    { -257.1840f, -409.2431f, 100.3819f, 0.0f },
                    { -277.5347f, -409.7222f, 101.2101f, 0.0f },
                    { -269.7708f, -418.5208f, 103.0486f, 0.0f },
                    { -259.8507f, -415.4288f, 102.4722f, 0.0f },
                    { -258.2917f, -399.0781f, 97.98196f, 0.0f },
                    { -268.6632f, -428.6806f, 104.2917f, 0.0f },
                    { -278.6389f, -399.5608f, 100.1273f, 0.0f },
                    { -254.6806f, -405.5052f, 99.24480f, 0.0f },
                    { -250.9583f, -420.4705f, 102.8750f, 0.0f },
                    { -267.0590f, -406.7031f, 99.94469f, 0.0f },
                    { -293.3559f, -423.1250f, 102.3403f, 0.0f },
                };

                static Position const CastSP5[12]=
                {
                    { -190.6406f, -306.3490f, 58.71085f, 0.0f },
                    { -177.7101f, -321.4462f, 59.20954f, 0.0f },
                    { -200.6979f, -330.1493f, 66.64584f, 0.0f },
                    { -186.9792f, -342.8767f, 64.67361f, 0.0f },
                    { -191.4097f, -327.0000f, 62.36363f, 0.0f },
                    { -184.2118f, -333.3507f, 61.69337f, 0.0f },
                    { -195.8715f, -337.8351f, 65.03993f, 0.0f },
                    { -186.6024f, -316.4045f, 59.69893f, 0.0f },
                    { -173.9705f, -308.2934f, 58.18403f, 0.0f },
                    { -176.9280f, -297.9230f, 57.36160f, 0.0f },
                    { -165.1830f, -307.9110f, 57.22440f, 0.0f },
                    { -181.1680f, -309.5700f, 58.79380f, 0.0f },
                };

                Position const * selectPos = CastSP0;

                switch (eventId)
                {
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 0:
                        selectPos = CastSP0;
                        break;
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 1:
                        selectPos = CastSP1;
                        break;
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 2:
                        selectPos = CastSP2;
                        break;
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 3:
                        selectPos = CastSP3;
                        break;
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 4:
                        selectPos = CastSP4;
                        break;
                    case EVENT_FIRESTORM_MOLTEN_BOULDER + 5:
                        selectPos = CastSP5;
                        break;
                }

                int indexes[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 };
                std::random_shuffle(indexes, indexes + 12);

                for (int i = 0; i < irand(1, 3); ++i)
                    me->CastSpell(selectPos[indexes[i]], 99602, false);
            }

            void UpdateAI(uint32 diff)
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 0:
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 1:
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 2:
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 3:
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 4:
                        case EVENT_FIRESTORM_MOLTEN_BOULDER + 5:
                            SelectFirestormId(eventId);
                            events.ScheduleEvent(eventId, urand(1000, 3000));
                            break;
                    }
                }
            }
        };
};

class at_firelands_trash_firestorm : public AreaTriggerScript
{
    public:
        at_firelands_trash_firestorm() : AreaTriggerScript("at_firelands_trash_firestorm") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/)
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* kar = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_KAR_THE_EVERBURNING)))
                    if (kar->IsAIEnabled())
                        kar->AI()->DoAction(ACTION_FIRESTORM);

            return false;
        }
};

enum
{
    EVENT_UNBOUND_PYRELORD_IGNITE       = 1,
};

class npc_firelands_trash_unbound_pyrelord : public CreatureScript
{
    public:
        npc_firelands_trash_unbound_pyrelord() : CreatureScript("npc_firelands_trash_unbound_pyrelord") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_unbound_pyrelordAI (creature);
        }

        struct npc_firelands_trash_unbound_pyrelordAI : public ScriptedAI
        {
            npc_firelands_trash_unbound_pyrelordAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 eventHealthPct;

            void Reset()
            {
                eventHealthPct = 80;
                events.Reset();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() < eventHealthPct)
                {
                    eventHealthPct -= 20;
                    std::list<Creature*> assistList;
                    me->GetCreatureListWithEntryInGrid(assistList, 53732, 100.0f);

                    for (std::list<Creature*>::const_iterator itr = assistList.begin(); itr != assistList.end(); ++itr)
                        if ((*itr) && (*itr)->IsAlive() && (*itr)->IsInCombat() && (*itr)->HasAura(99913))
                        {
                            (*itr)->RemoveAura(99913);
                            me->CastSpell((*itr), 99916, false);
                            (*itr)->CastSpell((*itr), 99918, false);
                            return;
                        }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_UNBOUND_PYRELORD_IGNITE, urand(3000, 7000));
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

                if (events.ExecuteEvent() == EVENT_UNBOUND_PYRELORD_IGNITE)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 90.0f, true, -101166))
                        me->CastSpell(target, 101166, false);

                    events.ScheduleEvent(EVENT_UNBOUND_PYRELORD_IGNITE, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_OVERSEER_FLAMIN_CLEAVE                = 1,
    EVENT_OVERSEER_DISCIPLINARY_ACTION          = 2,
};

class npc_firelands_trash_flamewaker_overseer : public CreatureScript
{
    public:
        npc_firelands_trash_flamewaker_overseer() : CreatureScript("npc_firelands_trash_flamewaker_overseer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_overseerAI (creature);
        }

        struct npc_firelands_trash_flamewaker_overseerAI : public ScriptedAI
        {
            npc_firelands_trash_flamewaker_overseerAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_OVERSEER_FLAMIN_CLEAVE, urand(3000, 7000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_OVERSEER_FLAMIN_CLEAVE:
                            me->CastSpell(me->GetVictim(), 100431, false);
                            events.ScheduleEvent(EVENT_OVERSEER_DISCIPLINARY_ACTION, urand(2000, 5000));
                            break;
                        case EVENT_OVERSEER_DISCIPLINARY_ACTION:
                            me->CastSpell(me, 100457, false);
                            events.ScheduleEvent(EVENT_OVERSEER_FLAMIN_CLEAVE, urand(12000, 15000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

enum
{
    EVENT_UNSTABLE_MAGMA_CHECK_ENERGY       = 1,
    EVENT_UNSTABLE_MAGMA_LAVA_SURGE         = 2,

    TYPE_UNSTABLE_MAGMA_EVENT               = 1,

    ACTION_BURNING_MOTIVATION               = 1,
};

class npc_firelands_trash_unstable_magma_elemental_stalker : public CreatureScript
{
    public:
        npc_firelands_trash_unstable_magma_elemental_stalker() : CreatureScript("npc_firelands_trash_unstable_magma_elemental_stalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_unstable_magma_elemental_stalkerAI (creature);
        }

        struct npc_firelands_trash_unstable_magma_elemental_stalkerAI : public ScriptedAI
        {
            npc_firelands_trash_unstable_magma_elemental_stalkerAI(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            SummonList summons;
            uint8 minionsCount;
            uint8 eventState;

            void InitializeAI()
            {
                eventState = NOT_STARTED;
            }

            uint32 GetData(uint32 type) const
            {
                if (type == TYPE_UNSTABLE_MAGMA_EVENT)
                    return eventState;

                return 0;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_UNSTABLE_MAGMA_EVENT)
                {
                    switch (data)
                    {
                        case FAIL:
                            {
                                if (eventState != FAIL)
                                {
                                    eventState = FAIL;

                                    for (SummonList::const_iterator itr = summons.begin(); itr != summons.end(); ++itr)
                                    {
                                        if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                        {
                                            float x, y, z, o;
                                            minion->GetHomePosition(x, y, z, o);

                                            if (!minion->IsAlive())
                                            {
                                                minion->Respawn();

                                                if (minion->IsAIEnabled())
                                                    minion->AI()->Reset();

                                                minion->SetHomePosition(x, y, z, o);
                                            }

                                            minion->NearTeleportTo(x, y, z, o);

                                            if (minion->IsAIEnabled())
                                                minion->AI()->EnterEvadeMode();
                                        }
                                    }

                                    minionsCount = summons.size();
                                    eventState = NOT_STARTED;
                                }
                            }
                            break;
                        case IN_PROGRESS:
                            {
                                if (eventState != IN_PROGRESS)
                                {
                                    eventState = IN_PROGRESS;

                                    for (SummonList::const_iterator itr = summons.begin(); itr != summons.end(); ++itr)
                                    {
                                        if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                                        {
                                            if (!minion->IsAlive())
                                            {
                                                minion->Respawn();

                                                if (minion->IsAIEnabled())
                                                    minion->AI()->Reset();
                                            }

                                            if (!minion->IsInCombat())
                                                minion->SetInCombatWithZone();
                                        }
                                    }
                                }
                            }
                            break;
                    }
                }
            }

            void SummonedCreatureDies(Creature* /*summoned*/, Unit* /*killer*/)
            {
                --minionsCount;

                if (!minionsCount)
                {
                    for (SummonList::iterator itr = summons.begin(); itr != summons.end(); )
                    {
                        if (Creature* minion = ObjectAccessor::GetCreature(*me, *itr))
                            minion->DespawnOrUnsummon(30000);

                        itr = summons.erase(itr);
                    }

                    eventState = DONE;
                }
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                summons.Summon(summoned);
            }
        };
};

struct npc_firelands_trash_unstable_magma_eventAI : public ScriptedAI
{
    npc_firelands_trash_unstable_magma_eventAI(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void _InitializeAI()
    {
        ASSERT(me->IsSummon());
        Reset();
    }

    void _Reset()
    {
        events.Reset();
    }

    void _EnterEvadeMode()
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
        {
            if (summoner->IsAIEnabled())
            {
                if (summoner->GetAI()->GetData(TYPE_UNSTABLE_MAGMA_EVENT) != FAIL)
                {
                    summoner->GetAI()->SetData(TYPE_UNSTABLE_MAGMA_EVENT, FAIL);
                    return;
                }
            }
        }

        ScriptedAI::EnterEvadeMode();
    }

    void _EnterCombat()
    {
        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
            if (summoner->IsAIEnabled())
                summoner->GetAI()->SetData(TYPE_UNSTABLE_MAGMA_EVENT, IN_PROGRESS);
    }

    void _JustDied()
    {
        events.Reset();
    }
};

class npc_firelands_trash_unstable_magma : public CreatureScript
{
    public:
        npc_firelands_trash_unstable_magma() : CreatureScript("npc_firelands_trash_unstable_magma") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_unstable_magmaAI (creature);
        }

        struct npc_firelands_trash_unstable_magmaAI : public npc_firelands_trash_unstable_magma_eventAI
        {
            npc_firelands_trash_unstable_magmaAI(Creature* creature) : npc_firelands_trash_unstable_magma_eventAI(creature) { }

            void InitializeAI()
            {
                _InitializeAI();
                me->setPowerType(POWER_ENERGY);
                me->ApplySpellImmune(0, IMMUNITY_ID, 97151, true);
                JustReachedHome();
            }

            void Reset()
            {
                _Reset();
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
            }

            void JustReachedHome()
            {
                me->SetPower(POWER_ENERGY, 0);
                me->CastSpell(me, 72242, false);
                me->CastSpell(me, 100566, false);
                me->CastSpell(me, 100410, false);
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->CastSpell(me, 100505, false);
                events.ScheduleEvent(EVENT_UNSTABLE_MAGMA_CHECK_ENERGY, 1000);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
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
                        case EVENT_UNSTABLE_MAGMA_CHECK_ENERGY:
                            {
                                if (me->GetPower(POWER_ENERGY) == 100)
                                {
                                    Talk(1);
                                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                                    me->SetReactState(REACT_AGGRESSIVE);
                                    me->RemoveAura(100410);
                                    me->CastSpell((Unit*)NULL, 100515, false);
                                    events.ScheduleEvent(EVENT_UNSTABLE_MAGMA_LAVA_SURGE, 1000);
                                    return;
                                }

                                events.ScheduleEvent(EVENT_UNSTABLE_MAGMA_CHECK_ENERGY, 1000);
                            }
                            break;
                        case EVENT_UNSTABLE_MAGMA_LAVA_SURGE:
                            me->CastSpell((Unit*)NULL, 100549, false);
                            events.ScheduleEvent(EVENT_UNSTABLE_MAGMA_LAVA_SURGE, urand(3000, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_flamewaker_subjugator : public CreatureScript
{
    public:
        npc_firelands_trash_flamewaker_subjugator() : CreatureScript("npc_firelands_trash_flamewaker_subjugator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_subjugatorAI (creature);
        }

        struct npc_firelands_trash_flamewaker_subjugatorAI : public npc_firelands_trash_unstable_magma_eventAI
        {
            npc_firelands_trash_flamewaker_subjugatorAI(Creature* creature) : npc_firelands_trash_unstable_magma_eventAI(creature) { }

            uint8 eventHealthPct;

            void InitializeAI()
            {
                _InitializeAI();
            }

            void Reset()
            {
                _Reset();
                eventHealthPct = 80;
                me->CastSpell(me, 100525, false);
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealthPct() < eventHealthPct)
                {
                    eventHealthPct -= 20;
                    me->CastSpell(me, 100527, false);
                    std::list<Creature*> assistList;
                    me->GetCreatureListWithEntryInGrid(assistList, 53187, 50.0f);

                    for (std::list<Creature*>::const_iterator itr = assistList.begin(); itr != assistList.end(); ++itr)
                        if ((*itr) && (*itr)->IsAlive() && (*itr)->IsInCombat() && (*itr)->HasAura(100742))
                        {
                            me->CastSpell((*itr), 100423, false);
                            return;
                        }
                }
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                Talk(1);
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void UpdateAI(uint32 /*diff*/)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_flamewaker_animator : public CreatureScript
{
    class AnimatorEvent : public BasicEvent
    {
        public:
            AnimatorEvent(Unit* caster) : _caster(caster){ }

            bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
            {
                if (!_caster->IsInCombat())
                    if (Creature* magma = _caster->FindNearestCreature(53901, 50.0f))
                        _caster->CastSpell(magma, 99045, true);

                return true;
            }

        private:
            Unit* _caster;
    };

    public:
        npc_firelands_trash_flamewaker_animator() : CreatureScript("npc_firelands_trash_flamewaker_animator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_animatorAI (creature);
        }

        struct npc_firelands_trash_flamewaker_animatorAI : public npc_firelands_trash_unstable_magma_eventAI
        {
            npc_firelands_trash_flamewaker_animatorAI(Creature* creature) : npc_firelands_trash_unstable_magma_eventAI(creature) { }

            void InitializeAI()
            {
                _InitializeAI();
            }

            void Reset()
            {
                _Reset();
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new AnimatorEvent(me), me->m_Events.CalculateTime(500));
                me->CastSpell(me, 100742, true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BURNING_MOTIVATION)
                {
                    me->RemoveAura(100742);
                    me->CastStop();

                    if (Creature* magma = me->FindNearestCreature(53901, 50.0f))
                        me->CastSpell(magma, 100407, true);
                }
            }

            void EnterEvadeMode()
            {
                _EnterEvadeMode();
            }

            void JustDied(Unit* /*killer*/)
            {
                _JustDied();
            }

            void EnterCombat(Unit* /*who*/)
            {
                _EnterCombat();
                me->CastStop();

                if (Creature* magma = me->FindNearestCreature(53901, 50.0f))
                    me->CastSpell(magma, 100406, true);
            }
        };
};

class spell_firelands_trash_burning_motivation : public SpellScriptLoader
{
    public:
        spell_firelands_trash_burning_motivation() : SpellScriptLoader("spell_firelands_trash_burning_motivation") { }

    private:
        class spell_firelands_trash_burning_motivationAuraScript : public AuraScript
        {
            PrepareAuraScript(spell_firelands_trash_burning_motivationAuraScript)

            void EffectApply(AuraEffect const * /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_BURNING_MOTIVATION);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_firelands_trash_burning_motivationAuraScript::EffectApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new spell_firelands_trash_burning_motivationAuraScript();
        }
};

enum
{
    EVENT_FLAME_ARCHON_FIERY_TORMENT            = 1,
    EVENT_FLAME_ARCHON_FLAME_TORRENT            = 2,
};

class npc_firelands_trash_flame_archon : public CreatureScript
{
    public:
        npc_firelands_trash_flame_archon() : CreatureScript("npc_firelands_trash_flame_archon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flame_archonAI (creature);
        }

        struct npc_firelands_trash_flame_archonAI : public ScriptedAI
        {
            npc_firelands_trash_flame_archonAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(urand(EVENT_FLAME_ARCHON_FIERY_TORMENT, EVENT_FLAME_ARCHON_FLAME_TORRENT), urand(3000, 7000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLAME_ARCHON_FLAME_TORRENT:
                            me->CastSpell(me, 100795, false);
                            events.ScheduleEvent(EVENT_FLAME_ARCHON_FIERY_TORMENT, urand(7500, 15000));
                            break;
                        case EVENT_FLAME_ARCHON_FIERY_TORMENT:
                            me->CastSpell(me, 100797, false);
                            events.ScheduleEvent(EVENT_FLAME_ARCHON_FLAME_TORRENT, urand(21000, 31000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_firelands_trash_fiery_torment_selector : public SpellScriptLoader
{
    public:
        spell_firelands_trash_fiery_torment_selector() : SpellScriptLoader("spell_firelands_trash_fiery_torment_selector") { }

    private:
        class spell_firelands_trash_fiery_torment_selector_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_fiery_torment_selector_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, 100802, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_fiery_torment_selector_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_firelands_trash_fiery_torment_selector_SpellScript();
        }
};

enum
{
    EVENT_FLAMEFATHER_MAGMA_CONDUIT     = 1,
    EVENT_FLAMEFATHER_EARTHQUAKE        = 2,
};

class npc_firelands_trash_molten_flamefather : public CreatureScript
{
    public:
        npc_firelands_trash_molten_flamefather() : CreatureScript("npc_firelands_trash_molten_flamefather") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_molten_flamefatherAI (creature);
        }

        struct npc_firelands_trash_molten_flamefatherAI : public ScriptedAI
        {
            npc_firelands_trash_molten_flamefatherAI(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            SummonList summons;
            EventMap events;

            void Reset()
            {
                events.Reset();
                summons.DespawnAll();
            }

            void SummonedCreatureDespawn(Creature* summon)
            {
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 54145)
                {
                    summoned->SetReactState(REACT_PASSIVE);
                    summoned->CastSpell(summoned, 98250, false);
                    summoned->CastSpell(summoned, 100746, false, NULL, NULL, me->GetGUID());
                    summoned->CastSpell(summoned, 97699, false);
                    summons.Summon(summoned);
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAMEFATHER_MAGMA_CONDUIT, urand(3000, 7000));
                events.ScheduleEvent(EVENT_FLAMEFATHER_EARTHQUAKE, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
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
                        case EVENT_FLAMEFATHER_MAGMA_CONDUIT:
                            me->CastSpell((Unit*)NULL, 100728, false);
                            events.ScheduleEvent(EVENT_FLAMEFATHER_MAGMA_CONDUIT, urand(7000, 14000));
                            break;
                        case EVENT_FLAMEFATHER_EARTHQUAKE:
                            me->CastSpell((Unit*)NULL, 100724, false);
                            events.ScheduleEvent(EVENT_FLAMEFATHER_EARTHQUAKE, urand(7000, 14000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_magmakin : public CreatureScript
{
    public:
        npc_firelands_trash_magmakin() : CreatureScript("npc_firelands_trash_magmakin") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_magmakinAI (creature);
        }

        struct npc_firelands_trash_magmakinAI : public ScriptedAI
        {
            npc_firelands_trash_magmakinAI(Creature* creature)
                : ScriptedAI(creature)
                , eruption(false)
            { }

            bool eruption;

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage && !eruption)
                {
                    eruption = true;
                    me->CastSpell((Unit*)NULL, 100755, false);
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

enum
{
    EVENT_FLAMEWAKER_CENTURION_MORTAL_STRIKE    = 1,

    EVENT_FLAMEWAKER_FORWARD_GUARD_DEVASTATE    = 1,
    EVENT_FLAMEWAKER_FORWARD_GUARD_SHOCKWAVE    = 2,

    ACTION_FIGHT_EVENT                          = 1,
};

class npc_firelands_trash_flamewaker_centurion : public CreatureScript
{
    class FightEvent : public BasicEvent
    {
        public:
            explicit FightEvent(Creature* attacker) : _attacker(attacker) { }

            bool Execute(uint64 /*time*/, uint32 /*diff*/)
            {
                if (_attacker->IsAIEnabled())
                    _attacker->GetAI()->DoAction(ACTION_FIGHT_EVENT);

                return true;
            }

        private:
            Creature* _attacker;
    };

    public:
        npc_firelands_trash_flamewaker_centurion() : CreatureScript("npc_firelands_trash_flamewaker_centurion") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_centurionAI (creature);
        }

        struct npc_firelands_trash_flamewaker_centurionAI : public ScriptedAI
        {
            npc_firelands_trash_flamewaker_centurionAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 trashId;
            bool fightEvent;

            void Reset()
            {
                events.Reset();
                fightEvent = false;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                {
                    trashId = data;
                    JustReachedHome();
                }
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FIGHT_EVENT && !me->IsInCombat() && !me->IsInEvadeMode())
                {
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);

                    if (Creature* target = me->FindNearestCreature(53119, 30.0f))
                    {
                        fightEvent = true;

                        if (target->IsAIEnabled())
                            target->GetAI()->DoAction(ACTION_FIGHT_EVENT);

                        me->Attack(target, true);
                        target->Attack(me, true);
                    }
                }
            }

            void JustReachedHome()
            {
                if (trashId)
                    me->m_Events.AddEvent(new FightEvent(me), me->m_Events.CalculateTime(2500));
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_PLAYER && me->GetDistance2d(who) < 30.0f && me->IsValidAttackTarget(who) && fightEvent)
                {
                    AttackStop();
                    me->getThreatManager().clearReferences();
                    me->RemoveAllAttackers();
                    AttackStart(who);
                    fightEvent = false;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT)
                    damage = 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAMEWAKER_CENTURION_MORTAL_STRIKE, urand(2500, 5000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                fightEvent = false;
            }

            void UpdateAI(uint32 diff)
            {
                if (!fightEvent && !UpdateVictim())
                    return;

                if (fightEvent)
                {
                    if (me->IsInCombat())
                    {
                        if (!me->GetVictim() || !me->GetVictim()->IsAlive())
                        {
                            EnterEvadeMode();
                            return;
                        }
                    }
                    else
                    {
                        fightEvent = false;
                        EnterEvadeMode();
                        return;
                    }
                }

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FLAMEWAKER_CENTURION_MORTAL_STRIKE)
                {
                    me->CastSpell(me->GetVictim(), 16856, false);
                    events.ScheduleEvent(EVENT_FLAMEWAKER_CENTURION_MORTAL_STRIKE, urand(3000, 7000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_firelands_trash_flamewaker_forward_guard : public CreatureScript
{
    public:
        npc_firelands_trash_flamewaker_forward_guard() : CreatureScript("npc_firelands_trash_flamewaker_forward_guard") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_flamewaker_forward_guardAI (creature);
        }

        struct npc_firelands_trash_flamewaker_forward_guardAI : public ScriptedAI
        {
            npc_firelands_trash_flamewaker_forward_guardAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 trashId;
            bool fightEvent;

            void Reset()
            {
                events.Reset();
                fightEvent = false;
            }

            void SetData(uint32 type, uint32 data)
            {
                if (type == TYPE_FIRELANDS_TRASH_ID)
                    trashId = data;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_FIGHT_EVENT && !me->IsInCombat() && !me->IsInEvadeMode())
                {
                    fightEvent = true;
                    me->HandleEmoteCommand(EMOTE_ONESHOT_ROAR);
                }
            }

            void MoveInLineOfSight(Unit* who)
            {
                if (who->GetTypeId() == TYPEID_PLAYER && me->GetDistance2d(who) < 30.0f && me->IsValidAttackTarget(who) && fightEvent)
                {
                    AttackStop();
                    me->getThreatManager().clearReferences();
                    me->RemoveAllAttackers();
                    AttackStart(who);
                    fightEvent = false;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (attacker->GetTypeId() == TYPEID_UNIT)
                    damage = 0;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_FLAMEWAKER_FORWARD_GUARD_DEVASTATE, urand(1500, 3000));
                events.ScheduleEvent(EVENT_FLAMEWAKER_FORWARD_GUARD_SHOCKWAVE, urand(3000, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                fightEvent = false;
            }

            void UpdateAI(uint32 diff)
            {
                if (!fightEvent && !UpdateVictim())
                    return;

                if (fightEvent)
                {
                    if (me->IsInCombat())
                    {
                        if (!me->GetVictim() || !me->GetVictim()->IsAlive())
                        {
                            EnterEvadeMode();
                            return;
                        }
                    }
                    else
                    {
                        fightEvent = false;
                        EnterEvadeMode();
                        return;
                    }
                }

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_FLAMEWAKER_FORWARD_GUARD_DEVASTATE:
                            me->CastSpell(me->GetVictim(), 78660, false);
                            events.ScheduleEvent(EVENT_FLAMEWAKER_FORWARD_GUARD_DEVASTATE, urand(3000, 7000));
                            break;
                        case EVENT_FLAMEWAKER_FORWARD_GUARD_SHOCKWAVE:
                            me->CastSpell(me->GetVictim(), 99610, false);
                            events.ScheduleEvent(EVENT_FLAMEWAKER_FORWARD_GUARD_SHOCKWAVE, urand(5000, 10000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_firelands_trash_launch_quest : public SpellScriptLoader
{
    class ClassFilter
    {
        public:
            ClassFilter() { }

            bool operator()(WorldObject* target)
            {
                if (Player* player = target->ToPlayer())
                {
                    uint32 playerClass = player->getClass();
                    return (playerClass != CLASS_PRIEST && playerClass != CLASS_SHAMAN && playerClass != CLASS_MAGE &&
                            playerClass != CLASS_WARLOCK && playerClass != CLASS_DRUID);
                }

                return true;
            }
    };

    public:
        spell_firelands_trash_launch_quest() : SpellScriptLoader("spell_firelands_trash_launch_quest") { }

    private:
        class spell_firelands_trash_launch_quest_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_launch_quest_SpellScript);

            WorldObjectList sharedList;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                targets.remove_if(ClassFilter());
                sharedList = targets;
            }

            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.swap(sharedList);
            }

            void ScriptEffect(SpellEffIndex effIndex)
            {
                Player const * const target = GetHitPlayer();
                if (target && static_cast<uint32>(target->GetTeamId()) == static_cast<uint32>(effIndex))
                    PreventHitDefaultEffect(effIndex);
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_firelands_trash_launch_quest_SpellScript::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_firelands_trash_launch_quest_SpellScript::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_launch_quest_SpellScript::ScriptEffect, EFFECT_0, SPELL_EFFECT_QUEST_START);
                OnEffectHitTarget += SpellEffectFn(spell_firelands_trash_launch_quest_SpellScript::ScriptEffect, EFFECT_1, SPELL_EFFECT_QUEST_START);

            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_firelands_trash_launch_quest_SpellScript();
        }
};

enum
{
    EVENT_LAVA_WIELDER_RAISE_LAVA           = 1,
};

class npc_firelands_trash_lava_wielder : public CreatureScript
{
    public:
        npc_firelands_trash_lava_wielder() : CreatureScript("npc_firelands_trash_lava_wielder") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_lava_wielderAI (creature);
        }

        struct npc_firelands_trash_lava_wielderAI : public ScriptedAI
        {
            npc_firelands_trash_lava_wielderAI(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);

                if (me->IsAlive())
                    Reset();
            }

            void Reset()
            {
                events.Reset();
                instance->SetData(TYPE_SULFURON_KEEP_WAY, NOT_STARTED);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_LAVA_WIELDER_RAISE_LAVA, 1000);
                instance->SetData(TYPE_SULFURON_KEEP_WAY, IN_PROGRESS);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SetData(TYPE_SULFURON_KEEP_WAY, DONE);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LAVA_WIELDER_RAISE_LAVA)
                {
                    me->CastSpell((Unit*)NULL, 99503, false);
                    events.ScheduleEvent(EVENT_LAVA_WIELDER_RAISE_LAVA, 12500);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_firelands_trash_lava_seletor : public SpellScriptLoader
{
    class LavaFilter
    {
        public:
            LavaFilter(G3D::Ray ray) : _ray(ray) { }

            bool operator()(WorldObject* target)
            {
                float x, y;
                target->GetPosition(x, y);
                G3D::Vector3 point(x, y, 0.0f);
                return _ray.distance(point) > 7.5f;
            }

        private:
            G3D::Ray _ray;
    };

    public:
        spell_firelands_trash_lava_seletor() : SpellScriptLoader("spell_firelands_trash_lava_seletor") { }

    private:
        class spell_firelands_trash_lava_seletor_SpellScript: public SpellScript
        {
            PrepareSpellScript(spell_firelands_trash_lava_seletor_SpellScript);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    float x0, y0, x1, y1, angle;
                    caster->GetPosition(x0, y0);
                    angle = caster->GetOrientation();
                    x1 = x0 + std::cos(angle);
                    y1 = y0 + std::sin(angle);
                    G3D::Vector3 vertice1(x0, y0, 0.0f);
                    G3D::Vector3 vertice2(x1, y1, 0.0f);
                    G3D::Ray ray(vertice1, (vertice2 - vertice1).direction());
                    targets.remove_if(LavaFilter(ray));
                }
            }

            void Register()
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_firelands_trash_lava_seletor_SpellScript::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_firelands_trash_lava_seletor_SpellScript();
        }
};

enum
{
    EVENT_MOLTEN_WYRMS_MOLTEN_BLAST         = 1,
    EVENT_MOLTEN_WYRMS_MOLTEN_ERUPTION      = 2,
    EVENT_MOLTEN_WYRMS_MOLTEN_VOLLEY        = 3,
    EVENT_MOLTEN_WYRMS_SUBMERGE             = 4,
    EVENT_MOLTEN_WYRMS_EMERGE               = 5,
};

class npc_firelands_trash_molten_erupter : public CreatureScript
{
    public:
        npc_firelands_trash_molten_erupter() : CreatureScript("npc_firelands_trash_molten_erupter") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_molten_erupterAI (creature);
        }

        struct npc_firelands_trash_molten_erupterAI : public ScriptedAI
        {
            npc_firelands_trash_molten_erupterAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                me->CastSpell(me, 101032, false);
            }

            void JustSummoned(Creature* summoned)
            {
                if (summoned->GetEntry() == 53621)
                    me->CastSpell(summoned, 99579, false);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_ERUPTION, 2000);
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOLTEN_WYRMS_MOLTEN_BLAST:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                    for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        {
                                            if (me->IsWithinMeleeRange(target))
                                            {
                                                me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                                me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                                                return;
                                            }
                                        }
                                    }

                                    me->CastSpell(me->GetVictim(), 99613, false);
                                }

                                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                            }
                            break;
                        case EVENT_MOLTEN_WYRMS_MOLTEN_ERUPTION:
                            me->CastSpell((Unit*)NULL, 99573, false);
                            events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_ERUPTION, urand(12000, 15000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

float TeleportSP[3][4]=
{
    {910.44f, -73.0209f, 37.6081f, 0.66f},
    {909.91f, -45.5260f, 37.6081f, 5.79f},
    {945.75f, -40.2812f, 37.6081f, 3.36f},
};

class npc_firelands_trash_molten_spewer : public CreatureScript
{
    public:
        npc_firelands_trash_molten_spewer() : CreatureScript("npc_firelands_trash_molten_spewer") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new npc_firelands_trash_molten_spewerAI (creature);
        }

        struct npc_firelands_trash_molten_spewerAI : public ScriptedAI
        {
            npc_firelands_trash_molten_spewerAI(Creature* creature) : ScriptedAI(creature) { }

            EventMap events;
            uint8 currPosId;

            void Reset()
            {
                events.Reset();
                SetCombatMovement(false);
                me->CastSpell(me, 101032, false);
                currPosId = 2;
                TeleportToCurrPos();
            }

            void TeleportToCurrPos()
            {
                me->NearTeleportTo(TeleportSP[currPosId][0], TeleportSP[currPosId][1], TeleportSP[currPosId][2], TeleportSP[currPosId][3]);
                me->PlayOneShotAnimKit(1254);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_VOLLEY, 2000);
                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_SUBMERGE, urand(10000, 20000));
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

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOLTEN_WYRMS_MOLTEN_BLAST:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    ThreatContainer::StorageType const& threatlist = me->getThreatManager().getThreatList();

                                    for (ThreatContainer::StorageType::const_iterator i = threatlist.begin(); i != threatlist.end(); ++i)
                                    {
                                        if (Unit* target = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                                        {
                                            if (me->IsWithinMeleeRange(target))
                                            {
                                                me->getThreatManager().addThreat(target, me->getThreatManager().getThreat(me->GetVictim()));
                                                me->getThreatManager().modifyThreatPercent(me->GetVictim(), -100);
                                                AttackStart(target);
                                                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                                                return;
                                            }
                                        }
                                    }

                                    me->CastSpell(me->GetVictim(), 99613, false);
                                }

                                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_BLAST, 2000);
                            }
                            break;
                        case EVENT_MOLTEN_WYRMS_MOLTEN_VOLLEY:
                            me->CastSpell((Unit*)NULL, 99611, false);
                            events.ScheduleEvent(EVENT_MOLTEN_WYRMS_MOLTEN_VOLLEY, urand(3500, 7000));
                            break;
                        case EVENT_MOLTEN_WYRMS_SUBMERGE:
                            me->CastSpell(me, 99593, false);
                            events.ScheduleEvent(EVENT_MOLTEN_WYRMS_EMERGE, 2000);
                            break;
                        case EVENT_MOLTEN_WYRMS_EMERGE:
                            {
                                uint8 _currPosId = 0;

                                switch (currPosId)
                                {
                                    case 0:
                                        _currPosId = irand(1, 2);
                                        break;
                                    case 1:
                                        _currPosId = RAND(0, 2);
                                        break;
                                    case 2:
                                        _currPosId = irand(0, 1);
                                        break;
                                }

                                currPosId = _currPosId;
                                TeleportToCurrPos();
                                events.ScheduleEvent(EVENT_MOLTEN_WYRMS_SUBMERGE, urand(10000, 20000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_firelands_circle_of_thorns_portal : public GameObjectScript
{
    public:
        go_firelands_circle_of_thorns_portal() : GameObjectScript("go_firelands_circle_of_thorns_portal") { }

        bool OnGossipHello(Player* player, GameObject* go)
        {
            if (InstanceScript* instance = go->GetInstanceScript())
            {
                for (int i = DATA_BETHTILAC; i <= DATA_BALEROC; ++i)
                    if (instance->GetBossState(i) != DONE)
                        return false;

                player->NearTeleportTo(362.44f, -98.254f, 78.239f, 1.452f);
            }

            return false;
        }
};

void AddSC_firelands()
{
    new npc_alysrazor_trash_harbinger_of_flame();
    new npc_alysrazor_trash_blazing_monstrosity();
    new npc_alysrazor_trash_blazing_monstrosity_vehicle();
    new npc_alysrazor_trash_molten_barrage();
    new npc_alysrazor_trash_egg_pile();
    new npc_alysrazor_trash_molten_egg();
    new npc_firelands_trash_cinderweb_drone();
    new npc_firelands_trash_cinderweb_spinner();
    new npc_firelands_trash_molten_lord();
    new npc_firelands_trash_inferno_hawk();
    new npc_firelands_trash_flamewaker_cauterizer();
    new npc_firelands_trash_flamewaker_cauterizer_little();
    new npc_firelands_trash_kar_the_everburning();
    new npc_firelands_trash_lava_spawn();
    new npc_firelands_trash_firestorm_caster();
    new npc_firelands_trash_unbound_pyrelord();
    new npc_firelands_trash_flamewaker_overseer();
    new npc_firelands_trash_unstable_magma_elemental_stalker();
    new npc_firelands_trash_unstable_magma();
    new npc_firelands_trash_flamewaker_subjugator();
    new npc_firelands_trash_flamewaker_animator();
    new npc_firelands_trash_flame_archon();
    new npc_firelands_trash_molten_flamefather();
    new npc_firelands_trash_magmakin();
    new npc_firelands_trash_flamewaker_centurion();
    new npc_firelands_trash_flamewaker_forward_guard();
    new npc_firelands_trash_lava_wielder();
    new npc_firelands_trash_molten_erupter();
    new npc_firelands_trash_molten_spewer();

    new go_firelands_circle_of_thorns_portal();

    new at_firelands_trash_firestorm();

    new spell_alysrazor_trash_aggro_closest();
    new spell_alysrazor_trash_turn_monstrosity();
    new spell_alysrazor_trash_generic_dummy_cast();
    new spell_firelands_trash_summon_lava_jets();
    new spell_firelands_trash_jump_to_trigger();
    new spell_firelands_trash_jump_to();
    new spell_firelands_trash_slightly_warm_pincers_proc();
    new spell_firelands_trash_dinner_time();
    new spell_firelands_trash_burning_motivation();
    new spell_firelands_trash_fiery_torment_selector();
    new spell_firelands_trash_launch_quest();
    new spell_firelands_trash_lava_seletor();
}
