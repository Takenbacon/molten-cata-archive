/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2009 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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
#include "old_hillsbrad.h"

/*###################
# boss_epoch_hunter #
####################*/

enum EpochHunter
{
    SAY_ENTER1                      = 0,
    SAY_ENTER2                      = 1,
    SAY_ENTER3                      = 2,

    SAY_AGGRO                       = 3,
    SAY_SLAY                        = 4,
    SAY_BREATH                      = 5,
    SAY_DEATH                       = 6,

    SPELL_SAND_BREATH               = 31914,
    SPELL_IMPENDING_DEATH           = 31916,
    SPELL_MAGIC_DISRUPTION_AURA     = 33834,
    SPELL_WING_BUFFET               = 31475,

    SPELL_TRANSFORM                 = 33133,

    EVENT_SAND_BREATH               = 0,
    EVENT_IMPENDING_DEATH           = 1,
    EVENT_MAGIC_DISRUPTION_AURA     = 2,
    EVENT_WING_BUFFET               = 3,

    ACTION_RP_1                     = 0,
    ACTION_RP_2                     = 1,
    ACTION_RP_3                     = 2,
    ACTION_RP_4                     = 3,
    ACTION_RP_5                     = 4,

    ACTION_START_ATTACK             = 5,

    NPC_THRALL                      = 17876,

    NPC_INFINITE_SLAYER             = 18170,
    NPC_INFINITE_SABOTEUR           = 18172,
    NPC_INFINITE_DEFILER            = 18171,

    NPC_TARREN_MILL_PROTECTOR       = 18093,
    NPC_TARREN_MILL_LOOKOUT         = 18094,

    WAVE_1                          = 1,
    WAVE_2                          = 2,
    WAVE_3                          = 3,
    MAX_WAVE                        = 4
};

// Adds system

uint32 entries[10] =
{
    // Wave 1
    NPC_INFINITE_SLAYER,
    NPC_INFINITE_SABOTEUR,  // Initially looks like NPC_TARREN_MILL_PROTECTOR
    NPC_INFINITE_DEFILER,   // Initially looks like NPC_TARREN_MILL_LOOKOUT
    // Wave 2
    NPC_INFINITE_SLAYER,
    NPC_INFINITE_SABOTEUR,
    NPC_INFINITE_DEFILER,
    // Wave 3
    NPC_INFINITE_SLAYER,
    NPC_INFINITE_SLAYER,
    NPC_INFINITE_SABOTEUR,
    NPC_INFINITE_DEFILER
};

Position positions[10] =
{
    // Wave 1
    { 2632.4873f, 696.4169f, 56.0857f, 4.6687f },
    { 2638.5727f, 696.6665f, 55.8332f, 55.833f },
    { 2634.2019f, 695.2031f, 55.7330f, 4.6135f },
    // Wave 2
    { 2591.6596f, 672.7927f, 56.1953f, 6.0973f },
    { 2595.3107f, 680.0816f, 56.0527f, 6.1876f },
    { 2595.7143f, 686.5520f, 55.7583f, 6.0973f },
    // Wave 3
    { 2630.4155f, 709.5067f, 56.1713f, 4.6648f },
    { 2643.8825f, 705.9882f, 56.2014f, 4.4992f },
    { 2639.4265f, 709.7452f, 56.1204f, 4.5895f },
    { 2629.5710f, 702.4019f, 56.2986f, 4.8346f }
};

struct Adds
{
    Adds()
    {
        currentWaveId = 0;
        currentWaveCount = 0;
    };

    class DelayEventTransform : public BasicEvent
    {
    public:
        DelayEventTransform(Unit* me) : m_me(me) { }

        bool Execute(uint64 /*execTime*/, uint32 /*diff*/)
        {
            if (Creature* me = m_me->ToCreature())
                me->SetDisplayId(me->GetNativeDisplayId());

            return true;
        }

    private:
        Unit* m_me;
    };

    uint8 GetCurrentWaveCount()
    {
        return currentWaveCount;
    }

    uint8 NextWave()
    {
        return ++currentWaveId;
    }

    void SummonWave(Creature* epoch, uint8 wave)
    {
        switch (wave)
        {
            case WAVE_1:
                currentWaveCount = 3;

                if (Creature* slayer = epoch->SummonCreature(entries[0], positions[0]))
                {
                    slayer->SetReactState(REACT_PASSIVE);
                    slayer->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                    summons.push_back(slayer->GetGUID());
                }

                if (Creature* saboteur = epoch->SummonCreature(entries[1], positions[1]))
                {
                    saboteur->SetDisplayId(18265);
                    saboteur->CastSpell(saboteur, SPELL_TRANSFORM);
                    saboteur->SetReactState(REACT_PASSIVE);
                    saboteur->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                    saboteur->m_Events.AddEvent(new DelayEventTransform(saboteur), saboteur->m_Events.CalculateTime(3000));
                    summons.push_back(saboteur->GetGUID());
                }
                
                if (Creature* defiler = epoch->SummonCreature(entries[2], positions[2]))
                {
                    defiler->SetDisplayId(18252);
                    defiler->CastSpell(defiler, SPELL_TRANSFORM);
                    defiler->SetReactState(REACT_PASSIVE);
                    defiler->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                    defiler->m_Events.AddEvent(new DelayEventTransform(defiler), defiler->m_Events.CalculateTime(3000));
                    summons.push_back(defiler->GetGUID());
                }
                break;
            case WAVE_2:
                currentWaveCount = 3;

                for (uint8 i = 3; i < 6; i++)
                    if (Creature* add = epoch->SummonCreature(entries[i], positions[i]))
                        if (Creature* thrall = epoch->FindNearestCreature(NPC_THRALL, 100.0f))
                            add->AI()->AttackStart(thrall);
                break;
            case WAVE_3:
                currentWaveCount = 4;

                for (uint8 i = 6; i < 10; i++)
                    if (Creature* add = epoch->SummonCreature(entries[i], positions[i]))
                        if (Creature* thrall = epoch->FindNearestCreature(NPC_THRALL, 100.0f))
                            add->AI()->AttackStart(thrall);
                break;
            case MAX_WAVE:
                if (Creature* thrall = epoch->FindNearestCreature(NPC_THRALL, 100.0f))
                {
                    epoch->SetReactState(REACT_AGGRESSIVE);
                    epoch->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
                    epoch->SetCanFly(false);
                    epoch->SetDisableGravity(false);
                    epoch->GetMotionMaster()->MoveFall();
                    epoch->AI()->AttackStart(thrall);
                }
                break;
        }
    }

    void FirstWaveAttack(Creature* epoch)
    {
        for (auto& guid : summons)
            if (Creature* add = ObjectAccessor::GetCreature(*epoch, guid))
                if (Creature* thrall = epoch->FindNearestCreature(NPC_THRALL, 100.0f))
                {
                    add->SetReactState(REACT_AGGRESSIVE);
                    add->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC);
                    add->AI()->AttackStart(thrall);
                }
    }

private:
    uint8 currentWaveId;
    uint8 currentWaveCount;
    GuidVector summons;
};

class boss_epoch_hunter : public CreatureScript
{
public:
    boss_epoch_hunter() : CreatureScript("boss_epoch_hunter") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_epoch_hunterAI>(creature);
    }

    struct boss_epoch_hunterAI : public BossAI
    {
        boss_epoch_hunterAI(Creature* creature) : BossAI(creature, BOSS_EPOCH_HUNTER), addsDead(0) {}

        void InitializeAI() override
        {
            Reset();
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_PACIFIED);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_1), me->m_Events.CalculateTime(2000));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_RP_1:
                    Talk(SAY_ENTER1);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_2), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_RP_2:
                    Talk(SAY_ENTER2);
                    if (instance)
                        if (Creature* taretha = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_TARETHA)))
                        {
                            taretha->RemoveFlag(UNIT_NPC_FLAGS, UNIT_NPC_FLAG_GOSSIP);
                            taretha->SetStandState(UNIT_STAND_STATE_DEAD);
                        }
                    break;
                case ACTION_RP_3:
                    Talk(SAY_ENTER3);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_4), me->m_Events.CalculateTime(4000));
                    break;
                case ACTION_RP_4:
                    adds.SummonWave(me, adds.NextWave());
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RP_5), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_RP_5:
                    adds.FirstWaveAttack(me);
                    break;
            }
        }

        void SummonedCreatureDies(Creature* /*summon*/, Unit* /*killer*/) override
        {
            if (++addsDead == adds.GetCurrentWaveCount())
            {
                addsDead = 0;
                adds.SummonWave(me, adds.NextWave());
            }
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (instance && instance->GetData(TYPE_THRALL_EVENT) == IN_PROGRESS)
            {
                instance->SetData(TYPE_THRALL_PART4, DONE);
                instance->SetData(TYPE_THRALL_EVENT, DONE);

                if (Creature* thrall = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_THRALL)))
                    thrall->AI()->DoAction(12);
            }

            Talk(SAY_DEATH);

            _JustDied();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_SAND_BREATH, urand(8000, 16000));
            events.ScheduleEvent(EVENT_IMPENDING_DEATH, urand(10000, 15000));
            events.ScheduleEvent(EVENT_MAGIC_DISRUPTION_AURA, 500);
            events.ScheduleEvent(EVENT_WING_BUFFET, 40000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SAND_BREATH:
                    DoCastVictim(SPELL_SAND_BREATH);
                    Talk(SAY_BREATH);
                    events.ScheduleEvent(EVENT_SAND_BREATH, urand(10000, 20000));
                    break;
                case EVENT_IMPENDING_DEATH:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_IMPENDING_DEATH);
                    events.ScheduleEvent(EVENT_IMPENDING_DEATH, urand(25000, 30000));
                    break;
                case EVENT_MAGIC_DISRUPTION_AURA:
                    DoCast(me, SPELL_MAGIC_DISRUPTION_AURA);
                    events.ScheduleEvent(EVENT_MAGIC_DISRUPTION_AURA, 10000);
                    break;
                case EVENT_WING_BUFFET:
                    DoCast(SPELL_WING_BUFFET);
                    events.ScheduleEvent(EVENT_WING_BUFFET, urand(25000, 35000));
                    break;
            }
        }

        void OnDespawn() override
        {
            instance->SetData(TYPE_THRALL_PART4, NOT_STARTED);
            summons.DespawnAll();
        }

        void EnterEvadeMode() override
        {
            me->DespawnOrUnsummon(10000);
        }

    private:
        Adds adds;
        uint8 addsDead;
    };
};

void AddSC_boss_epoch_hunter()
{
    new boss_epoch_hunter();
}
