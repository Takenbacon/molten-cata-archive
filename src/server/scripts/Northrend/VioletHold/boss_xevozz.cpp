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
#include "violet_hold.h"

enum Spells
{
    SPELL_ARCANE_BARRAGE_VOLLEY                 = 54202,
    SPELL_ARCANE_BUFFET                         = 54226,
    SPELL_SUMMON_TARGET_VISUAL                  = 54111,
};

static uint32 const EtherealSphereCount = 3;
static uint32 const EtherealSphereSummonSpells[EtherealSphereCount] = { 54102, 54137, 54138 };
static uint32 const EtherealSphereHeroicSummonSpells[EtherealSphereCount] = { 54102, 54137, 54138 };

enum NPCs
{
    NPC_ETHEREAL_SPHERE                         = 29271,
    NPC_ETHEREAL_SPHERE2                        = 32582,
    NPC_ETHEREAL_SUMMON_TARGET                  = 29276,
};

enum CreatureSpells
{
    SPELL_ARCANE_POWER                          = 54160,
    H_SPELL_ARCANE_POWER                        = 59474,
    SPELL_MAGIC_PULL                            = 50770,
    SPELL_SUMMON_PLAYERS                        = 54164,
    SPELL_POWER_BALL_VISUAL                     = 54141,
    SPELL_POWER_BALL_DAMAGE_TRIGGER             = 54207,
};

enum Yells
{
    // Xevozz
    SAY_AGGRO                                   = 0,
    SAY_SLAY                                    = 1,
    SAY_DEATH                                   = 2,
    SAY_SPAWN                                   = 3,
    SAY_CHARGED                                 = 4,
    SAY_REPEAT_SUMMON                           = 5,
    SAY_SUMMON_ENERGY                           = 6,

    // Ethereal Sphere
    SAY_ETHEREAL_SPHERE_SUMMON                  = 0,
};

enum SphereActions
{
    ACTION_SUMMON                               = -1,
};

class boss_xevozz : public CreatureScript
{
    public:
        boss_xevozz() : CreatureScript("boss_xevozz") { }

    private:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_XEVOZZ) { }

            enum
            {
                EVENT_ARCANE_BARRAGE_VOLLEY = 1,
                EVENT_ARCANE_BUFFET         = 2,
                EVENT_SUMMON_1              = 3,
                EVENT_SUMMON_2              = 4,
            };

            void Reset()
            {
                _Reset();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void JustReachedHome() override
            {
                instance->SetData(DATA_HANDLE_CELLS, DATA_XEVOZZ);
            }

            void JustSummoned(Creature* summon) override
            {
                BossAI::JustSummoned(summon);
                summon->GetMotionMaster()->MoveFollow(me, 0.0f, 0.0f);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_ARCANE_BARRAGE_VOLLEY, urand(8000, 10000));
                events.ScheduleEvent(EVENT_ARCANE_BUFFET, urand(10000, 11000));
                events.ScheduleEvent(EVENT_SUMMON_1, 5000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            void SpellHit(Unit* /*who*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_ARCANE_POWER || spell->Id == H_SPELL_ARCANE_POWER)
                    Talk(SAY_SUMMON_ENERGY);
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
                        case EVENT_ARCANE_BARRAGE_VOLLEY:
                            DoCastAOE(SPELL_ARCANE_BARRAGE_VOLLEY);
                            events.Repeat(8000, 10000);
                            break;
                        case EVENT_ARCANE_BUFFET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 45.0f, true))
                                    DoCast(target, SPELL_ARCANE_BUFFET);

                                events.Repeat(15000, 20000);
                            }
                            break;
                        case EVENT_SUMMON_1:
                            {
                                Talk(SAY_REPEAT_SUMMON);

                                std::list<uint8> summonSpells = { 0, 1, 2 };

                                uint8 spell = Trinity::Containers::SelectRandomContainerElement(summonSpells);
                                DoCast(me, EtherealSphereSummonSpells[spell]);
                                summonSpells.remove(spell);

                                if (IsHeroic())
                                {
                                    spell = Trinity::Containers::SelectRandomContainerElement(summonSpells);
                                    me->m_Events.AddEvent(new DelayEventCastSpell(me, spell, me->GetGUID()), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                                }

                                events.ScheduleEvent(EVENT_SUMMON_2, urand(33000, 35000));
                                events.ScheduleEvent(EVENT_SUMMON_1, urand(45000, 47000));
                            }
                            break;
                        case EVENT_SUMMON_2:
                            {
                                DummyEntryCheckPredicate pred;
                                summons.DoAction(ACTION_SUMMON, pred);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class npc_xevozz_ethereal_sphere : public CreatureScript
{
    public:
        npc_xevozz_ethereal_sphere() : CreatureScript("npc_xevozz_ethereal_sphere") { }

    private:
        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                EVENT_ARCANE_POWER  = 1,
            };

            InstanceScript* instance;
            EventMap events;

            void Reset() override
            {
                events.Reset();

                DoCast(me, SPELL_POWER_BALL_VISUAL);
                DoCast(me, SPELL_POWER_BALL_DAMAGE_TRIGGER);

                me->DespawnOrUnsummon(40000);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_SUMMON)
                {
                    Talk(SAY_ETHEREAL_SPHERE_SUMMON);
                    DoCastAOE(SPELL_SUMMON_PLAYERS);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_POWER)
                {
                    if (Creature* xevozz = instance->GetCreature(DATA_XEVOZZ))
                    {
                        if (me->IsWithinDist(xevozz, 3.0f))
                        {
                            DoCastAOE(SPELL_ARCANE_POWER);
                            me->DespawnOrUnsummon(8000);
                            return;
                        }
                    }

                    events.ScheduleEvent(EVENT_ARCANE_POWER, 1000);
                }
            }
        };

        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetVioletHoldAI<creature_script_impl>(creature);
        }
};

class spell_xevozz_summon_players : public SpellScriptLoader
{
    public:
        spell_xevozz_summon_players() : SpellScriptLoader("spell_xevozz_summon_players") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            bool Validate(SpellInfo const* /*spellInfo*/) override
            {
                if (!sSpellMgr->GetSpellInfo(SPELL_MAGIC_PULL))
                    return false;
                return true;
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                GetCaster()->CastSpell(GetHitUnit(), SPELL_MAGIC_PULL, true);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_xevozz()
{
    new boss_xevozz();
    new npc_xevozz_ethereal_sphere();

    new spell_xevozz_summon_players();
}
