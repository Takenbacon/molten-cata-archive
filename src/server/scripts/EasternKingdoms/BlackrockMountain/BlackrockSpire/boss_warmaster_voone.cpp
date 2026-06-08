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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "blackrock_spire.h"

enum Spells
{
    SPELL_SNAPKICK          = 15618,
    SPELL_CLEAVE            = 15284,
    SPELL_UPPERCUT          = 10966,
    SPELL_MORTALSTRIKE      = 16856,
    SPELL_PUMMEL            = 15615,
    SPELL_THROWAXE          = 16075,
    SPELL_THRASH            = 3417
};

enum Events
{
    EVENT_SNAP_KICK         = 1,
    EVENT_CLEAVE            = 2,
    EVENT_UPPERCUT          = 3,
    EVENT_MORTAL_STRIKE     = 4,
    EVENT_PUMMEL            = 5,
    EVENT_THROW_AXE         = 6,
    EVENT_THRASH            = 7
};

class boss_warmaster_voone : public CreatureScript
{
public:
    boss_warmaster_voone() : CreatureScript("boss_warmaster_voone") { }

    struct boss_warmastervooneAI : public BossAI
    {
        boss_warmastervooneAI(Creature* creature) : BossAI(creature, DATA_WARMASTER_VOONE) { }

        void Reset() override
        {
            _Reset();
            me->RemoveAurasDueToSpell(SPELL_THRASH);
            Phase = 0;
        }

        uint16 Phase;

        void EnterCombat(Unit* /*who*/) override
        {
            _EnterCombat();
            events.ScheduleEvent(EVENT_THROW_AXE, 10 * IN_MILLISECONDS);
            DoCast(me, SPELL_THRASH);
            Phase = 1;
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (Phase)
            {
                if (HealthAbovePct(40) && HealthBelowPct(65) && Phase == 1)
                {
                    Phase++;
                    me->RemoveAurasDueToSpell(SPELL_THRASH);
                    events.Reset();
                    events.ScheduleEvent(EVENT_CLEAVE, 12 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, 8 * IN_MILLISECONDS);
                }
                else if (HealthBelowPct(40) && Phase == 2)
                {
                    Phase++;
                    events.Reset();
                    events.ScheduleEvent(EVENT_PUMMEL, 16 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_SNAP_KICK, 8 * IN_MILLISECONDS);
                    events.ScheduleEvent(EVENT_UPPERCUT, 5 * IN_MILLISECONDS);
                }
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_THROW_AXE:
                    if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 1))
                        DoCast(victim, SPELL_THROWAXE);
                    if (Phase == 1)
                        events.ScheduleEvent(EVENT_THROW_AXE, 10 * IN_MILLISECONDS);
                    break;
                }
                switch (eventId)
                {
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    if (Phase == 2)
                        events.ScheduleEvent(EVENT_CLEAVE, 12 * IN_MILLISECONDS);
                    break;
                case EVENT_MORTAL_STRIKE:
                    DoCastVictim(SPELL_MORTALSTRIKE);
                    if (Phase == 2)
                        events.ScheduleEvent(EVENT_MORTAL_STRIKE, 10 * IN_MILLISECONDS);
                    break;
                }
                switch (eventId)
                {
                case EVENT_SNAP_KICK:
                    DoCastVictim(SPELL_SNAPKICK);
                    if (Phase == 3)
                        events.ScheduleEvent(EVENT_SNAP_KICK, 6 * IN_MILLISECONDS);
                    break;
                case EVENT_UPPERCUT:
                    DoCastVictim(SPELL_UPPERCUT);
                    if (Phase == 3)
                        events.ScheduleEvent(EVENT_UPPERCUT, 14 * IN_MILLISECONDS);
                    break;
                case EVENT_PUMMEL:
                    DoCastVictim(SPELL_PUMMEL);
                    if (Phase == 3)
                        events.ScheduleEvent(EVENT_PUMMEL, 16 * IN_MILLISECONDS);
                    break;
                }
            }
            DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_warmastervooneAI(creature);
    }
};

void AddSC_boss_warmastervoone()
{
    new boss_warmaster_voone();
}
