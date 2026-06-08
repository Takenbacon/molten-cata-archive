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
#include "karazhan.h"

class boss_curator : public CreatureScript
{
    public:
        boss_curator() : CreatureScript("boss_curator") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetKarazhanAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_CURATOR) { }

            enum
            {
                EVENT_SUMMON_ASTRAL_FLARE   = 1,
                EVENT_HATEFUL_BOLT          = 2,
                EVENT_RESET_ANTISPAM        = 3,

                ACTION_BERSERK              = 1,

                SAY_AGGRO                   = 0,
                SAY_SUMMON                  = 1,
                SAY_EVOCATE                 = 2,
                SAY_ENRAGE                  = 3,
                SAY_KILL                    = 4,
                SAY_DEATH                   = 5,

                SPELL_ASTRAL_FLARE_PASSIVE  = 30234,
                SPELL_HATEFUL_BOLT          = 30383,
                SPELL_EVOCATION             = 30254,
                SPELL_ARCANE_INFUSION       = 30403,
                SPELL_BERSERK               = 26662,

                NPC_ASTRAL_FLARE            = 17096,
            };

            bool enrage;
            bool slayAntiSpam;

            void InitializeAI()
            {
                me->ApplySpellImmune(0, IMMUNITY_DAMAGE, SPELL_SCHOOL_MASK_ARCANE, true);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                enrage = false;
                slayAntiSpam = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BERSERK)
                    DoCast(me, SPELL_BERSERK, true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_SUMMON_ASTRAL_FLARE, 10000);
                events.ScheduleEvent(EVENT_HATEFUL_BOLT, 15000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(720000), true, DEFAULT_BASIC_EVENT_ID);
            }


            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_KILL);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (!enrage && HealthBelowPct(20))
                {
                    enrage = true;
                    Talk(SAY_ENRAGE);
                    DoCast(me, SPELL_ARCANE_INFUSION);
                    events.CancelEvent(EVENT_SUMMON_ASTRAL_FLARE);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SUMMON_ASTRAL_FLARE:
                            {
                                Position pos = me->GetRandomNearPosition(frand(0.0f, 10.0f));

                                if (Creature* flare = me->SummonCreature(NPC_ASTRAL_FLARE, pos))
                                {
                                    flare->SetReactState(REACT_PASSIVE);
                                    flare->CastSpell(flare, SPELL_ASTRAL_FLARE_PASSIVE, true);
                                }

                                // Reduce Mana by 10% of max health
                                if (int32 mana = me->GetMaxPower(POWER_MANA))
                                {
                                    mana /= 10;
                                    me->ModifyPower(POWER_MANA, -mana);

                                    //if this get's us below 10%, then we evocate (the 10th should be summoned now)
                                    if (me->GetPower(POWER_MANA) * 100 / me->GetMaxPower(POWER_MANA) < 10)
                                    {
                                        Talk(SAY_EVOCATE);
                                        DoCast(me, SPELL_EVOCATION);
                                    }
                                    else if (urand(0, 1))
                                        Talk(SAY_SUMMON);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_ASTRAL_FLARE, 10000);
                            }
                            break;
                        case EVENT_HATEFUL_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 1))
                                    DoCast(target, SPELL_HATEFUL_BOLT);

                                events.ScheduleEvent(EVENT_HATEFUL_BOLT, enrage ? 7000 : 15000);
                            }
                            break;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_curator()
{
    new boss_curator();
}
