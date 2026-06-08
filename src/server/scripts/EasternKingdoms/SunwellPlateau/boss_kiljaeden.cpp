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

#include "GameObjectAI.h"
#include "CreatureTextMgr.h"
#include "sunwell_plateau.h"

enum
{
    ACTION_DECEIVER_DIED            = -1,
    ACTION_DECEIVER_ENTER_COMBAT    = -2,
    ACTION_FAILED                   = -3,
    ACTION_PHASE_3_BEGINS           = -4,
    ACTION_PHASE_4_BEGINS           = -5,
    ACTION_PHASE_5_BEGINS           = -6,
    ACTION_ORB_EMPOWER              = -7,
    ACTION_WIN                      = -8,

    TYPE_ORBID                      = 100,
    TYPE_ORBID_USED                 = 101,
};

const Position KiljaedenSP = { 1699.574f, 627.8289f, 28.40025f, 4.049164f };

const Position KalecgosSP = { 1733.851f, 592.8119f, 144.3349f, 2.134132f };

const Position AnveenaSP = { 1698.092f, 627.2899f, 58.17708f, 1.692969f };

const Position DeceiverSP[3] =
{
    { 1682.914f, 636.0675f, 27.81981f, 5.759586f },
    { 1686.344f, 615.6076f, 27.77539f, 0.802851f },
    { 1706.480f, 612.5295f, 27.71344f, 2.094395f },
};

const GOSpawn BlueOrbSP[4] =
{
    { 188114, { 1704.303f, 582.6811f, 28.16483f, 1.605702f, 0.f, 0.f, 0.f, 1.f } },
    { 188116, { 1696.155f, 674.9676f, 28.05021f, 4.817110f, 0.f, 0.f, 0.f, 1.f } },
    { 188115, { 1651.921f, 635.3501f, 28.12865f, 6.195920f, 0.f, 0.f, 0.f, 1.f } },
    { 187869, { 1746.565f, 621.9134f, 28.05021f, 2.984498f, 0.f, 0.f, 0.f, 1.f } },
};

const Position BlueOrbTargetSP[4] =
{
    { 1704.303f, 582.6811f, 28.16483f, 1.605702f },
    { 1696.155f, 674.9676f, 28.05021f, 4.817110f },
    { 1651.921f, 635.3501f, 28.12865f, 6.195920f },
    { 1746.565f, 621.9134f, 28.05021f, 2.984498f },
};

const Position ShieldOrbSP[4] =
{
    { 1722.709f, 616.562f, 45.5918f, 3.23064f },
    { 1695.320f, 652.928f, 28.2215f, 2.73341f },
    { 1682.121f, 609.276f, 28.1335f, 1.93362f },
    { 1718.740f, 645.033f, 31.4304f, 4.43069f },
};

class boss_kiljaeden : public CreatureScript
{
    public:
        boss_kiljaeden() : CreatureScript("boss_kiljaeden") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, BOSS_KILJAEDEN) { }

            enum
            {
                // phaseId 2
                EVENT_SOUL_FLAY                     = 1,
                EVENT_LEGION_LIGHTNING              = 2,
                EVENT_FIRE_BLOOM                    = 3,
                EVENT_SUMMON_SHILEDORB              = 4,
                // phaseId 3
                EVENT_SHADOW_SPIKE                  = 5,
                EVENT_FLAME_DART                    = 6,
                EVENT_DARKNESS                      = 7,
                // phaseId 4
                EVENT_ARMAGEDDON                    = 8,
                EVENT_SINISTER_REFLECTION           = 9,
                // Antispam
                EVENT_RESET_ANTISPAM                = 10,

                KJ_SAY_DEATH                        = 0,
                KJ_SAY_SLAY                         = 1,
                KJ_SAY_REFLECTION                   = 2,
                KJ_SAY_EMERGE                       = 3,
                KJ_SAY_DARKNESS                     = 4,
                KJ_SAY_PHASE3                       = 5,
                KJ_SAY_PHASE4                       = 6,
                KJ_SAY_PHASE5                       = 7,
                KJ_EMOTE_DARKNESS                   = 8,
                KALECGOS_SAY_AWAKEN                 = 5,
                KALECGOS_SAY_LETGO                  = 6,
                KALECGOS_SAY_FOCUS                  = 7,
                KALECGOS_SAY_FATE                   = 8,
                KALECGOS_SAY_GOODBYE                = 9,
                KALECGOS_SAY_JOIN                   = 10,
                ANVEENA_SAY_IMPRISONED              = 0,
                ANVEENA_SAY_LOST                    = 1,
                ANVEENA_SAY_KALEC                   = 2,
                ANVEENA_SAY_GOODBYE                 = 3,

                /* Kil'Jaeden's spells and cosmetics */
                SPELL_BIRTH                         = 26586, // Emerge from the Sunwell
                SPELL_SOUL_FLAY                     = 45442, // 9k Shadow damage over 3 seconds. Spammed throughout all the fight.
                SPELL_LEGION_LIGHTNING              = 45664, // Chain Lightning, 4 targets, ~3k Shadow damage, 1.5fk mana burn
                SPELL_FIRE_BLOOM                    = 45641, // Places a debuff on 5 raid members, which causes them to deal 2k Fire damage to nearby allies and selves. MIGHT NOT WORK
                SPELL_DESTROY_ALL_DRAKES            = 46707, // when he use it?
                SPELL_SHADOW_SPIKE                  = 46680, // Bombard random raid members with Shadow Spikes (Very similar to Void Reaver orbs)
                SPELL_FLAME_DART                    = 45737, // Bombards the raid with flames every 3(?) seconds
                SPELL_DARKNESS_OF_A_THOUSAND_SOULS  = 46605, // Begins a 8-second channeling, after which he will deal 50'000 damage to the raid
                SPELL_SINISTER_REFLECTION           = 45892,
                SPELL_ARMAGEDDON_SUMMON_TRIGGER     = 45921, // Summons the triggers that cast the spells on himself need random target select
                /*** Other Spells (used by players, etc) ***/
                SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT  = 45839, // Possess the blue dragon from the orb to help the raid.
                SPELL_ENTROPIUS_BODY                = 46819, // Visual for Entropius at the Epilogue
                SPELL_ARMAGEDDON_TRIGGER            = 45909,
                SPELL_ARMAGEDDON_VISUAL             = 45911,
                SPELL_ARMAGEDDON_VISUAL2            = 40031,

                PHASE_NORMAL                        = 2, // Kil'Jaeden emerges from the sunwell
                PHASE_DARKNESS                      = 3, // At 85%, he gains few abilities; Kalecgos joins the fight
                PHASE_ARMAGEDDON                    = 4, // At 55%, he gains even more abilities
                PHASE_SACRIFICE                     = 5, // At 25%, Anveena sacrifices herself into the Sunwell; at this point he becomes enraged and has *significally* shorter cooldowns.

                ACTION_EMERGE                       = 1,
            };

            uint32 eventHealthPct;
            uint8 phaseId;
            bool slayAntiSpam;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EMERGE), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                SetCombatMovement(false);
                Reset();
            }

            void Reset() override
            {
                _Reset();
                eventHealthPct = 85;
                slayAntiSpam = false;
                phaseId = PHASE_NORMAL;
            }

            void EnterEvadeMode() override
            {
                summons.DespawnAll();
                instance->SetBossState(BOSS_KILJAEDEN, NOT_STARTED);

                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                    if (controller->IsAIEnabled())
                        controller->GetAI()->DoAction(ACTION_FAILED);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->CastSpell(me, SPELL_BIRTH, false);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_ARMAGEDDON_TARGET)
                {
                    summoned->CastSpell(summoned, SPELL_ARMAGEDDON_VISUAL2, false);
                    summoned->CastSpell(summoned, SPELL_ARMAGEDDON_VISUAL, false);
                    summoned->CastSpell(summoned, SPELL_ARMAGEDDON_TRIGGER, false);
                }

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_EMERGE)
                {
                    me->SetReactState(REACT_AGGRESSIVE);
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                events.ScheduleEvent(EVENT_SOUL_FLAY, 11000);
                events.ScheduleEvent(EVENT_LEGION_LIGHTNING, 30000);
                events.ScheduleEvent(EVENT_FIRE_BLOOM, 20000);
                events.ScheduleEvent(EVENT_SUMMON_SHILEDORB, 35000);
            }

            void KilledUnit(Unit* victim) override
            {
                if (!slayAntiSpam && victim->GetTypeId() == TYPEID_PLAYER)
                {
                    Talk(KJ_SAY_SLAY);
                    slayAntiSpam = true;
                    events.ScheduleEvent(EVENT_RESET_ANTISPAM, 10000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(KJ_SAY_DEATH);

                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                    if (controller->IsAIEnabled())
                        controller->GetAI()->DoAction(ACTION_WIN);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (eventHealthPct && HealthBelowPct(eventHealthPct))
                {
                    switch (eventHealthPct)
                    {
                        case 85:
                            {
                                eventHealthPct = 55;
                                phaseId = PHASE_DARKNESS;
                                events.ScheduleEvent(EVENT_SINISTER_REFLECTION, 1000);
                                events.ScheduleEvent(EVENT_FLAME_DART, 3000);
                                events.ScheduleEvent(EVENT_SHADOW_SPIKE, 4000);
                                events.ScheduleEvent(EVENT_DARKNESS, 45000);

                                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                                    if (controller->IsAIEnabled())
                                        controller->GetAI()->DoAction(ACTION_PHASE_3_BEGINS);
                            }
                            break;
                        case 55:
                            {
                                eventHealthPct = 25;
                                phaseId = PHASE_ARMAGEDDON;
                                events.ScheduleEvent(EVENT_ARMAGEDDON, 0);
                                events.ScheduleEvent(EVENT_SINISTER_REFLECTION, 1000);
                                events.ScheduleEvent(EVENT_SHADOW_SPIKE, 3000);

                                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                                    if (controller->IsAIEnabled())
                                        controller->GetAI()->DoAction(ACTION_PHASE_4_BEGINS);
                            }
                            break;
                        case 25:
                            {
                                eventHealthPct = 0;
                                phaseId = PHASE_SACRIFICE;
                                events.CancelEvent(EVENT_SUMMON_SHILEDORB);
                                events.ScheduleEvent(EVENT_SINISTER_REFLECTION, 1000);
                                events.ScheduleEvent(EVENT_SHADOW_SPIKE, 3000);

                                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                                    if (controller->IsAIEnabled())
                                        controller->GetAI()->DoAction(ACTION_PHASE_5_BEGINS);
                            }
                            break;
                    }
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RESET_ANTISPAM:
                            slayAntiSpam = false;
                            break;
                        case EVENT_SOUL_FLAY:
                            DoCastVictim(SPELL_SOUL_FLAY);
                            events.ScheduleEvent(EVENT_SOUL_FLAY, 3500);
                            break;
                        case EVENT_LEGION_LIGHTNING:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true, -SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT))
                                    DoCast(target, SPELL_LEGION_LIGHTNING);

                                events.ScheduleEvent(EVENT_LEGION_LIGHTNING, phaseId == PHASE_SACRIFICE ? 18000 : 30000);
                            }
                            break;
                        case EVENT_FIRE_BLOOM:
                            me->RemoveAurasDueToSpell(SPELL_SOUL_FLAY);
                            DoCastAOE(SPELL_FIRE_BLOOM);
                            events.ScheduleEvent(EVENT_FIRE_BLOOM, phaseId == PHASE_SACRIFICE ? 25000 : 40000);
                            break;
                        case EVENT_SUMMON_SHILEDORB:
                            {
                                uint8 index[] = { 0, 1, 2, 3 };
                                std::random_shuffle(index, index + 4);

                                for (uint8 i = 1; i < phaseId; ++i)
                                {
                                    if (Creature* orb = me->SummonCreature(NPC_SHIELD_ORB, ShieldOrbSP[index[i - 1]], TEMPSUMMON_TIMED_OR_CORPSE_DESPAWN, 15000))
                                    {
                                        orb->SetReactState(REACT_PASSIVE);
                                        orb->GetMotionMaster()->MoveSplinePath(i, true, true, 10.f, true, true, true);
                                    }
                                }

                                events.ScheduleEvent(EVENT_SUMMON_SHILEDORB, urand(30000, 60000));
                            }
                            break;
                        case EVENT_SINISTER_REFLECTION:
                            Talk(KJ_SAY_REFLECTION);
                            DoCastAOE(SPELL_SINISTER_REFLECTION, false);
                            break;
                        case EVENT_SHADOW_SPIKE:
                            DoCastAOE(SPELL_SHADOW_SPIKE);
                            break;
                        case EVENT_FLAME_DART:
                            DoCastAOE(SPELL_FLAME_DART);
                            events.ScheduleEvent(EVENT_ARMAGEDDON, 1000);
                            break;
                        case EVENT_DARKNESS:
                            Talk(KJ_EMOTE_DARKNESS);
                            DoCastAOE(SPELL_DARKNESS_OF_A_THOUSAND_SOULS);
                            events.RescheduleEvent(EVENT_SOUL_FLAY, 20000);
                            events.ScheduleEvent(EVENT_DARKNESS, phaseId == PHASE_SACRIFICE ? 25000 : 45000);
                            me->m_Events.AddEvent(new DelayEventTalkTo(me, KJ_SAY_DARKNESS, ObjectGuid::Empty, false), me->m_Events.CalculateTime(8500));
                            break;
                        case EVENT_ARMAGEDDON:
                            DoCast(SPELL_ARMAGEDDON_SUMMON_TRIGGER);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_kiljaeden_controller : public CreatureScript
{
    public:
        npc_kiljaeden_controller() : CreatureScript("npc_kiljaeden_controller") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                SPELL_ANVEENA_PRISON                            = 46367, // She hovers locked within a bubble
                SPELL_ANVEENA_ENERGY_DRAIN                      = 46410, // Sunwell energy glow animation (Control mob uses this)
                SPELL_RING_OF_BLUE_FLAMES                       = 45825, //Cast this spell when the go is activated
                SPELL_ORB_MOONFIRE_VISUAL                       = 45821,
                SPELL_SACRIFICE_OF_ANVEENA                      = 46474, // This is cast on Kil'Jaeden when Anveena sacrifices herself into the Sunwell

                KJ_SAY_EMERGE                                   = 3,
                KJ_SAY_PHASE3                                   = 5,
                KJ_SAY_PHASE4                                   = 6,
                KJ_SAY_PHASE5                                   = 7,

                KALECGOS_SAY_ENCOURAGE                          = 0,
                KALECGOS_SAY_ORB_READY                          = 1,
                KALECGOS_SAY_ANOTHER_ORB_READY                  = 2,
                KALECGOS_SAY_ALL_ORBS_READY                     = 4,
                KALECGOS_SAY_AWAKEN                             = 5,
                KALECGOS_SAY_LETGO                              = 6,
                KALECGOS_SAY_FOCUS                              = 7,
                KALECGOS_SAY_FATE                               = 8,
                KALECGOS_SAY_GOODBYE                            = 9,
                KALECGOS_SAY_JOIN                               = 10,

                ANVEENA_SAY_IMPRISONED                          = 0,
                ANVEENA_SAY_LOST                                = 1,
                ANVEENA_SAY_KALEC                               = 2,
                ANVEENA_SAY_GOODBYE                             = 3,

                KJ_SAY_OFFCOMBAT                                = 0,

                NPC_ORB_TARGET                                  = 25640,

                ACTION_RANDOM_INTRO_YELL                        = 1,

                ACTION_ROLEPLAY_INTRO_KJ_SAY_APPEAR             = 2,
                ACTION_ROLEPLAY_INTRO_KALEC_SAY_NOT_ALONE       = 3,
                ACTION_ROLEPLAY_PHASE_3_KALEC_SAY_ANVEENA       = 4,
                ACTION_ROLEPLAY_PHASE_3_ANVEENA_SAY_MASTER      = 5,
                ACTION_ROLEPLAY_PHASE_3_KJ_SAY_WORLD_SHALL_FALL = 6,
                ACTION_ROLEPLAY_PHASE_3_EMPOWER_ORB             = 7,
                ACTION_ROLEPLAY_PHASE_4_KALEC_SAY_ANVEENA       = 8,
                ACTION_ROLEPLAY_PHASE_4_ANVEENA_SAY_LOST        = 9,
                ACTION_ROLEPLAY_PHASE_4_KJ_SAY_FALSE_HOPE       = 10,
                ACTION_ROLEPLAY_PHASE_4_EMPOWER_ORB             = 11,
                ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FOCUS         = 12,
                ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_KALEC       = 13,
                ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FATE          = 14,
                ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_GOODBYE     = 15,
                ACTION_ROLEPLAY_PHASE_5_KJ_SAY_AGGGHH           = 16,
                ACTION_ROLEPLAY_PHASE_5_ANVEENA_SACRIFICE       = 17,
                ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_EMPOWER_ORBS  = 18,
                ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_STRIKE_NOW    = 19,
            };

            InstanceScript* instance;
            GuidList drakes;
            ObjectGuid anveenaGUID;
            ObjectGuid kiljaedenGUID;
            ObjectGuid kalecgosGUID;
            std::array<ObjectGuid, 3> deceiverGUID;
            std::array<ObjectGuid, 4> orbGUID;
            std::array<ObjectGuid, 4> orbTargetGUID;
            uint8 deceiverDeathCount;

            void InitializeAI()
            {
                ASSERT(instance);
                Reset();

                if (instance->GetBossState(DATA_MURU) != DONE && instance->GetBossState(DATA_KILJAEDEN) == NOT_STARTED)
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_INTRO_YELL), me->m_Events.CalculateTime(urand(60000, 240000)), true, DEFAULT_BASIC_EVENT_ID);
            }

            void Reset() override
            {
                deceiverDeathCount = 0;
                DespawnCreature(anveenaGUID);
                DespawnCreature(kiljaedenGUID);
                DespawnCreature(kalecgosGUID);
                DespawnCreatureContainer(drakes);
                DespawnCreatureContainer(deceiverGUID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                for (uint8 i = 0; i < 3; ++i)
                    if (Creature* deceiver = me->SummonCreature(NPC_HAND_OF_THE_DECEIVER, DeceiverSP[i], TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                        deceiverGUID[i] = deceiver->GetGUID();

                for (uint8 i = 0; i < 4; ++i)
                {
                    DespawnGO(orbGUID[i]);

                    if (GameObject* orb = me->GetMap()->SummonGameObject(BlueOrbSP[i].entry, BlueOrbSP[i].spawnPos))
                    {
                        orbGUID[i] = orb->GetGUID();
                        orb->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                        if (orb->AI())
                            orb->AI()->SetData(TYPE_ORBID, i);
                    }
                }

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (Creature* orb = ObjectAccessor::GetCreature(*me, orbTargetGUID[i]))
                    {
                        orb->RemoveDynObject(SPELL_RING_OF_BLUE_FLAMES);
                        orb->DespawnOrUnsummon();
                    }

                    if (Creature* target = me->SummonCreature(NPC_ORB_TARGET, BlueOrbTargetSP[i]))
                        orbTargetGUID[i] = target->GetGUID();
                }

                if (Creature* anveena = me->SummonCreature(NPC_ANVEENA, AnveenaSP))
                {
                    anveenaGUID = anveena->GetGUID();
                    anveena->CastSpell(anveena, SPELL_ANVEENA_PRISON, true);
                }

                me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_ANVEENA_ENERGY_DRAIN), me->m_Events.CalculateTime(500));
            }
            
            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_POWER_OF_THE_BLUE_DRAGONFLIGHT)
                    drakes.push_back(summoned->GetGUID());
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_ORBID_USED)
                    if (Creature* orb = ObjectAccessor::GetCreature(*me, orbTargetGUID[data]))
                        orb->RemoveDynObject(SPELL_RING_OF_BLUE_FLAMES);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FAILED:
                        EnterEvadeMode();
                        break;
                    case ACTION_WIN:
                        DespawnCreatureContainer(drakes);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                        me->DeleteThreatList();
                        me->CombatStop();
                        break;
                    case ACTION_DECEIVER_DIED:
                        {
                            ++deceiverDeathCount;

                            if (deceiverDeathCount == 3)
                            {
                                me->RemoveAurasDueToSpell(SPELL_ANVEENA_ENERGY_DRAIN);

                                if (Creature* kiljaeden = me->SummonCreature(NPC_KILJAEDEN, KiljaedenSP))
                                    kiljaedenGUID = kiljaeden->GetGUID();

                                if (Creature* kalecgos = me->SummonCreature(NPC_KALECGOS_KJ, KalecgosSP))
                                {
                                    kalecgosGUID = kalecgos->GetGUID();
                                    kalecgos->GetMotionMaster()->MoveSplinePath(1, true, true, 10.f, true, true, true);
                                }

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_INTRO_KJ_SAY_APPEAR), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_DECEIVER_ENTER_COMBAT:
                        {
                            if (!me->IsInCombat())
                            {
                                me->SetInCombatWithZone();

                                for (uint8 i = 0; i < 3; ++i)
                                    if (Creature* deceiver = ObjectAccessor::GetCreature(*me, deceiverGUID[i]))
                                        if (!deceiver->IsInCombat())
                                            deceiver->SetInCombatWithZone();
                            }
                        }
                        break;
                    case ACTION_RANDOM_INTRO_YELL:
                        {
                            if (instance->GetBossState(DATA_MURU) != DONE && instance->GetBossState(DATA_KILJAEDEN) == NOT_STARTED)
                            {
                                Talk(KJ_SAY_OFFCOMBAT);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_INTRO_YELL), me->m_Events.CalculateTime(urand(300000, 480000)), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_PHASE_3_BEGINS:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_3_KALEC_SAY_ANVEENA), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_PHASE_4_BEGINS:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_4_KALEC_SAY_ANVEENA), me->m_Events.CalculateTime(17000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_PHASE_5_BEGINS:
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FOCUS), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_ROLEPLAY_INTRO_KJ_SAY_APPEAR:
                        {
                            if (Creature* kiljaeden = ObjectAccessor::GetCreature(*me, kiljaedenGUID))
                                sCreatureTextMgr->SendChat(kiljaeden, KJ_SAY_EMERGE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_INTRO_KALEC_SAY_NOT_ALONE), me->m_Events.CalculateTime(26000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_INTRO_KALEC_SAY_NOT_ALONE:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_JOIN);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_3_KALEC_SAY_ANVEENA:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_AWAKEN);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_3_ANVEENA_SAY_MASTER), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_3_ANVEENA_SAY_MASTER:
                        {
                            if (Creature* anveena = ObjectAccessor::GetCreature(*me, anveenaGUID))
                                sCreatureTextMgr->SendChat(anveena, ANVEENA_SAY_IMPRISONED);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_3_KJ_SAY_WORLD_SHALL_FALL), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_3_KJ_SAY_WORLD_SHALL_FALL:
                        {
                            if (Creature* kiljaeden = ObjectAccessor::GetCreature(*me, kiljaedenGUID))
                                sCreatureTextMgr->SendChat(kiljaeden, KJ_SAY_PHASE3);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_3_EMPOWER_ORB), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_3_EMPOWER_ORB:
                        {
                            EmpowerOrb();

                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_ORB_READY);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_4_KALEC_SAY_ANVEENA:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_LETGO);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_4_ANVEENA_SAY_LOST), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_4_ANVEENA_SAY_LOST:
                        {
                            if (Creature* anveena = ObjectAccessor::GetCreature(*me, anveenaGUID))
                                sCreatureTextMgr->SendChat(anveena, ANVEENA_SAY_LOST);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_4_KJ_SAY_FALSE_HOPE), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_4_KJ_SAY_FALSE_HOPE:
                        {
                            if (Creature* kiljaeden = ObjectAccessor::GetCreature(*me, kiljaedenGUID))
                                sCreatureTextMgr->SendChat(kiljaeden, KJ_SAY_PHASE4);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_4_EMPOWER_ORB), me->m_Events.CalculateTime(6000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_4_EMPOWER_ORB:
                        {
                            EmpowerOrb();

                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_ANOTHER_ORB_READY);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FOCUS:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_FOCUS);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_KALEC), me->m_Events.CalculateTime(11000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_KALEC:
                        {
                            if (Creature* anveena = ObjectAccessor::GetCreature(*me, anveenaGUID))
                                sCreatureTextMgr->SendChat(anveena, ANVEENA_SAY_KALEC);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FATE), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_FATE:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_FATE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_GOODBYE), me->m_Events.CalculateTime(8000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_ANVEENA_SAY_GOODBYE:
                        {
                            if (Creature* anveena = ObjectAccessor::GetCreature(*me, anveenaGUID))
                                sCreatureTextMgr->SendChat(anveena, ANVEENA_SAY_GOODBYE);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_KJ_SAY_AGGGHH), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_KJ_SAY_AGGGHH:
                        {
                            if (Creature* kiljaeden = ObjectAccessor::GetCreature(*me, kiljaedenGUID))
                                sCreatureTextMgr->SendChat(kiljaeden, KJ_SAY_PHASE5);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_ANVEENA_SACRIFICE), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_ANVEENA_SACRIFICE:
                        {
                            if (Creature* anveena = ObjectAccessor::GetCreature(*me, anveenaGUID))
                            {
                                anveena->RemoveAura(SPELL_ANVEENA_PRISON);
                                anveena->CastSpell(anveena, SPELL_SACRIFICE_OF_ANVEENA, false);
                                anveena->DespawnOrUnsummon(2000);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_EMPOWER_ORBS), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_EMPOWER_ORBS:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_ALL_ORBS_READY);

                            EmpowerOrb(true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_STRIKE_NOW), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_ROLEPLAY_PHASE_5_KALEC_SAY_STRIKE_NOW:
                        {
                            if (Creature* kalecgos = ObjectAccessor::GetCreature(*me, kalecgosGUID))
                                sCreatureTextMgr->SendChat(kalecgos, KALECGOS_SAY_ENCOURAGE);
                        }
                        break;
                }
            }

            void EmpowerOrb(bool all = false)
            {
                uint8 index[] = { 0, 1, 2, 3 };
                std::random_shuffle(index, index + 4);

                for (uint8 i = 0; i < 4; ++i)
                {
                    if (GameObject* orb = ObjectAccessor::GetGameObject(*me, orbGUID[index[i]]))
                    {
                        if (orb->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE))
                        {
                            if (Creature* target = ObjectAccessor::GetCreature(*me, orbTargetGUID[index[i]]))
                            {
                                target->CastSpell(target, SPELL_ORB_MOONFIRE_VISUAL, false);
                                target->CastSpell(target, SPELL_RING_OF_BLUE_FLAMES, false);
                            }

                            if (orb->AI())
                                orb->AI()->DoAction(ACTION_ORB_EMPOWER);

                            orb->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                            if (!all)
                                return;
                        }
                    }
                }
            }
        };
};

class npc_kiljaeden_hand_of_the_deceiver : public CreatureScript
{
    public:
        npc_kiljaeden_hand_of_the_deceiver() : CreatureScript("npc_kiljaeden_hand_of_the_deceiver") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetSunwellPlateauAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_SHADOW_BOLT_VOLLEY    = 1,
                EVENT_FELFIRE_PORTAL        = 2,

                SPELL_SHADOW_BOLT_VOLLEY    = 45770, // ~30 yard range Shadow Bolt Volley for ~2k(?) damage
                SPELL_SHADOW_INFUSION       = 45772, // They gain this at 20% - Immunity to Stun/Silence and makes them look angry!
                SPELL_FELFIRE_PORTAL        = 46875, // Creates a portal that spawns Felfire Fiends (LIVE FOR THE SWARM!1 FOR THE OVERMIND!)
                SPELL_SHADOW_CHANNELING     = 46757, // Channeling animation out of combat
            };

            SummonList summons;
            EventMap events;
            bool enrage;

            void Reset() override
            {
                enrage = false;
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void IsSummonedBy(Unit* summoner) override
            {
                me->CastSpell(me, SPELL_SHADOW_CHANNELING, false);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void EnterCombat(Unit* /*who*/) override
            {
                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                    if (controller->IsAIEnabled())
                        controller->GetAI()->DoAction(ACTION_DECEIVER_ENTER_COMBAT);

                me->InterruptNonMeleeSpells(true);
                events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(8000, 14000));
                events.ScheduleEvent(EVENT_FELFIRE_PORTAL, 20000);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (Unit* controller = me->ToTempSummon()->GetSummoner())
                    if (controller->IsAIEnabled())
                        controller->GetAI()->DoAction(ACTION_DECEIVER_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (!enrage && HealthBelowPct(20))
                {
                    enrage = true;
                    DoCast(me, SPELL_SHADOW_INFUSION, true);
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SHADOW_BOLT_VOLLEY:
                            DoCastVictim(SPELL_SHADOW_BOLT_VOLLEY);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT_VOLLEY, urand(8000, 14000));
                            break;
                        case EVENT_FELFIRE_PORTAL:
                            DoCast(SPELL_FELFIRE_PORTAL);
                            events.ScheduleEvent(EVENT_FELFIRE_PORTAL, 20000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_kiljaeden_volatile_felfire_fiend : public CreatureScript
{
    public:
        npc_kiljaeden_volatile_felfire_fiend() : CreatureScript("npc_kiljaeden_volatile_felfire_fiend") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CHASE_VICTIM      = 1,

                SPELL_FELFIRE_FISSION   = 45779,
            };

            EventMap events;
            ObjectGuid targetGUID;
            bool boomed;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                Reset();
            }

            void Reset() override
            {
                boomed = false;
                events.Reset();
            }

            void EnterEvadeMode() override
            {
                me->DespawnOrUnsummon();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!boomed && damage > me->GetHealth())
                    DoCast(me, SPELL_FELFIRE_FISSION, true);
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
                        boomed = true;
                        DoCastVictim(SPELL_FELFIRE_FISSION);
                        me->Kill(me);
                        me->DespawnOrUnsummon(500);
                        return;
                    }

                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                }
            }
        };
};

class npc_kiljaeden_sinster_reflection : public CreatureScript
{
    public:
        npc_kiljaeden_sinster_reflection() : CreatureScript("npc_kiljaeden_sinster_reflection") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            enum
            {
                EVENT_CURSE_OF_AGONY     = 1,
                EVENT_SHADOW_BOLT        = 2,
                EVENT_EARTH_SHOCK        = 3,
                EVENT_FIREBALL           = 4,
                EVENT_HEMORRHAGE         = 5,
                EVENT_HOLY_SHOCK         = 6,
                EVENT_HAMMER_OF_JUSTICE  = 7,
                EVENT_HOLY_SMITE         = 8,
                EVENT_RENEW              = 9,
                EVENT_SHOOT              = 10,
                EVENT_MULTI_SHOT         = 11,
                EVENT_WING_CLIP          = 12,
                EVENT_WHIRLWIND          = 13,
                EVENT_MOONFIRE           = 14,
                EVENT_PLAGUE_STRIKE      = 15,

                SPELL_CURSE_OF_AGONY     = 46190,
                SPELL_SHADOW_BOLT        = 47076,
                SPELL_EARTH_SHOCK        = 47071,
                SPELL_FIREBALL           = 47074,
                SPELL_HEMORRHAGE         = 45897,
                SPELL_HOLY_SHOCK         = 38921,
                SPELL_HAMMER_OF_JUSTICE  = 37369,
                SPELL_HOLY_SMITE         = 47077,
                SPELL_RENEW              = 47079,
                SPELL_SHOOT              = 16496,
                SPELL_MULTI_SHOT         = 48098,
                SPELL_WING_CLIP          = 40652,
                SPELL_WHIRLWIND          = 17207,
                SPELL_MOONFIRE           = 47072,
                SPELL_PLAGUE_STRIKE      = 58843,
            };

            EventMap events;

            void IsSummonedBy(Unit* summoner) override
            {
                me->CastSpell(me, 45893, false);
                AttackStart(summoner);

                switch (summoner->getClass())
                {
                    case CLASS_DRUID:
                        events.ScheduleEvent(EVENT_MOONFIRE, urand(2000, 4000));
                        break;
                    case CLASS_HUNTER:
                        SetCombatMovement(false);
                        events.ScheduleEvent(EVENT_SHOOT, 1000);
                        events.ScheduleEvent(EVENT_MULTI_SHOT, urand(8000, 10000));
                        break;
                    case CLASS_MAGE:
                        SetCombatMovement(false);
                        events.ScheduleEvent(EVENT_FIREBALL, 0);
                        break;
                    case CLASS_WARLOCK:
                        SetCombatMovement(false);
                        events.ScheduleEvent(EVENT_SHADOW_BOLT, 0);
                        events.ScheduleEvent(EVENT_CURSE_OF_AGONY, urand(2000, 4000));
                        break;
                    case CLASS_WARRIOR:
                        me->SetCanDualWield(true);
                        events.ScheduleEvent(EVENT_WHIRLWIND, urand(9000, 11000));
                        break;
                    case CLASS_PALADIN:
                        events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, urand(6000, 8000));
                        events.ScheduleEvent(EVENT_HOLY_SHOCK, urand(2000, 4000));
                        break;
                    case CLASS_PRIEST:
                        SetCombatMovement(false);
                        events.ScheduleEvent(EVENT_HOLY_SMITE, 0);
                        events.ScheduleEvent(EVENT_RENEW, urand(6000, 8000));
                        break;
                    case CLASS_SHAMAN:
                        me->SetCanDualWield(true);
                        events.ScheduleEvent(EVENT_EARTH_SHOCK, urand(4000, 6000));
                        break;
                    case CLASS_ROGUE:
                        me->SetCanDualWield(true);
                        events.ScheduleEvent(EVENT_HEMORRHAGE, urand(4000, 6000));
                        break;
                }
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
                        case EVENT_MOONFIRE:
                            DoCastVictim(SPELL_MOONFIRE);
                            events.ScheduleEvent(EVENT_MOONFIRE, urand(2000, 4000));
                            break;
                        case EVENT_MULTI_SHOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 40.f, true, 0, -5.f))
                                    DoCast(target, SPELL_MULTI_SHOT);

                                events.ScheduleEvent(EVENT_MULTI_SHOT, urand(8000, 10000));
                            }
                            break;
                        case EVENT_SHOOT:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_TOPAGGRO, 0, 40.f, true, 0, -5.f))
                                    DoCast(target, SPELL_SHOOT);

                                events.ScheduleEvent(EVENT_SHOOT, 2000);
                            }
                            break;
                        case EVENT_FIREBALL:
                            DoCastVictim(SPELL_FIREBALL);
                            events.ScheduleEvent(EVENT_FIREBALL, 2000);
                            break;
                        case EVENT_SHADOW_BOLT:
                            DoCastVictim(SPELL_SHADOW_BOLT);
                            events.ScheduleEvent(EVENT_SHADOW_BOLT, 1000);
                            break;
                        case EVENT_CURSE_OF_AGONY:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 100, true))
                                    DoCast(target, SPELL_CURSE_OF_AGONY);

                                events.ScheduleEvent(EVENT_CURSE_OF_AGONY, urand(2000, 4000));
                            }
                            break;
                        case EVENT_WHIRLWIND:
                            DoCastVictim(SPELL_WHIRLWIND, true);
                            events.ScheduleEvent(EVENT_WHIRLWIND, urand(9000, 11000));
                            break;
                        case EVENT_HAMMER_OF_JUSTICE:
                            DoCastVictim(SPELL_HAMMER_OF_JUSTICE);
                            events.ScheduleEvent(EVENT_HAMMER_OF_JUSTICE, urand(6000, 8000));
                            break;
                        case EVENT_HOLY_SHOCK:
                            DoCastVictim(SPELL_HOLY_SHOCK);
                            events.ScheduleEvent(EVENT_HOLY_SHOCK, urand(2000, 4000));
                            break;
                        case EVENT_HOLY_SMITE:
                            DoCastVictim(SPELL_HOLY_SMITE);
                            events.ScheduleEvent(EVENT_HOLY_SMITE, 1000);
                            break;
                        case EVENT_RENEW:
                            DoCast(me, SPELL_RENEW);
                            events.ScheduleEvent(EVENT_RENEW, urand(6000, 8000));
                            break;
                        case EVENT_EARTH_SHOCK:
                            DoCastVictim(SPELL_EARTH_SHOCK);
                            events.ScheduleEvent(EVENT_EARTH_SHOCK, urand(4000, 6000));
                            break;
                        case EVENT_HEMORRHAGE:
                            DoCastVictim(SPELL_HEMORRHAGE);
                            events.ScheduleEvent(EVENT_HEMORRHAGE, urand(4000, 6000));
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class go_orb_of_the_blue_flight : public GameObjectScript
{
    public:
        go_orb_of_the_blue_flight() : GameObjectScript("go_orb_of_the_blue_flight") { }

    private:
        GameObjectAI* GetAI(GameObject* go) const override
        {
            return GetInstanceAI<go_script_impl>(go);
        }

        struct go_script_impl : public GameObjectAI
        {
            go_script_impl(GameObject* go)
                : GameObjectAI(go)
                , orbId(0)
                , empowered(false)
            { }

            enum
            {
                EVENT_DESPAWN   = 1,
                EVENT_RESPAWN   = 2,
            };

            EventMap events;
            uint8 orbId;
            bool empowered;

            bool GossipHello(Player* player) override
            {
                if (empowered)
                {
                    if (InstanceScript* instance = go->GetInstanceScript())
                        if (Creature* controller = ObjectAccessor::GetCreature(*player, instance->GetGuidData(NPC_KILJAEDEN_CONTROLLER)))
                            controller->AI()->SetData(TYPE_ORBID_USED, orbId);

                    empowered = false;
                    player->m_Events.AddEvent(new DelayEventCastSpell(player, 45833, player->GetGUID()), player->m_Events.CalculateTime(500));
                    go->SetGoState(GO_STATE_ACTIVE);
                    go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                    events.ScheduleEvent(EVENT_DESPAWN, 250);
                }

                return true;
            }

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_ORBID)
                    orbId = data;
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ORB_EMPOWER)
                {
                    empowered = true;
                    go->SetCustomVisibility(CUSTOM_VISIBILITY_DEFAULT, ObjectGuid::Empty);
                    events.Reset();
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_DESPAWN:
                            go->SetLootState(GO_NOT_READY);
                            go->SendObjectDeSpawnAnim(go->GetGUID());
                            go->SetGoState(GO_STATE_READY);
                            go->DestroyForNearbyPlayers();
                            go->SetCustomVisibility(CUSTOM_VISIBILITY_INVISIBLE, ObjectGuid::Empty);
                            events.ScheduleEvent(EVENT_RESPAWN, 10000);
                            break;
                        case EVENT_RESPAWN:
                            go->SetCustomVisibility(CUSTOM_VISIBILITY_DEFAULT, ObjectGuid::Empty);
                            break;
                    }
                }
            }
        };
};

class spell_kiljaeden_sinister_reflection_selector : public SpellScriptLoader
{
    public:
        spell_kiljaeden_sinister_reflection_selector() : SpellScriptLoader("spell_kiljaeden_sinister_reflection_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    if (targets.size() > 4)
                        Trinity::Containers::RandomResizeList(targets, 4);

                    auto itr = targets.begin();

                    for (uint8 i = 0; i < 4; ++i)
                    {
                        if (Unit* target = (*itr)->ToUnit())
                            target->CastSpell((Unit*)NULL, 45891, true);

                        ++itr;

                        if (itr == targets.end())
                            itr = targets.begin();
                    }
                }
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, 45785, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_kiljaeden_sinister_reflection_clone : public SpellScriptLoader
{
    public:
        spell_kiljaeden_sinister_reflection_clone() : SpellScriptLoader("spell_kiljaeden_sinister_reflection_clone") { }
        
    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            class SummonsSelector : public std::unary_function<Unit*, bool>
            {
                public:
                    SummonsSelector(ObjectGuid casterGUID)
                        : m_casterGUID(casterGUID)
                    { }

                    bool operator()(WorldObject* object)
                    {
                        if (Creature* target = object->ToCreature())
                            if (target->IsSummon() && target->ToTempSummon()->GetSummonerGUID() == m_casterGUID)
                                return false;

                        return true;
                    }

                    ObjectGuid m_casterGUID;
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (Unit* caster = GetCaster())
                    targets.remove_if(SummonsSelector(caster->GetGUID()));

                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets = m_targets;
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(caster, GetSpellInfo()->Effects[effIndex].CalcValue(), false);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_2, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_SCRIPT_EFFECT);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_kiljaeden_darkness_of_a_thousand_souls : public SpellScriptLoader
{
    public:
        spell_kiljaeden_darkness_of_a_thousand_souls() : SpellScriptLoader("spell_kiljaeden_darkness_of_a_thousand_souls") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[EFFECT_2].CalcValue(), true);
            }

            void Register()
            {
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_kiljaeden_armageddon_missile : public SpellScriptLoader
{
    public:
        spell_kiljaeden_armageddon_missile() : SpellScriptLoader("spell_kiljaeden_armageddon_missile") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellDestination& dest)
            {
                Position const offset = { 0.f, 0.f, 72.f, 0.f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_kiljaeden_power_of_the_blue_flight : public SpellScriptLoader
{
    public:
        spell_kiljaeden_power_of_the_blue_flight() : SpellScriptLoader("spell_kiljaeden_power_of_the_blue_flight") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_BLUE_DRAKE             = 45836,
                SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT  = 45839, // Possess the blue dragon from the orb to help the raid.
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                {
                    if (InstanceScript* instance = target->GetInstanceScript())
                    {
                        if (Creature* controller = ObjectAccessor::GetCreature(*target, instance->GetGuidData(NPC_KILJAEDEN_CONTROLLER)))
                        {
                            target->CastSpell((Unit*)NULL, SPELL_SUMMON_BLUE_DRAKE, false, NULL, NULL, controller->GetGUID());
                            target->CastSpell((Unit*)NULL, SPELL_VENGEANCE_OF_THE_BLUE_FLIGHT, false);
                        }
                    }
                }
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

class spell_kiljaeden_shadow_spike_periodic : public SpellScriptLoader
{
    public:
        spell_kiljaeden_shadow_spike_periodic() : SpellScriptLoader("spell_kiljaeden_shadow_spike_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        if (Unit* target = caster->GetAI()->SelectTarget(SELECT_TARGET_RANDOM, 0, 0.f, true))
                            caster->CastSpell(target, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true);
            }

            void Register()
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript *GetAuraScript() const
        {
            return new aura_script_impl();
        }
};

class spell_kiljaeden_vengeance_of_the_blue_flight : public SpellScriptLoader
{
    public:
        spell_kiljaeden_vengeance_of_the_blue_flight() : SpellScriptLoader("spell_kiljaeden_vengeance_of_the_blue_flight") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApplyCharm(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (CharmInfo* charm = target->InitCharmInfo())
                        charm->InitPossessCreateSpells();
            }

            void OnRemoveCharm(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    caster->RemoveAura(GetSpellInfo()->Id);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApplyCharm, EFFECT_0, SPELL_AURA_MOD_POSSESS, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemoveCharm, EFFECT_0, SPELL_AURA_MOD_POSSESS, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_kiljaeden()
{
    new boss_kiljaeden();
    new npc_kiljaeden_controller();
    new npc_kiljaeden_hand_of_the_deceiver();
    new npc_kiljaeden_volatile_felfire_fiend();
    new npc_kiljaeden_sinster_reflection();

    new go_orb_of_the_blue_flight();

    new spell_kiljaeden_sinister_reflection_selector();
    new spell_kiljaeden_sinister_reflection_clone();
    new spell_kiljaeden_darkness_of_a_thousand_souls();
    new spell_kiljaeden_armageddon_missile();
    new spell_kiljaeden_power_of_the_blue_flight();
    new spell_kiljaeden_shadow_spike_periodic();
    new spell_kiljaeden_vengeance_of_the_blue_flight();
}
