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
#include "the_underbog.h"

enum Ghazan
{
    SAY_ENRAGE                  = 0,

    SPELL_THRASH                = 3417,
    SPELL_ACID_SPIT             = 34290,
    SPELL_ACID_BREATH           = 34268,
    SPELL_TAIL_SWEEP            = 34267,
    SPELL_TAIL_SWEEP_H          = 38737,
    SPELL_ENRAGE                = 15716,

    EVENT_ACID_SPIT             = 0,
    EVENT_ACID_BREATH           = 1,
    EVENT_TAIL_SWEEP            = 2
};

class boss_ghazzan : public CreatureScript
{
public:
    boss_ghazzan() : CreatureScript("boss_ghazzan") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_script_impl(creature);
    }

    struct boss_script_impl : public BossAI
    {
        boss_script_impl(Creature* creature) : BossAI(creature, DATA_GHAZAN)
        {
            bEnraged = false;
        }

        bool bEnraged;

        void Reset() override
        {
            if (!me->HasAura(SPELL_THRASH))
                DoCast(SPELL_THRASH);

            bEnraged = false;

            _Reset();
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/)
        {
            if (!bEnraged && me->HealthBelowPctDamaged(20, damage))
            {
                Talk(SAY_ENRAGE);
                DoCast(SPELL_ENRAGE);
                bEnraged = true;
            }
        }

        void EnterCombat(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_ACID_SPIT, 1000);
            events.ScheduleEvent(EVENT_ACID_BREATH, 3000);
            events.ScheduleEvent(EVENT_TAIL_SWEEP, 8000);

            _EnterCombat();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_ACID_SPIT:
                    DoCast(SPELL_ACID_SPIT);
                    events.ScheduleEvent(EVENT_ACID_SPIT, 8000);
                    break;
                case EVENT_ACID_BREATH:
                    DoCast(SPELL_ACID_BREATH);
                    events.ScheduleEvent(EVENT_ACID_BREATH, urand(5000, 7000));
                    break;
                case EVENT_TAIL_SWEEP:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        DoCast(target, IsHeroic() ? SPELL_TAIL_SWEEP_H : SPELL_TAIL_SWEEP);
                    events.ScheduleEvent(EVENT_TAIL_SWEEP, 12000);
                    break;
            }
        }
    };
};

void AddSC_boss_ghazan()
{
    new boss_ghazzan();
}