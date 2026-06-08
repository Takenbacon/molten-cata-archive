/*
 * Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2006-2008 ScriptDev2 <https://scriptdev2.svn.sourceforge.net/>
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

Position const GuestSP[4] =
{
    { -10991.0f, -1884.33f, 81.73f, 0.614315f },
    { -10989.4f, -1885.88f, 81.73f, 0.904913f },
    { -10978.1f, -1887.07f, 81.73f, 2.035550f },
    { -10975.9f, -1885.81f, 81.73f, 2.253890f },
};

class boss_moroes : public CreatureScript
{
    public:
        boss_moroes() : CreatureScript("boss_moroes") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_MOROES) { }

            enum
            {
                EVENT_VANISH            = 1,
                EVENT_GARROTE           = 2,
                EVENT_BLIND             = 3,
                EVENT_GOUGE             = 4,
                EVENT_RESET_ANTISPAM    = 5,

                SPELL_VANISH            = 29448,
                SPELL_GARROTE           = 37066,
                SPELL_BLIND             = 34694,
                SPELL_GOUGE             = 29425,
                SPELL_FRENZY            = 37023,

                SAY_AGGRO               = 0,
                SAY_SPECIAL             = 1,
                SAY_KILL                = 2,
                SAY_DEATH               = 3,
            };

            uint8 guestIndex[4];
            bool slayAntiSpam;
            bool enrage;

            void InitializeAI()
            {
                uint8 index[6] = { 0, 1, 2, 3, 4, 5 };
                std::random_shuffle(index, index + 6);

                for (uint8 i = 0; i < 4; ++i)
                    guestIndex[i] = index[i];

                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                enrage = false;
                slayAntiSpam = false;

                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GARROTE);
            }

            void JustReachedHome() override
            {
                static const uint32 GuestEntry[6] =
                {
                    17007,
                    19872,
                    19873,
                    19874,
                    19875,
                    19876,
                };

                for (uint8 i = 0; i < 4; ++i)
                    me->SummonCreature(GuestEntry[guestIndex[i]], GuestSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_GOUGE, urand(3000, 6000));
                events.ScheduleEvent(EVENT_BLIND, urand(5000, 10000));
                events.ScheduleEvent(EVENT_VANISH, urand(10000, 20000));

                for (auto guid : summons)
                    if (Creature* guest = ObjectAccessor::GetCreature(*me, guid))
                        guest->SetInCombatWithZone();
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
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_GARROTE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (!enrage && HealthBelowPct(30))
                {
                    enrage = true;
                    DoCast(me, SPELL_FRENZY);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_VANISH:
                            me->CastSpell(me, SPELL_VANISH, false);
                            events.ScheduleEvent(EVENT_GARROTE, 5000);
                            break;
                        case EVENT_GARROTE:
                            {
                                Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true, -SPELL_GARROTE);

                                if (!target)
                                    target = SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true);

                                if (target)
                                {
                                    Talk(SAY_SPECIAL);
                                    Position pos = target->GetFirstCollisionPosition(5.f, target->GetOrientation() + M_PI, target->GetObjectSize());
                                    me->NearTeleportTo(pos, true);
                                    target->CastSpell(target, SPELL_GARROTE, true);
                                }

                                events.ScheduleEvent(EVENT_VANISH, 40000);
                            }
                            break;
                        case EVENT_BLIND:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 10.f, true))
                                    DoCast(target, SPELL_BLIND);

                                events.ScheduleEvent(EVENT_BLIND, 25000);
                            }
                            break;
                        case EVENT_GOUGE:
                            DoCastVictim(SPELL_GOUGE);
                            events.ScheduleEvent(EVENT_GOUGE, 40000);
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

class boss_baroness_dorothea_millstipe : public CreatureScript
{
    public:
        boss_baroness_dorothea_millstipe() : CreatureScript("boss_baroness_dorothea_millstipe") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_MANABURN      = 1,
                EVENT_MINDFLY       = 2,
                EVENT_SWPAIN        = 3,

                SPELL_MANABURN      = 29405,
                SPELL_MINDFLY       = 29570,
                SPELL_SWPAIN        = 34441,
                SPELL_SHADOWFORM    = 29406,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
                DoCast(me, SPELL_SHADOWFORM, true);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SWPAIN, 6000);
                events.ScheduleEvent(EVENT_MANABURN, 7000);
                events.ScheduleEvent(EVENT_MINDFLY, 10000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MINDFLY:
                            DoCastVictim(SPELL_MINDFLY);
                            events.ScheduleEvent(EVENT_MINDFLY, 12000);
                            break;
                        case EVENT_SWPAIN:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true, -SPELL_SWPAIN))
                                    DoCast(target, SPELL_SWPAIN);

                                events.ScheduleEvent(EVENT_SWPAIN, 7000);
                            }
                            break;
                        case EVENT_MANABURN:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, SpellTargetSelector(me, SPELL_MANABURN)))
                                    DoCast(target, SPELL_MANABURN);

                                events.ScheduleEvent(EVENT_MANABURN, 5000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_baron_rafe_dreuger : public CreatureScript
{
    public:
        boss_baron_rafe_dreuger() : CreatureScript("boss_baron_rafe_dreuger") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HAMMER_OF_JUSTICE     = 1,
                EVENT_JUDGEMENT_OF_COMMAND  = 2,
                EVENT_SEAL_OF_COMMAND       = 3,

                SPELL_HAMMER_OF_JUSTICE     = 13005,
                SPELL_JUDGEMENT_OF_COMMAND  = 29386,
                SPELL_SEAL_OF_COMMAND       = 29385,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 1000);
                events.ScheduleEvent(EVENT_JUDGEMENT_OF_COMMAND, 7000);
                events.ScheduleEvent(EVENT_SEAL_OF_COMMAND, 36000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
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
                        case EVENT_HAMMER_OF_JUSTICE:
                            DoCastVictim(SPELL_HAMMER_OF_JUSTICE);
                            events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, 12000);
                            break;
                        case EVENT_JUDGEMENT_OF_COMMAND:
                            DoCastVictim(SPELL_JUDGEMENT_OF_COMMAND);
                            events.ScheduleEvent(EVENT_JUDGEMENT_OF_COMMAND, urand(25000, 35000));
                            break;
                        case EVENT_SEAL_OF_COMMAND:
                            DoCast(me, SPELL_SEAL_OF_COMMAND);
                            events.ScheduleEvent(EVENT_SEAL_OF_COMMAND, 32000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_lady_catriona_von_indi : public CreatureScript
{
    public:
        boss_lady_catriona_von_indi() : CreatureScript("boss_lady_catriona_von_indi") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DISPEL_MAGIC  = 1,
                EVENT_GREATER_HEAL  = 2,
                EVENT_HOLY_FIRE     = 3,
                EVENT_PWSHIELD      = 4,

                SPELL_DISPEL_MAGIC  = 15090,
                SPELL_GREATER_HEAL  = 29564,
                SPELL_HOLY_FIRE     = 29563,
                SPELL_PWSHIELD      = 29408,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_PWSHIELD, 1000);
                events.ScheduleEvent(EVENT_GREATER_HEAL, 1500);
                events.ScheduleEvent(EVENT_HOLY_FIRE, 5000);
                events.ScheduleEvent(EVENT_DISPEL_MAGIC, 11000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_PWSHIELD:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_PWSHIELD);

                                events.ScheduleEvent(EVENT_PWSHIELD, 15000);
                            }
                            break;
                        case EVENT_GREATER_HEAL:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_GREATER_HEAL);

                                events.ScheduleEvent(EVENT_GREATER_HEAL, 17000);
                            }
                            break;
                        case EVENT_HOLY_FIRE:
                            DoCastVictim(SPELL_HOLY_FIRE);
                            events.ScheduleEvent(EVENT_HOLY_FIRE, 22000);
                            break;
                        case EVENT_DISPEL_MAGIC:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_DISPEL_MAGIC);

                                events.ScheduleEvent(EVENT_DISPEL_MAGIC, 11000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_lady_keira_berrybuck : public CreatureScript
{
    public:
        boss_lady_keira_berrybuck() : CreatureScript("boss_lady_keira_berrybuck") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CLEANSE           = 1,
                EVENT_BLESS_OF_MIGHT    = 2,
                EVENT_HOLYLIGHT         = 3,
                EVENT_DIVINESHIELD      = 4,

                SPELL_CLEANSE           = 29380,
                SPELL_BLESS_OF_MIGHT    = 29381,
                SPELL_HOLYLIGHT         = 29562,
                SPELL_DIVINESHIELD      = 41367,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_BLESS_OF_MIGHT, 1000);
                events.ScheduleEvent(EVENT_HOLYLIGHT, 7000);
                events.ScheduleEvent(EVENT_CLEANSE, 13000);
                events.ScheduleEvent(EVENT_DIVINESHIELD, 31000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BLESS_OF_MIGHT:
                            DoCast(SPELL_BLESS_OF_MIGHT);
                            events.ScheduleEvent(EVENT_BLESS_OF_MIGHT, 50000);
                            break;
                        case EVENT_HOLYLIGHT:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_HOLYLIGHT);

                                events.ScheduleEvent(EVENT_HOLYLIGHT, 10000);
                            }
                            break;
                        case EVENT_CLEANSE:
                            {
                                if (Unit* target = DoSelectLowestHpFriendly(40.f))
                                    DoCast(target, SPELL_CLEANSE);

                                events.ScheduleEvent(EVENT_CLEANSE, 10000);
                            }
                            break;
                        case EVENT_DIVINESHIELD:
                            DoCast(me, SPELL_DIVINESHIELD);
                            events.ScheduleEvent(EVENT_DIVINESHIELD, 31000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_lord_robin_daris : public CreatureScript
{
    public:
        boss_lord_robin_daris() : CreatureScript("boss_lord_robin_daris") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HAMSTRING     = 1,
                EVENT_MORTALSTRIKE  = 2,
                EVENT_WHIRLWIND     = 3,

                SPELL_HAMSTRING     = 9080,
                SPELL_MORTALSTRIKE  = 29572,
                SPELL_WHIRLWIND     = 29573,
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_HAMSTRING, 7000);
                events.ScheduleEvent(EVENT_MORTALSTRIKE, 10000);
                events.ScheduleEvent(EVENT_WHIRLWIND, 21000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HAMSTRING:
                            DoCastVictim(SPELL_HAMSTRING);
                            events.ScheduleEvent(EVENT_HAMSTRING, 12000);
                            break;
                        case EVENT_MORTALSTRIKE:
                            DoCastVictim(SPELL_MORTALSTRIKE);
                            events.ScheduleEvent(EVENT_MORTALSTRIKE, 18000);
                            break;
                        case EVENT_WHIRLWIND:
                            DoCast(SPELL_WHIRLWIND);
                            events.ScheduleEvent(EVENT_WHIRLWIND, 21000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_lord_crispin_ference : public CreatureScript
{
    public:
        boss_lord_crispin_ference() : CreatureScript("boss_lord_crispin_ference") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_DISARM        = 1,
                EVENT_HEROICSTRIKE  = 2,
                EVENT_SHIELDBASH    = 3,
                EVENT_SHIELDWALL    = 4,

                SPELL_DISARM        = 8379,
                SPELL_HEROICSTRIKE  = 29567,
                SPELL_SHIELDBASH    = 11972,
                SPELL_SHIELDWALL    = 29390
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_SHIELDWALL, 4000);
                events.ScheduleEvent(EVENT_DISARM, 6000);
                events.ScheduleEvent(EVENT_SHIELDBASH, 8000);
                events.ScheduleEvent(EVENT_HEROICSTRIKE, 10000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHIELDWALL:
                            DoCast(SPELL_SHIELDWALL);
                            events.ScheduleEvent(EVENT_SHIELDWALL, 21000);
                            break;
                        case EVENT_DISARM:
                            DoCastVictim(SPELL_DISARM);
                            events.ScheduleEvent(EVENT_DISARM, 12000);
                            break;
                        case EVENT_SHIELDBASH:
                            DoCastVictim(SPELL_SHIELDBASH);
                            events.ScheduleEvent(EVENT_SHIELDBASH, 13000);
                            break;
                        case EVENT_HEROICSTRIKE:
                            DoCastVictim(SPELL_HEROICSTRIKE);
                            events.ScheduleEvent(EVENT_HEROICSTRIKE, 10000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

void AddSC_boss_moroes()
{
    new boss_moroes();
    new boss_baroness_dorothea_millstipe();
    new boss_baron_rafe_dreuger();
    new boss_lady_catriona_von_indi();
    new boss_lady_keira_berrybuck();
    new boss_lord_robin_daris();
    new boss_lord_crispin_ference();
}
