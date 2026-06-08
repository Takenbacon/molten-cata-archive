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
#include "steam_vault.h"

enum NagaDistiller
{
    SAY_INTRO                   = 0,
    SAY_REGEN                   = 1,
    SAY_AGGRO                   = 2,
    SAY_SLAY                    = 3,
    SAY_DEATH                   = 4,

    SPELL_SPELL_REFLECTION      = 31534,
    SPELL_IMPALE                = 39061,
    SPELL_HEAD_CRACK            = 35161,
    SPELL_WARLORDS_RAGE         = 37081,
    SPELL_WARLORDS_RAGE_NAGA    = 31543,

    EVENT_SPELL_REFLECTION      = 0,
    EVENT_IMPLATE               = 1,
    EVENT_HEAD_CRACK            = 2,
    EVENT_WARLORDS_RAGE         = 3
};

class npc_naga_distiller : public CreatureScript
{
public:
    npc_naga_distiller() : CreatureScript("npc_naga_distiller") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<npc_naga_distillerAI>(creature);
    }

    struct npc_naga_distillerAI : public ScriptedAI
    {
        npc_naga_distillerAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
        }

        void StartRageGen(Unit* /*caster*/)
        {
            me->SetFullHealth();
            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
            DoCast(me, SPELL_WARLORDS_RAGE_NAGA, true);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Creature* warlord = me->FindNearestCreature(NPC_WARLORD_KALITHRESH, 100.0f))
                warlord->RemoveAurasDueToSpell(SPELL_WARLORDS_RAGE);
        }
    };
};

class boss_warlord_kalithresh : public CreatureScript
{
public:
    boss_warlord_kalithresh() : CreatureScript("boss_warlord_kalithresh") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return GetInstanceAI<boss_warlord_kalithreshAI>(creature);
    }

    struct boss_warlord_kalithreshAI : public BossAI
    {
        boss_warlord_kalithreshAI(Creature* creature) : BossAI(creature, DATA_WARLORD_KALITHRESH)
        {
            bEnrage = false;
        }

        void EnterCombat(Unit* /*who*/) override
        {
            Talk(SAY_AGGRO);

            events.ScheduleEvent(EVENT_SPELL_REFLECTION, 10000);
            events.ScheduleEvent(EVENT_IMPLATE, urand(7000, 14000));
            events.ScheduleEvent(EVENT_HEAD_CRACK, urand(5000, 15000));
            events.ScheduleEvent(EVENT_WARLORDS_RAGE, 45000);
            bEnrage = false;

            _EnterCombat();
        }

        bool bEnrage;

        void KilledUnit(Unit* /*victim*/) override
        {
            Talk(SAY_SLAY);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);

            _JustDied();
        }

        void ExecuteEvent(uint32 eventId) override
        {
            switch (eventId)
            {
                case EVENT_SPELL_REFLECTION:
                    DoCast(me, SPELL_SPELL_REFLECTION);
                    events.ScheduleEvent(EVENT_SPELL_REFLECTION, urand(15000, 25000));
                    break;
                case EVENT_IMPLATE:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                        DoCast(target, SPELL_IMPALE);
                    events.ScheduleEvent(EVENT_SPELL_REFLECTION, urand(10000, 15000));
                    break;
                case EVENT_HEAD_CRACK:
                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 5.0f, true))
                        DoCast(target, SPELL_HEAD_CRACK);
                    events.ScheduleEvent(EVENT_SPELL_REFLECTION, urand(20000, 25000));
                    break;
                case EVENT_WARLORDS_RAGE:
                    if (Creature* distiller = me->FindNearestCreature(17954, 100.0f))
                    {
                        Talk(SAY_REGEN);
                        me->AddAura(SPELL_WARLORDS_RAGE, me);
                        ENSURE_AI(npc_naga_distiller::npc_naga_distillerAI, distiller->AI())->StartRageGen(me);
                    }
                    events.ScheduleEvent(EVENT_WARLORDS_RAGE, 57000);
                    break;
            }
        }
    };
};

void AddSC_boss_warlord_kalithresh()
{
    new npc_naga_distiller();
    new boss_warlord_kalithresh();
}