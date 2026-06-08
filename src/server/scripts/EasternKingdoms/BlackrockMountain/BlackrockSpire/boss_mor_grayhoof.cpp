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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "blackrock_spire.h"

enum Spells
{
    // Humanoid
    SPELL_HURRICANE             = 27530,
    SPELL_MOONFIRE              = 27737,
    SPELL_HEALING_TOUCH         = 27527,
    SPELL_REJUVENATION          = 27532,
    // Bear
    SPELL_BEAR_FORM             = 27543,
    SPELL_DEMORALIZING_ROAR     = 27551,
    // Cat
    SPELL_CAT_FORM              = 27545,
    SPELL_SHRED                 = 27555,
    // Faerie Dragon
    SPELL_FAERIE_DRAGON_FORM    = 27546,
    SPELL_REFLECTION            = 27564,
    SPELL_CHAIN_LIGHTNING       = 27567
};

enum Events
{
    // Humanoid
    EVENT_HURRICANE             = 1,
    EVENT_MOONFIRE              = 2,
    EVENT_HEALING_TOUCH         = 3,
    EVENT_REJUVENATION          = 4,
    // Bear
    EVENT_BEAR_FORM             = 5,
    EVENT_DEMORALIZING_ROAR     = 6,
    // Cat
    EVENT_CAT_FORM              = 7,
    EVENT_SHRED                 = 8,
    // Faerie Dragon
    EVENT_FAERIE_DRAGON_FORM    = 9,
    EVENT_REFLECTION            = 10,
    EVENT_CHAIN_LIGHTNING       = 11,
    // Else
    EVENT_SUMMONED              = 12,
    EVENT_HUMAN                 = 13
};

enum Quotes
{
    TALK_SUMMONED               = 0,
    TALK_DEATH                  = 1
};

enum Forms
{
    HUMAN_FORM                  = 1,
    BEAR_FORM                   = 2,
    HUMAN_FORM2                 = 3,
    CAT_FORM                    = 4,
    HUMAN_FORM3                 = 5,
    FAERIE_FORM                 = 6
};

class boss_mor_grayhoof : public CreatureScript
{
public:
    boss_mor_grayhoof() : CreatureScript("boss_mor_grayhoof") { }

    struct boss_mor_grayhoofAI : public CreatureAI
    {
        boss_mor_grayhoofAI(Creature* creature) : CreatureAI(creature) {}

        EventMap events;
        uint16 Form;

        void Reset() override
        {
            events.Reset();
            Form = 0;
        }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            Talk(TALK_SUMMONED);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
            events.ScheduleEvent(EVENT_SUMMONED, 5000);
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Form = HUMAN_FORM;
            events.ScheduleEvent(EVENT_HURRICANE, 10000);
            events.ScheduleEvent(EVENT_MOONFIRE, urand(5000, 7000));
            events.ScheduleEvent(EVENT_REJUVENATION, 12000);
            events.ScheduleEvent(EVENT_HEALING_TOUCH, 25000);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(TALK_DEATH);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (me->HealthBelowPct(75) && me->HealthAbovePct(50) && Form == HUMAN_FORM)
            {
                DoCast(me, SPELL_BEAR_FORM);
                Form = BEAR_FORM;
                events.ScheduleEvent(EVENT_DEMORALIZING_ROAR, 1000);
                events.ScheduleEvent(EVENT_HUMAN, 10500);
            }

            if (me->HealthBelowPct(50) && me->HealthAbovePct(25) && Form == HUMAN_FORM2)
            {
                DoCast(me, SPELL_CAT_FORM);
                Form = CAT_FORM;
                events.ScheduleEvent(EVENT_SHRED, 500);
                events.ScheduleEvent(EVENT_HUMAN, 10500);
            }

            if (me->HealthBelowPct(25) && Form == HUMAN_FORM3)
            {
                DoCast(me, SPELL_FAERIE_DRAGON_FORM);
                Form = FAERIE_FORM;
                events.ScheduleEvent(EVENT_REFLECTION, urand(5000, 7000));
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 3000);
            }

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_SUMMONED:
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_PACIFIED);
                    if (Unit* Target = SelectTarget(SELECT_TARGET_NEAREST))
                        me->AI()->AttackStart(Target);
                    break;
                case EVENT_HUMAN:
                    Form++;
                    events.ScheduleEvent(EVENT_HURRICANE, 8000);
                    events.ScheduleEvent(EVENT_MOONFIRE, urand(3000, 7000));
                    events.ScheduleEvent(EVENT_REJUVENATION, 2000);
                    events.ScheduleEvent(EVENT_HEALING_TOUCH, 5000);
                    break;
                case EVENT_HURRICANE:
                    DoCastVictim(SPELL_HURRICANE);
                    if (Form == HUMAN_FORM)
                        events.ScheduleEvent(EVENT_HURRICANE, 25000);
                    break;
                case EVENT_MOONFIRE:
                    DoCast(SelectTarget(SELECT_TARGET_RANDOM, 1), SPELL_MOONFIRE);
                    if (Form == HUMAN_FORM)
                        events.ScheduleEvent(EVENT_MOONFIRE, urand(3000, 7000));
                    break;
                case EVENT_REJUVENATION:
                    DoCast(me, SPELL_REJUVENATION);
                    if (Form == HUMAN_FORM)
                        events.ScheduleEvent(EVENT_REJUVENATION, urand(15000, 17000));
                    break;
                case EVENT_HEALING_TOUCH:
                    DoCast(me, SPELL_HEALING_TOUCH);
                    if (Form == HUMAN_FORM)
                        events.ScheduleEvent(EVENT_HEALING_TOUCH, 25000);
                    break;
                case EVENT_DEMORALIZING_ROAR:
                    DoCastVictim(SPELL_DEMORALIZING_ROAR);
                    break;
                case EVENT_SHRED:
                    DoCastVictim(SPELL_SHRED);
                    break;
                case EVENT_REFLECTION:
                    DoCast(me, SPELL_REFLECTION);
                    events.ScheduleEvent(EVENT_REFLECTION, urand(15000, 17000));
                    break;
                case EVENT_CHAIN_LIGHTNING:
                    DoCastVictim(SPELL_CHAIN_LIGHTNING);
                    events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(9000, 12000));
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_mor_grayhoofAI(creature);
    }
};

void AddSC_boss_mor_grayhoof()
{
    new boss_mor_grayhoof();
}
