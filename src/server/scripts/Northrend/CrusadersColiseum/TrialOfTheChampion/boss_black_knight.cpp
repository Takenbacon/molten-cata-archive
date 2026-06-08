/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#include "ScriptedCreature.h"
#include "trial_of_the_champion.h"
#include "Vehicle.h"

enum Talks
{
    SAY_INTRO_1,
    SAY_INTRO_2,
    SAY_INTRO_3,
    SAY_AGGRO,
    SAY_SKELETON,
    SAY_GHOST,
    SAY_SLAY,
    SAY_DEATH
};

enum Spells
{
    // Intro
    SPELL_ANNOUNCER_RESPITE     = 66798,
    SPELL_DEATHS_PUSH           = 66797,
    SPELL_ANNOUNCER_FEIGN_DEATH = 66804,
    SPELL_RAISE_DEAD_ARELAS     = 67705,
    SPELL_RAISE_DEAD_JAEREN     = 67715,

    // Phase 1
    SPELL_PLAGUE_STRIKE         = 67724,
    SPELL_ICY_TOUCH             = 67718,
    SPELL_DEATHS_RESPITE        = 67745,
    SPELL_OBLITERATE            = 67725,

    // Phase 2 - During this phase, the Black Knight will use the same abilities as in phase 1, except for Death's Respite
    SPELL_ARMY_DEAD             = 67761,
    SPELL_DESECRATION           = 67778,
    SPELL_GHOUL_EXPLODE         = 67751,

    // Phase 3 - During this phase, only these 2 spells are used
    SPELL_DEATH_BITE            = 67808,
    SPELL_MARKED_DEATH          = 67823,

    // Other
    SPELL_FEIGN_DEATH           = 67691,
    SPELL_LEAP                  = 67749,
    SPELL_KILL_CREDIT           = 68663,
    SPELL_EXPLODE               = 67729,
    SPELL_CLAW                  = 67774
};

enum Events
{
    EVENT_RAISE_DEAD_HERALD     = 1,
    EVENT_PLAGUE_STRIKE,
    EVENT_ICY_TOUCH,
    EVENT_DEATH_RESPITE,
    EVENT_OBLITERATE,

    EVENT_ARMY_OF_THE_DEAD,
    EVENT_DESECRATION,
    EVENT_GHOUL_EXPLODE,

    EVENT_DEATH_BITE,
    EVENT_MARKED_FOR_DEATH
};

enum Models
{
    MODEL_SKELETON              = 29846,
    MODEL_GHOST                 = 21300
};

enum Phases
{
    PHASE_UNDEAD                = 1,
    PHASE_SKELETON              = 2,
    PHASE_GHOST                 = 3
};

enum Misc
{
    ACTION_FINISHED_PATH,
    ACTION_INTRO_1,
    ACTION_INTRO_2,
    ACTION_INTRO_3,
    ACTION_INTRO_4,
    ACTION_INTRO_5,
    ACTION_INTRO_6,
    ACTION_TRANSFORM
};

Position MP = { 745.9378f, 624.5675f,  411.1720f, 0.0f };

class boss_black_knight : public CreatureScript
{
public:
    boss_black_knight() : CreatureScript("boss_black_knight") { }

    struct creature_script_impl : public BossAI
    {
        creature_script_impl(Creature* creature) : BossAI(creature, BOSS_BLACK_KNIGHT)
        {
            phase = PHASE_UNDEAD;
        }

        void InitializeAI() override
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            _Reset();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            ScheduleEvents();
            Talk(SAY_AGGRO);
        }

        void ScheduleEvents()
        {
            switch (phase)
            {
                case PHASE_UNDEAD:
                    events.ScheduleEvent(EVENT_PLAGUE_STRIKE, urand(10000, 13000));
                    events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 9000));
                    events.ScheduleEvent(EVENT_DEATH_RESPITE, urand(17000, 19000));
                    events.ScheduleEvent(EVENT_OBLITERATE, urand(17000, 19000));
                    break;
                case PHASE_SKELETON:
                    events.ScheduleEvent(EVENT_ARMY_OF_THE_DEAD, 2000);
                    events.ScheduleEvent(EVENT_PLAGUE_STRIKE, urand(10000, 13000));
                    events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 9000));
                    events.ScheduleEvent(EVENT_OBLITERATE, urand(17000, 19000));
                    events.ScheduleEvent(EVENT_DESECRATION, urand(15000, 16000));
                    events.ScheduleEvent(EVENT_GHOUL_EXPLODE, 8000);
                    break;
                case PHASE_GHOST:
                    events.ScheduleEvent(EVENT_DEATH_BITE, urand(2000, 4000));
                    events.ScheduleEvent(EVENT_MARKED_FOR_DEATH, urand(5000, 7000));
                    break;
            }
        }

        uint8 phase;

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_RAISE_DEAD_HERALD:
                    if (instance->GetOwnerTeam() == ALLIANCE)
                        DoCast(me, SPELL_RAISE_DEAD_ARELAS, true);
                    else
                        DoCast(me, SPELL_RAISE_DEAD_JAEREN, true);
                    break;
                case EVENT_PLAGUE_STRIKE:
                    DoCastVictim(SPELL_PLAGUE_STRIKE);
                    events.ScheduleEvent(EVENT_PLAGUE_STRIKE, urand(12000, 15000));
                    break;
                case EVENT_ICY_TOUCH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 20.0f, true), SPELL_ICY_TOUCH);
                    events.ScheduleEvent(EVENT_ICY_TOUCH, urand(5000, 7000));
                    break;
                case EVENT_DEATH_RESPITE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 50.0f, true), SPELL_DEATHS_RESPITE);
                    events.ScheduleEvent(EVENT_DEATH_RESPITE, 20000);
                    break;
                case EVENT_OBLITERATE:
                    DoCastVictim(SPELL_OBLITERATE);
                    events.ScheduleEvent(EVENT_OBLITERATE, urand(17000, 19000));
                    break;
                case EVENT_ARMY_OF_THE_DEAD:
                    DoCast(SPELL_ARMY_DEAD);
                    break;
                case EVENT_DESECRATION:
                    DoCast(SPELL_DESECRATION);
                    events.ScheduleEvent(EVENT_DESECRATION, urand(15000, 16000), 0, PHASE_SKELETON);
                    break;
                case EVENT_GHOUL_EXPLODE:
                    DoCast(SPELL_GHOUL_EXPLODE);
                    events.ScheduleEvent(EVENT_GHOUL_EXPLODE, 8000);
                    break;
                case EVENT_DEATH_BITE:
                    DoCast(SPELL_DEATH_BITE);
                    events.ScheduleEvent(EVENT_DEATH_BITE, urand(2000, 4000));
                    break;
                case EVENT_MARKED_FOR_DEATH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true), SPELL_MARKED_DEATH);
                    events.ScheduleEvent(EVENT_MARKED_FOR_DEATH, urand(6000, 10000));
                    break;
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (!me->HasAura(SPELL_FEIGN_DEATH))
                events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
                ExecuteEvent(eventId);

            DoMeleeAttackIfReady();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (damage > me->GetHealth() && phase < PHASE_GHOST)
            {
                damage = 0;
                me->SetHealth(0);
                ++phase;
                DoCast(SPELL_GHOUL_EXPLODE);
                DoCast(SPELL_FEIGN_DEATH);
                events.Reset();
                ScheduleEvents();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRANSFORM), me->m_Events.CalculateTime(5000));
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_FINISHED_PATH:
                {
                    Position const pos = me->GetNearPosition(3.0f, float(M_PI_2));
                    me->ExitVehicle(&pos);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_1), me->m_Events.CalculateTime(2000));
                    break;
                }
                case ACTION_INTRO_1:
                    if (Creature* announcer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ANNOUNCER)))
                    {
                        me->SetFacingToObject(announcer);
                        announcer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                        announcer->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    }

                    Talk(SAY_INTRO_1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_2), me->m_Events.CalculateTime(3000));
                    break;
                case ACTION_INTRO_2:
                    if (Creature* tirion = me->FindNearestCreature(NPC_TIRION_FORDRING, 150.0f))
                        tirion->AI()->Talk(SAY_TIRION_WHAT);

                    DoCast(SPELL_ANNOUNCER_RESPITE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_3), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_INTRO_3:
                    if (Creature* announcer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ANNOUNCER)))
                    {
                        DoCast(announcer, SPELL_DEATHS_PUSH);
                        announcer->m_Events.AddEvent(new DelayEventCastSpell(announcer, SPELL_ANNOUNCER_FEIGN_DEATH), announcer->m_Events.CalculateTime(3000));
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_4), me->m_Events.CalculateTime(2000));
                    break;
                case ACTION_INTRO_4:
                    Talk(SAY_INTRO_2);
                    me->GetMotionMaster()->MoveSplinePoint(MP);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_5), me->m_Events.CalculateTime(9000));
                    break;
                case ACTION_INTRO_5:
                    Talk(SAY_INTRO_3);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_6), me->m_Events.CalculateTime(5000));
                    break;
                case ACTION_INTRO_6:
                    me->SetHomePosition(me->GetPosition());
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
                    DoZoneInCombat();
                    events.ScheduleEvent(EVENT_RAISE_DEAD_HERALD, 10000);
                    break;
                case ACTION_TRANSFORM:
                    me->SetHealth(me->GetMaxHealth());

                    switch (phase)
                    {
                        case PHASE_SKELETON:
                            Talk(SAY_SKELETON);
                            me->SetDisplayId(MODEL_SKELETON);
                            break;
                        case PHASE_GHOST:
                            Talk(SAY_GHOST);
                            me->SetDisplayId(MODEL_GHOST);
                            break;
                    }
                    break;
            }
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            DoCast(me, SPELL_KILL_CREDIT);
            _JustDied();
        }

        void KilledUnit(Unit* /*unit*/) override
        {
            Talk(SAY_SLAY);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<creature_script_impl>(creature);
    }
};

class npc_risen_ghoul : public CreatureScript
{
public:
    npc_risen_ghoul() : CreatureScript("npc_risen_ghoul") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) 
        {
            clawTimer = 0;
            resetThreatTimer = 0;
        }

        void InitializeAI() override
        {
            DoZoneInCombat();
        }

        void SpellHit(Unit* caster, const SpellInfo* spellInfo) override
        {
            if (spellInfo->Id == SPELL_GHOUL_EXPLODE)
                DoCast(SPELL_EXPLODE);
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
        {
            if (me->HealthBelowPctDamaged(30, damage) && me->GetEntry() != 35590)
                DoCast(SPELL_EXPLODE);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (clawTimer <= diff)
            {
                DoCastVictim(SPELL_CLAW);
                clawTimer = 5000;
                resetThreatTimer = 1000;
            }
            else
                clawTimer -= diff;

            if (resetThreatTimer)
            {
                if (resetThreatTimer <= diff)
                {
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 30.0f, true, 0, -5.0f))
                    {
                        DoResetThreat();
                        me->AddThreat(target, 10000.0f);

                        if (me->GetEntry() != 35590)
                            DoCast(target, (SPELL_LEAP));
                    }

                    resetThreatTimer = 10000;
                }
                else
                    resetThreatTimer -= diff;
            }

            DoMeleeAttackIfReady();
        }

    private:
        uint32 clawTimer;
        uint32 resetThreatTimer;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

class npc_black_knight_skeletal_gryphon : public CreatureScript
{
public:
    npc_black_knight_skeletal_gryphon() : CreatureScript("npc_black_knight_skeletal_gryphon") { }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) 
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_PC);
        }

        enum
        {
            ACTION_PATH_DONE,
            ACTION_FLY_AWAY
        };

        void InitializeAI() override
        {
            me->GetMotionMaster()->MoveSplinePath(1, true);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PATH_DONE), me->m_Events.CalculateTime(me->GetSplineDuration() + 1000));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_PATH_DONE:
                    if (Vehicle* vehicle = me->GetVehicleKit())
                    {
                        if (Unit* passenger = vehicle->GetPassenger(0))
                            if (Creature* blackKnight = passenger->ToCreature())
                                blackKnight->AI()->DoAction(ACTION_FINISHED_PATH);  
                    }

                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_AWAY), me->m_Events.CalculateTime(6000));
                    break;
                case ACTION_FLY_AWAY:
                    me->GetMotionMaster()->MoveSplinePath(2, true);
                    me->DespawnOrUnsummon(me->GetSplineDuration());
                    break;
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }
};

void AddSC_boss_black_knight()
{
    new boss_black_knight();
    new npc_risen_ghoul();
    new npc_black_knight_skeletal_gryphon();
}
