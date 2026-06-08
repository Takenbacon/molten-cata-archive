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

/*######################
# boss_captain_skarloc #
#######################*/

enum CaptainSkarloc
{
    NPC_MOUNT                   = 18798,
    NPC_THRALL                  = 17876,
    NPC_WARDEN                  = 17833,
    NPC_VETERAN                 = 17860,

    SAY_ENTER                   = 0,
    SAY_TAUNT1                  = 1,
    SAY_TAUNT2                  = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4,

    EVENT_RANDOM_TAUNT          = 0,

    SPELL_HOLY_LIGHT            = 29427,
    SPELL_CLEANSE               = 29380,
    SPELL_HAMMER_OF_JUSTICE     = 13005,
    SPELL_HOLY_SHIELD           = 31904,
    SPELL_DEVOTION_AURA         = 8258,
    SPELL_CONSECRATION          = 38385,

    EVENT_HOLY_LIGHT            = 1,
    EVENT_CLEANSE               = 2,
    EVENT_HAMMER_OF_JUSTICE     = 3,
    EVENT_HOLY_SHIELD           = 4,
    EVENT_DEVOTION_AURA         = 5,
    EVENT_CONSECRATION          = 6,

    ACTION_STOP_1               = 0,
    ACTION_STOP_2               = 1,
    ACTION_START_FIGHT          = 2
};

Position const pos[2] =
{
    { 2049.7795f, 252.3905f, 62.8714f, 5.2308f },
    { 2064.8596f, 227.5884f, 64.6157f, 5.3814f }
};

Position const summonPos[2] =
{
    { 2031.5714f, 271.4562f, 63.7571f, 5.3814f },
    { 2036.9212f, 275.2313f, 63.6501f, 5.3814f }
};

class boss_captain_skarloc : public CreatureScript
{
public:
    boss_captain_skarloc() : CreatureScript("boss_captain_skarloc") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_captain_skarlocAI>(creature);
    }

    struct boss_captain_skarlocAI : public BossAI
    {
        boss_captain_skarlocAI(Creature* creature) : BossAI(creature, BOSS_SKARLOC)
        {
            Initialize();
        }

        void Initialize()
        {
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            me->SetReactState(REACT_PASSIVE);
            me->GetMotionMaster()->MoveSplinePoint(pos[0], 0.0f, false);
            me->SetWalk(true);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STOP_1), me->m_Events.CalculateTime(me->GetSplineDuration()));

            if (Creature* add = me->SummonCreature(NPC_VETERAN, summonPos[0], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
            {
                add->GetMotionMaster()->MoveFollow(me, PET_FOLLOW_DIST, 4.186f);
                add->SetReactState(REACT_PASSIVE);
                add->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            }

            if (Creature* add = me->SummonCreature(NPC_WARDEN, summonPos[1], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30000))
            {
                add->GetMotionMaster()->MoveFollow(me, PET_FOLLOW_DIST, 2.093f);
                add->SetReactState(REACT_PASSIVE);
                add->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
            }
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_STOP_1:
                    me->Dismount();

                    if (Creature* thrall = me->FindNearestCreature(NPC_THRALL, 100.0f))
                        if (Creature* horse = thrall->SummonCreature(NPC_MOUNT, me->GetPosition()))
                            horse->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                    me->GetMotionMaster()->MoveSplinePoint(pos[1]);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_STOP_2), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    break;
                case ACTION_STOP_2:
                    Talk(SAY_ENTER);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_FIGHT), me->m_Events.CalculateTime(10000));
                    break;
                case ACTION_START_FIGHT:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_AGGRESSIVE);

                    if (Creature* thrall = me->FindNearestCreature(NPC_THRALL, 20.0f))
                    {
                        AttackStart(thrall);

                        if (Creature* add = me->FindNearestCreature(NPC_VETERAN, 10.0f))
                        {
                            add->SetReactState(REACT_AGGRESSIVE);
                            add->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
                            add->AI()->AttackStart(thrall);
                        }

                        if (Creature* add = me->FindNearestCreature(NPC_WARDEN, 10.0f))
                        {
                            add->SetReactState(REACT_AGGRESSIVE);
                            add->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NON_ATTACKABLE);
                            add->AI()->AttackStart(thrall);
                        }
                    }
                    break;
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            DoCast(me, SPELL_DEVOTION_AURA);

            events.ScheduleEvent(EVENT_RANDOM_TAUNT, 20000);

            events.ScheduleEvent(EVENT_HOLY_LIGHT, urand(20000, 30000));
            events.ScheduleEvent(EVENT_CLEANSE, 10000);
            events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, urand(20000, 25000));
            events.ScheduleEvent(EVENT_HOLY_SHIELD, 20000);
            events.ScheduleEvent(EVENT_DEVOTION_AURA, urand(45000, 55000));
            events.ScheduleEvent(EVENT_CONSECRATION, 8000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_RANDOM_TAUNT:
                    Talk(urand(SAY_TAUNT1, SAY_TAUNT2));
                    events.ScheduleEvent(EVENT_RANDOM_TAUNT, 20000);
                    break;
                case EVENT_HOLY_LIGHT:
                    if (HealthBelowPct(50))
                    {
                        DoCast(me, SPELL_HOLY_LIGHT);
                        events.ScheduleEvent(EVENT_HOLY_LIGHT, 30000);
                    }
                    else if (Unit* friendly = DoSelectLowestHpFriendly(40.0f))
                    {
                        DoCast(friendly, SPELL_HOLY_LIGHT);
                        events.ScheduleEvent(EVENT_HOLY_LIGHT, 20000);
                    }
                    else
                        events.ScheduleEvent(EVENT_HOLY_LIGHT, 15000);
                    break;
                case EVENT_CLEANSE:
                    if (urand(0, 1) && DoSelectLowestHpFriendly(30.0f))
                        DoCast(DoSelectLowestHpFriendly(30.0f), SPELL_CLEANSE);
                    else
                        DoCast(me, SPELL_CLEANSE);
                    events.ScheduleEvent(EVENT_CLEANSE, 10000);
                    break;
                case EVENT_HAMMER_OF_JUSTICE:
                    DoCastVictim(SPELL_HAMMER_OF_JUSTICE);
                    events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 30000);
                    break;
                case EVENT_HOLY_SHIELD:
                    DoCast(me, SPELL_HOLY_SHIELD);
                    events.ScheduleEvent(EVENT_HOLY_SHIELD, 45000);
                    break;
                case EVENT_DEVOTION_AURA:
                    if (!me->HasAura(SPELL_DEVOTION_AURA))
                        DoCast(SPELL_DEVOTION_AURA);
                    events.ScheduleEvent(EVENT_DEVOTION_AURA, urand(45000, 55000));
                    break;
                case EVENT_CONSECRATION:
                    DoCast(SPELL_CONSECRATION);
                    events.ScheduleEvent(EVENT_CONSECRATION, 10000);
                    break;
            }
        }

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            instance->SetData(TYPE_THRALL_PART1, DONE);

            _JustDied();
        }

        void JustSummoned(Creature* summon) override { }
    };
};

void AddSC_boss_captain_skarloc()
{
    new boss_captain_skarloc();
}
