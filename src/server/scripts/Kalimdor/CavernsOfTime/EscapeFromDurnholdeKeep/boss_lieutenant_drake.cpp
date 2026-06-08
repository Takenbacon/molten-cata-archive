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

/*######
## go_barrel_old_hillsbrad
######*/

class go_barrel_old_hillsbrad : public GameObjectScript
{
public:
    go_barrel_old_hillsbrad() : GameObjectScript("go_barrel_old_hillsbrad") { }

    bool OnGossipHello(Player* /*player*/, GameObject* go) override
    {
        if (InstanceScript* instance = go->GetInstanceScript())
        {
            if (instance->GetData(TYPE_BARREL_DIVERSION) == DONE)
                return false;

            instance->SetData(TYPE_BARREL_DIVERSION, IN_PROGRESS);
        }

        return false;
    }
};

/*######
## boss_lieutenant_drake
######*/

enum LieutenantDrake
{
    SAY_ENTER                   = 0,
    SAY_AGGRO                   = 1,
    SAY_SLAY                    = 2,
    SAY_MORTAL                  = 3,
    SAY_SHOUT                   = 4,
    SAY_DEATH                   = 5,

    SPELL_WHIRLWIND             = 31909,
    SPELL_HAMSTRING             = 9080,
    SPELL_MORTAL_STRIKE         = 31911,
    SPELL_FRIGHTENING_SHOUT     = 33789,
    SPELL_EXPLODING_SHOT        = 33792,

    EVENT_WHIRLIND              = 0,
    EVENT_HAMSTRING             = 1,
    EVENT_MORTAL_STRIKE         = 2,
    EVENT_FRIGHTENING_SHOUT     = 3,
    EVENT_EXPLODING_SHOT        = 4,

    ACTION_REACHED_STAIRS       = 0,
    ACTION_REACHED_BOTTOM       = 1
};

Position const stairPos = { 2128.15f, 71.1318f, 64.4165f, 0.0f };

class boss_lieutenant_drake : public CreatureScript
{
public:
    boss_lieutenant_drake() : CreatureScript("boss_lieutenant_drake") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_lieutenant_drakeAI(creature);
    }

    struct boss_lieutenant_drakeAI : public BossAI
    {
        boss_lieutenant_drakeAI(Creature* creature) : BossAI(creature, BOSS_DRAKE) { }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            me->GetMotionMaster()->MoveSplinePoint(stairPos, 0.0f, false);
            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_STAIRS), me->m_Events.CalculateTime(me->GetSplineDuration()));
        }

        void DoAction(int32 action) override
        {
            switch (action)
            {
                case ACTION_REACHED_STAIRS:
                    Talk(SAY_ENTER);
                    me->SetHomePosition(me->GetPosition());
                    if (!me->IsInCombat())
                    {
                        me->GetMotionMaster()->MoveSplinePath(1);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_BOTTOM), me->m_Events.CalculateTime(me->GetSplineDuration()));
                    }
                    break;
                case ACTION_REACHED_BOTTOM:
                    me->SetHomePosition(me->GetPosition());
                    if (!me->IsInCombat())
                        me->GetMotionMaster()->MoveSplinePath(2, false, true, 0.0f, true);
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
            _JustDied();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_WHIRLIND, 20000);
            events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, 30000);
            events.ScheduleEvent(EVENT_MORTAL_STRIKE, 15000);
            events.ScheduleEvent(EVENT_HAMSTRING, 10000);
            events.ScheduleEvent(EVENT_EXPLODING_SHOT, 25000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_WHIRLIND:
                    DoCastVictim(SPELL_WHIRLWIND);
                    events.ScheduleEvent(EVENT_WHIRLIND, urand(20000, 25000));
                    break;
                case EVENT_FRIGHTENING_SHOUT:
                    Talk(SAY_SHOUT);
                    DoCastVictim(SPELL_FRIGHTENING_SHOUT);
                    events.ScheduleEvent(EVENT_FRIGHTENING_SHOUT, urand(25000, 35000));
                    break;
                case EVENT_MORTAL_STRIKE:
                    Talk(SAY_MORTAL);
                    DoCastVictim(SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, urand(20000, 30000));
                    break;
                case EVENT_HAMSTRING:
                    DoCast(SPELL_HAMSTRING);
                    events.ScheduleEvent(EVENT_HAMSTRING, urand(15000, 20000));
                    break;
                case EVENT_EXPLODING_SHOT:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM), SPELL_EXPLODING_SHOT);
                    events.ScheduleEvent(EVENT_HAMSTRING, urand(15000, 25000));
                    break;
            }
        }
    };
};

void AddSC_boss_lieutenant_drake()
{
    new go_barrel_old_hillsbrad();
    new boss_lieutenant_drake();
}
