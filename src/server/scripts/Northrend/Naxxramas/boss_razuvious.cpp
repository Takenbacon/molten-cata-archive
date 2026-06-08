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

enum
{
    ACTION_START_FIGHT  = -1,
};

const Position UnderstudySP[4]=
{
    { 2778.56f, -3113.73f, 267.684f, 5.28023f },
    { 2782.44f, -3088.03f, 267.684f, 0.75476f },
    { 2758.05f, -3110.93f, 267.685f, 3.92419f },
    { 2762.24f, -3084.86f, 267.685f, 2.12327f },
};

class boss_razuvious : public CreatureScript
{
    public:
        boss_razuvious() : CreatureScript("boss_razuvious") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new boss_razuviousAI(creature);
        }

        struct boss_razuviousAI : public BossAI
        {
            boss_razuviousAI(Creature* creature) : BossAI(creature, BOSS_RAZUVIOUS) { }

            enum
            {
                EVENT_STRIKE                = 1,
                EVENT_SHOUT                 = 2,
                EVENT_KNIFE                 = 3,
                EVENT_COMMAND               = 4,
                EVENT_RESET_ANTISPAM        = 5,

                SPELL_UNBALANCING_STRIKE    = 26613,
                SPELL_DISRUPTING_SHOUT      = 29107,
                SPELL_JAGGED_KNIFE          = 55550,
                SPELL_HOPELESS              = 29125,

                SAY_AGGRO                   = 1,
                SAY_SLAY                    = 2,
                SAY_COMMAND                 = 3,
                SAY_DEATH                   = 4,
            };

            GuidList minionsGUID;
            bool slayAntiSpam;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                slayAntiSpam = false;
                DespawnCreatureContainer(minionsGUID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                if (me->IsAlive())
                    for (uint8 i = 0; i < RAID_MODE(2, 4); ++i)
                        if (Creature* minion = me->SummonCreature(NPC_DK_UNDERSTUDY, UnderstudySP[i]))
                            minionsGUID.push_back(minion->GetGUID());
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_START_FIGHT && !me->IsInCombat())
                    me->SetInCombatWithZone();
            }

            void JustSummoned(Creature* /*summoned*/) override { }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_STRIKE, 30000);
                events.ScheduleEvent(EVENT_SHOUT, 25000);
                events.ScheduleEvent(EVENT_COMMAND, 40000);
                events.ScheduleEvent(EVENT_KNIFE, 10000);

                for (auto guid : minionsGUID)
                    if (Creature* minion = ObjectAccessor::GetCreature(*me, guid))
                        if (!minion->IsInCombat())
                            minion->SetInCombatWithZone();

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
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
                me->CastSpell(me, SPELL_HOPELESS, true);
                me->SetLootRecipient(instance->GetValidLootRecipient());
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_STRIKE:
                            DoCastVictim(SPELL_UNBALANCING_STRIKE);
                            events.ScheduleEvent(EVENT_STRIKE, 30000);
                            return;
                        case EVENT_SHOUT:
                            DoCastAOE(SPELL_DISRUPTING_SHOUT);
                            events.ScheduleEvent(EVENT_SHOUT, 25000);
                            return;
                        case EVENT_KNIFE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f))
                                    DoCast(target, SPELL_JAGGED_KNIFE);

                                events.ScheduleEvent(EVENT_KNIFE, 10000);
                            }
                            return;
                        case EVENT_COMMAND:
                            Talk(SAY_COMMAND);
                            events.ScheduleEvent(EVENT_COMMAND, 40000);
                            return;
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_razuvious_death_knight_understudy : public CreatureScript
{
    public:
        npc_razuvious_death_knight_understudy() : CreatureScript("npc_razuvious_death_knight_understudy") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                SPELL_BLOOD_STRIKE = 61696,
                SPELL_BONE_BARRIER = 29061,

                EVENT_BLOOD_STRIKE = 1,
                EVENT_BONE_BARRIER = 2,
            };

            InstanceScript* instance;
            EventMap events;

            void Reset()
            {
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void OnDespawn() override
            {
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void EnterCombat(Unit* /*who*/)
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_START_FIGHT);

                events.ScheduleEvent(EVENT_BLOOD_STRIKE, urand(5000, 10000));
                events.ScheduleEvent(EVENT_BONE_BARRIER, urand(7000, 14000));
                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 2);
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BLOOD_STRIKE:
                            DoCastVictim(SPELL_BLOOD_STRIKE);
                            events.ScheduleEvent(EVENT_BLOOD_STRIKE, urand(4000, 8000));
                            break;
                        case EVENT_BONE_BARRIER:
                            DoCast(SPELL_BONE_BARRIER);
                            events.ScheduleEvent(EVENT_BONE_BARRIER, urand(20000, 30000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_razuvious()
{
    new boss_razuvious();
    new npc_razuvious_death_knight_understudy();
}
