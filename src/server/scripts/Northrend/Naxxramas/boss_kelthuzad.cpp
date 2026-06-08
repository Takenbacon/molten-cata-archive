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
#include "naxxramas.h"

enum
{
    TYPE_SPECIAL_MINION_ID      = 100,
    TYPE_SPECIAL_ABOM_DIED      = 101,
    TYPE_SPECIAL_SOLDIER_DIED   = 102,
    TYPE_SPECIAL_WEAVER_DIED    = 103,
};

Position const WaveMinionSP[12] =
{
    { 3783.27f, -5062.69f, 143.71f, 3.61f },    //LEFT_FAR
    { 3730.29f, -5027.23f, 143.95f, 4.46f },    //LEFT_MIDDLE
    { 3757.60f, -5172.00f, 143.70f, 1.97f },    //WINDOW_PORTAL05
    { 3759.35f, -5174.12f, 143.80f, 2.17f },    //RIGHT_FAR
    { 3700.72f, -5185.12f, 143.92f, 1.30f },    //RIGHT_MIDDLE
    { 3700.86f, -5181.29f, 143.92f, 1.42f },    //WINDOW_PORTAL04
    { 3754.43f, -5080.72f, 142.03f, 3.73f },    //LEFT_FAR
    { 3724.39f, -5061.33f, 142.03f, 4.56f },    //LEFT_MIDDLE
    { 3732.02f, -5028.53f, 143.92f, 4.49f },    //WINDOW_PORTAL02
    { 3687.57f, -5126.83f, 142.01f, 0.60f },    //RIGHT_FAR
    { 3707.99f, -5151.45f, 142.03f, 1.37f },    //RIGHT_MIDDLE
    { 3782.76f, -5062.97f, 143.79f, 3.82f },    //WINDOW_PORTAL03
};

Position const AbominationSP[21] =
{
    { 3678.84f, -5062.01f, 143.240f, 2.57048f },
    { 3679.20f, -5052.80f, 143.299f, 1.52983f },
    { 3688.02f, -5053.62f, 143.326f, 6.21473f },
    { 3721.32f, -5047.18f, 143.580f, 1.47878f },
    { 3728.69f, -5039.99f, 143.496f, 0.36744f },
    { 3735.08f, -5046.79f, 143.598f, 5.10339f },
    { 3758.49f, -5068.94f, 143.217f, 0.83082f },
    { 3768.76f, -5068.89f, 143.328f, 6.19509f },
    { 3767.82f, -5079.94f, 143.202f, 4.64001f },
    { 3754.87f, -5149.82f, 143.303f, 5.42932f },
    { 3755.12f, -5160.85f, 143.379f, 4.49077f },
    { 3745.35f, -5161.29f, 143.440f, 3.23414f },
    { 3711.35f, -5167.19f, 143.602f, 4.57717f },
    { 3704.67f, -5172.95f, 143.495f, 3.68574f },
    { 3696.55f, -5165.01f, 143.635f, 2.15422f },
    { 3661.35f, -5144.50f, 143.333f, 3.76035f },
    { 3660.48f, -5136.08f, 143.497f, 0.88972f },
    { 3671.00f, -5143.37f, 143.180f, 5.61782f },
    { 3648.23f, -5092.03f, 143.348f, 3.15560f },
    { 3654.62f, -5101.56f, 143.619f, 5.50002f },
    { 3659.01f, -5086.51f, 143.654f, 1.34919f },
};

Position const SoldierSP[49] =
{
    { 3685.34f, -5060.47f, 143.181f, 1.81572f },
    { 3681.69f, -5057.67f, 143.182f, 2.29088f },
    { 3683.13f, -5053.24f, 143.280f, 1.17954f },
    { 3684.89f, -5048.18f, 143.506f, 1.28557f },
    { 3689.79f, -5048.99f, 143.667f, 5.80554f },
    { 3691.86f, -5056.50f, 143.169f, 3.39045f },
    { 3673.91f, -5053.93f, 143.533f, 2.33801f },
    { 3726.69f, -5051.00f, 143.278f, 0.31404f },
    { 3732.94f, -5051.66f, 143.480f, 6.15348f },
    { 3731.06f, -5046.73f, 143.420f, 2.17936f },
    { 3726.65f, -5044.95f, 143.415f, 2.80768f },
    { 3722.53f, -5041.62f, 143.627f, 2.19507f },
    { 3723.95f, -5036.92f, 143.709f, 0.49075f },
    { 3735.85f, -5040.83f, 143.657f, 5.36809f },
    { 3763.36f, -5072.67f, 143.178f, 0.56851f },
    { 3764.02f, -5066.82f, 143.522f, 1.23610f },
    { 3769.08f, -5063.78f, 143.562f, 0.22293f },
    { 3774.86f, -5068.15f, 143.447f, 5.52437f },
    { 3774.27f, -5073.46f, 143.445f, 4.47194f },
    { 3770.13f, -5075.68f, 143.353f, 2.90900f },
    { 3773.01f, -5079.56f, 143.607f, 5.29896f },
    { 3749.25f, -5152.47f, 143.178f, 5.47567f },
    { 3749.18f, -5156.96f, 143.184f, 5.51494f },
    { 3754.80f, -5156.06f, 143.425f, 0.13889f },
    { 3759.44f, -5157.19f, 143.603f, 5.69951f },
    { 3758.00f, -5166.31f, 143.539f, 4.40361f },
    { 3750.99f, -5167.15f, 143.529f, 3.00560f },
    { 3744.32f, -5165.59f, 143.640f, 3.99913f },
    { 3705.22f, -5165.83f, 143.327f, 4.67928f },
    { 3710.73f, -5174.60f, 143.692f, 5.17801f },
    { 3704.17f, -5179.71f, 143.712f, 3.98813f },
    { 3697.08f, -5174.03f, 143.673f, 2.16601f },
    { 3700.44f, -5168.21f, 143.469f, 1.40810f },
    { 3701.01f, -5161.46f, 143.414f, 1.19997f },
    { 3708.56f, -5170.98f, 143.557f, 5.84167f },
    { 3670.73f, -5138.21f, 143.180f, 2.15972f },
    { 3666.45f, -5132.26f, 143.171f, 2.48881f },
    { 3669.49f, -5149.24f, 143.655f, 4.05961f },
    { 3663.67f, -5150.17f, 143.580f, 3.60015f },
    { 3665.30f, -5143.83f, 143.324f, 1.36569f },
    { 3664.98f, -5138.83f, 143.183f, 2.27675f },
    { 3656.82f, -5140.33f, 143.505f, 3.49412f },
    { 3659.87f, -5097.12f, 143.323f, 3.05430f },
    { 3654.32f, -5093.77f, 143.347f, 1.89976f },
    { 3651.71f, -5086.62f, 143.635f, 3.12498f },
    { 3646.84f, -5099.36f, 143.583f, 4.08317f },
    { 3652.62f, -5097.82f, 143.500f, 0.06585f },
    { 3656.91f, -5106.77f, 143.774f, 5.50081f },
    { 3661.13f, -5090.76f, 143.449f, 0.98476f },
};

Position const WeaverSP[14] =
{
    { 3660.84f, -5139.79f, 143.345f, 3.06057f },
    { 3654.76f, -5134.42f, 143.740f, 2.36235f },
    { 3649.56f, -5103.77f, 143.779f, 3.25770f },
    { 3655.02f, -5088.69f, 143.563f, 5.97911f },
    { 3679.57f, -5064.52f, 143.168f, 2.52728f },
    { 3675.80f, -5057.15f, 143.503f, 2.24847f },
    { 3719.55f, -5050.62f, 143.571f, 2.09924f },
    { 3732.55f, -5035.99f, 143.663f, 2.00892f },
    { 3762.91f, -5075.78f, 143.181f, 0.30067f },
    { 3767.58f, -5072.96f, 143.185f, 5.42540f },
    { 3743.49f, -5153.32f, 143.177f, 4.54575f },
    { 3740.36f, -5160.16f, 143.402f, 4.41616f },
    { 3708.34f, -5162.14f, 143.368f, 5.21333f },
    { 3715.09f, -5166.77f, 143.742f, 5.66494f },
};

class boss_kelthuzad : public CreatureScript
{
    public:
        boss_kelthuzad() : CreatureScript("boss_kelthuzad") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_KELTHUZAD), spawns(creature) { }

            enum Texts
            {
                SAY_AGGRO                   = 7,
                SAY_SLAY                    = 8,
                SAY_DEATH                   = 9,
                SAY_CHAIN                   = 10,
                SAY_FROST_BLAST             = 11,
                SAY_REQUEST_AID             = 12,   //start of phase 3
                EMOTE_PHASE_TWO             = 13,
                SAY_SUMMON_MINIONS          = 14,   //start of phase 1
                SAY_SPECIAL                 = 15,

                // The Lich King
                SAY_ANSWER_REQUEST          = 3,

                // Old World Trigger
                SAY_GUARDIAN_SPAWNED        = 0,

                EVENT_BOLT                  = 1,
                EVENT_NOVA                  = 2,
                EVENT_CHAIN                 = 3,
                EVENT_DETONATE              = 5,
                EVENT_FISSURE               = 6,
                EVENT_BLAST                 = 7,
                EVENT_WASTE                 = 8,
                EVENT_ABOMIN                = 9,
                EVENT_WEAVER                = 10,
                EVENT_ICECROWN              = 11,
                EVENT_TRIGGER               = 12,
                EVENT_PHASE                 = 13,
                EVENT_RESET_ANTISPAM        = 14,

                ACTION_ANSWER_REQUEST       = 1,
                ACTION_SUMMON_GUARDIANS     = 2,
                ACTION_ENABLE_FRAME         = 3,

                SPELL_FROST_BOLT            = 28478,
                SPELL_FROST_BOLT_AOE        = 28479,
                SPELL_SHADOW_FISURE         = 27810,
                SPELL_VOID_BLAST            = 27812,
                SPELL_MANA_DETONATION       = 27819,
                SPELL_FROST_BLAST           = 27808,
                SPELL_CHAINS_OF_KELTHUZAD   = 28410,    //28408 script effect
                SPELL_KELTHUZAD_CHANNEL     = 29423,
                SPELL_BERSERK               = 28498,

                PHASE_ONE                   = 1,        // Players move in the circle and Kel'Thuzad spawns his minions.
                PHASE_TWO                   = 2,        // Starts on a timer.
                PHASE_THREE                 = 3,        // At 45% health.
            };

            SummonList spawns; // adds spawn by the trigger. kept in separated list (i.e. not in summons)
            uint8  guardiansOfIcecrownCount;
            uint8  abominationCount;
            uint8  soldiersCount;
            uint8  weaversCount;
            bool slayAntiSpam;

            void Reset() override
            {
                _Reset();
                spawns.DespawnAll();

                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE | UNIT_FLAG_NOT_SELECTABLE);

                instance->SetData(DATA_ABOMINATION_KILLED, 0);

                if (GameObject* trigger = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_TRIGGER)))
                {
                    trigger->SetGoState(GO_STATE_READY);
                    trigger->SetCustomVisibility(CUSTOM_VISIBILITY_DEFAULT, ObjectGuid::Empty);
                }

                for (uint8 i = 0; i <= 3; ++i)
                    if (GameObject* portal = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_PORTAL01 + i)))
                        portal->SetGoState(GO_STATE_READY);

                if (Is25ManRaid())
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CHAINS_OF_KELTHUZAD);

                guardiansOfIcecrownCount = 0;
                abominationCount = 0;
                soldiersCount = 0;
                weaversCount = 0;
                slayAntiSpam = false;
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            if (!me->IsInCombat() && me->IsAlive())
                                me->SetInCombatWithZone();
                        }
                        break;
                    case ACTION_ANSWER_REQUEST:
                        {
                            if (Creature* lichKing = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LICH_KING)))
                                lichKing->AI()->Talk(SAY_ANSWER_REQUEST);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GUARDIANS), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_SUMMON_GUARDIANS:
                        {
                            me->SummonCreature(NPC_ICECROWN, WaveMinionSP[RAND(2, 5, 8, 11)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);
                            ++guardiansOfIcecrownCount;

                            if (guardiansOfIcecrownCount < RAID_MODE(2, 4))
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GUARDIANS), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ENABLE_FRAME:
                        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
                        break;
                }
            }

            void SetData(uint32 type, uint32 data) override
            {
                switch (type)
                {
                    case TYPE_SPECIAL_ABOM_DIED:
                        SummonCosmeticCreature(NPC_ABOMINATION, AbominationSP[data], data);
                        break;
                    case TYPE_SPECIAL_SOLDIER_DIED:
                        SummonCosmeticCreature(NPC_WASTE, SoldierSP[data], data);
                        break;
                    case TYPE_SPECIAL_WEAVER_DIED:
                        SummonCosmeticCreature(NPC_WEAVER, WeaverSP[data], data);
                        break;
                }
            }

            void SummonCosmeticCreature(uint32 entry, Position pos, uint32 id)
            {
                if (TempSummon* creature = me->GetMap()->SummonCreature(entry, pos, NULL, 5000))
                {
                    if (creature->IsAIEnabled())
                        creature->GetAI()->SetData(TYPE_SPECIAL_MINION_ID, id);

                    creature->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                    creature->GetMotionMaster()->MoveRandom(5.0f);
                    spawns.Summon(creature);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_SUMMON_MINIONS);
                DoCast(me, SPELL_KELTHUZAD_CHANNEL, true);
                events.SetPhase(PHASE_ONE);
                events.ScheduleEvent(EVENT_TRIGGER, 5000);
                events.ScheduleEvent(EVENT_WASTE, 15000);
                events.ScheduleEvent(EVENT_ABOMIN, 30000);
                events.ScheduleEvent(EVENT_WEAVER, 50000);
                events.ScheduleEvent(EVENT_PHASE, 228000);

                if (GameObject* trigger = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_TRIGGER)))
                    trigger->SetGoState(GO_STATE_ACTIVE);

                for (uint8 i = 0; i <= 3; ++i)
                    if (GameObject* portal = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_PORTAL01 + i)))
                        portal->SetGoState(GO_STATE_ACTIVE);
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (events.IsInPhase(PHASE_TWO) && me->HealthBelowPctDamaged(45, damage))
                {
                    Talk(SAY_REQUEST_AID);
                    events.SetPhase(PHASE_THREE);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ANSWER_REQUEST), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);

                    for (uint8 i = 0; i <= 3; ++i)
                        if (GameObject* portal = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_PORTAL01 + i)))
                            portal->SetGoState(GO_STATE_ACTIVE);
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

                if (Is25ManRaid())
                    instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_CHAINS_OF_KELTHUZAD);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_WASTE:
                            {
                                soldiersCount++;
                                me->SummonCreature(NPC_WASTE, WaveMinionSP[RAND(0, 3, 6, 9)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);

                                uint32 timer = 2000;

                                if (soldiersCount < 30)
                                    timer = 3000;
                                else if (soldiersCount < 60)
                                    timer = 2500;

                                events.ScheduleEvent(EVENT_WASTE, timer);
                            }
                            break;
                        case EVENT_ABOMIN:
                            {
                                abominationCount++;
                                me->SummonCreature(NPC_ABOMINATION, WaveMinionSP[RAND(1, 4, 7, 10)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);

                                uint32 timer = 20000;

                                if (abominationCount < 5)
                                    timer = 30000;
                                else if (abominationCount < 10)
                                    timer = 25000;

                                events.ScheduleEvent(EVENT_ABOMIN, timer);
                            }
                            break;
                        case EVENT_WEAVER:
                            {
                                weaversCount++;
                                me->SummonCreature(NPC_WEAVER, WaveMinionSP[RAND(0, 3, 6, 9)], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 30000);

                                uint32 timer = 20000;

                                if (weaversCount < 5)
                                    timer = 25000;

                                events.ScheduleEvent(EVENT_WEAVER, timer);
                            }
                            break;
                        case EVENT_TRIGGER:
                            {
                                if (GameObject* trigger = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_KELTHUZAD_TRIGGER)))
                                    trigger->SetCustomVisibility(CUSTOM_VISIBILITY_INVISIBLE, ObjectGuid::Empty);

                                for (uint8 i = 0; i < 21; ++i)
                                    SummonCosmeticCreature(NPC_ABOMINATION, AbominationSP[i], i);

                                for (uint8 i = 0; i < 49; ++i)
                                    SummonCosmeticCreature(NPC_WASTE, SoldierSP[i], i);

                                for (uint8 i = 0; i < 14; ++i)
                                    SummonCosmeticCreature(NPC_WEAVER, WeaverSP[i], i);
                            }
                            break;
                        case EVENT_PHASE:
                            {
                                events.Reset();
                                Talk(SAY_AGGRO);
                                Talk(EMOTE_PHASE_TWO);
                                spawns.DespawnAll();
                                me->CastStop();
                                me->SetReactState(REACT_AGGRESSIVE);
                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_DISABLE_MOVE | UNIT_FLAG_NOT_SELECTABLE);

                                events.SetPhase(PHASE_TWO);
                                events.ScheduleEvent(EVENT_BOLT, urand(5000, 10000));
                                events.ScheduleEvent(EVENT_NOVA, 15000);
                                events.ScheduleEvent(EVENT_DETONATE, urand(30000, 40000));
                                events.ScheduleEvent(EVENT_FISSURE, urand(10000, 30000));
                                events.ScheduleEvent(EVENT_BLAST, urand(30000, 45000));

                                if (Is25ManRaid())
                                    events.ScheduleEvent(EVENT_CHAIN, 30000);

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENABLE_FRAME), me->m_Events.CalculateTime(500), true, DEFAULT_BASIC_EVENT_ID);
                            }
                            break;
                        case EVENT_BOLT:
                            DoCastVictim(SPELL_FROST_BOLT);
                            events.ScheduleEvent(EVENT_BOLT, urand(5000, 10000));
                            break;
                        case EVENT_NOVA:
                            DoCastAOE(SPELL_FROST_BOLT_AOE);
                            events.ScheduleEvent(EVENT_NOVA, 15000);
                            break;
                        case EVENT_CHAIN:
                            {
                                std::list<Unit*> targets;

                                DoublePredicateSelector<NonTankTargetSelector, DefaultTargetSelector> checker(NonTankTargetSelector(me), DefaultTargetSelector(me, 0.f, 0.f, true, -SPELL_CHAINS_OF_KELTHUZAD));
                                SelectTargetList(targets, checker, 3, SELECT_TARGET_RANDOM);

                                for (auto target : targets)
                                    DoCast(target, SPELL_CHAINS_OF_KELTHUZAD);

                                if (!targets.empty())
                                    Talk(SAY_CHAIN);

                                events.ScheduleEvent(EVENT_CHAIN, 90000);
                            }
                            break;
                        case EVENT_DETONATE:
                            {
                                DoublePredicateSelector<PowersSelector, DefaultTargetSelector> checker(PowersSelector(POWER_MANA), DefaultTargetSelector(me, 0.f, 0.f, true));

                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, checker))
                                {
                                    Talk(SAY_SPECIAL);
                                    DoCast(target, SPELL_MANA_DETONATION);
                                }

                                events.ScheduleEvent(EVENT_DETONATE, urand(25000, 35000));
                            }
                            break;
                        case EVENT_FISSURE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0))
                                    DoCast(target, SPELL_SHADOW_FISURE);

                                events.ScheduleEvent(EVENT_FISSURE, urand(15000, 30000));
                            }
                            break;
                        case EVENT_BLAST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, RAID_MODE(1, 0), 0.f, true))
                                    DoCast(target, SPELL_FROST_BLAST);

                                if (rand32() % 2)
                                    Talk(SAY_FROST_BLAST);

                                events.ScheduleEvent(EVENT_BLAST, urand(30000, 45000));
                            }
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

class npc_kelthuzad_abomination : public CreatureScript
{
    public:
        npc_kelthuzad_abomination() : CreatureScript("npc_kelthuzad_abomination") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , minionId(-1)
            { }

            enum
            {
                EVENT_MORTAL_WOUND  = 1,

                SPELL_FRENZY        = 28468,
                SPELL_MORTAL_WOUND  = 28467,
            };

            EventMap events;
            int8 minionId;
            bool enraged;

            void InitializeAI()
            {
                Reset();
                me->SetReactDistance(7.5f);
                me->SetNoCallAssistance(true);
            }

            void Reset() override
            {
                events.Reset();
                enraged = false;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_SPECIAL_MINION_ID)
                    minionId = data;
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(2000, 5000));
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/)
            {
                if (!enraged && me->HealthBelowPctDamaged(30, damage))
                {
                    enraged = true;
                    DoCast(me, SPELL_FRENZY, true);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (InstanceScript* instance = me->GetInstanceScript())
                {
                    instance->SetData(DATA_ABOMINATION_KILLED, instance->GetData(DATA_ABOMINATION_KILLED) + 1);

                    if (minionId >= 0)
                        if (Creature* kelthuzad = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KELTHUZAD)))
                            kelthuzad->m_Events.AddEvent(new DelayEventSetData(kelthuzad, TYPE_SPECIAL_ABOM_DIED, minionId), kelthuzad->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MORTAL_WOUND)
                {
                    DoCastVictim(SPELL_MORTAL_WOUND, true);
                    events.ScheduleEvent(EVENT_MORTAL_WOUND, urand(10000, 15000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_kelthuzad_minion : public CreatureScript
{
    public:
        npc_kelthuzad_minion(const char* scriptName, uint32 cosmeticMinionType)
            : CreatureScript(scriptName)
            , m_cosmeticMinionType(cosmeticMinionType)
        { }

    private:
        uint32 m_cosmeticMinionType;

        CreatureAI* GetAI(Creature* creature) const
        {
            return GetNaxxramasAI<creature_script_impl>(creature, m_cosmeticMinionType);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature, uint32 cosmeticMinionType)
                : ScriptedAI(creature)
                , m_cosmeticMinionType(cosmeticMinionType)
                , minionId(-1)
            { }

            uint8 m_cosmeticMinionType;
            int8 minionId;

            void InitializeAI()
            {
                Reset();
                me->SetReactDistance(7.5f);
                me->SetNoCallAssistance(true);
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_SPECIAL_MINION_ID)
                {
                    minionId = data;
                    me->SetReactDistance(7.5f);
                    me->SetNoCallAssistance(true);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (minionId >= 0)
                    if (InstanceScript* instance = me->GetInstanceScript())
                        if (Creature* kelthuzad = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_KELTHUZAD)))
                            kelthuzad->m_Events.AddEvent(new DelayEventSetData(kelthuzad, m_cosmeticMinionType, minionId), kelthuzad->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void UpdateAI(uint32 diff)
            {
                if (!UpdateVictim())
                    return;

                DoMeleeAttackIfReady();
            }
        };
};

class npc_kelthuzad_guardian_of_icecrown : public CreatureScript
{
    public:
        npc_kelthuzad_guardian_of_icecrown() : CreatureScript("npc_kelthuzad_guardian_of_icecrown") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_BLOOD_TAP = 1,

                SPELL_BLOOD_TAP = 28470,
            };

            EventMap events;
            uint32 bloodTapTimer;

            void InitializeAI()
            {
                Reset();
                me->SetReactDistance(7.5f);
                me->SetNoCallAssistance(true);
                SetImmuneToPullPushEffects(true);
            }

            void Reset()
            {
                events.Reset();
                bloodTapTimer = 25000;
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_BLOOD_TAP, urand(1500, 3000));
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

                if (events.ExecuteEvent() == EVENT_BLOOD_TAP)
                {
                    DoCast(SPELL_BLOOD_TAP);
                    events.ScheduleEvent(EVENT_BLOOD_TAP, bloodTapTimer);

                    if (bloodTapTimer > 8000)
                        bloodTapTimer -= 2000;
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_kelthuzad_shadow_fissure : public CreatureScript
{
    public:
        npc_kelthuzad_shadow_fissure() : CreatureScript("npc_kelthuzad_shadow_fissure") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                ACTION_VOID_BLAST   = 1,

                SPELL_VOID_BLAST    = 27812,
            };

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_VOID_BLAST), me->m_Events.CalculateTime(5000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_VOID_BLAST)
                {
                    DoCastAOE(SPELL_VOID_BLAST);
                    me->DespawnOrUnsummon(500);
                }
            }
        };
};

class at_kelthuzad_center : public AreaTriggerScript
{
    public:
        at_kelthuzad_center() : AreaTriggerScript("at_kelthuzad_center") { }

    private:
        bool OnTrigger(Player* player, const AreaTriggerEntry* /*at*/) override
        {
            if (player->IsGameMaster())
                return false;

            if (InstanceScript* instance = player->GetInstanceScript())
                if (Creature* kelthuzad = ObjectAccessor::GetCreature(*player, instance->GetGuidData(DATA_KELTHUZAD)))
                    if (kelthuzad->IsAIEnabled())
                        kelthuzad->GetAI()->DoAction(ACTION_START_ENCOUNTER);

            return true;
        }
};

class spell_kelthuzad_detonate_mana : public SpellScriptLoader
{
    public:
        spell_kelthuzad_detonate_mana() : SpellScriptLoader("spell_kelthuzad_detonate_mana") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_MANA_DETONATION_DAMAGE = 27820,
            };

            void HandleScript(AuraEffect const* aurEff)
            {
                PreventDefaultAction();

                if (Unit* target = GetTarget())
                {
                    int32 detonateMana = CalculatePct(target->GetMaxPower(POWER_MANA), 25);

                    target->ModifyPower(POWER_MANA, -detonateMana);
                    target->CastCustomSpell(SPELL_MANA_DETONATION_DAMAGE, SPELLVALUE_BASE_POINT0, detonateMana * 10, target, true, NULL, aurEff);
                }
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleScript, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_kelthuzad_frost_blast_periodic : public SpellScriptLoader
{
    public:
        spell_kelthuzad_frost_blast_periodic() : SpellScriptLoader("spell_kelthuzad_frost_blast_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_FROST_BLAST_DAMAGE = 29879,
            };

            void PeriodicTick(AuraEffect const* aurEff)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    caster->CastCustomSpell(SPELL_FROST_BLAST_DAMAGE, SPELLVALUE_BASE_POINT0, int32(target->CountPctFromMaxHealth(26)), target, true, NULL, aurEff);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_just_cant_get_enough : public AchievementCriteriaScript
{
   public:
       achievement_just_cant_get_enough() : AchievementCriteriaScript("achievement_just_cant_get_enough") { }

    private:
       bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*player*/, Unit* target) override
       {
           if (!target)
               return false;

           if (InstanceScript* instance = target->GetInstanceScript())
               if (instance->GetData(DATA_ABOMINATION_KILLED) >= 18)
                   return true;

           return false;
       }
};

void AddSC_boss_kelthuzad()
{
    new boss_kelthuzad();
    new npc_kelthuzad_abomination();
    new npc_kelthuzad_minion("npc_kelthuzad_soldier", TYPE_SPECIAL_SOLDIER_DIED);
    new npc_kelthuzad_minion("npc_kelthuzad_soul_weaver", TYPE_SPECIAL_WEAVER_DIED);
    new npc_kelthuzad_guardian_of_icecrown();
    new npc_kelthuzad_shadow_fissure();

    new at_kelthuzad_center();

    new spell_kelthuzad_detonate_mana();
    new spell_kelthuzad_frost_blast_periodic();

    new achievement_just_cant_get_enough();
}
