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
    ACTION_INTRUDERS = -1,
};

Position const GuardSP[3] =
{
    { 3308.59f, -3466.29f, 287.161f, 3.19f },
    { 3308.59f, -3486.29f, 287.161f, 3.19f },
    { 3334.41f, -3476.84f, 287.155f, 0.00f },
};

class boss_anubrekhan : public CreatureScript
{
    public:
        boss_anubrekhan() : CreatureScript("boss_anubrekhan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ANUBREKHAN) { }

            enum
            {
                EVENT_IMPALE_START              = 1,
                EVENT_IMPALE_DONE               = 2,
                EVENT_LOCUST                    = 3,
                EVENT_SPAWN_GUARDIAN_NORMAL     = 4,
                ACTION_BERSERK                  = 5,
                EVENT_RESET_ANTISPAM            = 6,

                SPELL_IMPALE                    = 28783,
                SPELL_LOCUST_SWARM              = 28785,
                SPELL_SUMMON_CORPSE_SCARABS_PLR = 29105, // This spawns 5 corpse scarabs on top of player
                SPELL_SUMMON_CORPSE_SCARABS_MOB = 28864, // This spawns 10 corpse scarabs on top of dead guards
                SPELL_BERSERK                   = 27680,

                ACHIEV_TIMED_START_EVENT        = 9891,

                SAY_AGGRO                       = 0,
                SAY_GREET                       = 1,
                SAY_SLAY                        = 2,
                WARNING_SPAWN_GUARDIAN          = 3,
                WARNING_LOCUST_SWARM            = 4,
            };

            bool greet;
            bool slayAntiSpam;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                greet = false;
                slayAntiSpam = false;
                me->SetReactState(REACT_AGGRESSIVE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                if (me->IsAlive() && GetDifficulty() == RAID_DIFFICULTY_25MAN_NORMAL)
                    for (uint8 i = 0; i < 2; ++i)
                        me->SummonCreature(NPC_CRYPT_GUARD, GuardSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_INTRUDERS:
                        {
                            if (!greet && me->IsAlive())
                            {
                                greet = true;
                                Talk(SAY_GREET);
                            }
                        }
                        break;
                    case ACTION_BERSERK:
                        DoCast(SPELL_BERSERK);
                        break;
                }
            }

            void SummonedCreatureDespawn(Creature* summon) override
            {
                BossAI::SummonedCreatureDespawn(summon);

                // check if it is an actual killed guard
                if (!me->IsAlive() || summon->IsAlive() || summon->GetEntry() != NPC_CRYPT_GUARD)
                    return;

                summon->CastSpell(summon, SPELL_SUMMON_CORPSE_SCARABS_MOB, true, NULL, NULL, me->GetGUID());
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_IMPALE_START, urand(10000, 20000));
                events.ScheduleEvent(EVENT_LOCUST, 90000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID);

                if (GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL)
                    events.ScheduleEvent(EVENT_SPAWN_GUARDIAN_NORMAL, urand(15000, 20000));

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                {
                    if (!slayAntiSpam)
                    {
                        Talk(SAY_SLAY);
                        slayAntiSpam = true;
                        events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                    }

                    if (!urand(0, 2))
                        victim->CastSpell(victim, SPELL_SUMMON_CORPSE_SCARABS_PLR, true, NULL, NULL, me->GetGUID());
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                // start achievement timer (kill Maexna within 20 min)
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_IMPALE_START:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                {
                                    me->SetReactState(REACT_PASSIVE);
                                    AttackStop();
                                    me->SetTarget(target->GetGUID());
                                    me->SetFacingTo(me->GetAngle(target));
                                    DoCast(target, SPELL_IMPALE);
                                    // Prevent execute other events during cast of impale
                                    events.DelayEvents(2500);
                                    events.ScheduleEvent(EVENT_IMPALE_DONE, 2000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_IMPALE_START, 2000);
                            }
                            break;
                        case EVENT_IMPALE_DONE:
                            me->SetTarget(ObjectGuid::Empty);
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.ScheduleEvent(EVENT_IMPALE_START, urand(10000, 20000));
                            break;
                        case EVENT_LOCUST:
                            Talk(WARNING_LOCUST_SWARM);
                            DoCast(me, SPELL_LOCUST_SWARM);
                            me->SummonCreature(NPC_CRYPT_GUARD, GuardSP[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
                            events.RescheduleEvent(EVENT_IMPALE_START, urand(20000, 30000));
                            events.ScheduleEvent(EVENT_LOCUST, urand(60000, 70000));
                            break;
                        case EVENT_SPAWN_GUARDIAN_NORMAL:
                            Talk(WARNING_SPAWN_GUARDIAN);
                            me->SummonCreature(NPC_CRYPT_GUARD, GuardSP[2], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 2000);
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

class at_anubrekhan_entrance : public AreaTriggerScript
{
    public:
        at_anubrekhan_entrance() : AreaTriggerScript("at_anubrekhan_entrance") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* anub = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_ANUB)))
                    if (anub->IsAIEnabled())
                        anub->AI()->DoAction(ACTION_INTRUDERS);

            return false;
        }
};

void AddSC_boss_anubrekhan()
{
    new boss_anubrekhan();

    new at_anubrekhan_entrance();
}
