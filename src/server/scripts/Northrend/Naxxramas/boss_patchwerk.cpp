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
#include "naxxramas.h"
#include "CellVisitors.hpp"

const float PatchwerTrashPos[10][2] =
{
    { 3009.34f, -3233.66f },
    { 3011.24f, -3206.35f },
    { 3018.53f, -3177.66f },
    { 3029.58f, -3155.85f },
    { 3059.92f, -3120.46f },
    { 3080.26f, -3109.01f },
    { 3106.28f, -3103.13f },
    { 3082.64f, -3081.87f },
    { 3033.54f, -3112.71f },
    { 2996.36f, -3160.59f },
};

class boss_patchwerk : public CreatureScript
{
    public:
        boss_patchwerk() : CreatureScript("boss_patchwerk") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_PATCHWERK) { }

            enum
            {
                EVENT_BERSERK                                   = 1,
                EVENT_HATEFUL                                   = 2,
                EVENT_SLIME                                     = 3,
                EVENT_RESET_ANTISPAM                            = 4,

                SPELL_HATEFUL_STRIKE                            = 28308,
                SPELL_FRENZY                                    = 28131,
                SPELL_BERSERK                                   = 26662,
                SPELL_SLIME_BOLT                                = 32309,

                SAY_AGGRO                                       = 0,
                SAY_SLAY                                        = 1,
                SAY_DEATH                                       = 2,
                EMOTE_BERSERK                                   = 3,
                EMOTE_ENRAGE                                    = 4,

                ACHIEV_MAKE_QUICK_WERK_OF_HIM_STARTING_EVENT    = 10286,
            };

            bool enrage;
            bool slayAntiSpam;

            void Reset() override
            {
                _Reset();
                enrage = false;
                slayAntiSpam = false;
                me->SetNoCallAssistance(true);
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_MAKE_QUICK_WERK_OF_HIM_STARTING_EVENT);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void EnterEvadeMode() override
            {
                float x, y, z, ori;
                me->GetRespawnPosition(x, y, z, &ori);
                me->SetHomePosition(x, y, z, ori);
                BossAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_HATEFUL, 1000);
                events.ScheduleEvent(EVENT_BERSERK, 360000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_MAKE_QUICK_WERK_OF_HIM_STARTING_EVENT);

                for (uint8 i = 0; i < 10; ++i)
                {
                    std::list<Creature*> creatures;

                    CellCoord pair(Trinity::ComputeCellCoord(PatchwerTrashPos[i][0], PatchwerTrashPos[i][1]));
                    Cell cell(pair);
                    cell.SetNoCreate();

                    Trinity::AllFriendlyCreaturesInGrid creature_check(me, true);
                    Trinity::CreatureListSearcher<Trinity::AllFriendlyCreaturesInGrid> creature_searcher(me, creatures, creature_check);
                    Trinity::VisitCell(cell, pair, Trinity::makeGridVisitor(creature_searcher), *(me->GetMap()), *me, 30.f);

                    for (auto creature : creatures)
                        if (!creature->IsInCombat() && creature->GetExactDist2dSq(PatchwerTrashPos[i][0], PatchwerTrashPos[i][1]) < 900.f)
                            creature->SetInCombatWithZone();
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (!enrage && HealthBelowPct(10))
                {
                    enrage = true;
                    Talk(EMOTE_ENRAGE);
                    DoCast(me, SPELL_FRENZY, true);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HATEFUL:
                            {
                                //Cast Hateful strike on the player with the highest
                                //amount of HP within melee distance
                                uint32 maxtHealth = 0;
                                Unit* target = NULL;

                                auto const& threatlist = me->getThreatManager().getThreatList();

                                for (auto ref : threatlist)
                                {
                                    Unit* currTarget = ObjectAccessor::GetUnit((*me), ref->getUnitGuid());

                                    if (currTarget && currTarget->IsAlive() && currTarget != me->GetVictim() && currTarget->GetHealth() > maxtHealth && me->IsWithinMeleeRange(currTarget) && currTarget->GetTypeId() == TYPEID_PLAYER)
                                    {
                                        maxtHealth = currTarget->GetHealth();
                                        target = currTarget;
                                    }
                                }

                                if (!target)
                                    target = me->GetVictim();

                                DoCast(target, SPELL_HATEFUL_STRIKE, true);
                                events.ScheduleEvent(EVENT_HATEFUL, 1000);
                            }
                            break;
                        case EVENT_BERSERK:
                            Talk(EMOTE_BERSERK);
                            DoCast(me, SPELL_BERSERK, true);
                            events.ScheduleEvent(EVENT_SLIME, 2000);
                            break;
                        case EVENT_SLIME:
                            DoCastVictim(SPELL_SLIME_BOLT, true);
                            events.ScheduleEvent(EVENT_SLIME, 2000);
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

void AddSC_boss_patchwerk()
{
    new boss_patchwerk();
}
