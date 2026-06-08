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
#include "Vehicle.h"
#include "ulduar.h"

enum
{
    ACTION_REMOVE_BUFF  = -1,

    DATA_SHATTERED      = 1,
};

Position const ConstructSP[20] =
{
    { 630.366f, 216.772f, 360.891f, 3.001970f },
    { 630.594f, 231.846f, 360.891f, 3.124140f },
    { 630.435f, 337.246f, 360.886f, 3.211410f },
    { 630.493f, 313.349f, 360.886f, 3.054330f },
    { 630.444f, 321.406f, 360.886f, 3.124140f },
    { 630.366f, 247.307f, 360.888f, 3.211410f },
    { 630.698f, 305.311f, 360.886f, 3.001970f },
    { 630.500f, 224.559f, 360.891f, 3.054330f },
    { 630.668f, 239.840f, 360.890f, 3.159050f },
    { 630.384f, 329.585f, 360.886f, 3.159050f },
    { 543.220f, 313.451f, 360.886f, 0.104720f },
    { 543.356f, 329.408f, 360.886f, 6.248280f },
    { 543.076f, 247.458f, 360.888f, 6.213370f },
    { 543.117f, 232.082f, 360.891f, 0.069813f },
    { 543.161f, 305.956f, 360.886f, 0.157080f },
    { 543.277f, 321.482f, 360.886f, 0.052360f },
    { 543.316f, 337.468f, 360.886f, 6.195920f },
    { 543.280f, 239.674f, 360.890f, 6.265730f },
    { 543.265f, 217.147f, 360.891f, 0.174533f },
    { 543.256f, 224.831f, 360.891f, 0.122173f },
};

class boss_ignis : public CreatureScript
{
    public:
        boss_ignis() : CreatureScript("boss_ignis") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_IGNIS) { }

            enum
            {
                EVENT_JET                       = 1,
                EVENT_SCORCH                    = 2,
                EVENT_SLAG_POT                  = 3,
                EVENT_GRAB_POT                  = 4,
                EVENT_CHANGE_POT                = 5,
                EVENT_END_POT                   = 6,
                EVENT_CONSTRUCT                 = 7,
                EVENT_BERSERK                   = 8,

                SPELL_FLAME_JETS                = 62680,
                SPELL_SCORCH                    = 62546,
                SPELL_SLAG_POT                  = 62717,
                SPELL_ACTIVATE_CONSTRUCT        = 62488,
                SPELL_STRENGHT                  = 64473,
                SPELL_GRAB                      = 62707,
                SPELL_BERSERK                   = 47008,

                SAY_AGGRO                       = 0,
                SAY_SUMMON                      = 1,
                SAY_SLAG_POT                    = 2,
                SAY_SCORCH                      = 3,
                SAY_SLAY                        = 4,
                SAY_BERSERK                     = 5,
                SAY_DEATH                       = 6,
                EMOTE_JETS                      = 7,

                NPC_IRON_CONSTRUCT              = 33121,
                NPC_GROUND_SCORCH               = 33221,

                ACHIEVEMENT_IGNIS_START_EVENT   = 20951,
            };

            ObjectGuid slagPotGUID;
            time_t lastConstructKillTime;
            bool shattered;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                slagPotGUID.Clear();
                shattered = false;
                lastConstructKillTime = 0;
                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEVEMENT_IGNIS_START_EVENT);
            }

            void JustReachedHome() override
            {
                for (uint8 i = 0; i < 20; ++i)
                    me->SummonCreature(33121, ConstructSP[i]);
            }

            void JustSummoned(Creature* summoned) override
            {
                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_REMOVE_BUFF)
                {
                    me->RemoveAuraFromStack(SPELL_STRENGHT);
                    // Shattered Achievement
                    time_t currConstructKillTime = sWorld->GetGameTime();

                    if ((currConstructKillTime - lastConstructKillTime) < 5)
                        shattered = true;

                    lastConstructKillTime = currConstructKillTime;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == DATA_SHATTERED)
                    return uint32(shattered);

                return 0;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_CONSTRUCT, 15000);
                events.ScheduleEvent(EVENT_SCORCH, 25000);
                events.ScheduleEvent(EVENT_JET, 30000);
                events.ScheduleEvent(EVENT_SLAG_POT, 35000);
                events.ScheduleEvent(EVENT_BERSERK, 480000);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEVEMENT_IGNIS_START_EVENT);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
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

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_JET:
                            Talk(EMOTE_JETS);
                            DoCast(me, SPELL_FLAME_JETS);
                            events.ScheduleEvent(EVENT_JET, urand(35000, 40000));
                            break;
                        case EVENT_SLAG_POT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1, 100.f, true))
                                {
                                    Talk(SAY_SLAG_POT);
                                    slagPotGUID = target->GetGUID();
                                    DoCast(target, SPELL_GRAB);
                                    events.DelayEvents(3000);
                                    events.ScheduleEvent(EVENT_GRAB_POT, 500);
                                }

                                events.ScheduleEvent(EVENT_SLAG_POT, RAID_MODE(30000, 15000));
                            }
                            break;
                        case EVENT_GRAB_POT:
                            {
                                if (Unit* slagPotTarget = ObjectAccessor::GetUnit(*me, slagPotGUID))
                                {
                                    slagPotTarget->EnterVehicle(me, 0);
                                    events.CancelEvent(EVENT_GRAB_POT);
                                    events.ScheduleEvent(EVENT_CHANGE_POT, 1000);
                                }
                            }
                            break;
                        case EVENT_CHANGE_POT:
                            {
                                if (Unit* slagPotTarget = ObjectAccessor::GetUnit(*me, slagPotGUID))
                                {
                                    DoCast(slagPotTarget, SPELL_SLAG_POT, true);
                                    slagPotTarget->EnterVehicle(me, 1);
                                    events.CancelEvent(EVENT_CHANGE_POT);
                                    events.ScheduleEvent(EVENT_END_POT, 10000);
                                }
                            }
                            break;
                        case EVENT_END_POT:
                            {
                                if (Unit* slagPotTarget = ObjectAccessor::GetUnit(*me, slagPotGUID))
                                {
                                    slagPotTarget->ExitVehicle();
                                    slagPotTarget = NULL;
                                    slagPotGUID.Clear();
                                    events.CancelEvent(EVENT_END_POT);
                                }
                            }
                            break;
                        case EVENT_SCORCH:
                            {
                                if (Unit* target = me->GetVictim())
                                    me->SummonCreature(NPC_GROUND_SCORCH, *target, TEMPSUMMON_TIMED_DESPAWN, 45000);

                                Talk(SAY_SCORCH);
                                DoCast(SPELL_SCORCH);
                                events.ScheduleEvent(EVENT_SCORCH, 25000);
                            }
                            break;
                        case EVENT_CONSTRUCT:
                            Talk(SAY_SUMMON);
                            DoCast(SPELL_STRENGHT);
                            DoCast(me, SPELL_ACTIVATE_CONSTRUCT);
                            events.ScheduleEvent(EVENT_CONSTRUCT, RAID_MODE(40000, 30000));
                            break;
                        case EVENT_BERSERK:
                            DoCast(me, SPELL_BERSERK, true);
                            Talk(SAY_BERSERK);
                            break;
                    }
                }

                DoMeleeAttackIfReady();

                EnterEvadeIfOutOfCombatArea(diff);
            }
        };
};

class npc_ignis_iron_construct : public CreatureScript
{
    public:
        npc_ignis_iron_construct() : CreatureScript("npc_ignis_iron_construct") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_HEAT          = 65667,
                SPELL_MOLTEN        = 62373,
                SPELL_BRITTLE       = 62382,
                SPELL_BRITTLE_25    = 67114,
                SPELL_SHATTER       = 62383,
            };

            bool brittled;
            bool shattered;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                brittled = false;
                shattered = false;
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                me->CastSpell(me, 62468, false);
                me->CastSpell(me, 65110, false);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_ENCOUNTER)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    {
                        //if (summoner->IsInCombat())
                        {
                            me->RemoveAura(62468);
                            me->RemoveAura(65110);
                            me->setFaction(16);
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            me->SetInCombatWithZone();
                        }
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!shattered && brittled && damage >= 5000 && me->HasAura(RAID_MODE(SPELL_BRITTLE, SPELL_BRITTLE_25)))
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (summoner->IsAIEnabled())
                            summoner->GetAI()->DoAction(ACTION_REMOVE_BUFF);

                    shattered = true;
                    DoCast(SPELL_SHATTER);
                    me->DespawnOrUnsummon(1000);
                }
            }

            void UpdateAI(uint32 /*diff*/) override
            {
                if (!UpdateVictim())
                    return;

                if (Aura* aura = me->GetAura(SPELL_HEAT))
                {
                    if (aura->GetStackAmount() >= 10)
                    {
                        me->RemoveAura(SPELL_HEAT);
                        DoCast(SPELL_MOLTEN);
                        brittled = false;
                    }
                }

                // Water pools
                if (!brittled && me->IsInWater() && me->HasAura(SPELL_MOLTEN))
                {
                    DoCast(SPELL_BRITTLE);
                    me->RemoveAura(SPELL_MOLTEN);
                    brittled = true;
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_ignis_scorch_ground : public CreatureScript
{
    public:
        npc_ignis_scorch_ground() : CreatureScript("npc_ignis_scorch_ground") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_HEAT          = 1,

                SPELL_HEAT          = 65667,
                SPELL_MOLTEN        = 62373,
                SPELL_GROUND        = 62548,

                NPC_IRON_CONSTRUCT  = 33121,
            };

            EventMap events;
            ObjectGuid constructGUID;
            bool heat;

            void Reset() override
            {
                heat = false;
                events.Reset();
                constructGUID.Clear();
                DoCast(me, SPELL_GROUND);
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (!heat && who->GetEntry() == NPC_IRON_CONSTRUCT && (!who->HasAura(SPELL_HEAT) || !who->HasAura(SPELL_MOLTEN)))
                {
                    heat = true;
                    constructGUID = who->GetGUID();
                    events.ScheduleEvent(EVENT_HEAT, 0);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_HEAT)
                {
                    Creature* construct = ObjectAccessor::GetCreature(*me, constructGUID);

                    if (construct && !construct->HasAura(SPELL_MOLTEN))
                    {
                        me->AddAura(SPELL_HEAT, construct);
                        events.ScheduleEvent(EVENT_HEAT, 1000);
                    }
                }
            }
        };
};

class spell_ignis_slag_pot : public SpellScriptLoader
{
    public:
        spell_ignis_slag_pot() : SpellScriptLoader("spell_ignis_slag_pot") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SLAG_POT_DAMAGE   = 65722,
                SPELL_SLAG_IMBUED       = 62836,
            };

            void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster &&target)
                    caster->CastSpell(target, SPELL_SLAG_POT_DAMAGE, true);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAlive())
                        target->CastSpell(target, SPELL_SLAG_IMBUED, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_ignis_activate_construct : public SpellScriptLoader
{
    public:
        spell_ignis_activate_construct() : SpellScriptLoader("spell_ignis_activate_construct") {  }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_START_ENCOUNTER);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_ignis_shattered : public AchievementCriteriaScript
{
    public:
        achievement_ignis_shattered() : AchievementCriteriaScript("achievement_ignis_shattered") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            if (target && target->IsAIEnabled())
                return target->GetAI()->GetData(DATA_SHATTERED) != 0;

            return false;
        }
};

void AddSC_boss_ignis()
{
    new boss_ignis();
    new npc_ignis_iron_construct();
    new npc_ignis_scorch_ground();

    new spell_ignis_slag_pot();
    new spell_ignis_activate_construct();

    new achievement_ignis_shattered();
}
