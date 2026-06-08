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
    ACTION_EMERGE               = -1,
    ACTION_STONE_GRIP           = -2,

    SPELL_STONE_GRIP_PROTECTION = 1032930,
};

const Position RubbleStalkerSP[2]=
{
    { 1776.969971f, -44.8396f, 448.888f },
    { 1777.819946f, -3.50803f, 448.888f },
};

class boss_kologarn : public CreatureScript
{
    public:
        boss_kologarn() : CreatureScript("boss_kologarn") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_KOLOGARN) { }

            enum
            {
                EVENT_MELEE_CHECK                   = 1,
                EVENT_SMASH                         = 2,
                EVENT_SWEEP                         = 3,
                EVENT_STONE_SHOUT                   = 4,
                EVENT_STONE_GRIP                    = 5,
                EVENT_FOCUSED_EYEBEAM               = 6,
                EVENT_RESPAWN_LEFT_ARM              = 7,
                EVENT_RESPAWN_RIGHT_ARM             = 8,
                EVENT_ENRAGE                        = 9,

                SPELL_ARM_DEAD_DAMAGE_10            = 63629,
                SPELL_ARM_DEAD_DAMAGE_25            = 63979,
                SPELL_TWO_ARM_SMASH                 = 63356,
                SPELL_ONE_ARM_SMASH                 = 63573,
                SPELL_ARM_SWEEP                     = 63766,
                SPELL_STONE_SHOUT                   = 63716,
                SPELL_PETRIFY_BREATH                = 62030,
                SPELL_STONE_GRIP                    = 62166,
                SPELL_SUMMON_RUBBLE                 = 63633,
                SPELL_FALLING_RUBBLE                = 63821,
                SPELL_ARM_RESPAWN_VISUAL            = 64753,
                SPELL_SUMMON_FOCUSED_EYEBEAM        = 63342,
                SPELL_FOCUSED_EYEBEAM_VISUAL_LEFT   = 63676,
                SPELL_FOCUSED_EYEBEAM_VISUAL_RIGHT  = 63702,
                SPELL_KILL_ARMS                     = 63628,
                SPELL_KOLOGARN_REDUCE_PARRY         = 64651,
                SPELL_KOLOGARN_PACIFY               = 63726,
                SPELL_KOLOGARN_UNK_0                = 65219,
                SPELL_BERSERK                       = 47008,
                SPELL_STONE_GRIP_CANCEL             = 65594,

                NPC_RUBBLE_STALKER                  = 33809,
                NPC_FOCUSED_EYEBEAM                 = 33632,
                NPC_FOCUSED_EYEBEAM_RIGHT           = 33802,
                NPC_LEFT_ARM                        = 32933,
                NPC_RIGHT_ARM                       = 32934,
                NPC_RUBBLE                          = 33768,

                SAY_AGGRO                           = 0,
                SAY_SLAY                            = 1,
                SAY_LEFT_ARM_GONE                   = 2,
                SAY_RIGHT_ARM_GONE                  = 3,
                SAY_SHOCKWAVE                       = 4,
                SAY_GRAB_PLAYER                     = 5,
                SAY_DEATH                           = 6,
                SAY_BERSERK                         = 7,
                EMOTE_STONE_GRIP                    = 8,

                ID_LEFT                             = 0,
                ID_RIGHT                            = 1,
            };

            ObjectGuid rubbleStalkerGUID[2];
            ObjectGuid armGUID[2];
            bool emerged;

            void InitializeAI() override
            {
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);

                if (instance->GetBossState(BOSS_KOLOGARN) == DONE)
                {
                    emerged = true;
                    me->setFaction(35);
                    me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                    me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                }
                else
                {
                    emerged = false;
                    EnterEvadeMode();
                    me->SetStandState(UNIT_STAND_STATE_SUBMERGED);

                    for (uint8 i = ID_LEFT; i <= ID_RIGHT; ++i)
                        if (Creature* stalker = me->SummonCreature(NPC_RUBBLE_STALKER, RubbleStalkerSP[i]))
                            rubbleStalkerGUID[i] = stalker->GetGUID();
                }
            }

            void Reset() override
            {
                if (instance->GetBossState(BOSS_KOLOGARN) == DONE)
                    return;

                if (Creature* stalker = ObjectAccessor::GetCreature(*me, rubbleStalkerGUID[ID_RIGHT]))
                    stalker->CastSpell((Unit*)NULL, SPELL_STONE_GRIP_CANCEL, true);

                _Reset();
                DespawnCreature(armGUID[ID_RIGHT]);
                DespawnCreature(armGUID[ID_LEFT]);
                DoCast(SPELL_KOLOGARN_REDUCE_PARRY);
                instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());
            }

            void JustReachedHome() override
            {
                if (instance->GetBossState(BOSS_KOLOGARN) == DONE)
                    return;

                if (Creature* arm = me->SummonCreature(NPC_LEFT_ARM, *me))
                {
                    armGUID[ID_LEFT] = arm->GetGUID();
                    arm->EnterVehicle(me, 0);
                }

                if (Creature* arm = me->SummonCreature(NPC_RIGHT_ARM, *me))
                {
                    armGUID[ID_RIGHT] = arm->GetGUID();
                    arm->EnterVehicle(me, 1);
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_EMERGE:
                        {
                            if (!emerged)
                            {
                                emerged = true;
                                me->CastSpell(me, SPELL_ARM_RESPAWN_VISUAL, false);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                me->SetStandState(UNIT_STAND_STATE_STAND);
                                me->HandleEmoteCommand(EMOTE_ONESHOT_EMERGE);
                            }
                        }
                        break;
                    case ACTION_STONE_GRIP:
                        Talk(SAY_GRAB_PLAYER);
                        Talk(EMOTE_STONE_GRIP);
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_LEFT_ARM:
                        {
                            if (instance->GetBossState(BOSS_KOLOGARN) != DONE)
                            {
                                Talk(SAY_LEFT_ARM_GONE);
                                ArmdDied(summoned, ID_LEFT);
                                events.ScheduleEvent(EVENT_RESPAWN_LEFT_ARM, 30000);
                            }
                        }
                        break;
                    case NPC_RIGHT_ARM:
                        {
                            if (instance->GetBossState(BOSS_KOLOGARN) != DONE)
                            {
                                Talk(SAY_RIGHT_ARM_GONE);
                                ArmdDied(summoned, ID_RIGHT);
                                events.ScheduleEvent(EVENT_RESPAWN_RIGHT_ARM, 30000);
                            }
                        }
                        break;
                }
            }

            void ArmdDied(Creature* arm, uint8 sideId)
            {
                armGUID[sideId].Clear();
                arm->CastSpell(me, RAID_MODE(SPELL_ARM_DEAD_DAMAGE_10, SPELL_ARM_DEAD_DAMAGE_25), true);

                if (instance->GetBossState(BOSS_KOLOGARN) != DONE)
                {
                    if (Creature* stalker = ObjectAccessor::GetCreature(*me, rubbleStalkerGUID[sideId]))
                    {
                        stalker->CastSpell(stalker, SPELL_FALLING_RUBBLE, true);
                        stalker->CastSpell(stalker, SPELL_SUMMON_RUBBLE, true, NULL, NULL, me->GetGUID());
                    }

                    if (armGUID[ID_RIGHT].IsEmpty() && armGUID[ID_LEFT].IsEmpty())
                        events.ScheduleEvent(EVENT_STONE_SHOUT, 1000);

                    instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, CRITERIA_DISARMED);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_FOCUSED_EYEBEAM:
                        summoned->CastSpell(me, SPELL_FOCUSED_EYEBEAM_VISUAL_LEFT, true);
                        break;
                    case NPC_FOCUSED_EYEBEAM_RIGHT:
                        summoned->CastSpell(me, SPELL_FOCUSED_EYEBEAM_VISUAL_RIGHT, true);
                        break;
                    case NPC_RUBBLE_STALKER:
                        return;
                    case NPC_LEFT_ARM:
                    case NPC_RIGHT_ARM:
                        summoned->SetReactState(REACT_PASSIVE);
                        return;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                    who->setVehicleEjectPos(who);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (instance->GetBossState(BOSS_KOLOGARN) == DONE)
                    return;

                _EnterCombat();
                Talk(SAY_AGGRO);
                me->SetReactState(REACT_AGGRESSIVE);
                events.ScheduleEvent(EVENT_SMASH, 5000);
                events.ScheduleEvent(EVENT_SWEEP, 19000);
                events.ScheduleEvent(EVENT_MELEE_CHECK, 20000);
                events.ScheduleEvent(EVENT_FOCUSED_EYEBEAM, 21000);
                events.ScheduleEvent(EVENT_STONE_GRIP, 25000);
                events.ScheduleEvent(EVENT_ENRAGE, 600000);

                if (Creature* arm = ObjectAccessor::GetCreature(*me, armGUID[ID_RIGHT]))
                    arm->SetInCombatWithZone();

                if (Creature* arm = ObjectAccessor::GetCreature(*me, armGUID[ID_LEFT]))
                    arm->SetInCombatWithZone();
            }

            void KilledUnit(Unit* who) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER)
                    Talk(SAY_SLAY);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (me->GetHealth() <= damage)
                {
                    damage = 0;

                    if (instance->GetBossState(BOSS_KOLOGARN) != DONE)
                    {

                        if (Player* player = instance->GetValidLootRecipient())
                            player->RewardPlayerAndGroupAtKill(me, false);

                        if (Creature* stalker = ObjectAccessor::GetCreature(*me, rubbleStalkerGUID[ID_RIGHT]))
                            stalker->CastSpell((Unit*)NULL, SPELL_STONE_GRIP_CANCEL, true);

                        _JustDied();
                        Talk(SAY_DEATH);
                        me->RemoveAllAurasOnEvade();
                        me->CastSpell(me, SPELL_KOLOGARN_PACIFY, false);
                        me->CastSpell((Unit*)NULL, SPELL_KILL_ARMS, false);
                        me->SetFlag(UNIT_DYNAMIC_FLAGS, UNIT_DYNFLAG_DEAD);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->SetFlag(UNIT_FIELD_FLAGS_2, UNIT_FLAG2_FEIGN_DEATH);
                        me->SetReactState(REACT_PASSIVE);
                        me->DeleteThreatList();
                        me->CombatStop(true);
                        me->setFaction(35);
                        instance->DoRemoveAurasOfCasterOnPlayers(me->GetGUID());
                    }
                }
            }

            Unit* SelectVictim()
            {
                Unit* mainTarget = NULL;

                auto const& tauntAuras = me->GetAuraEffectsByType(SPELL_AURA_MOD_TAUNT);

                if (!tauntAuras.empty())
                {
                    // Auras are pushed_back, last caster will be on the end
                    for (auto aura = tauntAuras.rbegin(); aura != tauntAuras.rend(); ++aura)
                    {
                        if (Unit* caster = (*aura)->GetCaster())
                        {
                            if (me->CanSeeOrDetect(caster, true) && me->IsValidAttackTarget(caster) && caster->isInAccessiblePlaceFor(me))
                            {
                                if (me->IsWithinMeleeRange(caster))
                                {
                                    AttackStart(caster);
                                    return caster;
                                }
                                else if (!mainTarget)
                                    mainTarget = caster;
                            }
                        }
                    }
                }

                if (mainTarget)
                {
                    AttackStart(mainTarget);
                    return mainTarget;
                }

                float mainTargetThreat = std::numeric_limits<float>::lowest();
                float threat = std::numeric_limits<float>::lowest();
                Unit* target = NULL;

                auto const& threatlist = me->getThreatManager().getThreatList();

                for (auto i = threatlist.begin(); i != threatlist.end(); ++i)
                {
                    if (Unit* currTarget = ObjectAccessor::GetUnit((*me), (*i)->getUnitGuid()))
                    {
                        if (me->CanSeeOrDetect(currTarget, true) && me->IsValidAttackTarget(currTarget) && currTarget->isInAccessiblePlaceFor(me))
                        {
                            if (me->IsWithinMeleeRange(currTarget))
                            {
                                if (((*i)->getThreat() > threat))
                                {
                                    threat = (*i)->getThreat();
                                    target = currTarget;
                                }
                            }
                            else
                            {
                                if (((*i)->getThreat() > mainTargetThreat))
                                {
                                    mainTargetThreat = (*i)->getThreat();
                                    mainTarget = currTarget;
                                }
                            }
                        }
                    }
                }

                if (target)
                {
                    AttackStart(target);
                    return target;
                }
                else if (mainTarget)
                {
                    AttackStart(mainTarget);
                    return mainTarget;
                }

                EnterEvadeMode();
                return NULL;
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                return SelectVictim();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MELEE_CHECK:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                    DoCast(SPELL_PETRIFY_BREATH);

                                events.ScheduleEvent(EVENT_MELEE_CHECK, 1000);
                            }
                            break;
                        case EVENT_SWEEP:
                            DoCast(SPELL_ARM_SWEEP);
                            events.ScheduleEvent(EVENT_SWEEP, 25000);
                            break;
                        case EVENT_SMASH:
                            {
                                if (!(armGUID[ID_RIGHT].IsEmpty() && armGUID[ID_LEFT].IsEmpty()))
                                    DoCastVictim(SPELL_TWO_ARM_SMASH);
                                else if (!armGUID[ID_RIGHT].IsEmpty() || !armGUID[ID_LEFT].IsEmpty())
                                    DoCastVictim(SPELL_ONE_ARM_SMASH);

                                events.ScheduleEvent(EVENT_SMASH, 15000);
                            }
                            break;
                        case EVENT_STONE_SHOUT:
                            DoCastVictim(SPELL_STONE_SHOUT);
                            events.ScheduleEvent(EVENT_STONE_SHOUT, 2000);
                            break;
                        case EVENT_ENRAGE:
                            Talk(SAY_BERSERK);
                            DoCast(SPELL_BERSERK);
                            break;
                        case EVENT_STONE_GRIP:
                            {
                                if (!armGUID[ID_RIGHT].IsEmpty())
                                    DoCast(SPELL_STONE_GRIP);

                                events.ScheduleEvent(EVENT_STONE_GRIP, 25000);
                            }
                            break;
                        case EVENT_FOCUSED_EYEBEAM:
                            me->CastSpell((Unit*)NULL, SPELL_SUMMON_FOCUSED_EYEBEAM, false);
                            events.ScheduleEvent(EVENT_FOCUSED_EYEBEAM, urand(15000, 35000));
                            break;
                        case EVENT_RESPAWN_LEFT_ARM:
                            {
                                if (Creature* arm = me->SummonCreature(NPC_LEFT_ARM, *me))
                                {
                                    armGUID[ID_LEFT] = arm->GetGUID();
                                    arm->CastSpell(arm, SPELL_ARM_RESPAWN_VISUAL, false);
                                    arm->EnterVehicle(me, 0);
                                }

                                events.CancelEvent(EVENT_STONE_SHOUT);
                            }
                            break;
                        case EVENT_RESPAWN_RIGHT_ARM:
                            {
                                if (Creature* arm = me->SummonCreature(NPC_RIGHT_ARM, *me))
                                {
                                    armGUID[ID_RIGHT] = arm->GetGUID();
                                    arm->CastSpell(arm, SPELL_ARM_RESPAWN_VISUAL, false);
                                    arm->EnterVehicle(me, 1);
                                }

                                events.CancelEvent(EVENT_STONE_SHOUT);
                            }
                            break;
                    }
                }

                if (!armGUID[ID_RIGHT].IsEmpty() || !armGUID[ID_LEFT].IsEmpty())
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_kologarn_focused_eyebeam : public CreatureScript
{
    public:
        npc_kologarn_focused_eyebeam() : CreatureScript("npc_kologarn_focused_eyebeam") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_FOCUSED_EYEBEAM_PERIODIC  = 63347,
            };

            void IsSummonedBy(Unit* summoner) override
            {
                me->CastSpell(me, SPELL_FOCUSED_EYEBEAM_PERIODIC, true);
                me->GetMotionMaster()->MoveFollow(summoner, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, true, 5.f);

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* kologarn = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_KOLOGARN)))
                        if (kologarn->IsAIEnabled())
                            kologarn->AI()->JustSummoned(me);
            }

            void UpdateAI(uint32 diff) override { }
        };
};

class npc_kologarn_right_arm : public CreatureScript
{
    public:
        npc_kologarn_right_arm() : CreatureScript("npc_kologarn_right_arm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                SPELL_STONE_GRIP_10 = 64290,
                SPELL_STONE_GRIP_25 = 64292,
            };

            void InitializeAI() override
            {
                SetCombatMovement(false);
            }

            void PassengerBoarded(Unit* who, int8 /*seatId*/, bool apply)
            {
                if (!apply)
                {
                    Position exitPosition;
                    exitPosition.m_positionX = 1760.f + frand(-3.0f, 3.0f);
                    exitPosition.m_positionY = -10.f + frand(-3.0f, 3.0f);
                    exitPosition.m_positionZ = 457.f;
                    who->setVehicleEjectPos(&exitPosition);
                    who->RemoveAura(SPELL_STONE_GRIP_PROTECTION);
                    who->RemoveAurasDueToSpell(Is25ManRaid() ? SPELL_STONE_GRIP_25 : SPELL_STONE_GRIP_10);
                }
                else
                    who->CastSpell(who, SPELL_STONE_GRIP_PROTECTION, false);
            }
        };
};

class npc_kologarn_left_arm : public CreatureScript
{
    public:
        npc_kologarn_left_arm() : CreatureScript("npc_kologarn_left_arm") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI() override
            {
                SetCombatMovement(false);
            }
        };
};

class npc_kologarn_rubble : public CreatureScript
{
    public:
        npc_kologarn_rubble() : CreatureScript("npc_kologarn_rubble") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_RUMBLE        = 1,
                EVENT_STONE_NOVA    = 2,

                SPELL_RUMBLE        = 63818,
                SPELL_STONE_NOVA    = 63978,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            bool CanAIAttack(Unit const* target) const override
            {
                return !target->HasAura(SPELL_STONE_GRIP_PROTECTION);
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_RUMBLE, urand(2500, 5000));
                events.ScheduleEvent(EVENT_STONE_NOVA, urand(3500, 7000));
            }

            void JustDied(Unit* /*killer*/)
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff)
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
                        case EVENT_RUMBLE:
                            me->CastSpell((Unit*)NULL, SPELL_RUMBLE, false);
                            events.ScheduleEvent(EVENT_RUMBLE, urand(2500, 5000));
                            break;
                        case EVENT_STONE_NOVA:
                            me->CastSpell((Unit*)NULL, SPELL_STONE_NOVA, false);
                            events.ScheduleEvent(EVENT_STONE_NOVA, urand(3500, 7000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class spell_kologarn_rubble_summon : public SpellScriptLoader
{
    public:
        spell_kologarn_rubble_summon() : SpellScriptLoader("spell_kologarn_rubble_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && originalCaster)
                    for (uint8 i = 0; i < 5; ++i)
                        caster->CastSpell(caster, 63634, true, NULL, NULL, originalCaster->GetGUID());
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

class spell_kologarn_stone_grip_cast_target : public SpellScriptLoader
{
    public:
        spell_kologarn_stone_grip_cast_target() : SpellScriptLoader("spell_kologarn_stone_grip_cast_target") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                {
                    if (targets.size() > 1)
                        targets.remove_if(ExcludeTargetCheck(caster->GetVictim()));

                    uint32 maxTargets = GetSpellInfo()->Id == 63981 ? 3 : 1;

                    if (targets.size() > maxTargets)
                        Trinity::Containers::RandomResizeList(targets, maxTargets);

                    m_targets = targets;

                    if (!targets.empty() && caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_STONE_GRIP);
                }
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets = m_targets;
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_kologarn_stone_grip_absorb : public SpellScriptLoader
{
    public:
        spell_kologarn_stone_grip_absorb() : SpellScriptLoader("spell_kologarn_stone_grip_absorb") { }
        
    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_STONE_GRIP_CANCEL = 65594,
            };

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_ENEMY_SPELL)
                    return;

                if (Creature* stalker = GetOwner()->FindNearestCreature(33809, 50.f, true))
                    stalker->CastSpell((Unit*)NULL, SPELL_STONE_GRIP_CANCEL, true);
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

class spell_kologarn_cancel_stone_grip : public SpellScriptLoader
{
    public:
        spell_kologarn_cancel_stone_grip() : SpellScriptLoader("spell_kologarn_cancel_stone_grip") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    if (target->GetVehicle())
                        target->ExitVehicle();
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

class spell_kologarn_summon_focused_eyebeam : public SpellScriptLoader
{
    public:
        spell_kologarn_summon_focused_eyebeam() : SpellScriptLoader("spell_kologarn_summon_focused_eyebeam") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : target(nullptr)
            { }

        private:
            WorldObject* target;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.empty())
                {
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
                    return;
                }

                // select one random target, preferring ranged targets
                uint32 targetsAtRange = 0;
                uint32 const minTargets = uint32(GetCaster()->GetMap()->Is25ManRaid() ? 10 : 4);
                targets.sort(Trinity::ObjectDistanceOrderPred(GetCaster(), false));

                // get target count at range
                for (WorldObjectList::iterator itr = targets.begin(); itr != targets.end(); ++itr, ++targetsAtRange)
                    if ((*itr)->GetDistance(GetCaster()) > 12.0f)
                        break;

                // If not enough ranged targets are present just select anyone
                if (targetsAtRange < minTargets)
                    targetsAtRange = uint32(targets.size());

                WorldObjectList::const_iterator itr = targets.begin();
                std::advance(itr, urand(0, targetsAtRange - 1));
                target = *itr;
                targets.clear();
                targets.push_back(target);

                if (!target)
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            // use the same target for first and second effect
            void FilterTargetsSubsequent(WorldObjectList& targets)
            {
                targets.clear();
                targets.push_back(target);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsSubsequent, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class at_kologarn_hall : public AreaTriggerScript
{
    public:
        at_kologarn_hall() : AreaTriggerScript("at_kologarn_hall") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* kologarn = ObjectAccessor::GetCreature(*player, instance->GetGuidData(BOSS_KOLOGARN)))
                    if (kologarn->IsAIEnabled())
                        kologarn->AI()->DoAction(ACTION_EMERGE);

            return false;
        }
};

class at_kologarn_feet : public AreaTriggerScript
{
    public:
        at_kologarn_feet() : AreaTriggerScript("at_kologarn_feet") { }

    private:
        bool OnTrigger(Player* player, AreaTriggerEntry const* /*trigger*/) override
        {
            player->Kill(player);
            return false;
        }
};

void AddSC_boss_kologarn()
{
    new boss_kologarn();
    new npc_kologarn_focused_eyebeam();
    new npc_kologarn_right_arm();
    new npc_kologarn_left_arm();
    new npc_kologarn_rubble();

    new at_kologarn_hall();
    new at_kologarn_feet();

    new spell_kologarn_rubble_summon();
    new spell_kologarn_stone_grip_cast_target();
    new spell_kologarn_stone_grip_absorb();
    new spell_kologarn_cancel_stone_grip();
    new spell_kologarn_summon_focused_eyebeam();
}
