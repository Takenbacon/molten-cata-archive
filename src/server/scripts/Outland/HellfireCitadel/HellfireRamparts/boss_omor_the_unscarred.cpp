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
#include "hellfire_ramparts.h"

enum Spells
{
    SAY_AGGRO                    = 0,
    SAY_SUMMON                   = 1,
    SAY_CURSE                    = 2,
    SAY_KILL_1                   = 3,
    SAY_DIE                      = 4,
    SAY_WIPE                     = 5,

    SPELL_ORBITAL_STRIKE         = 30637,
    SPELL_SHADOW_WHIP            = 30638,
    SPELL_TREACHEROUS_AURA       = 30695,
    H_SPELL_BANE_OF_TREACHERY    = 37566,
    SPELL_DEMONIC_SHIELD         = 31901,
    SPELL_SHADOW_BOLT            = 30686,
    H_SPELL_SHADOW_BOLT          = 39297,
    SPELL_SUMMON_FIENDISH_HOUND  = 30707,

    EVENT_ORBITAL_STRIKE         = 1,
    EVENT_SHADOW_WHIP,
    EVENT_TRACHEROUS_AURA,
    EVENT_DEMONIC_SHIELD,
    EVENT_SHADOW_BOLT,
    EVENT_SUMMON
};

class boss_omor_the_unscarred : public CreatureScript
{
    public: boss_omor_the_unscarred() : CreatureScript("boss_omor_the_unscarred") { }

        struct boss_omor_the_unscarredAI : public BossAI
        {
            boss_omor_the_unscarredAI(Creature* creature) : BossAI(creature, DATA_OMOR_THE_UNSCARRED) { }

            void InitializeAI() override
            {
                SetCombatMovement(false);
                Reset();
            }

            void Reset() override
            {
                sayKilledCooldown = 0;
                SummonedCount = 0;
                PlayerGUID.Clear();

                _Reset();
            }

            void EnterEvadeMode() override
            {
                Talk(SAY_WIPE);

                // Used CreatureAI instead of BossAI since there's no need for the 5 second disappearance or teleporting back.
                CreatureAI::EnterEvadeMode();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_AGGRO);

                events.ScheduleEvent(EVENT_ORBITAL_STRIKE, 25000);
                events.ScheduleEvent(EVENT_TRACHEROUS_AURA, 10000);
                events.ScheduleEvent(EVENT_SHADOW_BOLT, 2000);
                events.ScheduleEvent(EVENT_SHADOW_WHIP, 2000);
                events.ScheduleEvent(EVENT_SUMMON, 10000);

                _EnterCombat();
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                if (sayKilledCooldown)
                    return;

                Talk(SAY_KILL_1);
            }

            void SummonedCreatureDespawn(Creature* summon) override
            { 
                --SummonedCount;
                summons.Despawn(summon);
            }

            void JustSummoned(Creature* summoned) override
            {
                Talk(SAY_SUMMON);

                if (Unit* random = SelectTarget(SELECT_TARGET_RANDOM, 0))
                    summoned->AI()->AttackStart(random);

                ++SummonedCount;
                summons.Summon(summoned);
            }

            void JustDied(Unit* /*killer*/) override
            {
                Talk(SAY_DIE);

                _JustDied();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (sayKilledCooldown)
                {
                    if (sayKilledCooldown <= diff)
                        sayKilledCooldown = 0;
                    else sayKilledCooldown -= diff;
                }

                if (HealthBelowPct(20) && !shield)
                {
                    shield = true;
                    DoCast(SPELL_DEMONIC_SHIELD);
                    events.ScheduleEvent(EVENT_DEMONIC_SHIELD, 15000);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                    case EVENT_SHADOW_BOLT:
                        if (me->GetVictim() && !me->IsWithinMeleeRange(me->GetVictim()))
                            DoCastVictim(IsHeroic() ? H_SPELL_SHADOW_BOLT : SPELL_SHADOW_BOLT);
                        events.ScheduleEvent(EVENT_SHADOW_BOLT, urand(3500, 5000));
                        break;
                    case EVENT_TRACHEROUS_AURA:
                        Talk(SAY_CURSE);
                        if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                            DoCast(target, IsHeroic() ? H_SPELL_BANE_OF_TREACHERY : SPELL_TREACHEROUS_AURA);
                        // 16 Seconds in heroic because it can't be dispelled.
                        events.ScheduleEvent(EVENT_TRACHEROUS_AURA, IsHeroic() ? 16000 : urand(8000, 16000));
                        break;
                    case EVENT_ORBITAL_STRIKE:
                        {
                            Unit* victim = NULL;
                            if (me->IsWithinMeleeRange(me->GetVictim()) && me->GetVictim()->GetTypeId() == TYPEID_PLAYER)
                                victim = me->GetVictim();
                            else victim = SelectTarget(SELECT_TARGET_RANDOM, 0, me->GetMeleeReach(), true);
                            if (victim)
                            {
                                DoCast(victim, SPELL_ORBITAL_STRIKE);
                                PlayerGUID = victim->GetGUID();
                                events.DelayEvents(3000);
                                events.ScheduleEvent(EVENT_SHADOW_WHIP, 2000);
                            }
                            events.ScheduleEvent(EVENT_ORBITAL_STRIKE, urand(10000, 16000));
                            break;
                        }
                    case EVENT_SHADOW_WHIP:
                        {
                            if (PlayerGUID)
                                if (Player* victim = ObjectAccessor::GetPlayer(*me, PlayerGUID))
                                    DoCast(victim, SPELL_SHADOW_WHIP);
                        break;
                        }
                    case EVENT_SUMMON:
                        if (SummonedCount < 2)
                        {
                            DoCast(me, SPELL_SUMMON_FIENDISH_HOUND);
                            events.ScheduleEvent(EVENT_SUMMON, urand(15000, 30000));
                        }
                        events.ScheduleEvent(EVENT_SUMMON, urand(15000, 30000));
                        break;
                    case EVENT_DEMONIC_SHIELD:
                        DoCast(me, SPELL_DEMONIC_SHIELD);
                        events.ScheduleEvent(EVENT_DEMONIC_SHIELD, 15000);
                        break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                uint32 sayKilledCooldown;
                uint32 SummonedCount;
                ObjectGuid PlayerGUID;
                bool shield;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<boss_omor_the_unscarredAI>(creature);
        }
};

void AddSC_boss_omor_the_unscarred()
{
    new boss_omor_the_unscarred();
}

