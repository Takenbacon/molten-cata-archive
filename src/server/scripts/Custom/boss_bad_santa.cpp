#include "ScriptedCreature.h"

const Position SantaHomePositions[2] =
{
    { 1562.504f, -4426.195f, 7.735f, 8.926f },
    { -8837.928f, 634.455f, 94.571f, 1.945f }
};

class boss_evil_santa : public CreatureScript
{
public:
    boss_evil_santa() : CreatureScript("boss_evil_santa") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), step(0), summons(me) { }

        enum Talks
        {
            SAY_TIME_TO_OPEN,
            SAY_YOU_MUST_TRY_HARDER,
            SAY_LET_IT_SNOW,
            SAY_TIME_TO_SNUGGLE,
            SAY_LIGHT_MY_FIREPLACE,
            SAY_FINAL_PRESENT,
            SAY_CHILL,
            SAY_NO_PRESENTS_FOR_YOU_ALL,
            SAY_ELF
        };

        enum SpellIds
        {
            SPELL_REINDEER              = 25675,

            SPELL_FROSTBITE             = 72004,
            SPELL_FROST_BURN            = 80336,
            SPELL_FLASH_FREEZE          = 78987,

            SPELL_REMORSELESS_WINTER    = 68981,

            SPELL_ICY_GRIP              = 70117,
            SPELL_BLISTERING_COLD       = 70123,

            SPELL_FROST_BREATH          = 71386,
            SPELL_PENETRATING_COLD      = 66013
        };

        enum EventIds
        {
            EVENT_FROSTBITE             = 1,
            EVENT_FROST_BURN,
            EVENT_FLASH_FREEZE,

            EVENT_ICY_GRIP,
            EVENT_BLISTERING_COLD,

            EVENT_FROST_BREATH,
            EVENT_PENETRATING_COLD
        };

        enum Phases
        {
            PHASE_NONE,
            PHASE_1_100_85,
            PHASE_2_85_70,
            PHASE_3_70_40,
            PHASE_4_40_0
        };

        enum Steps
        {
            STEP_1_100_90,
            STEP_2_90_85,
            STEP_3_85_70,
            STEP_4_70_50,
            STEP_5_50_40,
            STEP_6_40_10,
            STEP_7_10_0
        };

        enum Creatures
        {
            NPC_ENSLAVED_ELF            = 157001
        };

        enum Zones
        {
            ZONE_ORGRIMMAR              = 1637,
            ZONE_STORMWIND              = 1519
        };

        enum Actions
        {
            ACTION_SUMMON_ELF
        };

        void InitializeAI() override
        {
            if (me->isDead())
                return;

            me->Mount(15902);

            if (me->GetZoneId() == ZONE_ORGRIMMAR)
            {
                me->GetMotionMaster()->MoveSplinePath(1);
                me->SetHomePosition(SantaHomePositions[0]);
            }
            else if (me->GetZoneId() == ZONE_STORMWIND)
            {
                me->GetMotionMaster()->MoveSplinePath(2);
                me->SetHomePosition(SantaHomePositions[1]);
            }

            me->SetSightDistance(60.0f);
            me->setActive(true);
        }

        void Reset() override
        {
            me->Mount(15902);
            events.Reset();
            me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            step = 0;
            summons.DespawnAll();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            me->Dismount();
            Talk(SAY_TIME_TO_OPEN);
            events.ScheduleEvent(EVENT_FROSTBITE, 5000);
            events.ScheduleEvent(EVENT_FROST_BURN, 8000);
            events.ScheduleEvent(EVENT_FLASH_FREEZE, 15000);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ELF), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
        {
            switch (step)
            {
                case STEP_1_100_90:
                    if (me->HealthBelowPctDamaged(90, damage))
                    {
                        step++;
                        Talk(SAY_YOU_MUST_TRY_HARDER);
                    }
                    break;
                case STEP_2_90_85:
                    if (me->HealthBelowPctDamaged(85, damage))
                    {
                        step++;
                        events.Reset();
                        me->StopMovingAndDisableMovementGenerators();
                        me->CastStop();
                        DoCast(SPELL_REMORSELESS_WINTER);
                        Talk(SAY_LET_IT_SNOW);
                    }
                    break;
                case STEP_3_85_70:
                    if (me->HealthBelowPctDamaged(70, damage))
                    {
                        step++;
                        me->CastStop();
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                        events.Reset();
                        events.ScheduleEvent(EVENT_ICY_GRIP, 1000, 0, PHASE_3_70_40);
                        Talk(SAY_TIME_TO_SNUGGLE);
                    }
                    break;
                case STEP_4_70_50:
                    if (me->HealthBelowPctDamaged(50, damage))
                    {
                        step++;
                        Talk(SAY_LIGHT_MY_FIREPLACE);
                    }
                    break;
                case STEP_5_50_40:
                    if (me->HealthBelowPctDamaged(40, damage))
                    {
                        step++;
                        events.Reset();
                        events.ScheduleEvent(EVENT_FROST_BREATH, 6000, 0, PHASE_4_40_0);
                        events.ScheduleEvent(EVENT_PENETRATING_COLD, 1000, 0, PHASE_4_40_0);
                        Talk(SAY_FINAL_PRESENT);
                    }
                    break;
                case STEP_6_40_10:
                    if (me->HealthBelowPctDamaged(10, damage))
                    {
                        step++;
                        Talk(SAY_CHILL);
                    }
                    break;
                case STEP_7_10_0:
                default:
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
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
                    case EVENT_FROSTBITE:
                        DoCastVictim(SPELL_FROSTBITE);
                        events.ScheduleEvent(EVENT_FROSTBITE, 5000);
                        break;
                    case EVENT_FROST_BURN:
                        DoCastAOE(SPELL_FROST_BURN);
                        events.ScheduleEvent(EVENT_FROST_BURN, 8000);
                        break;
                    case EVENT_FLASH_FREEZE:
                        DoCastAOE(SPELL_FLASH_FREEZE);
                        events.ScheduleEvent(EVENT_FLASH_FREEZE, 15000);
                        break;
                    case EVENT_ICY_GRIP:
                        DoCastAOE(SPELL_ICY_GRIP);
                        events.ScheduleEvent(EVENT_ICY_GRIP, 10000);
                        events.ScheduleEvent(EVENT_BLISTERING_COLD, 1000);
                        break;
                    case EVENT_BLISTERING_COLD:
                        DoCastAOE(SPELL_BLISTERING_COLD);
                        break;
                    case EVENT_FROST_BREATH:
                        DoCastAOE(SPELL_FROST_BREATH);

                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                            me->SetOrientation(me->GetAngle(target));

                        events.ScheduleEvent(EVENT_FROST_BREATH, 15000);
                        break;
                    case EVENT_PENETRATING_COLD:
                        DoCastAOE(SPELL_PENETRATING_COLD);
                        events.ScheduleEvent(EVENT_PENETRATING_COLD, 20000);
                        break;
                }
            }

            DoMeleeAttackIfReady();
        }

        void DoAction(int32 action) override
        {
            if (action == ACTION_SUMMON_ELF)
            {
                Position pos = me->GetNearPosition(40.0f, frand(0.0f, 6.28f));
                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 40.0f, true))
                {
                    if (Creature* elf = me->SummonCreature(NPC_ENSLAVED_ELF, pos))
                    {
                        summons.Summon(elf);
                        Talk(SAY_ELF);
                        elf->AI()->AttackStart(target);
                    }
                }

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_ELF), me->m_Events.CalculateTime(25000), true, DEFAULT_BASIC_EVENT_ID);
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_NO_PRESENTS_FOR_YOU_ALL);
            events.Reset();
            summons.DespawnAll();
        }

        void DamageDealt(Unit* victim, uint32& damage, DamageEffectType damageType, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (victim->getLevel() != 85)
                damage = 0;
            else
            {
                if (damageType == SPELL_DIRECT_DAMAGE || damageType == DOT)
                    damage *= 11;
            }
        }

        bool CanAIAttack(const Unit* who) const override
        {
            return who->getLevel() == 85;
        }

        void SummonedCreatureDespawn(Creature* summon)
        {
            summons.Despawn(summon);
        }

    private:
        SummonList summons;
        EventMap events;
        uint8 step;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_evil_santa_elf : public CreatureScript
{
public:
    npc_evil_santa_elf() : CreatureScript("npc_evil_santa_elf") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature), ranAway(false) { }
        
        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage) override
        {
            if (!ranAway && me->HealthBelowPctDamaged(20.0f, damage))
            {
                Talk(0);
                ranAway = true;
                me->CombatStop();
                DoStopAttack();
                me->RemoveAllAuras();
                me->StopMovingAndDisableMovementGenerators();
                Position pos = me->GetNearPosition(20.0f, frand(0.0f, 6.28f));
                me->GetMotionMaster()->MoveSplinePoint(pos, 0.0f, false);
                me->DespawnOrUnsummon(me->GetSplineDuration());
            }
        }

        void EnterEvadeMode() override { }

    private:
        bool ranAway;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_boss_evil_santa()
{
    new boss_evil_santa();
    new npc_evil_santa_elf();
}
