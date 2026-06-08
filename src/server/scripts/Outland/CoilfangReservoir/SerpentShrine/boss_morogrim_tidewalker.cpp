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
#include "serpent_shrine.h"

const Position MurlocSP[12] =
{
    { 428.969f, -703.217f, -7.14434f, 3.86224f },
    { 428.237f, -742.004f, -7.14424f, 4.54711f },
    { 419.854f, -772.889f, -7.14424f, 4.34290f },
    { 445.156f, -752.854f, -7.14424f, 0.17243f },
    { 443.559f, -684.936f, -7.14424f, 0.33737f },
    { 431.135f, -673.447f, -7.14424f, 0.90678f },
    { 314.497f, -765.706f, -13.1581f, 3.64389f },
    { 307.507f, -733.722f, -13.1665f, 3.79312f },
    { 332.736f, -706.149f, -13.1595f, 0.69472f },
    { 326.981f, -671.195f, -13.1595f, 1.67254f },
    { 312.520f, -683.592f, -13.1595f, 3.04306f },
    { 305.087f, -714.168f, -13.1595f, 0.35307f },
};

class boss_morogrim_tidewalker : public CreatureScript
{
    public:
        boss_morogrim_tidewalker() : CreatureScript("boss_morogrim_tidewalker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_MOROGRIM_TIDEWALKER) { }

            enum
            {
                EVENT_TIDAL_WAVE                = 1,
                EVENT_WATERY_GRAVE              = 2,
                EVENT_EARTHQUAKE                = 3,
                EVENT_SUMMON_MURLOCS            = 4,
                EVENT_WATER_GLOBULE             = 5,

                SPELL_TIDAL_WAVE                = 37730,
                SPELL_EARTHQUAKE                = 37764,
                SPELL_WATERY_GRAVE              = 38028,
                SPELL_SUMMON_WATER_GLOBULE_1    = 37854,
                SPELL_SUMMON_WATER_GLOBULE_2    = 37858,
                SPELL_SUMMON_WATER_GLOBULE_3    = 37860,
                SPELL_SUMMON_WATER_GLOBULE_4    = 37861,

                NPC_TIDEWALKER_LURKER           = 21920,

                // Yell
                SAY_AGGRO                       = 0,
                SAY_SUMMON                      = 1,
                SAY_SUMMON_BUBL                 = 2,
                SAY_SLAY                        = 3,
                SAY_DEATH                       = 4,
                // Emotes
                EMOTE_WATERY_GRAVE              = 5,
                EMOTE_EARTHQUAKE                = 6,
                EMOTE_WATERY_GLOBULES           = 7,
            };

            bool phaseTwo;

            void Reset() override
            {
                _Reset();
                phaseTwo = false;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_EARTHQUAKE, 1000);

                events.ScheduleEvent(EVENT_TIDAL_WAVE, 10000);
                events.ScheduleEvent(EVENT_WATERY_GRAVE, 30000);
                events.ScheduleEvent(EVENT_EARTHQUAKE, 40000);
            }

            void KilledUnit(Unit* /*victim*/) override
            {
                Talk(SAY_SLAY);
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                if (!phaseTwo && HealthBelowPct(25))
                {
                    phaseTwo = true;
                    events.CancelEvent(EVENT_WATERY_GRAVE);
                    events.ScheduleEvent(EVENT_WATER_GLOBULE, 0);
                }

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_TIDAL_WAVE:
                            DoCastVictim(SPELL_TIDAL_WAVE);
                            events.ScheduleEvent(EVENT_TIDAL_WAVE, 20000);
                            break;
                        case EVENT_WATERY_GRAVE:
                            Talk(SAY_SUMMON_BUBL);
                            Talk(EMOTE_WATERY_GRAVE);
                            DoCastAOE(SPELL_WATERY_GRAVE);
                            events.ScheduleEvent(EVENT_WATERY_GRAVE, 30000);
                            break;
                        case EVENT_EARTHQUAKE:
                            Talk(EMOTE_EARTHQUAKE);
                            DoCast(SPELL_EARTHQUAKE);
                            events.ScheduleEvent(EVENT_SUMMON_MURLOCS, 10000);
                            break;
                        case EVENT_SUMMON_MURLOCS:
                            {
                                Talk(SAY_SUMMON);

                                for (uint8 i = 0; i < 12; ++i)
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                        me->SummonCreature(NPC_TIDEWALKER_LURKER, MurlocSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                events.ScheduleEvent(EVENT_EARTHQUAKE, urand(35000, 45000));
                            }
                            break;
                        case EVENT_WATER_GLOBULE:
                            {
                                Talk(EMOTE_WATERY_GLOBULES);

                                static const uint32 wateryGlobuleId[4] =
                                {
                                    SPELL_SUMMON_WATER_GLOBULE_1,
                                    SPELL_SUMMON_WATER_GLOBULE_2,
                                    SPELL_SUMMON_WATER_GLOBULE_3,
                                    SPELL_SUMMON_WATER_GLOBULE_4,
                                };

                                for (uint8 i = 0; i < 4; ++i)
                                    me->CastSpell((Unit*)NULL, wateryGlobuleId[i], false);

                                events.ScheduleEvent(EVENT_WATER_GLOBULE, 25000);
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_morogrim_water_globule : public CreatureScript
{
    public:
        npc_morogrim_water_globule() : CreatureScript("npc_morogrim_water_globule") { }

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
                EVENT_CHASE_VICTIM      = 1,

                SPELL_GLOBULE_EXPLOSION = 37871,
            };

            EventMap events;
            ObjectGuid targetGUID;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHASE_VICTIM)
                {
                    Unit* victim = ObjectAccessor::GetPlayer(*me, targetGUID);

                    if (!victim || !victim->IsAlive())
                    {
                        victim = SelectTarget(SELECT_TARGET_NEAREST, 0, 0.f, true);

                        if (victim)
                        {
                            targetGUID = victim->GetGUID();
                            me->SetWalk(false);
                            me->GetMotionMaster()->MoveFollow(victim, 0.f, 0.f, MOTION_SLOT_ACTIVE, 0, true);
                        }
                    }

                    if (victim && me->IsWithinMeleeRange(victim))
                    {
                        me->StopMovingAndDisableMovementGenerators();
                        me->RemoveAllAurasOnEvade();

                        DoCast(victim, SPELL_GLOBULE_EXPLOSION);
                        me->DespawnOrUnsummon(500);
                        return;
                    }

                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                }
            }
        };
};

class spell_morogrim_watery_grave_selector : public SpellScriptLoader
{
    public:
        spell_morogrim_watery_grave_selector() : SpellScriptLoader("spell_morogrim_watery_grave_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : graveSpellIndex(0)
            { }

        private:

            enum
            {
                SPELL_WATERY_GRAVE_1    = 38023,
                SPELL_WATERY_GRAVE_2    = 38024,
                SPELL_WATERY_GRAVE_3    = 38025,
                SPELL_WATERY_GRAVE_4    = 37850,
            };

            uint8 graveSpellIndex;

            void FilterTargets(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));

                if (targets.size() > 4)
                    Trinity::Containers::RandomResizeList(targets, 4);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                {
                    static const uint32 wateryGraveId[4] =
                    {
                        SPELL_WATERY_GRAVE_1,
                        SPELL_WATERY_GRAVE_2,
                        SPELL_WATERY_GRAVE_3,
                        SPELL_WATERY_GRAVE_4,
                    };

                    if (graveSpellIndex < 4)
                    {
                        caster->CastSpell(target, wateryGraveId[graveSpellIndex], false);
                        ++graveSpellIndex;
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_morogrim_tidewalker()
{
    new boss_morogrim_tidewalker();
    new npc_morogrim_water_globule();

    new spell_morogrim_watery_grave_selector();
}
