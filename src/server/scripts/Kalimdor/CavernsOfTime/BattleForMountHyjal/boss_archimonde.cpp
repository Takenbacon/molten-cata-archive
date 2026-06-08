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
#include "hyjal_summit.h"

const Position WispSP[20]=
{
    { 5668.24f, -3392.36f, 1591.31f, 0.95248f },
    { 5720.53f, -3399.49f, 1593.76f, 5.04441f },
    { 5722.82f, -3432.19f, 1592.85f, 4.65171f },
    { 5715.79f, -3459.13f, 1589.68f, 4.27865f },
    { 5691.15f, -3494.27f, 1588.33f, 3.94486f },
    { 5658.15f, -3521.27f, 1584.01f, 4.21189f },
    { 5640.63f, -3559.34f, 1588.70f, 4.22367f },
    { 5620.35f, -3591.91f, 1591.07f, 4.07445f },
    { 5596.50f, -3608.16f, 1587.07f, 3.26156f },
    { 5546.77f, -3644.32f, 1586.49f, 3.81134f },
    { 5522.50f, -3616.80f, 1573.31f, 1.36090f },
    { 5602.19f, -3647.77f, 1602.43f, 0.08462f },
    { 5624.37f, -3386.71f, 1584.07f, 2.97882f },
    { 5577.83f, -3382.30f, 1580.34f, 2.46046f },
    { 5557.59f, -3367.02f, 1580.83f, 2.53900f },
    { 5533.64f, -3387.95f, 1577.69f, 3.66605f },
    { 5510.84f, -3420.39f, 1572.52f, 3.66997f },
    { 5465.92f, -3436.69f, 1566.86f, 3.48933f },
    { 5724.80f, -3494.15f, 1595.46f, 5.65703f },
    { 5574.20f, -3658.39f, 1595.98f, 4.85985f },
};

class boss_archimonde : public CreatureScript
{
    public:
        boss_archimonde() : CreatureScript("boss_archimonde") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_ARCHIMONDE) { }

            enum
            {
                EVENT_HAND_OF_DEATH             = 1, // Raid wiper
                EVENT_UNLEASH_SOUL_CHARGE       = 2,
                EVENT_FINGER_OF_DEATH           = 3,
                EVENT_GRIP_OF_THE_LEGION        = 4,
                EVENT_FEAR                      = 5,
                EVENT_AIR_BURST                 = 6,
                EVENT_DOOMFIRE                  = 7,
                EVENT_KILL_WISP                 = 8,
                EVENT_SUMMON_WISP               = 9,
                EVENT_RESET_ANTISPAM            = 10,
                EVENT_DIE                       = 11,

                SPELL_PROTECTION_OF_ELUNE       = 38528,
                SPELL_DRAIN_WORLD_TREE          = 39140,
                SPELL_FINGER_OF_DEATH           = 31984,
                SPELL_HAND_OF_DEATH             = 35354,
                SPELL_AIR_BURST                 = 32014,
                SPELL_GRIP_OF_THE_LEGION        = 31972,
                SPELL_DOOMFIRE_STRIKE           = 31903, // summons two creatures
                SPELL_DOOMFIRE_SPAWN            = 32074,
                SPELL_DOOMFIRE                  = 31945,
                SPELL_SOUL_CHARGE_YELLOW        = 32045,
                SPELL_SOUL_CHARGE_GREEN         = 32051,
                SPELL_SOUL_CHARGE_RED           = 32052,
                SPELL_UNLEASH_SOUL_YELLOW       = 32054,
                SPELL_UNLEASH_SOUL_GREEN        = 32057,
                SPELL_UNLEASH_SOUL_RED          = 32053,

                SPELL_FEAR                      = 31970,
                SPELL_DENOUEMENT_WISP           = 32124,
                SPELL_FINGER_OF_DEATH_VISUAL    = 39369,
                SPELL_FINGER_OF_DEATH_WISP      = 32111,

                SAY_AGGRO                       = 1,
                SAY_DOOMFIRE                    = 2,
                SAY_AIR_BURST                   = 3,
                SAY_SLAY                        = 4,
                SAY_ENRAGE                      = 5,
                SAY_DEATH                       = 6,
                SAY_SOUL_CHARGE                 = 7,
                YELL_ARCHIMONDE_INTRO           = 8,

                NPC_DOOMFIRE                    = 18095,
                NPC_DOOMFIRE_SPIRIT             = 18104,
                NPC_ANCIENT_WISP                = 17946,
            };

            ObjectGuid doomfireSpiritGUID;
            uint8 soulChargeCount;
            uint32 chargeSpell;
            uint32 unleashSpell;
            bool outroEvent;
            bool slayAntiSpam;
            bool canDie;

            void InitializeAI() override
            {
                Reset();
                JustReachedHome();

                if (instance->GetBossState(BOSS_AZGALOR) != DONE)
                {
                    me->SetVisible(false);
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void Reset() override
            {
                _Reset();
                doomfireSpiritGUID.Clear();

                soulChargeCount = 0;
                unleashSpell = 0;
                chargeSpell = 0;

                canDie = false;
                outroEvent = false;
                slayAntiSpam = false;
            }

            void JustReachedHome() override
            {
                DoCastAOE(SPELL_DRAIN_WORLD_TREE, true);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_START_INTRO)
                {
                    me->SetVisible(true);
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                    Talk(YELL_ARCHIMONDE_INTRO);
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_ANCIENT_WISP:
                        return;
                    case NPC_DOOMFIRE_SPIRIT:
                        doomfireSpiritGUID = summoned->GetGUID();
                        break;
                    case NPC_DOOMFIRE:
                        {
                            summoned->CastSpell(summoned, SPELL_DOOMFIRE_SPAWN, false);
                            summoned->CastSpell(summoned, SPELL_DOOMFIRE, true, 0, 0, me->GetGUID());

                            if (Unit* doomfireSpirit = ObjectAccessor::GetUnit(*me, doomfireSpiritGUID))
                            {
                                doomfireSpiritGUID.Clear();
                                summoned->GetMotionMaster()->MoveFollow(doomfireSpirit, 0.0f, 0.0f, MOTION_SLOT_ACTIVE, 0, true);
                            }
                        }
                        break;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                Talk(SAY_AGGRO);
                _EnterCombat();
                events.ScheduleEvent(EVENT_FEAR, 42000);
                events.ScheduleEvent(EVENT_AIR_BURST, 30000);
                events.ScheduleEvent(EVENT_GRIP_OF_THE_LEGION, urand(5000, 25000));
                events.ScheduleEvent(EVENT_DOOMFIRE, 20000);
                events.ScheduleEvent(EVENT_UNLEASH_SOUL_CHARGE, urand(2000, 30000));
                events.ScheduleEvent(EVENT_FINGER_OF_DEATH, 15000);
                events.ScheduleEvent(EVENT_HAND_OF_DEATH, 600000);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!outroEvent && me->HealthBelowPctDamaged(10, damage))
                {
                    outroEvent = true;
                    Talk(SAY_ENRAGE);
                    me->SetControlled(true, UNIT_STATE_ROOT);
                    DoCastAOE(SPELL_PROTECTION_OF_ELUNE, true);
                    events.Reset();
                    events.ScheduleEvent(EVENT_SUMMON_WISP, 1500);
                    events.ScheduleEvent(EVENT_KILL_WISP, 5000);
                    events.ScheduleEvent(EVENT_DIE, 60000);
                }

                if (!canDie)
                    if (me->GetHealth() <= damage)
                        damage = me->GetHealth() - 1;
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

                    switch (victim->getClass())
                    {
                        case CLASS_PRIEST:
                        case CLASS_MAGE:
                        case CLASS_WARLOCK:
                            victim->CastSpell(me, SPELL_SOUL_CHARGE_RED, true);
                            break;
                        case CLASS_PALADIN:
                        case CLASS_ROGUE:
                        case CLASS_WARRIOR:
                            victim->CastSpell(me, SPELL_SOUL_CHARGE_YELLOW, true);
                            break;
                        case CLASS_DRUID:
                        case CLASS_SHAMAN:
                        case CLASS_HUNTER:
                            victim->CastSpell(me, SPELL_SOUL_CHARGE_GREEN, true);
                            break;
                    }

                    ++soulChargeCount;
                    events.ScheduleEvent(EVENT_UNLEASH_SOUL_CHARGE, urand(2000, 3000));
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                DoCastAOE(SPELL_DENOUEMENT_WISP);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!outroEvent && !UpdateVictim())
                    return;

                EnterEvadeIfOutOfCombatArea(diff);

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_HAND_OF_DEATH:
                            DoCastAOE(SPELL_HAND_OF_DEATH);
                            events.ScheduleEvent(EVENT_HAND_OF_DEATH, 2000);
                            break;
                        case EVENT_UNLEASH_SOUL_CHARGE:
                            {
                                static const uint32 chargeSpell[3]=
                                {
                                    SPELL_SOUL_CHARGE_RED,
                                    SPELL_SOUL_CHARGE_YELLOW,
                                    SPELL_SOUL_CHARGE_GREEN,
                                };

                                static const uint32 unleashSpell[3] =
                                {
                                    SPELL_UNLEASH_SOUL_RED,
                                    SPELL_UNLEASH_SOUL_YELLOW,
                                    SPELL_UNLEASH_SOUL_GREEN,
                                };

                                for (uint8 i = 0; i < 3; ++i)
                                {
                                    if (me->HasAura(chargeSpell[i]))
                                    {
                                        me->RemoveAuraFromStack(chargeSpell[i]);
                                        DoCastAOE(unleashSpell[i]);
                                        --soulChargeCount;

                                        if (soulChargeCount)
                                            events.ScheduleEvent(EVENT_UNLEASH_SOUL_CHARGE, urand(2000, 3000));

                                        break;
                                    }
                                }
                            }
                            break;
                        case EVENT_FINGER_OF_DEATH:
                            {
                                if (!me->IsWithinMeleeRange(me->GetVictim()))
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 5.0f))
                                    {
                                        AttackStart(target);
                                        me->AddThreat(target, std::numeric_limits<float>::max());
                                    }
                                    else if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                        me->CastSpell(target, SPELL_FINGER_OF_DEATH, false);

                                    events.ScheduleEvent(EVENT_FINGER_OF_DEATH, 1000);
                                }
                                else
                                    events.ScheduleEvent(EVENT_FINGER_OF_DEATH, 5000);
                            }
                            break;
                        case EVENT_GRIP_OF_THE_LEGION:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_GRIP_OF_THE_LEGION);

                                events.ScheduleEvent(EVENT_GRIP_OF_THE_LEGION, urand(5000, 25000));
                            }
                            break;
                        case EVENT_AIR_BURST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 1))
                                    DoCast(target, SPELL_AIR_BURST);

                                Talk(SAY_AIR_BURST);
                                events.ScheduleEvent(EVENT_AIR_BURST, urand(25000, 40000));
                            }
                            break;
                        case EVENT_FEAR:
                            DoCastAOE(SPELL_FEAR);
                            events.ScheduleEvent(EVENT_FEAR, 42000);
                            break;
                        case EVENT_DOOMFIRE:
                            Talk(SAY_DOOMFIRE);
                            DoCastAOE(SPELL_DOOMFIRE_STRIKE);
                            events.ScheduleEvent(EVENT_DOOMFIRE, 20000);
                            break;
                        case EVENT_SUMMON_WISP:
                            {
                                uint8 index = urand(0, 19);
                                Position spawnPos;
                                spawnPos.Relocate(WispSP[index]);

                                me->MovePosition(spawnPos, frand(0, 10), frand(0, float(M_PI * 2)));
                                me->SummonCreature(NPC_ANCIENT_WISP, spawnPos, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 15000);
                                events.ScheduleEvent(EVENT_SUMMON_WISP, 1000);
                            }
                            break;
                        case EVENT_KILL_WISP:
                            {
                                if (urand(0, 4))
                                    DoCastAOE(SPELL_FINGER_OF_DEATH_WISP);
                                else
                                    DoCastAOE(SPELL_FINGER_OF_DEATH_VISUAL);
                            }
                            events.ScheduleEvent(EVENT_KILL_WISP, 2000);
                            break;
                        case EVENT_DIE:
                            canDie = true;
                            me->Kill(me);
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

class npc_ancient_wisp : public CreatureScript
{
    public:
        npc_ancient_wisp() : CreatureScript("npc_ancient_wisp") { }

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
                EVENT_ANCIENT_SPARK = 1,

                SPELL_ANCIENT_SPARK = 39349,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                float x, y, z = summoner->GetPositionZ();
                summoner->GetNearPoint2D(x, y, frand(15, 30), summoner->GetAngle(me), false);
                z = me->GetMap()->GetHeight(x, y, z + 25.f);
                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, false, NULL, 0.f, false, true);
                events.ScheduleEvent(EVENT_ANCIENT_SPARK, me->GetSplineDuration());
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ANCIENT_SPARK)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        DoCast(summoner, SPELL_ANCIENT_SPARK);

                    events.ScheduleEvent(EVENT_ANCIENT_SPARK, 500);
                }
            }
        };
};

class npc_doomfire_targetting : public CreatureScript
{
    public:
        npc_doomfire_targetting() : CreatureScript("npc_doomfire_targetting") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            ObjectGuid targetGUID;
            uint32 changeTargetTimer;

            void Reset() override
            {
                targetGUID.Clear();
                changeTargetTimer = 0;
            }

            void UpdateAI(uint32 diff) override
            {
                if (changeTargetTimer <= diff)
                {
                    Unit* target = NULL;

                    if (targetGUID.IsEmpty())
                    {
                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            if (summoner->IsAIEnabled())
                            {
                                target = summoner->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, -15.f, true);

                                if (!target)
                                    target = summoner->GetAI()->SelectTarget(SELECT_TARGET_FARTHEST, 0, 0.f, true);
                            }
                        }
                    }

                    if (target)
                    {
                        targetGUID = target->GetGUID();
                        me->getThreatManager().resetAllAggro();
                        me->AddThreat(target, std::numeric_limits<float>::max());
                        me->GetMotionMaster()->MoveSplinePoint(*target, 0.f, false, false, NULL, 0.f, false, true);
                    }
                    else
                    {
                        targetGUID.Clear();

                        if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        {
                            float angle = summoner->GetAngle(me);
                            angle += frand(float(-M_PI / 2), float(M_PI / 2));

                            Position pos = me->GetPosition();
                            me->MovePosition(pos, 40.f, angle);
                            me->GetMotionMaster()->MoveSplinePoint(pos, 0.f, false, false, NULL, 0.f, false, true);
                        }
                    }

                    uint32 maxTimer = me->GetSplineDuration();
                    uint32 minTimer = std::min<uint32>(5000, maxTimer);

                    changeTargetTimer = urand(minTimer, maxTimer);
                }
                else
                    changeTargetTimer -= diff;
            }
        };
};

// 39142 - Drain World Tree Dummy
class spell_archimonde_drain_world_tree_dummy : public SpellScriptLoader
{
    public:
        spell_archimonde_drain_world_tree_dummy() : SpellScriptLoader("spell_archimonde_drain_world_tree_dummy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_DRAIN_WORLD_TREE_TRIGGERED = 39141,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, SPELL_DRAIN_WORLD_TREE_TRIGGERED, true);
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

void AddSC_boss_archimonde()
{
    new boss_archimonde();
    new npc_ancient_wisp();
    new npc_doomfire_targetting();

    new spell_archimonde_drain_world_tree_dummy();
}
