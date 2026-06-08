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

#include "MoveSplineInit.h"
#include "ScriptedCreature.h"
#include "sethekk_halls.h"

enum Anzu
{
    SAY_SUMMON_BROOD            = 0,
    SAY_SPELL_BOMB              = 1,

    SPELL_PARALYZING_SCREECH    = 40184,
    SPELL_SPELL_BOMB            = 40303,
    SPELL_CYCLONE_OF_FEATHERS   = 40321,
    SPELL_BANISH_SELF           = 42354,
    SPELL_FLESH_RIP             = 40199,
    SPELL_DIVE                  = 37156,

    EVENT_PARALYZING_SCREECH    = 1,
    EVENT_SPELL_BOMB            = 2,
    EVENT_CYCLONE_OF_FEATHERS   = 3,
    EVENT_SUMMON                = 4,
    EVENT_FLESH_RIP             = 5,
    EVENT_DIVE                  = 6,

    ACTION_BROOD_DIED           = 1,

    SPELL_BROOD_SCREECH         = 31273
};

Position const PosSummonBrood[7] =
{
    { -118.1717f, 284.5299f, 121.2287f, 2.775074f },
    { -98.15528f, 293.4469f, 109.2385f, 0.174533f },
    { -99.70160f, 270.1699f, 98.27389f, 6.178465f },
    { -69.25543f, 303.0768f, 97.84479f, 5.532694f },
    { -87.59662f, 263.5181f, 92.70478f, 1.658063f },
    { -73.54323f, 276.6267f, 94.25807f, 2.802979f },
    { -81.70527f, 280.8776f, 44.58830f, 0.526849f }
};

class boss_anzu : public CreatureScript
{
    public:
        boss_anzu() : CreatureScript("boss_anzu") { }

        struct boss_anzuAI : public BossAI
        {
            boss_anzuAI(Creature* creature) : BossAI(creature, DATA_ANZU) { }

            void InitializeAI() override
            {
                Reset();
                if (Unit* target = me->SelectNearestPlayer(20.0f))
                    AttackStart(target);
            }

            void Reset() override
            {
                _Reset();
                healthPctStep = 0;
                broodCount = 0;
            }

            void JustSummoned(Creature* summon) override
            {
                summons.Summon(summon);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_PARALYZING_SCREECH, 14000);
                events.ScheduleEvent(EVENT_CYCLONE_OF_FEATHERS, 5000);
                events.ScheduleEvent(EVENT_SPELL_BOMB, 20000);
                events.ScheduleEvent(EVENT_FLESH_RIP, urand (5000, 12000));
                events.ScheduleEvent(EVENT_DIVE, 30000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if ((healthPctStep == 0 && me->HealthBelowPctDamaged(66, damage)) ||
                    (healthPctStep == 1 && me->HealthBelowPctDamaged(33, damage)))
                {
                    healthPctStep++;
                    Talk(SAY_SUMMON_BROOD);
                    events.ScheduleEvent(EVENT_SUMMON, 1000);
                }
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_BROOD_DIED)
                    if (++broodCount == 7)
                        me->RemoveAurasDueToSpell(SPELL_BANISH_SELF);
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
                        case EVENT_PARALYZING_SCREECH:
                            DoCastVictim(SPELL_PARALYZING_SCREECH);
                            events.ScheduleEvent(EVENT_PARALYZING_SCREECH, 26000);
                            break;
                        case EVENT_CYCLONE_OF_FEATHERS:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_CYCLONE_OF_FEATHERS);
                            events.ScheduleEvent(EVENT_CYCLONE_OF_FEATHERS, 21000);
                            break;
                        case EVENT_SUMMON:
                            broodCount = 0;
                            for (uint8 i = 0; i < 7; i++)
                                Creature* brood = me->SummonCreature(NPC_BROOD_OF_ANZU, PosSummonBrood[i], TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 46000);

                            DoCast(me, SPELL_BANISH_SELF);
                            break;
                        case EVENT_SPELL_BOMB:
                            {
                                DoublePredicateSelector<PowersSelector, DefaultTargetSelector> checker(PowersSelector(POWER_MANA), DefaultTargetSelector(me, 50.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    DoCast(target, SPELL_SPELL_BOMB);
                                    Talk(SAY_SPELL_BOMB, target);
                                }

                                events.ScheduleEvent(EVENT_SPELL_BOMB, 20000);
                            }
                            break;
                        case EVENT_FLESH_RIP:
                            DoCastVictim(SPELL_FLESH_RIP);
                            events.ScheduleEvent(EVENT_FLESH_RIP, urand(10000, 20000));
                            break;
                        case EVENT_DIVE:
                            if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                DoCast(target, SPELL_DIVE);
                            events.ScheduleEvent(EVENT_DIVE, 30000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }

            private:
                uint8 healthPctStep;
                uint8 broodCount;
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSethekkHallsAI<boss_anzuAI>(creature);
        }
};

class npc_brood_of_anzu : public CreatureScript
{
public:
    npc_brood_of_anzu() : CreatureScript("npc_brood_of_anzu") { }

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new creature_script_impl(creature);
    }

    struct creature_script_impl : public ScriptedAI
    {
        creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

        void IsSummonedBy(Unit* /*summoner*/) override
        {
            me->SetDisableGravity(true);

            // Helical motion

            uint8 circularRes = 8;
            float radius = 12.0f;
            float verticalStep = 1.0f;
            float step = 2 * float(M_PI) / circularRes;
            Position const& pos = { -87.574203f, 287.855988f, 26.4832f, 0.087702f };
            float initialAngle = pos.GetAngle(me->GetPositionX(), me->GetPositionY());
            float z = me->GetPositionZ() - 20.0f /*Initial dive*/;
            float numLoops = (z - 26.8f /*floor*/) / (verticalStep * circularRes);

            Movement::MoveSplineInit init(me);

            G3D::Vector3 point;

            for (uint8 j = 0; j < numLoops; j++)
            {
                float angle = initialAngle;
                for (uint8 i = 0; i < circularRes; angle += step, z -= verticalStep, i++)
                {
                    point.x = pos.GetPositionX() + radius * cosf(angle);
                    point.y = pos.GetPositionY() + radius * sinf(angle);
                    point.z = z;

                    init.Path().push_back(point);
                }
            }

            init.SetSmooth();
            init.SetFly();
            init.SetVelocity(15.0f);

            init.Launch();
        }

        void EnterCombat(Unit* /*who*/) override
        {
            screechTimer = 4000;
        }

        void JustDied(Unit* /*killter*/) override
        {
            if (Creature* anzu = me->FindNearestCreature(NPC_ANZU, 100.0f))
                anzu->AI()->DoAction(ACTION_BROOD_DIED);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            if (screechTimer <= diff)
            {
                if (urand(0, 3) < 1)
                {
                    DoCast(SPELL_BROOD_SCREECH);
                    screechTimer = urand(6000, 12000);
                }
            }
            else screechTimer -= diff;


            DoMeleeAttackIfReady();
        }
    private:
        uint32 screechTimer;
    };
};

void AddSC_boss_anzu()
{
    new boss_anzu();
    new npc_brood_of_anzu();
}
