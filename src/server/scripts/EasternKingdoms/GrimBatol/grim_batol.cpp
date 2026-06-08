#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellScript.h"
#include "MoveSplineInit.h"
#include "MoveSpline.h"
#include "Vehicle.h"
#include "CombatAI.h"
#include "SpellAuraEffects.h"
#include "grim_batol.h"

class npc_battered_red_drake : public CreatureScript
{
public:
    npc_battered_red_drake() : CreatureScript("npc_battered_red_drake") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_battered_red_drakeAI (creature);
    }

    struct npc_battered_red_drakeAI : public VehicleAI
    {
        npc_battered_red_drakeAI(Creature* creature) : VehicleAI(creature), instance(me->GetInstanceScript())
        {
            ASSERT(me->GetVehicleKit());
            ASSERT(instance);
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->SetControlled(true, UNIT_STATE_STUNNED);
        }

        InstanceScript* instance;
        EventMap events;
        uint8 pathId;

        void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply)
        {
            if (apply)
            {
                events.ScheduleEvent(1, 1000);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void UpdateAI(uint32 diff)
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case 1:
                        {
                            int i = 3;
                            uint8 textId = 0;

                            while (i > 0)
                            {
                                --i;

                                if (instance->GetData(i) == DONE)
                                {
                                    switch (i)
                                    {
                                        case 0:
                                            textId = 0;
                                            pathId = urand(0, 2);
                                            break;
                                        case 1:
                                            i = 0;
                                            textId = 1;
                                            pathId = urand(3, 5);
                                            break;
                                        case 2:
                                            i = 0;
                                            textId = 2;
                                            pathId = urand(6, 8);
                                            break;
                                    }
                                }
                            }

                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                                Talk(textId, passenger->GetGUID());

                            me->SetCanFly(true);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                            me->PlayOneShotAnimKit(1009);
                            me->GetMotionMaster()->MoveTakeoff(0, me->m_positionX, me->m_positionY, me->m_positionZ + 10.0f, 5.0f);
                            events.ScheduleEvent(2, 3000);
                        }
                        break;
                    case 2:
                        me->SetControlled(false, UNIT_STATE_STUNNED);
                        me->GetMotionMaster()->MoveSplinePath(pathId, true, true, 12.0f);
                        events.ScheduleEvent(3, me->GetSplineDuration());
                        break;
                    case 3:
                        me->GetMotionMaster()->MoveSplinePath(pathId + 9, true, true, 12.0f);
                        me->DespawnOrUnsummon(30000);
                        break;
                }
            }
        }
    };
};

class npc_battered_red_drake_vehicle : public CreatureScript
{
public:
    npc_battered_red_drake_vehicle() : CreatureScript("npc_battered_red_drake_vehicle") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_battered_red_drake_vehicleAI (creature);
    }

    struct npc_battered_red_drake_vehicleAI : public VehicleAI
    {
        npc_battered_red_drake_vehicleAI(Creature* creature) : VehicleAI(creature), instance(me->GetInstanceScript())
        {
            ASSERT(me->GetVehicleKit());
            ASSERT(instance);
            me->SetControlled(true, UNIT_STATE_ROOT);
            me->SetControlled(true, UNIT_STATE_STUNNED);
            me->SetUInt32Value(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_NONE);
            curr_point = 0;
            Start = false;

            if (Creature* net = me->SummonCreature(42570, me->m_positionX, me->m_positionY, me->m_positionZ, me->m_orientation, TEMPSUMMON_CORPSE_DESPAWN, 0))
                NetGUID = net->GetGUID();
        }

        InstanceScript* instance;
        EventMap events;
        ObjectGuid NetGUID;
        uint8 curr_point;
        bool Start;

        void PassengerBoarded(Unit* /*passenger*/, int8 /*seatId*/, bool apply)
        {
            if (apply)
            {
                Start = true;
                events.ScheduleEvent(1, 1000);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void SummonedCreatureDies(Creature* /*summoned*/, Unit* /*who*/)
        {
            if (InstanceScript* instance = me->GetInstanceScript())
            {
                Talk(0);
                instance->SetData(DATA_DRAKE_FREE, 1);
            }
        }

        void DoAction(int32 action)
        {
            switch (action)
            {
                case 1:
                    {
                        if (!Start)
                        {
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->setActive(true);
                            Start = true;
                            events.ScheduleEvent(5, urand(500, 2000));
                        }
                    }
                    break;
                case 2:
                    {
                        if (Creature* net = ObjectAccessor::GetCreature(*me, NetGUID))
                            net->DespawnOrUnsummon();

                        me->DespawnOrUnsummon();
                    }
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
                    case 1:
                        {
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(0))
                                Talk(1, passenger->GetGUID());

                            me->SetCanFly(true);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                            me->PlayOneShotAnimKit(1009);
                            me->GetMotionMaster()->MoveTakeoff(0, me->m_positionX, me->m_positionY, me->m_positionZ + 10.0f, 5.0f);
                            events.ScheduleEvent(2, 3000);
                        }
                        break;
                    case 2:
                        me->SetControlled(false, UNIT_STATE_STUNNED);
                        me->GetMotionMaster()->MoveSplinePath(urand(0, 2), true, false, 12.0f);
                        events.ScheduleEvent(3, 250);
                        break;
                    case 3:
                        {
                            if (me->movespline->Finalized())
                            {
                                instance->SetData(DATA_DRAKE_EVENT, DONE);
                                me->GetVehicleKit()->RemoveAllPassengers();
                                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                events.ScheduleEvent(4, 2000);
                                return;
                            }

                            if (curr_point < me->movespline->currentPathIdx())
                            {
                                curr_point = me->movespline->currentPathIdx();

                                switch (curr_point)
                                {
                                    case 4:
                                        instance->SetData(DATA_DRAKE_EVENT, FRONT);
                                        break;
                                    case 20:
                                        instance->SetData(DATA_DRAKE_EVENT, REAR);
                                        break;
                                }
                            }

                            events.ScheduleEvent(3, 250);
                        }
                        break;
                    case 4:
                        me->GetMotionMaster()->MoveSplinePath(3, true, false, 12.0f);
                        me->DespawnOrUnsummon(30000);
                        break;
                    case 5:
                        me->SetCanFly(true);
                        me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0x3000000);
                        me->GetMotionMaster()->MoveTakeoff(0, me->m_positionX, me->m_positionY, me->m_positionZ + 10.0f, 5.0f);
                        events.ScheduleEvent(4, urand(3000, 5000));
                        break;
                }
            }
        }
    };
};

class spell_engulfing_flames : public SpellScriptLoader
{
    public:
        spell_engulfing_flames() : SpellScriptLoader("spell_engulfing_flames") { }

        class spell_engulfing_flames_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_engulfing_flames_SpellScript)

            SpellCastResult Function()
            {
                Unit* caster = GetCaster();

                if (Vehicle* vehicle = caster->GetVehicleKit())
                    if (Unit* owner = vehicle->GetPassenger(0))
                        if (Player* player = owner->ToPlayer())
                        {
                            WorldPacket data(SMSG_SPELL_COOLDOWN, 8+1+4+4);
                            data << caster->GetGUID();
                            data << uint8(0x0);
                            data << uint32(74039);
                            data << uint32(uint32(1500));
                            player->SendDirectMessage(&data);
                        }

                return SPELL_CAST_OK;
            }

            void Register()
            {
                OnCheckCast += SpellCheckCastFn(spell_engulfing_flames_SpellScript::Function);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_engulfing_flames_SpellScript();
        }
};

grim_batol_trashAI::grim_batol_trashAI(Creature* creature) : ScriptedAI(creature)
{
    uiCurrentHP = creature->GetMaxHealth();
    creature->SetHealth(uiCurrentHP);
    events.Reset();
}

void grim_batol_trashAI::JustDied(Unit* killer)
{
    if (killer->GetEntry() == 39294)
        killer->CastSpell(killer, 94360, false);

    events.Reset();
};

void grim_batol_trashAI::EnterEvadeMode()
{
    events.Reset();
    me->SetHealth(uiCurrentHP);
    ScriptedAI::EnterEvadeMode();
};

void grim_batol_trashAI::SpellHit(Unit* /*caster*/, const SpellInfo* spell)
{
    if (spell->Id == 74040 || spell->Id == 90904)
        uiCurrentHP = me->GetHealth();
};

enum
{
    EVENT_CRIMSON_CHARGE      = 1,
};

class npc_crimsonborne_guardian : public CreatureScript
{
public:
    npc_crimsonborne_guardian() : CreatureScript("npc_crimsonborne_guardian") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_crimsonborne_guardianAI (creature);
    }

    struct npc_crimsonborne_guardianAI : public grim_batol_trashAI
    {
        npc_crimsonborne_guardianAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_CRIMSON_CHARGE, 3000);
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CRIMSON_CHARGE)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 30.0f, true))
                {
                    AttackStop();
                    me->getThreatManager().resetAllAggro();
                    me->CastSpell(target, 76404, false);
                    AttackStart(target);
                }

                events.ScheduleEvent(EVENT_CRIMSON_CHARGE, urand(10000, 20000));
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_BLAZING_TWILIGHT_SHIELD    = 1,
    EVENT_BURNING_CORRUPTION         = 2,
    EVENT_CORRUPTED_FLAME            = 3,
};

class npc_crimsonborne_seer : public CreatureScript
{
public:
    npc_crimsonborne_seer() : CreatureScript("npc_crimsonborne_seer") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_crimsonborne_seerAI (creature);
    }

    struct npc_crimsonborne_seerAI : public grim_batol_trashAI
    {
        npc_crimsonborne_seerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_BLAZING_TWILIGHT_SHIELD, urand(10000, 30000));
            events.ScheduleEvent(EVENT_BURNING_CORRUPTION, urand(3000, 7000));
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
                    case EVENT_BLAZING_TWILIGHT_SHIELD:
                        me->CastSpell(me, 76314, false);
                        events.ScheduleEvent(EVENT_BLAZING_TWILIGHT_SHIELD, urand(10000, 30000));
                        break;
                    case EVENT_BURNING_CORRUPTION:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                me->CastSpell(target, 76332, false);

                            events.ScheduleEvent(EVENT_CORRUPTED_FLAME, 500);
                        }
                        break;
                    case EVENT_CORRUPTED_FLAME:
                        me->CastSpell((Unit*)NULL, 76327, false);
                        events.ScheduleEvent(EVENT_BURNING_CORRUPTION, urand(2000, 3000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_ALPHA_STRIKE       = 1,
    EVENT_ABSORB_WATER       = 2,
};

class npc_ascended_windwalker : public CreatureScript
{
public:
    npc_ascended_windwalker() : CreatureScript("npc_ascended_windwalker") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_ascended_windwalkerAI (creature);
    }

    struct npc_ascended_windwalkerAI : public grim_batol_trashAI
    {
        npc_ascended_windwalkerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_ALPHA_STRIKE, urand(5000, 10000));
            events.ScheduleEvent(EVENT_ABSORB_WATER, urand(3000, 7000));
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
                    case EVENT_ALPHA_STRIKE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_FARTHEST, 0, 60.0f, true))
                            {
                                AttackStop();
                                me->getThreatManager().resetAllAggro();
                                me->CastSpell(target, 76523, false);
                                AttackStart(target);
                            }

                            events.ScheduleEvent(EVENT_ALPHA_STRIKE, urand(10000, 20000));
                        }
                        break;
                    case EVENT_ABSORB_WATER:
                        {
                            if (Creature* water = me->FindNearestCreature(39961, 15.0f))
                                me->CastSpell(water, 76029, false);

                            events.ScheduleEvent(EVENT_ABSORB_WATER, urand(7000, 14000));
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
    EVENT_CONFOUNDING_FLAMES             = 1,
    EVENT_ERUPTING_FIRE                  = 2,
    EVENT_ABSORB_EARTH                   = 3,
};

class npc_ascended_flameseeker : public CreatureScript
{
public:
    npc_ascended_flameseeker() : CreatureScript("npc_ascended_flameseeker") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_ascended_flameseekerAI (creature);
    }

    struct npc_ascended_flameseekerAI : public grim_batol_trashAI
    {
        npc_ascended_flameseekerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void Reset()
        {
            events.ScheduleEvent(EVENT_ABSORB_EARTH, urand(2000, 3000));
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_CONFOUNDING_FLAMES, urand(3000, 7000));
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
            {
                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (events.ExecuteEvent() == EVENT_ABSORB_EARTH)
                {
                    if (Creature* water = me->FindNearestCreature(39900, 15.0f))
                        me->CastSpell(water, 76004, false);

                    events.ScheduleEvent(EVENT_ABSORB_EARTH, urand(11000, 22000));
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
                    case EVENT_CONFOUNDING_FLAMES:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true))
                                me->CastSpell(target, 76514, false);

                            events.ScheduleEvent(EVENT_ERUPTING_FIRE, 1500);
                        }
                        break;
                    case EVENT_ERUPTING_FIRE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76517, false);

                            events.ScheduleEvent(EVENT_CONFOUNDING_FLAMES, urand(5000, 15000));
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
    EVENT_DISARMING_BLAZE             = 1,
    EVENT_EMPOWERING_TWILIGHT         = 2,
    EVENT_BLAZE                       = 3,
};

class npc_crimsonborne_warlord : public CreatureScript
{
public:
    npc_crimsonborne_warlord() : CreatureScript("npc_crimsonborne_warlord") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_crimsonborne_warlordAI (creature);
    }

    struct npc_crimsonborne_warlordAI : public grim_batol_trashAI
    {
        npc_crimsonborne_warlordAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_DISARMING_BLAZE, urand(2000, 7000));
            events.ScheduleEvent(EVENT_EMPOWERING_TWILIGHT, urand(2000, 7000));
            events.ScheduleEvent(EVENT_BLAZE, urand(7000, 14000));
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
                    case EVENT_DISARMING_BLAZE:
                        me->CastSpell(me->GetVictim(), 76679, false);
                        events.ScheduleEvent(EVENT_DISARMING_BLAZE, urand(7000, 14000));
                        break;
                    case EVENT_EMPOWERING_TWILIGHT:
                        me->CastSpell(me, 76685, false);
                        events.ScheduleEvent(EVENT_EMPOWERING_TWILIGHT, urand(7000, 14000));
                        break;
                    case EVENT_BLAZE:
                        me->CastSpell(me, 76327, false);
                        events.ScheduleEvent(EVENT_BLAZE, urand(7000, 21000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_ARCANE_INFUSION            = 1,
    EVENT_CURSE_OF_THE_AZUREBORNE    = 2,
};

class npc_azureborne_guardian : public CreatureScript
{
public:
    npc_azureborne_guardian() : CreatureScript("npc_azureborne_guardian") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_azureborne_guardianAI (creature);
    }

    struct npc_azureborne_guardianAI : public grim_batol_trashAI
    {
        npc_azureborne_guardianAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_ARCANE_INFUSION, urand(3000, 5000));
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
                    case EVENT_CURSE_OF_THE_AZUREBORNE:
                        me->CastSpell(me->GetVictim(), 76394, false);
                        events.ScheduleEvent(EVENT_ARCANE_INFUSION, 1000);
                        break;
                    case EVENT_ARCANE_INFUSION:
                        me->CastSpell(me, 76378, false);
                        events.ScheduleEvent(EVENT_CURSE_OF_THE_AZUREBORNE, urand(12000, 17000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_FLAME_CONDUIT           = 1,
    EVENT_MOLTEN_BLAST            = 2,
};

class npc_twilight_firecatcher : public CreatureScript
{
public:
    npc_twilight_firecatcher() : CreatureScript("npc_twilight_firecatcher") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_firecatcherAI (creature);
    }

    struct npc_twilight_firecatcherAI : public grim_batol_trashAI
    {
        npc_twilight_firecatcherAI(Creature* creature) : grim_batol_trashAI(creature)
        {
            me->CastSpell((Unit*)NULL, 74551, true);
        }

        void Reset()
        {
            me->CastSpell((Unit*)NULL, 74551, false);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            summon->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_FLAME_CONDUIT, urand(3000, 7000));
            events.ScheduleEvent(EVENT_MOLTEN_BLAST, urand(3000, 7000));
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
                    case EVENT_FLAME_CONDUIT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 25.0f, true))
                                me->CastSpell(target, 76766, false);

                            events.ScheduleEvent(EVENT_FLAME_CONDUIT, urand(7000, 21000));
                        }
                        break;
                    case EVENT_MOLTEN_BLAST:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76765, false);

                            events.ScheduleEvent(EVENT_MOLTEN_BLAST, urand(7000, 21000));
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
    EVENT_EARTH_SPIKE                = 1,
    EVENT_STONE_SKIN                 = 2,
};

class npc_twilight_earthshaper : public CreatureScript
{
public:
    npc_twilight_earthshaper() : CreatureScript("npc_twilight_earthshaper") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_earthshaperAI (creature);
    }

    struct npc_twilight_earthshaperAI : public grim_batol_trashAI
    {
        npc_twilight_earthshaperAI(Creature* creature) : grim_batol_trashAI(creature)
        {
            me->CastSpell((Unit*)NULL, 74552, true);
        }

        void Reset()
        {
            me->CastSpell((Unit*)NULL, 74552, false);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            summon->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_EARTH_SPIKE, urand(3000, 7000));
            events.ScheduleEvent(EVENT_STONE_SKIN, 2000);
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
                    case EVENT_EARTH_SPIKE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76603, false);

                            events.ScheduleEvent(EVENT_EARTH_SPIKE, urand(7000, 21000));
                        }
                        break;
                    case EVENT_STONE_SKIN:
                        me->CastSpell(me, 76596, false);
                        events.ScheduleEvent(EVENT_STONE_SKIN, 31000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_AZURE_BLAST                    = 1,
    EVENT_CONJURE_TWISTED_VISAGE         = 2,
};

class npc_azureborne_warlord : public CreatureScript
{
public:
    npc_azureborne_warlord() : CreatureScript("npc_azureborne_warlord") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_azureborne_warlordAI (creature);
    }

    struct npc_azureborne_warlordAI : public grim_batol_trashAI
    {
        npc_azureborne_warlordAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void JustSummoned(Creature* summoned)
        {
            summoned->SetInCombatWithZone();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_AZURE_BLAST, urand(3000, 7000));
            events.ScheduleEvent(EVENT_CONJURE_TWISTED_VISAGE, urand(5000, 10000));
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
                    case EVENT_AZURE_BLAST:
                        me->CastSpell((Unit*)NULL, 90697, false);
                        events.ScheduleEvent(EVENT_AZURE_BLAST, urand(11000, 22000));
                        break;
                    case EVENT_CONJURE_TWISTED_VISAGE:
                        me->CastSpell((Unit*)NULL, 90695, false);
                        events.ScheduleEvent(EVENT_CONJURE_TWISTED_VISAGE, urand(10000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_SHADOW_BOLT               = 1,
    EVENT_SHADOW_WEAVE              = 2,
};

class npc_twilight_shadow_weaver : public CreatureScript
{
public:
    npc_twilight_shadow_weaver() : CreatureScript("npc_twilight_shadow_weaver") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_shadow_weaverAI (creature);
    }

    struct npc_twilight_shadow_weaverAI : public grim_batol_trashAI
    {
        npc_twilight_shadow_weaverAI(Creature* creature) : grim_batol_trashAI(creature)
        {
            if (IsHeroic())
                me->CastSpell((Unit*)NULL, 76418, true);
        }

        void Reset()
        {
            if (IsHeroic())
                me->CastSpell((Unit*)NULL, 76418, false);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            summon->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_SHADOW_BOLT, 1000);

            if (IsHeroic())
                events.ScheduleEvent(EVENT_SHADOW_WEAVE, urand(5000, 7000));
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
                    case EVENT_SHADOW_BOLT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 35.0f, true))
                                me->CastSpell(target, 76416, false);

                            events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(2000, 5000));
                        }
                        break;
                    case EVENT_SHADOW_WEAVE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 15.0f, true))
                            {
                                me->CastSpell(target, 90678, false);
                                me->CastSpell(target, 90673, false);
                                me->CastSpell(target, 90674, false);
                            }

                            events.ScheduleEvent(EVENT_SHADOW_WEAVE, urand(3000, 7000));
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
    SPELL_MEAT_GRINDER                = 1,
};

class npc_twilight_enforcer : public CreatureScript
{
public:
    npc_twilight_enforcer() : CreatureScript("npc_twilight_enforcer") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_enforcerAI (creature);
    }

    struct npc_twilight_enforcerAI : public grim_batol_trashAI
    {
        npc_twilight_enforcerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(SPELL_MEAT_GRINDER, urand(2000, 5000));
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->GetUInt32Value(UNIT_CHANNEL_SPELL))
                return;

            if (events.ExecuteEvent() == SPELL_MEAT_GRINDER)
            {
                me->CastSpell(me, 76411, false);
                me->ClearUnitState(UNIT_STATE_CASTING);
                events.ScheduleEvent(SPELL_MEAT_GRINDER, urand(10000, 15000));
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_meat_grinder : public SpellScriptLoader
{
    public:
        spell_meat_grinder() : SpellScriptLoader("spell_meat_grinder") { }

        class spell_meat_grinder_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_meat_grinder_SpellScript)

            void Function(SpellEffIndex effIndex)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell(caster, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_meat_grinder_SpellScript::Function, EFFECT_2, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_meat_grinder_SpellScript();
        }
};

class spell_meat_grinder_dizzy_trigger : public SpellScriptLoader
{
    public:
        spell_meat_grinder_dizzy_trigger() : SpellScriptLoader("spell_meat_grinder_dizzy_trigger") { }

        class spell_meat_grinder_dizzy_trigger_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_meat_grinder_dizzy_trigger_AuraScript)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, GetSpellInfo()->Effects[EFFECT_1].BasePoints, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_meat_grinder_dizzy_trigger_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_meat_grinder_dizzy_trigger_AuraScript();
        }
};

enum
{
    EVENT_WATER_BOLT                = 1,
    EVENT_WATER_SHELL               = 2,
};

class npc_twilight_stormbreaker : public CreatureScript
{
public:
    npc_twilight_stormbreaker() : CreatureScript("npc_twilight_stormbreaker") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_stormbreakerAI (creature);
    }

    struct npc_twilight_stormbreakerAI : public grim_batol_trashAI
    {
        npc_twilight_stormbreakerAI(Creature* creature) : grim_batol_trashAI(creature)
        {
            me->CastSpell((Unit*)NULL, 74561, true);
        }

        void Reset()
        {
            me->CastSpell((Unit*)NULL, 74561, false);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            summon->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_WATER_BOLT, urand(2000, 5000));

            if (IsHeroic())
                events.ScheduleEvent(EVENT_WATER_SHELL, urand(5000, 10000));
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
                    case EVENT_WATER_BOLT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76720, false);

                            events.ScheduleEvent(EVENT_WATER_BOLT, urand(3000, 7000));
                        }
                        break;
                    case EVENT_WATER_SHELL:
                        me->CastSpell(me, 90522, false);
                        events.ScheduleEvent(EVENT_WATER_SHELL, urand(10000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_water_shell : public SpellScriptLoader
{
    public:
        spell_water_shell() : SpellScriptLoader("spell_water_shell") { }

        class spell_water_shell_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_water_shell_AuraScript)

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                Unit* caster = GetTarget();

                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL || !caster)
                    return;

                caster->CastSpell(caster, 90524, true);
            }

            void Register()
            {
                OnEffectRemove += AuraEffectRemoveFn(spell_water_shell_AuraScript::OnRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript * GetAuraScript() const
        {
            return new spell_water_shell_AuraScript();
        }
};

enum
{
    EVENT_POLYMORPH              = 1,
};

class npc_twilight_war_mage : public CreatureScript
{
public:
    npc_twilight_war_mage() : CreatureScript("npc_twilight_war_mage") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_war_mageAI (creature);
    }

    struct npc_twilight_war_mageAI : public grim_batol_trashAI
    {
        npc_twilight_war_mageAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            me->CastSpell(me, 76822, false);
            me->CastSpell(me, 76823, false);
            events.ScheduleEvent(EVENT_POLYMORPH, urand(2000, 7000));
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (events.ExecuteEvent() == EVENT_POLYMORPH)
            {
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 30.0f, true, -76826))
                    me->CastSpell(target, 76826, false);

                events.ScheduleEvent(EVENT_POLYMORPH, urand(3000, 7000));
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_CHAIN_LIGHTNING                 = 1,
    EVENT_OVERCHARGE                      = 2,
};

class npc_twilight_thundercaller : public CreatureScript
{
public:
    npc_twilight_thundercaller() : CreatureScript("npc_twilight_thundercaller") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_thundercallerAI (creature);
    }

    struct npc_twilight_thundercallerAI : public grim_batol_trashAI
    {
        npc_twilight_thundercallerAI(Creature* creature) : grim_batol_trashAI(creature)
        {
            me->CastSpell((Unit*)NULL, 75096, true);
        }

        void Reset()
        {
            me->CastSpell((Unit*)NULL, 75096, false);
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/)
        {
            summon->DespawnOrUnsummon();
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(3000, 7000));
            events.ScheduleEvent(EVENT_OVERCHARGE, urand(7000, 14000));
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
                    case EVENT_CHAIN_LIGHTNING:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                me->CastSpell(target, 76578, false);

                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(3000, 7000));
                        }
                        break;
                    case EVENT_OVERCHARGE:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76579, false);

                            events.ScheduleEvent(EVENT_OVERCHARGE, urand(7000, 9000));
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
    EVENT_BURNING_WOUND            = 1,
    EVENT_PETRIFIED_SKIN           = 2,
    EVENT_ROCK_SMASH               = 3,
};

class npc_ascended_rockbreaker : public CreatureScript
{
public:
    npc_ascended_rockbreaker() : CreatureScript("npc_ascended_rockbreaker") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_ascended_rockbreakerAI (creature);
    }

    struct npc_ascended_rockbreakerAI : public grim_batol_trashAI
    {
        npc_ascended_rockbreakerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_BURNING_WOUND, urand(7000, 21000));
            events.ScheduleEvent(EVENT_PETRIFIED_SKIN, urand(7000, 14000));
            events.ScheduleEvent(EVENT_ROCK_SMASH, urand(3000, 9000));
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
                    case EVENT_BURNING_WOUND:
                        {
                            if (Creature* fire = me->FindNearestCreature(39892, 15.0f))
                                me->CastSpell(fire, 76068, false);

                            events.ScheduleEvent(EVENT_BURNING_WOUND, urand(20000, 40000));
                        }
                        break;
                    case EVENT_PETRIFIED_SKIN:
                        me->CastSpell(me, 90867, false);
                        events.ScheduleEvent(EVENT_PETRIFIED_SKIN, 25000, 35000);
                        break;
                    case EVENT_ROCK_SMASH:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 15.0f, true))
                            {
                                AttackStop();
                                me->CastSpell(target, 76779, false);
                                AttackStart(target);
                                me->AddThreat(target, 10000.0f);
                            }

                            events.ScheduleEvent(EVENT_ROCK_SMASH, urand(7000, 14000));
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
    EVENT_FOCUSED_GEYSER            = 1,
    EVENT_WATER_SPOUT               = 2,
    EVENT_BACK_TO_FIGHT             = 3,
    EVENT_ABSORB_THUNDER            = 4,
};

class npc_ascended_waterlasher : public CreatureScript
{
public:
    npc_ascended_waterlasher() : CreatureScript("npc_ascended_waterlasher") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_ascended_waterlasherAI (creature);
    }

    struct npc_ascended_waterlasherAI : public grim_batol_trashAI
    {
        npc_ascended_waterlasherAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void Reset()
        {
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_FOCUSED_GEYSER, urand(2000, 3000));
            events.ScheduleEvent(EVENT_WATER_SPOUT, urand(5000, 10000));
            events.ScheduleEvent(EVENT_ABSORB_THUNDER, urand(7000, 14000));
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
                    case EVENT_WATER_SPOUT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 25.0f, true))
                            {
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                me->SetFacingTo(me->GetAngle(target));
                                me->CastSpell(me, 90870, false);
                            }

                            events.ScheduleEvent(EVENT_BACK_TO_FIGHT, 250);
                            events.ScheduleEvent(EVENT_WATER_SPOUT, urand(10000, 20000));
                        }
                        break;
                    case EVENT_BACK_TO_FIGHT:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                    case EVENT_FOCUSED_GEYSER:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 90868, false);

                            events.ScheduleEvent(EVENT_FOCUSED_GEYSER, urand(10000, 20000));
                        }
                        break;
                    case EVENT_ABSORB_THUNDER:
                        {
                            if (Creature* thunder = me->FindNearestCreature(40269, 20.0f))
                                me->CastSpell(thunder, 76095, false);

                            events.ScheduleEvent(EVENT_ABSORB_THUNDER, urand(20000, 40000));
                        }
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_absorb_thunder : public SpellScriptLoader
{
    public:
        spell_absorb_thunder() : SpellScriptLoader("spell_absorb_thunder") { }

        class spell_absorb_thunder_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_absorb_thunder_AuraScript)

            void HandleTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (!(target && caster))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true, NULL, aurEff, caster->GetGUID());
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_absorb_thunder_AuraScript::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_absorb_thunder_AuraScript();
        }
};

enum
{
    EVENT_TWILIGHT_BOLT              = 1,
    EVENT_WARPED_TWILIGHT            = 2,
};

class npc_azureborne_seer : public CreatureScript
{
public:
    npc_azureborne_seer() : CreatureScript("npc_azureborne_seer") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_azureborne_seerAI (creature);
    }

    struct npc_azureborne_seerAI : public grim_batol_trashAI
    {
        npc_azureborne_seerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            me->CastSpell(me, 79446, false);
            events.ScheduleEvent(EVENT_TWILIGHT_BOLT, urand(3000, 7000));
            events.ScheduleEvent(EVENT_WARPED_TWILIGHT, urand(7000, 14000));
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
                    case EVENT_TWILIGHT_BOLT:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                                me->CastSpell(target, 76369, false);

                            events.ScheduleEvent(EVENT_TWILIGHT_BOLT, urand(3000, 7000));
                        }
                        break;
                    case EVENT_WARPED_TWILIGHT:
                        me->CastSpell((Unit*)NULL, 76370, false);
                        events.ScheduleEvent(EVENT_WARPED_TWILIGHT, urand(7000, 14000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_warped_twilight : public SpellScriptLoader
{
    public:
        spell_warped_twilight() : SpellScriptLoader("spell_warped_twilight") { }

        class spell_warped_twilight_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_warped_twilight_SpellScript)

            void SetDamage(SpellEffIndex effIndex)
            {
                SetHitDamage(int32(GetHitUnit()->GetMaxHealth() / 100 * GetSpellInfo()->Effects[effIndex].BasePoints));
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_warped_twilight_SpellScript::SetDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_warped_twilight_SpellScript();
        }
};

enum
{
    EVENT_FLURRY_OF_BLOWS           = 1,
    EVENT_MORTAL_STRIKE             = 2,
};

class npc_twilight_armsmaster : public CreatureScript
{
public:
    npc_twilight_armsmaster() : CreatureScript("npc_twilight_armsmaster") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_armsmasterAI (creature);
    }

    struct npc_twilight_armsmasterAI : public grim_batol_trashAI
    {
        npc_twilight_armsmasterAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(2000, 5000));
            events.ScheduleEvent(EVENT_FLURRY_OF_BLOWS, urand(5000, 10000));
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
                    case EVENT_MORTAL_STRIKE:
                        me->CastSpell(me->GetVictim(), 90526, false);
                        events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(3000, 7000));
                        break;
                    case EVENT_FLURRY_OF_BLOWS:
                        me->CastSpell(me, 76729, false);
                        events.ScheduleEvent(EVENT_FLURRY_OF_BLOWS, urand(11000, 22000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_CRUNCH_ARMOR              = 1,
    EVENT_GRONN_KNOCKBACK_COSMETIC  = 2,
};

class npc_enslaved_gronn_brute : public CreatureScript
{
public:
    npc_enslaved_gronn_brute() : CreatureScript("npc_enslaved_gronn_brute") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_enslaved_gronn_bruteAI (creature);
    }

    struct npc_enslaved_gronn_bruteAI : public ScriptedAI
    {
        npc_enslaved_gronn_bruteAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;

        void Reset()
        {
            events.Reset();
            events.ScheduleEvent(EVENT_GRONN_KNOCKBACK_COSMETIC, urand(10000, 30000));
        }

        void EnterCombat(Unit* /*who*/)
        {
            events.Reset();
            events.ScheduleEvent(EVENT_CRUNCH_ARMOR, urand(3000, 7000));
        }

        void JustDied(Unit* /*killer*/)
        {
            events.Reset();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_GRONN_KNOCKBACK_COSMETIC)
                {
                    me->CastSpell((Unit*)NULL, 76138, false);
                    events.ScheduleEvent(EVENT_GRONN_KNOCKBACK_COSMETIC, urand(10000, 30000));
                }

                return;
            }

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CRUNCH_ARMOR)
            {
                me->CastSpell(me->GetVictim(), 76703, false);
                events.ScheduleEvent(EVENT_CRUNCH_ARMOR, urand(3000, 7000));
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_DECEITFUL_BLAST       = 1,
    EVENT_CHAINED_MIND          = 2,

    POS_LEFT             = 1,
    POS_RIGHT            = 2,
    POS_CENTER           = 3,
};

const Position BPos[6]=
{
    {-541.078f, -477.630f, 276.597f, 5.62653f},
    {-483.066f, -520.472f, 271.908f, 4.06662f},
    {-524.318f, -581.104f, 276.597f, 2.28638f},
    {-523.493f, -477.537f, 276.676f, 3.80481f},
    {-482.470f, -541.484f, 271.907f, 2.30383f},
    {-542.840f, -579.990f, 276.597f, 0.87266f},
};

class npc_twilight_beguiler : public CreatureScript
{
public:
    npc_twilight_beguiler() : CreatureScript("npc_twilight_beguiler") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_beguilerAI (creature);
    }

    struct npc_twilight_beguilerAI : public ScriptedAI
    {
        npc_twilight_beguilerAI(Creature* creature) : ScriptedAI(creature)
        {
            float dist = 100500.0f;
            int id = -1;
            uiPos = POS_CENTER;

            for (int i = 0; i < 6; ++i)
            {
                float curr_dist = me->GetExactDist2d(&BPos[i]);

                if (curr_dist < dist)
                {
                    id = i;
                    dist = curr_dist;
                }
            }

            if (id > -1 && dist < 3.0f)
                uiPos = (id < 3) ? POS_RIGHT : POS_LEFT;

            JustReachedHome();
        }

        EventMap events;
        uint8 uiPos;

        void Reset()
        {
            events.Reset();
        }

        void JustReachedHome()
        {
            switch (uiPos)
            {
                case POS_LEFT:
                    me->CastSpell((Unit*)NULL, 74867, false);
                    break;
                case POS_RIGHT:
                    me->CastSpell((Unit*)NULL, 74884, false);
                    break;
                case POS_CENTER:
                    me->CastSpell((Unit*)NULL, 76151, false);
                    break;
            }

            me->StopMoving();
        }

        void EnterCombat(Unit* /*who*/)
        {
            me->CastStop();
            events.ScheduleEvent(EVENT_CHAINED_MIND, urand(3000, 7000));
            events.ScheduleEvent(EVENT_DECEITFUL_BLAST, urand(3000, 7000));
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
                    case EVENT_CHAINED_MIND:
                        {
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true))
                                me->CastSpell(target, 90715, false);

                            events.ScheduleEvent(EVENT_CHAINED_MIND, urand(10000, 27000));
                        }
                        break;
                    case EVENT_DECEITFUL_BLAST:
                        me->CastSpell((Unit*)NULL, 90712, false);
                        events.ScheduleEvent(EVENT_DECEITFUL_BLAST, urand(7000, 14000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class spell_gronn_knockback_cosmetic : public SpellScriptLoader
{
    public:
        spell_gronn_knockback_cosmetic() : SpellScriptLoader("spell_gronn_knockback_cosmetic") { }

        class spell_gronn_knockback_cosmetic_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_gronn_knockback_cosmetic_AuraScript)

            void OnApply(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();
                const_cast<AuraEffect*>(aurEff)->SetPeriodic(true);
                const_cast<AuraEffect*>(aurEff)->SetPeriodicTimer(1000);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                PreventDefaultAction();
                GetTarget()->SetControlled(false, UNIT_STATE_STUNNED);

                if (Creature* beguiler = GetTarget()->ToCreature())
                    beguiler->GetMotionMaster()->MoveTargetedHome();
            }

            void HandlePeriodicTick(AuraEffect const* /*aurEff*/)
            {
                GetTarget()->SetControlled(true, UNIT_STATE_STUNNED);
            }

            void Register()
            {
                OnEffectApply += AuraEffectApplyFn(spell_gronn_knockback_cosmetic_AuraScript::OnApply, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(spell_gronn_knockback_cosmetic_AuraScript::OnRemove, EFFECT_1, SPELL_AURA_MOD_STUN, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_gronn_knockback_cosmetic_AuraScript::HandlePeriodicTick, EFFECT_1, SPELL_AURA_MOD_STUN);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new spell_gronn_knockback_cosmetic_AuraScript();
        }
};

enum
{
    EVENT_CLAW_PUNCTURE            = 1,
};

class npc_trogg_dweller : public CreatureScript
{
public:
    npc_trogg_dweller() : CreatureScript("npc_trogg_dweller") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_trogg_dwellerAI (creature);
    }

    struct npc_trogg_dwellerAI : public grim_batol_trashAI
    {
        npc_trogg_dwellerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            events.ScheduleEvent(EVENT_CLAW_PUNCTURE, (urand(2000, 5000)));
        }

        void JustDied(Unit* killer)
        {
            if (killer->GetEntry() == 39294)
                killer->CastSpell(killer, 94361, false);

            events.Reset();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (events.ExecuteEvent() == EVENT_CLAW_PUNCTURE)
            {
                me->CastSpell(me->GetVictim(), 90212, false);
                events.ScheduleEvent(EVENT_CLAW_PUNCTURE, (urand(2000, 5000)));
            }

            DoMeleeAttackIfReady();
        }
    };
};

enum
{
    EVENT_TWILIGHT_CORRUPTION         = 1,
    EVENT_SIPHON_ESSENCE              = 2,
    EVENT_UMBRAL_MENDING              = 3,
};

class npc_faceless_corruptor_trash : public CreatureScript
{
public:
    npc_faceless_corruptor_trash() : CreatureScript("npc_faceless_corruptor_trash") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_faceless_corruptor_trashAI (creature);
    }

    struct npc_faceless_corruptor_trashAI : public ScriptedAI
    {
        npc_faceless_corruptor_trashAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;
        bool Damage;

        void Reset()
        {
            Damage = false;
            events.Reset();
            events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, 1000);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->GetHealthPct() <= 35.0f && !Damage && !me->IsInEvadeMode())
            {
                events.ScheduleEvent(EVENT_UMBRAL_MENDING, urand(2000, 5000));
                Damage = true;
            }
        }

        void SpellHitTarget(Unit* /*target*/, SpellInfo const* spell)
        {
            if (spell->Id == 79467 || spell->Id == 91026)
            {
                events.CancelEvent(EVENT_UMBRAL_MENDING);
                Damage = false;
            }
        }

        void EnterCombat(Unit* /*who*/)
        {
            me->CastStop();
            events.Reset();
            events.ScheduleEvent(EVENT_SIPHON_ESSENCE, (urand(2000, 5000)));
        }

        void JustDied(Unit* /*killer*/)
        {
            events.Reset();
        }

        void UpdateAI(uint32 diff)
        {
            if (!UpdateVictim())
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_TWILIGHT_CORRUPTION)
                {
                    me->CastSpell(me, 75569, false);
                    events.ScheduleEvent(EVENT_TWILIGHT_CORRUPTION, urand(11000, 15000));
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
                    case EVENT_UMBRAL_MENDING:
                        me->CastSpell(me, 79467, false);
                        events.ScheduleEvent(EVENT_UMBRAL_MENDING, urand(3000, 7000));
                        break;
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

enum
{
    EVENT_FEED_PET             = 1,
    EVENT_HOOKED_NET           = 2,
};

class npc_twilight_wyrmcaller : public CreatureScript
{
public:
    npc_twilight_wyrmcaller() : CreatureScript("npc_twilight_wyrmcaller") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_twilight_wyrmcallerAI (creature);
    }

    struct npc_twilight_wyrmcallerAI : public grim_batol_trashAI
    {
        npc_twilight_wyrmcallerAI(Creature* creature) : grim_batol_trashAI(creature) { }

        void EnterCombat(Unit* /*who*/)
        {
            Talk(0);
            events.ScheduleEvent(EVENT_FEED_PET, urand(10000, 20000));
            events.ScheduleEvent(EVENT_HOOKED_NET, urand(10000, 20000));
            Position pos;
            me->GetPosition(&pos);
            Position offset = {0.0f, 0.0f, 20.0f, 0.0f};
            pos.RelocateOffset(offset);

            if (Creature* drake = me->SummonCreature(41095, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 2500))
            {
                drake->SetDisableGravity(true);
                drake->SetInCombatWithZone();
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
                    case EVENT_FEED_PET:
                        me->CastSpell((Unit*)NULL, 76816, false);
                        events.ScheduleEvent(EVENT_FEED_PET, urand(10000, 20000));
                        break;
                    case EVENT_HOOKED_NET:
                        me->CastSpell((Unit*)NULL, 90878, false);
                        events.ScheduleEvent(EVENT_HOOKED_NET, urand(10000, 20000));
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }
    };
};

class npc_hooked_net : public CreatureScript
{
public:
    npc_hooked_net() : CreatureScript("npc_hooked_net") { }

    CreatureAI* GetAI(Creature* creature) const
    {
        return new npc_hooked_netAI (creature);
    }

    struct npc_hooked_netAI : public ScriptedAI
    {
        npc_hooked_netAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        void JustDied(Unit* /*killer*/)
        {
            if (me->IsSummon())
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    summoner->RemoveAura(90880);
        }
    };
};

class spell_hooked_net : public SpellScriptLoader
{
    public:
        spell_hooked_net() : SpellScriptLoader("spell_hooked_net") { }

        class spell_hooked_net_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hooked_net_SpellScript)

            void Function(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* target = GetHitPlayer();

                if (!target)
                    return;

                target->CastSpell(target, GetSpellInfo()->Effects[effIndex].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hooked_net_SpellScript::Function, EFFECT_2, SPELL_EFFECT_FORCE_CAST);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_hooked_net_SpellScript();
        }
};

class spell_hooked_net_target_finder : public SpellScriptLoader
{
    public:
        spell_hooked_net_target_finder() : SpellScriptLoader("spell_hooked_net_target_finder") { }

        class spell_hooked_net_target_finder_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_hooked_net_target_finder_SpellScript)

            void TriggerSpell(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitPlayer();

                if (!(caster && target))
                    return;

                caster->CastSpell(target, GetSpellInfo()->Effects[effIndex].BasePoints, true);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_hooked_net_target_finder_SpellScript::TriggerSpell, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript *GetSpellScript() const
        {
            return new spell_hooked_net_target_finder_SpellScript();
        }
};

void AddSC_grim_batol()
{
    new npc_battered_red_drake();
    new npc_battered_red_drake_vehicle();
    new npc_crimsonborne_guardian();
    new npc_crimsonborne_seer();
    new npc_ascended_windwalker();
    new npc_ascended_flameseeker();
    new npc_crimsonborne_warlord();
    new npc_azureborne_guardian();
    new npc_twilight_firecatcher();
    new npc_twilight_earthshaper();
    new npc_azureborne_warlord();
    new npc_twilight_shadow_weaver();
    new npc_twilight_enforcer();
    new npc_twilight_stormbreaker();
    new npc_twilight_war_mage();
    new npc_twilight_thundercaller();
    new npc_ascended_rockbreaker();
    new npc_ascended_waterlasher();
    new npc_azureborne_seer();
    new npc_twilight_armsmaster();
    new npc_enslaved_gronn_brute();
    new npc_twilight_beguiler();
    new npc_trogg_dweller();
    new npc_faceless_corruptor_trash();
    new npc_twilight_wyrmcaller();
    new npc_hooked_net();

    new spell_meat_grinder();
    new spell_meat_grinder_dizzy_trigger();
    new spell_water_shell();
    new spell_absorb_thunder();
    new spell_warped_twilight();
    new spell_gronn_knockback_cosmetic();
    new spell_engulfing_flames();
    new spell_hooked_net();
    new spell_hooked_net_target_finder();
}
