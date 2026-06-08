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

enum
{
    TYPEI_SHIELD_DISABLED   = 100,
};

struct GeneratorData
{
    uint32 entry;
    GOPosition spawnPos;
};

const GeneratorData Generators[4]=
{
    { 185051, { 50.11681f, -944.2600f, 44.2385f, 0.7500172f, 0.f, 0.f, 0.f, 0.f } },
    { 185052, { 50.11680f, -903.2713f, 44.2385f, 0.7500172f, 0.f, 0.f, 0.f, 0.f } },
    { 185053, { 9.143900f, -903.2713f, 44.2385f, 0.7500172f, 0.f, 0.f, 0.f, 0.f } },
    { 185054, { 9.143904f, -944.2600f, 44.2385f, 0.7500172f, 0.f, 0.f, 0.f, 0.f } },
};

const Position ShieldGeneratorSP[4] =
{
    { 50.27484f, -944.1087f, 46.11316f, 2.3561940f },
    { 49.85210f, -902.9232f, 46.11993f, 3.9095380f },
    { 8.955979f, -903.0726f, 46.11310f, 5.5676000f },
    { 8.991876f, -944.3672f, 46.10596f, 0.7853982f },
};

const Position ElementalSP[40] =
{
    { 2.09628f, -832.448f, 19.0478f, 5.998930f },
    { 10.7387f, -830.405f, 19.6820f, 0.222325f },
    { 32.6874f, -826.429f, 19.9779f, 5.800230f },
    { 47.7422f, -830.544f, 19.7040f, 3.008930f },
    { 59.1363f, -833.681f, 19.7517f, 5.816720f },
    { 70.0933f, -836.699f, 19.7977f, 5.875630f },
    { 83.3005f, -843.587f, 19.7326f, 5.192340f },
    { 89.0835f, -849.758f, 19.8929f, 5.282660f },
    { 99.6346f, -860.225f, 19.8582f, 5.259100f },
    { 108.421f, -869.135f, 19.9092f, 5.188410f },
    { -6.4990f, -835.934f, 19.9864f, 5.011700f },
    { -57.320f, -883.421f, 19.7517f, 4.995990f },
    { -59.377f, -891.298f, 19.6842f, 4.666120f },
    { -61.376f, -899.677f, 19.8229f, 4.736800f },
    { -63.082f, -905.872f, 19.7971f, 4.607220f },
    { -65.681f, -913.851f, 19.5370f, 4.721100f },
    { -56.756f, -965.974f, 19.5843f, 5.443650f },
    { -54.930f, -971.424f, 19.7911f, 5.526110f },
    { -45.929f, -980.537f, 19.9753f, 5.702830f },
    { -41.016f, -986.055f, 19.7252f, 5.855980f },
    { -31.985f, -994.775f, 19.8535f, 5.675340f },
    { -25.781f, -1001.36f, 19.6944f, 5.726390f },
    { -8.4247f, -1010.67f, 19.8222f, 0.008691f },
    { -1.9309f, -1012.41f, 19.8231f, 6.264390f },
    { 4.50902f, -1014.14f, 19.8225f, 6.150510f },
    { 9.95818f, -1015.90f, 19.6501f, 0.016548f },
    { 17.6677f, -1018.02f, 19.6235f, 0.122578f },
    { 24.5699f, -1019.71f, 19.7141f, 0.122579f },
    { 32.1392f, -1020.24f, 19.8336f, 0.346418f },
    { 39.3920f, -1018.44f, 19.7497f, 0.417104f },
    { 45.9125f, -1016.84f, 19.6707f, 0.444593f },
    { 52.4708f, -1014.97f, 19.7348f, 0.456374f },
    { 60.9846f, -1012.54f, 19.8182f, 0.377834f },
    { 71.2400f, -1010.01f, 19.6927f, 0.440666f },
    { 83.0000f, -1003.92f, 19.5773f, 0.872635f },
    { 89.6530f, -997.197f, 19.6068f, 0.982591f },
    { 111.594f, -975.268f, 19.6022f, 1.104330f },
    { 122.894f, -942.183f, 19.3736f, 3.278320f },
    { -65.6952f, -932.438f, 19.6123f, 5.91776f },
    { 119.251f, -953.735f, 19.7407f, 4.687820f },
};

const Position TaintedElementalSP[8] =
{
    { 8.300f, -835.30f, 21.9f, 5.0f },
    { 53.40f, -835.30f, 21.9f, 4.5f },
    { 96.00f, -861.90f, 21.8f, 4.0f },
    { 96.00f, -986.40f, 21.4f, 2.5f },
    { 54.40f, -1010.6f, 22.0f, 1.8f },
    { 9.800f, -1012.0f, 21.7f, 1.4f },
    { -35.0f, -987.60f, 21.5f, 0.8f },
    { -58.9f, -901.60f, 21.5f, 6.0f }
};

const Position CoilfangEliteSP[3] =
{
    { 28.8402345f, -923.282342f, 42.954321f, 6.042323f },
    { 31.1832815f, -953.502625f, 41.523602f, 1.640957f },
    { 58.8951803f, -923.124268f, 41.545307f, 3.152848f }
};

const Position CoilfangStriderSP[3] =
{
    { 66.4270101f, -948.778503f, 41.262245f, 2.584220f },
    { 7.51396232f, -959.538208f, 41.300422f, 1.034629f },
    { -12.843201f, -907.798401f, 41.239620f, 6.087094f }
};

const float RoomCenter[3] = { 29.415501f, -924.127991f, 42.901901f };

const Position SporebatSP = { 30.977156f, -925.297761f, 77.176567f, 5.223932f };

class boss_lady_vashj : public CreatureScript
{
    public:
        boss_lady_vashj() : CreatureScript("boss_lady_vashj") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_LADY_VASHJ) { }

            enum
            {
                EVENT_SHOOT                         = 1,
                EVENT_SHOCK_BLAST                   = 2,
                EVENT_ENTANGLE                      = 3,
                EVENT_STATIC_CHARGE                 = 4,
                EVENT_MULTI_SHOT                    = 5,
                EVENT_FORKED_LIGHTNING              = 6,
                EVENT_SUMMON_ENCHANTED_ELEMENTAL    = 7,
                EVENT_SUMMON_TAINTED_ELEMENTAL      = 8,
                EVENT_SUMMON_COILFANG_ELITE         = 9,
                EVENT_SUMMON_COILFANG_STRIDER       = 10,
                EVENT_ENABLE_SHIELD                 = 11,
                EVENT_SUMMON_SPOREBAT               = 12,

                SPELL_MULTI_SHOT                    = 38310,
                SPELL_SHOCK_BLAST                   = 38509,
                SPELL_ENTANGLE                      = 38316,
                SPELL_STATIC_CHARGE                 = 38280,
                SPELL_FORKED_LIGHTNING              = 40088,
                SPELL_SHOOT                         = 40873,
                SPELL_MAGIC_BARRIER                 = 38112,
                SPELL_TOXIC_SPORES                  = 38575,

                NPC_SHIED_GENERATOR                 = 21987,
                NPC_ENCHANTED_ELEMENTAL             = 21958,
                NPC_TAINTED_ELEMENTAL               = 22009,
                NPC_COILFANG_STRIDER                = 22056,
                NPC_COILFANG_ELITE                  = 22055,
                NPC_TOXIC_SPOREBAT                  = 22140,
                NPC_TOXIC_SPORES                    = 22207,

                SAY_INTRO                           = 0,
                SAY_AGGRO                           = 1,
                SAY_PHASE1                          = 2,
                SAY_PHASE2                          = 3,
                SAY_PHASE3                          = 4,
                SAY_BOWSHOT                         = 5,
                SAY_SLAY                            = 6,
                SAY_DEATH                           = 7,

                VASHJ_STAGE_ONE                     = 1,
                VASHJ_STAGE_TWO                     = 2,
                VASHJ_STAGE_THREE                   = 3,

                VASHJ_STAGE_ONE_MASK                = 0x1,
                VASHJ_STAGE_TWO_MASK                = 0x2,
                VASHJ_STAGE_THREE_MASK              = 0x4,
            };

            EventMap events;
            ObjectGuid shieldGeneratorGUID[4];
            ObjectGuid generatorGUID[4];
            uint32 sporebatTimer;
            uint8 generatorsUsed;
            bool intro;

            void InitializeAI()
            {
                for (uint8 i = 0; i < 4; ++i)
                    if (GameObject* generator = me->GetMap()->SummonGameObject(Generators[i].entry, Generators[i].spawnPos))
                        generatorGUID[i] = generator->GetGUID();

                for (uint8 i = 0; i < 4; ++i)
                    if (Creature* creature = me->SummonCreature(NPC_SHIED_GENERATOR, ShieldGeneratorSP[i]))
                        shieldGeneratorGUID[i] = creature->GetGUID();

                intro = true;
                Reset();
            }

            void Reset() override
            {
                _Reset();
                DeleteTaintedCoreFromPlayers();
                sporebatTimer = 30000;
                generatorsUsed = 0;

                for (uint8 i = 0; i < 4; ++i)
                    if (GameObject* generator = ObjectAccessor::GetGameObject(*me, generatorGUID[i]))
                        generator->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }

            void DeleteTaintedCoreFromPlayers()
            {
                auto const &players = me->GetMap()->GetPlayers();

                for (auto itr = players.begin(); itr != players.end(); ++itr)
                    if (Player* player = itr->GetSource())
                        player->DestroyItemCount(31088, 1, true);
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_SHIED_GENERATOR:
                        return;
                    case NPC_TOXIC_SPORES:
                        summoned->CastSpell(summoned, SPELL_TOXIC_SPORES, false);
                        break;
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPEI_SHIELD_DISABLED)
                {
                    if (GameObject* generator = ObjectAccessor::GetGameObject(*me, generatorGUID[data]))
                        generator->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                    me->RemoveAura(SPELL_MAGIC_BARRIER, shieldGeneratorGUID[data]);
                    ++generatorsUsed;

                    if (generatorsUsed == 4)
                    {
                        Talk(SAY_PHASE3);
                        me->SetHealth(me->CountPctFromMaxHealth(50));
                        me->GetMotionMaster()->MoveChase(me->GetVictim());
                        events.Reset();
                        events.SetPhase(VASHJ_STAGE_THREE);
                        events.ScheduleEvent(EVENT_SHOOT, 1500);
                        events.ScheduleEvent(EVENT_SUMMON_SPOREBAT, 10000);
                        events.ScheduleEvent(EVENT_STATIC_CHARGE, urand(10000, 20000));
                        events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(15000, 30000));
                        events.ScheduleEvent(EVENT_ENTANGLE, 30000);
                    }
                }
            }

            void MoveInLineOfSight(Unit* who) override
            {
                if (intro)
                {
                    intro = false;
                    Talk(SAY_INTRO);
                }

                BossAI::MoveInLineOfSight(who);
            }

            void AttackStart(Unit* who)
            {
                bool melee = me->IsWithinMeleeRange(who);

                if (me->Attack(who, melee) && events.GetPhaseMask() != VASHJ_STAGE_TWO_MASK)
                    me->GetMotionMaster()->MoveChase(who);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                DeleteTaintedCoreFromPlayers();
                events.SetPhase(VASHJ_STAGE_ONE);
                events.ScheduleEvent(EVENT_SHOOT, 1500);
                events.ScheduleEvent(EVENT_STATIC_CHARGE, urand(10000, 20000));
                events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(15000, 30000));
                events.ScheduleEvent(EVENT_ENTANGLE, 30000);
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
                DeleteTaintedCoreFromPlayers();

                for (uint8 i = 0; i < 4; ++i)
                    if (GameObject* generator = ObjectAccessor::GetGameObject(*me, generatorGUID[i]))
                        generator->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) && events.GetPhaseMask() != VASHJ_STAGE_TWO_MASK)
                    return;

                if (events.GetPhaseMask() == VASHJ_STAGE_ONE_MASK && HealthBelowPct(70))
                {
                    Talk(SAY_PHASE2);
                    me->StopMovingAndDisableMovementGenerators();
                    me->GetMotionMaster()->MoveSplinePoint(RoomCenter[0], RoomCenter[1], RoomCenter[2], 0.f, false, false, NULL, 0.f, false, true);
                    events.Reset();
                    events.SetPhase(VASHJ_STAGE_TWO);
                    events.ScheduleEvent(EVENT_ENABLE_SHIELD, me->GetSplineDuration() + 250);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHOOT:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (!me->IsWithinMeleeRange(victim))
                                    {
                                        if (me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                                        {
                                            me->ClearUnitState(UNIT_STATE_MELEE_ATTACKING);
                                            me->SendMeleeAttackStart(victim->GetGUID());
                                        }

                                        DoCastVictim(RAND(SPELL_SHOOT, SPELL_MULTI_SHOT));

                                        if (roll_chance_i(10))
                                            Talk(SAY_BOWSHOT);
                                    }
                                    else
                                    {
                                        if (!me->HasUnitState(UNIT_STATE_MELEE_ATTACKING))
                                        {
                                            me->AddUnitState(UNIT_STATE_MELEE_ATTACKING);
                                            me->SendMeleeAttackStart(victim->GetGUID());
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_SHOOT, 1500);
                            }
                            break;
                        case EVENT_STATIC_CHARGE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 200, true, -SPELL_STATIC_CHARGE))
                                    DoCast(target, SPELL_STATIC_CHARGE);

                                events.ScheduleEvent(EVENT_STATIC_CHARGE, urand(10000, 20000));
                            }
                            break;
                        case EVENT_SHOCK_BLAST:
                            {
                                if (Unit* target = me->GetVictim())
                                {
                                    DoCast(target, SPELL_SHOCK_BLAST);
                                    me->getThreatManager().modifyThreatPercent(target, 100);
                                }

                                events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(10000, 20000));
                            }
                            break;
                        case EVENT_ENTANGLE:
                            DoCastAOE(SPELL_ENTANGLE);
                            events.ScheduleEvent(EVENT_MULTI_SHOT, 10000);
                            break;
                        case EVENT_MULTI_SHOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, -10.f, true))
                                    DoCast(target, SPELL_MULTI_SHOT);

                                events.ScheduleEvent(EVENT_ENTANGLE, urand(10000, 20000));
                            }
                            break;
                        case EVENT_SUMMON_SPOREBAT:
                            {
                                me->SummonCreature(NPC_TOXIC_SPOREBAT, SporebatSP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);

                                if (sporebatTimer > 5000)
                                    sporebatTimer -= 1000;

                                events.ScheduleEvent(EVENT_SUMMON_SPOREBAT, sporebatTimer);
                            }
                            break;
                        case EVENT_ENABLE_SHIELD:
                            {
                                for (uint8 i = 0; i < 4; ++i)
                                {
                                    if (GameObject* generator = ObjectAccessor::GetGameObject(*me, generatorGUID[i]))
                                        generator->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                                    if (Creature* generator = ObjectAccessor::GetCreature(*me, shieldGeneratorGUID[i]))
                                        generator->CastSpell(me, SPELL_MAGIC_BARRIER, false);
                                }

                                events.ScheduleEvent(EVENT_FORKED_LIGHTNING, 1000);
                                events.ScheduleEvent(EVENT_SUMMON_ENCHANTED_ELEMENTAL, 5000);
                                events.ScheduleEvent(EVENT_SUMMON_TAINTED_ELEMENTAL, urand(30000, 45000));
                                events.ScheduleEvent(EVENT_SUMMON_COILFANG_ELITE, urand(45000, 55000));
                                events.ScheduleEvent(EVENT_SUMMON_COILFANG_STRIDER, urand(60000, 70000));
                            }
                            break;
                        case EVENT_FORKED_LIGHTNING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                                    DoCast(target, SPELL_FORKED_LIGHTNING);

                                events.ScheduleEvent(EVENT_FORKED_LIGHTNING, 2500);
                            }
                            break;
                        case EVENT_SUMMON_ENCHANTED_ELEMENTAL:
                            me->SummonCreature(NPC_ENCHANTED_ELEMENTAL, ElementalSP[urand(0, 39)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                            events.ScheduleEvent(EVENT_SUMMON_ENCHANTED_ELEMENTAL, urand(3000, 9000));
                            break;
                        case EVENT_SUMMON_TAINTED_ELEMENTAL:
                            me->SummonCreature(NPC_TAINTED_ELEMENTAL, TaintedElementalSP[urand(0, 7)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                            events.ScheduleEvent(EVENT_SUMMON_TAINTED_ELEMENTAL, urand(30000, 45000));
                            break;
                        case EVENT_SUMMON_COILFANG_ELITE:
                            me->SummonCreature(NPC_COILFANG_ELITE, CoilfangEliteSP[urand(0, 2)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                            events.ScheduleEvent(EVENT_SUMMON_COILFANG_ELITE, urand(45000, 55000));
                            break;
                        case EVENT_SUMMON_COILFANG_STRIDER:
                            me->SummonCreature(NPC_COILFANG_STRIDER, CoilfangStriderSP[urand(0, 2)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000);
                            events.ScheduleEvent(EVENT_SUMMON_COILFANG_STRIDER, urand(60000, 70000));
                            break;
                    }
                }

                if (events.GetPhaseMask() != VASHJ_STAGE_TWO_MASK)
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_vashj_enchanted_elemental : public CreatureScript
{
    public:
        npc_vashj_enchanted_elemental() : CreatureScript("npc_vashj_enchanted_elemental") { }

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
                SPELL_SURGE     = 38044,

                ACTION_SURGE    = 1,
            };

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                me->SetReactState(REACT_PASSIVE);
                me->ApplySpellImmune(0, IMMUNITY_SCHOOL, SPELL_SCHOOL_MASK_FROST, false);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->GetMotionMaster()->MoveSplinePoint(RoomCenter[0], RoomCenter[1], RoomCenter[2], 5.f, false, false, NULL, 0.f, false, true);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SURGE), me->m_Events.CalculateTime(me->GetSplineDuration() - 250), true, DEFAULT_BASIC_EVENT_ID);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SURGE)
                    DoCast(me, SPELL_SURGE);
            }

            void JustDied(Unit* /*killer*/) override
            {
                me->m_Events.DeleteEventId(ACTION_SURGE);
            }

            void UpdateAI(uint32 /*diff*/) override { }
        };
};

class npc_vashj_tainted_elemental : public CreatureScript
{
    public:
        npc_vashj_tainted_elemental() : CreatureScript("npc_vashj_tainted_elemental") { }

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
                EVENT_POISON_BOLT   = 1,
                EVENT_DESPAWN       = 2,

                SPELL_POISON_BOLT   = 38253,
            };

            EventMap events;

            void InitializeAI()
            {
                SetCombatMovement(false);
            }

            void Reset() override
            {
                events.Reset();
            }

            void EnterCombat(Unit* who) override
            {
                events.ScheduleEvent(EVENT_POISON_BOLT, 0);
                events.ScheduleEvent(EVENT_DESPAWN, 15000);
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
                        case EVENT_POISON_BOLT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100.f, true))
                                    DoCast(target, SPELL_POISON_BOLT);

                                events.ScheduleEvent(EVENT_POISON_BOLT, 2500);
                            }
                            break;
                        case EVENT_DESPAWN:
                            me->DespawnOrUnsummon();
                            break;
                    }
                }
            }
        };
};

class npc_vashj_toxic_sporebat : public CreatureScript
{
    public:
        npc_vashj_toxic_sporebat() : CreatureScript("npc_vashj_toxic_sporebat") { }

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
                EVENT_RANDOM_MOVEMENT   = 1,
                EVENT_TOXIC_SPORES      = 2,

                SPELL_TOXIC_SPORES      = 38574,
            };

            EventMap events;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetDisableGravity(true);
                me->SetReactState(REACT_PASSIVE);
                events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, 0);
                events.ScheduleEvent(EVENT_TOXIC_SPORES, 5000);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RANDOM_MOVEMENT:
                            {
                                float dist = frand(10.f, 50.f);
                                float angle = frand(0, float(M_PI) * 2);

                                float x = RoomCenter[0] + dist * std::cos(angle);
                                float y = RoomCenter[1] + dist * std::sin(angle);
                                float z = RoomCenter[2] + frand(5.f, 15.f);
                                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true);
                                events.ScheduleEvent(EVENT_RANDOM_MOVEMENT, me->GetSplineDuration());
                            }
                            break;
                        case EVENT_TOXIC_SPORES:
                            me->CastSpell((Unit*)NULL, SPELL_TOXIC_SPORES, false, NULL, NULL, me->ToTempSummon()->GetSummonerGUID());
                            events.ScheduleEvent(EVENT_TOXIC_SPORES, urand(7000, 14000));
                            break;
                    }
                }
            }
        };
};

class item_tainted_core : public ItemScript
{
    public:
        item_tainted_core() : ItemScript("item_tainted_core") { }

    private:
        bool OnUse(Player* player, Item* item, SpellCastTargets const& targets) override
        {
            if (InstanceScript* instance = player->GetInstanceScript())
            {
                if (Creature* vashj = ObjectAccessor::GetCreature((*player), instance->GetGuidData(BOSS_LADY_VASHJ)))
                {
                    if (GameObject* go = targets.GetGOTarget())
                    {
                        uint32 shieldId;

                        switch (go->GetEntry())
                        {
                            case 185051:
                                shieldId = 0;
                                break;
                            case 185052:
                                shieldId = 1;
                                break;
                            case 185053:
                                shieldId = 2;
                                break;
                            case 185054:
                                shieldId = 3;
                                break;
                            default:
                                return true;
                        }

                        if (vashj->IsAIEnabled())
                            vashj->GetAI()->SetData(TYPEI_SHIELD_DISABLED, shieldId);

                        player->DestroyItemCount(item->GetEntry(), 1, true);
                        return true;
                    }
                }
            }

            return false;
        }
};

class go_bridge_console : public GameObjectScript
{
    public:
        go_bridge_console() : GameObjectScript("go_bridge_console") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            if (InstanceScript* instance = go->GetInstanceScript())
            {
                for (uint8 i = BOSS_HYDROSS_THE_UNSTABLE; i <= BOSS_MOROGRIM_TIDEWALKER; ++i)
                    if (instance->GetBossState(i) != DONE)
                        return true;

                instance->SetData(DATA_CONTROL_CONSOLE, DONE);
            }

            go->SetGoState(GO_STATE_ACTIVE);
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return true;
        }
};

void AddSC_boss_lady_vashj()
{
    new boss_lady_vashj();
    new npc_vashj_enchanted_elemental();
    new npc_vashj_tainted_elemental();
    new npc_vashj_toxic_sporebat();

    new item_tainted_core();

    new go_bridge_console();
}
