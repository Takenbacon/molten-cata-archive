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
#include "ulduar.h"

enum AssemblyActions
{
    ACTION_SUPERCHARGE  = -1,
    ACTION_ADD_CHARGE   = -2,

    TYPE_I_CHOOSE_YOU   = 1,
};

const Position RoomCenter = { 1585.680054f, 121.222f, 427.350006f };

class boss_steelbreaker : public CreatureScript
{
    public:
        boss_steelbreaker() : CreatureScript("boss_steelbreaker") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ASSEMBLY_OF_IRON) { }

            enum
            {
                EVENT_FUSION_PUNCH                  = 1,
                EVENT_STATIC_DISRUPTION             = 2,
                EVENT_OVERWHELMING_POWER            = 3,

                SPELL_HIGH_VOLTAGE                  = 61890,
                SPELL_FUSION_PUNCH                  = 61903,
                SPELL_STATIC_DISRUPTION             = 61911,
                SPELL_OVERWHELMING_POWER            = 64637,
                SPELL_ELECTRICAL_CHARGE             = 61900,
                SPELL_SUPERCHARGE                   = 61920,
                SPELL_BERSERK                       = 47008,
                SPELL_KILL_CREDIT                   = 65195,
                SPELL_IRON_BOOT_FLASK               = 58501,

                SAY_STEELBREAKER_AGGRO              = 0,
                SAY_STEELBREAKER_SLAY               = 1,
                SAY_STEELBREAKER_POWER              = 2,
                SAY_STEELBREAKER_DEATH              = 3,
                SAY_STEELBREAKER_ENCOUNTER_DEFEATED = 4,
                SAY_STEELBREAKER_BERSERK            = 5,

                ACTION_BERSERK                      = 1,
            };

            uint8 phase;

            void Reset() override
            {
                _Reset();
                phase = 1;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_I_CHOOSE_YOU)
                    return (phase >= 3) ? 1 : 0;

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SUPERCHARGE:
                        {
                            me->SetFullHealth();
                            events.Reset();
                            events.ScheduleEvent(EVENT_FUSION_PUNCH, 15000);
                            ++phase;

                            if (phase == 2)
                                events.ScheduleEvent(EVENT_STATIC_DISRUPTION, 30000);

                            if (phase == 3)
                            {
                                DoCast(me, SPELL_ELECTRICAL_CHARGE);
                                events.ScheduleEvent(EVENT_OVERWHELMING_POWER, urand(2000, 5000));
                            }
                        }
                        break;
                    case ACTION_BERSERK:
                        Talk(SAY_STEELBREAKER_BERSERK);
                        DoCast(SPELL_BERSERK);
                        break;
                    case ACTION_DONE_ENCOUNTER:
                        summons.DespawnAll();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_STEELBREAKER_AGGRO);
                DoCast(me, SPELL_HIGH_VOLTAGE);
                events.ScheduleEvent(EVENT_FUSION_PUNCH, 15000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_STEELBREAKER_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (phase < 3 && me->GetHealth() <= damage)
                {
                    me->SetLootRecipient(NULL);
                    me->SetPlayerDamageReq(me->GetMaxHealth() * 2);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                instance->SetBossState(BOSS_ASSEMBLY_OF_IRON, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (instance->GetBossState(BOSS_ASSEMBLY_OF_IRON) == DONE)
                {
                    Talk(SAY_STEELBREAKER_ENCOUNTER_DEFEATED);
                    DoCastAOE(SPELL_KILL_CREDIT, true);
                }
                else
                {
                    Talk(SAY_STEELBREAKER_DEATH);
                    DoCastAOE(SPELL_SUPERCHARGE, true);
                    me->SetLootRecipient(NULL);
                }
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
                        case EVENT_FUSION_PUNCH:
                            DoCastVictim(SPELL_FUSION_PUNCH);
                            events.ScheduleEvent(EVENT_FUSION_PUNCH, urand(13000, 22000));
                            break;
                        case EVENT_STATIC_DISRUPTION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_STATIC_DISRUPTION);

                                events.ScheduleEvent(EVENT_STATIC_DISRUPTION, urand(20000, 40000));
                            }
                            break;
                        case EVENT_OVERWHELMING_POWER:
                            Talk(SAY_STEELBREAKER_POWER);
                            DoCastVictim(SPELL_OVERWHELMING_POWER);
                            events.ScheduleEvent(EVENT_OVERWHELMING_POWER, RAID_MODE(60000, 35000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_runemaster_molgeim : public CreatureScript
{
    public:
        boss_runemaster_molgeim() : CreatureScript("boss_runemaster_molgeim") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ASSEMBLY_OF_IRON) { }

            enum
            {
                EVENT_RUNE_OF_POWER             = 1,
                EVENT_SHIELD_OF_RUNES           = 2,
                EVENT_RUNE_OF_DEATH             = 3,
                EVENT_RUNE_OF_SUMMONING         = 4,
                EVENT_LIGHTNING_BLAST           = 5,

                SPELL_SHIELD_OF_RUNES           = 62274,
                SPELL_SUMMON_RUNE_OF_POWER      = 63513,
                SPELL_RUNE_OF_DEATH             = 62269,
                SPELL_RUNE_OF_SUMMONING         = 62273,
                SPELL_BERSERK                   = 47008,
                SPELL_KILL_CREDIT               = 65195,
                SPELL_IRON_BOOT_FLASK           = 58501,
                SPELL_SUPERCHARGE               = 61920,

                SAY_MOLGEIM_AGGRO               = 0,
                SAY_MOLGEIM_SLAY                = 1,
                SAY_MOLGEIM_RUNE_DEATH          = 2,
                SAY_MOLGEIM_SUMMON              = 3,
                SAY_MOLGEIM_DEATH               = 4,
                SAY_MOLGEIM_ENCOUNTER_DEFEATED  = 5,
                SAY_MOLGEIM_BERSERK             = 6,

                ACTION_BERSERK                  = 1,
            };

            uint8 phase;

            void Reset() override
            {
                _Reset();
                phase = 1;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_I_CHOOSE_YOU)
                    return (phase >= 3) ? 1 : 0;

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SUPERCHARGE:
                        {
                            me->SetFullHealth();
                            events.Reset();
                            events.ScheduleEvent(EVENT_SHIELD_OF_RUNES, 27000);
                            events.ScheduleEvent(EVENT_RUNE_OF_POWER, 25000);
                            ++phase;

                            if (phase == 2)
                                events.ScheduleEvent(EVENT_RUNE_OF_DEATH, 30000);

                            if (phase == 3)
                                events.ScheduleEvent(EVENT_RUNE_OF_SUMMONING, urand(20000, 30000));
                        }
                        break;
                    case ACTION_BERSERK:
                        Talk(SAY_MOLGEIM_BERSERK);
                        DoCast(SPELL_BERSERK);
                        break;
                    case ACTION_DONE_ENCOUNTER:
                        summons.DespawnAll();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_MOLGEIM_AGGRO);
                events.ScheduleEvent(EVENT_SHIELD_OF_RUNES, 30000);
                events.ScheduleEvent(EVENT_RUNE_OF_POWER, 20000);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_MOLGEIM_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (phase < 3 && me->GetHealth() <= damage)
                {
                    me->SetLootRecipient(NULL);
                    me->SetPlayerDamageReq(me->GetMaxHealth() * 2);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                instance->SetBossState(BOSS_ASSEMBLY_OF_IRON, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (instance->GetBossState(BOSS_ASSEMBLY_OF_IRON) == DONE)
                {
                    Talk(SAY_MOLGEIM_ENCOUNTER_DEFEATED);
                    DoCastAOE(SPELL_KILL_CREDIT, true);
                }
                else
                {
                    Talk(SAY_MOLGEIM_DEATH);
                    DoCastAOE(SPELL_SUPERCHARGE, true);
                    me->SetLootRecipient(NULL);
                }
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
                        case EVENT_RUNE_OF_POWER:
                            {
                                Unit* target = me;

                                if (Creature* boss = ObjectAccessor::GetCreature(*me, instance->GetGuidData(RAND(DATA_STEELBREAKER, DATA_BRUNDIR))))
                                    if (boss->IsAlive())
                                        target = boss;

                                DoCast(target, SPELL_SUMMON_RUNE_OF_POWER);
                                events.ScheduleEvent(EVENT_RUNE_OF_POWER, 60000);
                            }
                            break;
                        case EVENT_SHIELD_OF_RUNES:
                            DoCast(me, SPELL_SHIELD_OF_RUNES);
                            events.ScheduleEvent(EVENT_SHIELD_OF_RUNES, urand(27000, 34000));
                            break;
                        case EVENT_RUNE_OF_DEATH:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_RUNE_OF_DEATH);

                                Talk(SAY_MOLGEIM_RUNE_DEATH);
                                events.ScheduleEvent(EVENT_RUNE_OF_DEATH, urand(30000, 40000));
                            }
                            break;
                        case EVENT_RUNE_OF_SUMMONING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_RUNE_OF_SUMMONING);

                                Talk(SAY_MOLGEIM_SUMMON);
                                events.ScheduleEvent(EVENT_RUNE_OF_SUMMONING, urand(30000, 45000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_stormcaller_brundir : public CreatureScript
{
    public:
        boss_stormcaller_brundir() : CreatureScript("boss_stormcaller_brundir") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_ASSEMBLY_OF_IRON) { }

            enum
            {
                EVENT_CHAIN_LIGHTNING           = 1,
                EVENT_OVERLOAD                  = 2,
                EVENT_LIGHTNING_WHIRL           = 3,
                EVENT_LIGHTNING_TENDRILS        = 4,
                EVENT_FLIGHT                    = 5,
                EVENT_FLIGHT_CHANGE_TARGET      = 6,
                EVENT_ENDFLIGHT                 = 7,
                EVENT_LAND                      = 8,
                EVENT_MOVE_POSITION             = 9,

                SPELL_CHAIN_LIGHTNING           = 61879,
                SPELL_OVERLOAD                  = 61869,
                SPELL_LIGHTNING_WHIRL           = 61915,
                SPELL_LIGHTNING_TENDRILS        = 61887,
                SPELL_LIGHTNING_TENDRILS_VISUAL = 61883,
                SPELL_STORMSHIELD               = 64187,
                SPELL_BERSERK                   = 47008,
                SPELL_KILL_CREDIT               = 65195,
                SPELL_SUPERCHARGE               = 61920,

                SAY_BRUNDIR_AGGRO               = 0,
                SAY_BRUNDIR_SLAY                = 1,
                SAY_BRUNDIR_SPECIAL             = 2,
                SAY_BRUNDIR_FLIGHT              = 3,
                SAY_BRUNDIR_DEATH               = 4,
                SAY_BRUNDIR_ENCOUNTER_DEFEATED  = 5,
                SAY_BRUNDIR_BERSERK             = 6,
                EMOTE_BRUNDIR_OVERLOAD          = 7,

                ACTION_BERSERK                  = 1,
            };

            ObjectGuid tetendrillsTargetGUID;
            uint8 phase;

            void Reset() override
            {
                _Reset();
                phase = 1;
                tetendrillsTargetGUID.Clear();
                SetCombatMovement(false);
                me->SetDisableGravity(false);
                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, 0);
                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, false);  // Should be interruptable unless overridden by spell (Overload)
                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, false);       // Reset immumity, brundir should be stunnable by default
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_I_CHOOSE_YOU)
                    return (phase >= 3) ? 1 : 0;

                return 0;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SUPERCHARGE:
                        {
                            me->SetFullHealth();
                            events.Reset();
                            events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(7000, 12000));
                            events.ScheduleEvent(EVENT_OVERLOAD, urand(40000, 50000));
                            ++phase;

                            if (phase == 2)
                                events.ScheduleEvent(EVENT_LIGHTNING_WHIRL, urand(15000, 25000));

                            if (phase == 3)
                            {
                                DoCast(me, SPELL_STORMSHIELD);
                                SetCombatMovement(true);
                                AttackStart(me->GetVictim());
                                events.ScheduleEvent(EVENT_LIGHTNING_TENDRILS, urand(50000, 60000));
                                me->ApplySpellImmune(0, IMMUNITY_MECHANIC, MECHANIC_STUN, true); // Apply immumity to stuns
                            }
                        }
                        break;
                    case ACTION_BERSERK:
                        Talk(SAY_BRUNDIR_BERSERK);
                        DoCast(SPELL_BERSERK);
                        break;
                    case ACTION_DONE_ENCOUNTER:
                        summons.DespawnAll();
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_BRUNDIR_AGGRO);
                events.ScheduleEvent(EVENT_MOVE_POSITION, 1000);
                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, 4000);
                events.ScheduleEvent(EVENT_OVERLOAD, urand(60000, 120000));
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_BRUNDIR_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (phase < 3 && me->GetHealth() <= damage)
                {
                    me->SetLootRecipient(NULL);
                    me->SetPlayerDamageReq(me->GetMaxHealth() * 2);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
                instance->SetBossState(BOSS_ASSEMBLY_OF_IRON, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (instance->GetBossState(BOSS_ASSEMBLY_OF_IRON) == DONE)
                {
                    Talk(SAY_BRUNDIR_ENCOUNTER_DEFEATED);
                    DoCastAOE(SPELL_KILL_CREDIT, true);
                    summons.DespawnAll();
                }
                else
                {
                    Talk(SAY_BRUNDIR_DEATH);
                    DoCastAOE(SPELL_SUPERCHARGE, true);
                    me->SetLootRecipient(NULL);
                }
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
                        case EVENT_CHAIN_LIGHTNING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_CHAIN_LIGHTNING);

                                events.ScheduleEvent(EVENT_CHAIN_LIGHTNING, urand(2500, 5000));
                            }
                            break;
                        case EVENT_OVERLOAD:
                            Talk(EMOTE_BRUNDIR_OVERLOAD);
                            Talk(SAY_BRUNDIR_SPECIAL);
                            DoCast(SPELL_OVERLOAD);
                            events.ScheduleEvent(EVENT_OVERLOAD, urand(60000, 120000));
                            break;
                        case EVENT_LIGHTNING_WHIRL:
                            DoCast(SPELL_LIGHTNING_WHIRL);
                            events.ScheduleEvent(EVENT_LIGHTNING_WHIRL, urand(15000, 20000));
                            break;
                        case EVENT_LIGHTNING_TENDRILS:
                            {
                                if (Unit* victim = me->GetVictim())
                                    tetendrillsTargetGUID = victim->GetGUID();

                                Talk(SAY_BRUNDIR_FLIGHT);
                                DoCast(me, SPELL_LIGHTNING_TENDRILS);
                                DoCast(me, SPELL_LIGHTNING_TENDRILS_VISUAL);
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();
                                me->SetDisableGravity(true);
                                me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER);
                                me->GetMotionMaster()->MoveSplinePoint(me->GetPositionX(), me->GetPositionY(), RoomCenter.GetPositionZ() + 10.f, 0.f, false, true);
                                events.DelayEvents(35000);
                                events.ScheduleEvent(EVENT_FLIGHT, 1500);
                                events.ScheduleEvent(EVENT_FLIGHT_CHANGE_TARGET, urand(5000, 10000));
                                events.ScheduleEvent(EVENT_ENDFLIGHT, 32500);
                                events.ScheduleEvent(EVENT_LIGHTNING_TENDRILS, 90000);
                            }
                            break;
                        case EVENT_FLIGHT:
                            {
                                if (Unit* target = ObjectAccessor::GetUnit(*me, tetendrillsTargetGUID))
                                {
                                    if (target->IsAlive())
                                    {
                                        me->GetMotionMaster()->MoveSplinePoint(target->GetPositionX(), target->GetPositionY(), RoomCenter.GetPositionZ() + 10.f, 0.f, false, true);
                                        events.ScheduleEvent(EVENT_FLIGHT, 500);
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_FLIGHT_CHANGE_TARGET, 0);
                                events.ScheduleEvent(EVENT_FLIGHT, 500);
                            }
                            break;
                        case EVENT_FLIGHT_CHANGE_TARGET:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM))
                                    tetendrillsTargetGUID = target->GetGUID();

                                events.ScheduleEvent(EVENT_FLIGHT_CHANGE_TARGET, urand(5000, 10000));
                            }
                            break;
                        case EVENT_ENDFLIGHT:
                            me->GetMotionMaster()->MoveSplinePoint(me->GetPositionX(), me->GetPositionY(), RoomCenter.GetPositionZ(), 0.f, false, true);
                            events.CancelEvent(EVENT_FLIGHT);
                            events.ScheduleEvent(EVENT_LAND, me->GetSplineDuration() + 250);
                            break;
                        case EVENT_LAND:
                            me->SetDisableGravity(false);
                            me->SetByteFlag(UNIT_FIELD_BYTES_1, 3, 0);
                            me->RemoveAurasDueToSpell(sSpellMgr->GetSpellIdForDifficulty(SPELL_LIGHTNING_TENDRILS, me));
                            me->RemoveAurasDueToSpell(SPELL_LIGHTNING_TENDRILS_VISUAL);
                            me->getThreatManager().resetAllAggro();
                            me->SetReactState(REACT_AGGRESSIVE);
                            break;
                        case EVENT_MOVE_POSITION:
                            {
                                if (!me->isMoving() && me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    float x, y;
                                    float dist = frand(15.f, 30.f);
                                    float angle = frand(float(-M_PI * 2), float(M_PI * 2));
                                    x = RoomCenter.GetPositionX() + dist * std::cos(angle);
                                    y = RoomCenter.GetPositionY() + dist * std::sin(angle);
                                    me->GetMotionMaster()->MoveSplinePoint(x, y, RoomCenter.GetPositionZ(), 0.f, false);
                                }

                                events.ScheduleEvent(EVENT_MOVE_POSITION, urand(5000, 10000));
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_assembly_shield_of_runes : public SpellScriptLoader
{
    public:
        spell_assembly_shield_of_runes() : SpellScriptLoader("spell_assembly_shield_of_runes") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_HIELD_OF_RUNES_BUFF = 62277,
            };

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
                        caster->CastSpell(caster, SPELL_HIELD_OF_RUNES_BUFF, false);
            }

            void Register() override
            {
                 AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_SCHOOL_ABSORB, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_assembly_rune_of_summoning : public SpellScriptLoader
{
    public:
        spell_assembly_rune_of_summoning() : SpellScriptLoader("spell_assembly_rune_of_summoning") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_RUNE_OF_SUMMONING_SUMMON = 62020,
            };

            void HandlePeriodic(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();

                if (target && target->IsSummon())
                    target->CastSpell(target, SPELL_RUNE_OF_SUMMONING_SUMMON, true, NULL, aurEff, target->ToTempSummon()->GetSummonerGUID());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_assembly_supercharge : public SpellScriptLoader
{
    public:
        spell_assembly_supercharge() : SpellScriptLoader("spell_assembly_supercharge") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_SUPERCHARGE);
            }

            void Register()
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const
        {
            return new spell_script_impl();
        }
};

class spell_assembly_electrical_charge : public SpellScriptLoader
{
    public:
        spell_assembly_electrical_charge() : SpellScriptLoader("spell_assembly_electrical_charge") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnProc(AuraEffect const* /*aurEff*/, ProcEventInfo& /*eventInfo*/)
            {
                PreventDefaultAction();
                Unit* target = GetTarget();
                Unit* caster = GetCaster();

                if (target && caster)
                    target->m_Events.AddEvent(new DelayEventCastSpell(target, 61901, caster->GetGUID()), target->m_Events.CalculateTime(250));
            }

            void Register() override
            {
                OnEffectProc += AuraEffectProcFn(aura_script_impl::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_assembly_overload_summon : public SpellScriptLoader
{
    public:
        spell_assembly_overload_summon() : SpellScriptLoader("spell_assembly_overload_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellDestination& dest)
            {
                Position const offset = { 0.f, 0.f, 3.f, 0.f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER_FRONT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_assembly_i_choose_you : public AchievementCriteriaScript
{
    public:
        achievement_assembly_i_choose_you() : AchievementCriteriaScript("achievement_assembly_i_choose_you") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
        {
            return target && target->GetAI()->GetData(TYPE_I_CHOOSE_YOU);
        }
};

class achievement_but_i_am_on_your_side : public AchievementCriteriaScript
{
    public:
        achievement_but_i_am_on_your_side() : AchievementCriteriaScript("achievement_but_i_am_on_your_side") { }

    private:
        enum
        {
            SPELL_IRON_BOOT_FLASK = 58501,
        };

        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* player, Unit* target)
        {
            return target && target->GetAI()->GetData(TYPE_I_CHOOSE_YOU) && player->HasAura(SPELL_IRON_BOOT_FLASK);
        }
};

void AddSC_boss_assembly_of_iron()
{
    new boss_steelbreaker();
    new boss_runemaster_molgeim();
    new boss_stormcaller_brundir();

    new achievement_assembly_i_choose_you();
    new achievement_but_i_am_on_your_side();

    new spell_assembly_shield_of_runes();
    new spell_assembly_rune_of_summoning();
    new spell_assembly_supercharge();
    new spell_assembly_electrical_charge();
    new spell_assembly_overload_summon();
}
