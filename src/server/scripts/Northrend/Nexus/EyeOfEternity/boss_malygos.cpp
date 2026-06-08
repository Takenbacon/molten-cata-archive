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
#include "eye_of_eternity.h"
#include "Vehicle.h"
#include "CreatureTextMgr.h"

enum
{
    ACTION_STOP_PORTAL_BEAM                     = -1,
    ACTION_SELECT_PORTAL                        = -2,
    ACTION_SAY_RANDOM_INTRO                     = -3,

    ACTION_INTRO_MOVE_LAND                      = -4,
    ACTION_INTRO_LANDED                         = -5,
    ACTION_INTRO_DONE                           = -6,

    ACTION_TRIGGER_VORTEX                       = -7,
    ACTION_EXECUTE_VORTEX                       = -8,
    ACTION_FINISH_VORTEX                        = -9,
    ACTION_LAND_AFTER_VORTEX                    = -10,
    ACTION_RETURN_TO_FIGHT_AFTER_VORTEX         = -11,
    ACTION_POWER_SPARK                          = -12,
    ACTION_PHASE_2_STARTED                      = -13,

    ACTION_EXECUTE_SURGE_OF_POWER               = -14,
    ACTION_SURGE_OF_POWER_DONE                  = -15,
    ACTION_FLY_OUT_OF_PLATFORM                  = -16,
    ACTION_AT_POINT_FLY_OUT_OF_PLATFORM_P_TWO   = -17,
    ACTION_AT_POINT_PHASE_ONE_TO_TWO_TRANSITION = -18,
    ACTION_MINION_DIED                          = -19,

    ACTION_DELAYED_DESPAWN                      = -20,
    ACTION_AT_DESTROY_PLATFORM_POINT            = -21,
    ACTION_LIGHT_DIMENSION_CHANGE               = -22,
    ACTION_MOVE_TO_P_THREE_POINT                = -23,
    ACTION_DESTROY_PLATFORM_START               = -24,
    ACTION_DESTROY_PLATFORM_VISUAL              = -25,
    ACTION_START_P_THREE                        = -26,
};

Position const RangeHoverDisksSP[8] =
{
    { 782.9821f, 1296.652f, 282.1114f, 0.f },
    { 764.3126f, 1328.871f, 282.3091f, 0.f },
    { 725.8506f, 1306.749f, 282.2698f, 0.f },
    { 744.5175f, 1274.396f, 282.3402f, 0.f },
    { 764.3936f, 1274.371f, 282.6011f, 0.f },
    { 779.3761f, 1316.166f, 282.1653f, 0.f },
    { 744.4915f, 1328.901f, 282.2112f, 0.f },
    { 729.2364f, 1287.328f, 282.4173f, 0.f }
};

Position const MeleeHoverDisksSP[4] =
{
    { 754.4617f, 1283.859f, 285.0522f, 0.f },
    { 771.7864f, 1301.853f, 285.0522f, 0.f },
    { 753.9635f, 1319.003f, 285.0522f, 0.f },
    { 736.4914f, 1301.683f, 285.0522f, 0.f }
};

const Position MalygosMovementPositions[5] =
{
    { 754.544f, 1301.71f, 320.01f, 0.f }, // Point destroy platform
    { 754.393f, 1301.27f, 292.91f, 0.f }, // Point Vortex
    { 754.362f, 1301.61f, 266.17f, 0.f }, // Point land after Vortex
    { 754.695f, 1301.66f, 316.65f, 0.f }, // Point Surge of Power phase II
    { 755.681f, 1298.41f, 220.06f, 0.f }  // Point idle phase III
};

const Position PortalSP[4]=
{
    { 843.182007f, 1215.420044f, 295.971985f, 2.35619f },
    { 647.674988f, 1403.800049f, 295.971985f, 5.53269f },
    { 847.669983f, 1408.050049f, 295.971985f, 3.97935f },
    { 652.416992f, 1200.520020f, 295.971985f, 0.785398f },
};

const Position VortexSP[5] =
{
    { 754.732971f, 1301.51001f, 283.378998f, 5.58505f },
    { 754.520996f, 1301.22998f, 279.523987f, 0.68067f },
    { 754.356018f, 1301.47998f, 285.733002f, 5.96903f },
    { 754.192017f, 1301.18005f, 281.851013f, 5.75959f },
    { 754.687988f, 1301.80004f, 287.295013f, 1.25664f },
};

class boss_malygos : public CreatureScript
{
    public:
        boss_malygos() : CreatureScript("boss_malygos") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

    public:
        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature) : BossAI(creature, DATA_MALYGOS_EVENT) { }

        public:
            void AddSurgeOfPowerTarget(ObjectGuid targetGUID)
            {
                surgeOfPowerTargets.push_back(targetGUID);
            }

            bool IsSurgeOfPowerTarget(ObjectGuid targetGUID)
            {
                auto itr = std::find(surgeOfPowerTargets.begin(), surgeOfPowerTargets.end(), targetGUID);
                return itr != surgeOfPowerTargets.end();
            }

        private:
            enum
            {
                EVENT_ARCANE_BREATH                         = 1,
                EVENT_ARCANE_STORM_P_1                      = 2,
                EVENT_VORTEX                                = 3,
                EVENT_POWER_SPARK                           = 4,
                EVENT_ARCANE_REINFORCEMENTS                 = 5,
                EVENT_DELAYED_REINFORCEMENTS                = 6,
                EVENT_FLY_AROUND_PLATFORM                   = 7,
                EVENT_SURGE_OF_POWER_P_TWO                  = 8,
                EVENT_PREPARE_ARCANE_BOMB                   = 9,
                EVENT_ARCANE_BOMB                           = 10,
                EVENT_SURGE_OF_POWER                        = 11,
                EVENT_ARCANE_PULSE_INITIAL                  = 12,
                EVENT_ARCANE_PULSE_TRANSITIONAL             = 13,
                EVENT_ARCANE_PULSE_REGULAR                  = 14,
                EVENT_SURGE_OF_POWER_P_THREE                = 15,
                EVENT_STATIC_FIELD                          = 16,
                EVENT_ARCANE_STORM_P_3                      = 17,
                EVENT_PREVENT_SAY_SPAM_ON_KILL              = 18,

                // Intro
                SPELL_RANDOM_PORTAL                         = 56047,

                //Phase I
                SPELL_BERSERK                               = 47008,
                SPELL_BERSERK_TIMED_TRIGGER                 = 60670,
                SPELL_MALYGOS_BERSERK                       = 47008,
                SPELL_SUMMON_POWER_SPARK                    = 56140,
                SPELL_ARCANE_BREATH                         = 56272,
                SPELL_ARCANE_STORM_P_I                      = 61693,
                SPELL_VORTEX_1                              = 56237, // visual effect object animation
                SPELL_VORTEX_2                              = 55873, // visual effect
                SPELL_VORTEX_3                              = 56105, // this spell must handle all the script - cast by the boss and to himself

                // Phase II
                SPELL_RIDE_HOVER_DISK                       = 61421,
                SPELL_SUMMON_ARCANE_BOMB                    = 56429,
                SPELL_ARCANE_BOMB_TRIGGER                   = 56430,

                // SPELL_ARCANE_OVERLOAD_2                  = 56435, // Triggered by 56432 - resizing target
                // SPELL_ARCANE_OVERLOAD_3                  = 56438, // Triggered by 56432 - damage reduction
                SPELL_SURGE_OF_POWER_P_II                   = 56505,
                // SPELL_SURGE_OF_POWER_TRIGGERED           = 56548,

                // Transition /II-III/
                SPELL_RIDE_RED_DRAGON_BUDDY                 = 56071,
                SPELL_SUMMON_RED_DRAGON_BUDDY_F_CAST        = 58846, // After implicitly hit player targets they will force cast 56070 on self
                SPELL_DESTROY_PLATFORM_CHANNEL              = 58842,
                SPELL_DESTROY_PLATFORM_BOOM_VISUAL          = 59084,
                SPELL_DESTROY_PLATFORM_EVENT                = 59099,

                // Phase III
                SPELL_CLEAR_ALL_DEBUFFS                     = 34098,
                SPELL_IMMUNE_CURSES                         = 64515,
                SPELL_STATIC_FIELD_MISSLE                   = 57430,
                SPELL_ARCANE_PULSE                          = 57432,
                SPELL_SURGE_OF_POWER_PHASE_3_10             = 57407,
                SPELL_SURGE_OF_POWER_PHASE_3_25             = 60936,
                SPELL_SURGE_OF_POWER_WARNING_SELECTOR_25    = 60939, // used in 25 player mode for selecting targets for warnings and then sends to actual spell
                SPELL_ARCANE_STORM_P_III                    = 57459,

                ACHIEV_TIMED_START_EVENT                    = 20387,

                AREA_EYE_OF_ETERNITY                        = 4500,

                LIGHT_GET_DEFAULT_FOR_MAP                   = 0,
                LIGHT_OBSCURE_SPACE                         = 1822,
                LIGHT_CHANGE_DIMENSIONS                     = 1823,
                LIGHT_ARCANE_RUNES                          = 1824,
                LIGHT_OBSCURE_ARCANE_RUNES                  = 1825,

                SAY_INTRO_EVENT                             = 0,
                SAY_START_P_ONE                             = 1,
                SAY_DEEP_BREATH                             = 2,
                SAY_KILLED_PLAYER_P_ONE                     = 3,
                SAY_END_P_ONE                               = 4,
                // SAY_START_P_TWO                          = 5, // Unused by Blizzard for some reason on any version
                SAY_ANTI_MAGIC_SHELL                        = 6,
                SAY_MAGIC_BLAST                             = 7,
                SAY_KILLED_PLAYER_P_TWO                     = 8,
                SAY_END_P_TWO                               = 9,
                SAY_START_P_THREE                           = 10,
                // SAY_START_P_THREE                        = 11, // Unused by Blizzard for some reason on any version
                EMOTE_SURGE_OF_POWER_WARNING_P2             = 12,
                SAY_SURGE_OF_POWER                          = 13,
                SAY_BUFF_SPARK                              = 14,
                SAY_KILLED_PLAYER_P_THREE                   = 15,
                SAY_SPELL_CASTING_P_THREE                   = 16,
                SAY_DEATH                                   = 17,
                EMOTE_SURGE_OF_POWER_WARNING_P3             = 18,
                EMOTE_HIT_BERSERKER_TIMER                   = 19,

                ACTION_BERSERK                              = 1,

                MALYGOS_STAGE_ONE                           = 1,
                MALYGOS_STAGE_TWO                           = 2,
                MALYGOS_STAGE_THREE                         = 3,

                MALYGOS_STAGE_ONE_MASK                      = 0x1,
                MALYGOS_STAGE_TWO_MASK                      = 0x2,
                MALYGOS_STAGE_THREE_MASK                    = 0x4,
            };

            GuidList surgeOfPowerTargets;
            uint8 minionsCount;
            bool executeEventsPreventer;
            bool slayAntiSpam;
            bool canDie;

            void InitializeAI()
            {
                Reset();
                JustReachedHome();
            }

            void Reset() override
            {
                _Reset();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + 1);

                surgeOfPowerTargets.clear();
                minionsCount = RAID_MODE(6, 12);
                executeEventsPreventer = false;
                slayAntiSpam = false;
                canDie = false;

                SetCombatMovement(true);
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->SetReactState(REACT_PASSIVE);
                me->SetDisableGravity(true);

                instance->DoStopTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
                me->GetMap()->SetAreaOrZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_GET_DEFAULT_FOR_MAP, 1000);

                for (uint8 i = 0; i < 4; ++i)
                    me->SummonCreature(NPC_PORTAL_TRIGGER, PortalSP[i]);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void JustReachedHome() override
            {
                me->GetMotionMaster()->MoveTakeoff(0, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ() + 2.5f);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_RANDOM_INTRO), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SELECT_PORTAL), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
            }

            void SwitchToPhase(uint8 newPhase)
            {
                events.Reset();
                events.SetPhase(newPhase);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_ARCANE_OVERLOAD)
                    DoCast(summoned, SPELL_ARCANE_BOMB_TRIGGER, false);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_ATTACKER)
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, guid))
                    {
                        me->SetInCombatWithZone();
                        me->AddThreat(target, std::numeric_limits<float>::max());

                        SwitchToPhase(MALYGOS_STAGE_ONE);
                        me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                        if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                        {
                            float x, y, z = me->GetPositionZ();
                            bunny->GetNearPoint2D(x, y, 30.f, bunny->GetAngle(me), true);
                            me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true, bunny);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_MOVE_LAND), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        }
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_SAY_RANDOM_INTRO:
                        Talk(SAY_INTRO_EVENT);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_RANDOM_INTRO), me->m_Events.CalculateTime(urand(85000, 95000)), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_STOP_PORTAL_BEAM:
                        me->InterruptNonMeleeSpells(true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SELECT_PORTAL), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SELECT_PORTAL:
                        me->CastCustomSpell(SPELL_RANDOM_PORTAL, SPELLVALUE_MAX_TARGETS, 1);
                        break;
                    case ACTION_INTRO_MOVE_LAND:
                        {
                            float x, y, z;
                            me->GetPosition(x, y, z);
                            z = me->GetMap()->GetHeight(me->GetPhaseMask(), x, y, z);
                            me->GetMotionMaster()->MoveLand(0, x, y, z);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_LANDED), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_INTRO_LANDED:
                        me->SetDisableGravity(false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_INTRO_DONE), me->m_Events.CalculateTime(1500), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_INTRO_DONE:
                        {
                            if (GameObject* iris = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_FOCUSING_IRIS_GUID)))
                                iris->Delete();

                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                            events.ScheduleEvent(EVENT_ARCANE_BREATH, urand(8000, 10000));
                            events.ScheduleEvent(EVENT_ARCANE_STORM_P_1, urand(3000, 6000));
                            events.ScheduleEvent(EVENT_VORTEX, urand(30000, 35000));
                            events.ScheduleEvent(EVENT_POWER_SPARK, urand(30000, 35000));
                        }
                        break;
                    case ACTION_TRIGGER_VORTEX:
                        me->SetDisableGravity(true);
                        me->GetMotionMaster()->MoveSplinePoint(MalygosMovementPositions[1], 0.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EXECUTE_VORTEX), me->m_Events.CalculateTime(me->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_EXECUTE_VORTEX:
                        {
                            if (Creature* trigger = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_WORLD_TRIGGER_GUID)))
                                trigger->CastSpell(trigger, SPELL_VORTEX_2, false);

                            DoCast(me, SPELL_VORTEX_1, false);
                            DoCast(me, SPELL_VORTEX_3, false);

                            EntryCheckPredicate pred(NPC_POWER_SPARK);
                            summons.DoAction(ACTION_EXECUTE_VORTEX, pred);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FINISH_VORTEX), me->m_Events.CalculateTime(10000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FINISH_VORTEX:
                        me->RemoveAura(SPELL_VORTEX_1);
                        me->GetMotionMaster()->MoveLand(0, MalygosMovementPositions[2]);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LAND_AFTER_VORTEX), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_LAND_AFTER_VORTEX:
                        me->SetDisableGravity(false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RETURN_TO_FIGHT_AFTER_VORTEX), me->m_Events.CalculateTime(1500), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_RETURN_TO_FIGHT_AFTER_VORTEX:
                        {
                            executeEventsPreventer = false;
                            me->SetReactState(REACT_AGGRESSIVE);

                            EntryCheckPredicate pred(NPC_POWER_SPARK);
                            summons.DoAction(ACTION_RETURN_TO_FIGHT_AFTER_VORTEX, pred);
                        }
                        break;
                    case ACTION_POWER_SPARK:
                        Talk(SAY_BUFF_SPARK);
                        break;
                    case ACTION_AT_POINT_PHASE_ONE_TO_TWO_TRANSITION:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                me->SetFacingTo(me->GetAngle(bunny));

                            me->SetDisableGravity(true);
                            me->GetMap()->SetAreaOrZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_ARCANE_RUNES, 5000);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FLY_OUT_OF_PLATFORM), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_FLY_OUT_OF_PLATFORM:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                            {
                                float x, y, z = 283.0521f;
                                bunny->GetNearPoint2D(x, y, 120.f, bunny->GetAngle(me));
                                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true);
                            }

                            me->RemoveAllAurasOnEvade();
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            events.ScheduleEvent(EVENT_ARCANE_REINFORCEMENTS, 1000);
                            events.ScheduleEvent(EVENT_SURGE_OF_POWER, 40000);
                            events.ScheduleEvent(EVENT_PREPARE_ARCANE_BOMB, me->GetSplineDuration() + 1000);
                        }
                        break;
                    case ACTION_AT_POINT_FLY_OUT_OF_PLATFORM_P_TWO:
                        executeEventsPreventer = false;
                        events.ScheduleEvent(EVENT_FLY_AROUND_PLATFORM, 1000);
                        break;
                    case ACTION_EXECUTE_SURGE_OF_POWER:
                        Talk(EMOTE_SURGE_OF_POWER_WARNING_P2);
                        DoCastAOE(SPELL_SURGE_OF_POWER_P_II, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SURGE_OF_POWER_DONE), me->m_Events.CalculateTime(7000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_SURGE_OF_POWER_DONE:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                            {
                                executeEventsPreventer = true;
                                float x, y, z = 283.0521f;
                                bunny->GetNearPoint2D(x, y, 120.f, bunny->GetAngle(me));
                                me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_FLY_OUT_OF_PLATFORM_P_TWO), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_MINION_DIED:
                        {
                            if (minionsCount)
                                --minionsCount;

                            if (!minionsCount)
                            {
                                Talk(SAY_END_P_TWO);
                                SwitchToPhase(MALYGOS_STAGE_THREE);
                                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                                executeEventsPreventer = false;

                                DummyEntryCheckPredicate pred;
                                summons.DoAction(ACTION_DELAYED_DESPAWN, pred);

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                    me->GetMotionMaster()->MoveSplinePoint(MalygosMovementPositions[0], 0.f, false, true, bunny);

                                uint32 timeToPlatformDestroying = me->GetSplineDuration();

                                if (timeToPlatformDestroying < 5000)
                                    timeToPlatformDestroying = 5000;

                                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_NON_ATTACKABLE);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_LIGHT_DIMENSION_CHANGE), me->m_Events.CalculateTime(1000), true, DEFAULT_BASIC_EVENT_ID);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_DESTROY_PLATFORM_POINT), me->m_Events.CalculateTime(timeToPlatformDestroying), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_LIGHT_DIMENSION_CHANGE:
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_CHANGE_DIMENSIONS, 2000);
                        break;
                    case ACTION_AT_DESTROY_PLATFORM_POINT:
                        DoCast(me, SPELL_DESTROY_PLATFORM_CHANNEL);
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_OBSCURE_SPACE, 1000);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESTROY_PLATFORM_START), me->m_Events.CalculateTime(3000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_DESTROY_PLATFORM_START:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                bunny->CastSpell(bunny, SPELL_DESTROY_PLATFORM_BOOM_VISUAL, true);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESTROY_PLATFORM_VISUAL), me->m_Events.CalculateTime(250), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_DESTROY_PLATFORM_VISUAL:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                bunny->CastSpell(bunny, SPELL_DESTROY_PLATFORM_EVENT, false);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_P_THREE_POINT), me->m_Events.CalculateTime(5000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_MOVE_TO_P_THREE_POINT:
                        Talk(SAY_START_P_THREE);
                        me->GetMotionMaster()->MoveSplinePoint(MalygosMovementPositions[4], 0.f, false, true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_START_P_THREE), me->m_Events.CalculateTime(me->GetSplineDuration() + 5000), true, DEFAULT_BASIC_EVENT_ID);
                        break;
                    case ACTION_START_P_THREE:
                        canDie = true;
                        me->GetMap()->SetAreaOrZoneOverrideLight(AREA_EYE_OF_ETERNITY, LIGHT_OBSCURE_ARCANE_RUNES, 1000);
                        DoCast(me, SPELL_CLEAR_ALL_DEBUFFS);
                        DoCast(me, SPELL_IMMUNE_CURSES);
                        SetCombatMovement(false);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.ScheduleEvent(EVENT_ARCANE_PULSE_INITIAL, 7000);
                        events.ScheduleEvent(EVENT_ARCANE_STORM_P_3, 10000);
                        events.ScheduleEvent(EVENT_SURGE_OF_POWER_P_THREE, urand(4000, 6000));
                        events.ScheduleEvent(EVENT_STATIC_FIELD, urand(20000, 30000));
                        break;
                    case ACTION_BERSERK:
                        Talk(EMOTE_HIT_BERSERKER_TIMER);
                        DoCast(me, SPELL_BERSERK, true);
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                Talk(SAY_START_P_ONE);
                DoCast(SPELL_BERSERK_TIMED_TRIGGER);
                instance->DoStartTimedAchievement(ACHIEVEMENT_TIMED_TYPE_EVENT, ACHIEV_TIMED_START_EVENT);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(600000), true, DEFAULT_BASIC_EVENT_ID + 1);

                for (uint8 i = 0; i < 5; ++i)
                    me->SummonCreature(NPC_VORTEX, VortexSP[i]);

                instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me);
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() != TYPEID_PLAYER)
                    return;

                if (!slayAntiSpam)
                {
                    switch (events.GetPhaseMask())
                    {
                        case MALYGOS_STAGE_ONE_MASK:
                            slayAntiSpam = true;
                            Talk(SAY_KILLED_PLAYER_P_ONE);
                            events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 10000);
                            break;
                        case MALYGOS_STAGE_TWO_MASK:
                            slayAntiSpam = true;
                            Talk(SAY_KILLED_PLAYER_P_TWO);
                            events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 10000);
                            break;
                        case MALYGOS_STAGE_THREE_MASK:
                            slayAntiSpam = true;
                            Talk(SAY_KILLED_PLAYER_P_THREE);
                            events.ScheduleEvent(EVENT_PREVENT_SAY_SPAM_ON_KILL, 10000);
                            break;
                    }
                }
            }

            void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (!canDie && damage >= me->GetHealth())
                    damage = me->GetHealth() - 1;
            }

            void JustDied(Unit* /*killer*/) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                surgeOfPowerTargets.clear();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID + 1);

                me->SetCanFly(false);
                me->SetDisableGravity(false);
                me->SendMovementUpdate();
                me->GetMotionMaster()->MoveSpot();
                me->GetMotionMaster()->MoveFall(0, -10000.f);

                me->DespawnOrUnsummon(10000);
                instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdatePlayerVictim())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING) || executeEventsPreventer)
                    return;

                if (events.GetPhaseMask() == MALYGOS_STAGE_ONE_MASK && me->GetHealthPct() <= 50.f)
                {
                    Talk(SAY_END_P_ONE);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();

                    EntryCheckPredicate pred(NPC_POWER_SPARK);
                    summons.DoAction(ACTION_PHASE_2_STARTED, pred);

                    SwitchToPhase(MALYGOS_STAGE_TWO);
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                    me->GetMotionMaster()->MoveTakeoff(0, me->GetPositionX(), me->GetPositionY(), 300.1f);
                    me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_AT_POINT_PHASE_ONE_TO_TWO_TRANSITION), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                    return;
                }

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_VORTEX:
                            {
                                executeEventsPreventer = true;
                                me->SetReactState(REACT_PASSIVE);
                                AttackStop();

                                float x, y, z;
                                me->GetPosition(x, y, z);
                                me->GetMotionMaster()->MoveTakeoff(0, x, y, z + 20.f);

                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_TRIGGER_VORTEX), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                                events.ScheduleEvent(EVENT_VORTEX, urand(60000, 80000));
                            }
                            break;
                        case EVENT_POWER_SPARK:
                            me->CastSpell((Unit*)NULL, SPELL_SUMMON_POWER_SPARK, false);
                            events.ScheduleEvent(EVENT_POWER_SPARK, urand(30000, 40000));
                            break;
                        case EVENT_ARCANE_BREATH:
                            me->CastSpell(me->GetVictim(), SPELL_ARCANE_BREATH);
                            events.ScheduleEvent(EVENT_ARCANE_BREATH, 20000);
                            break;
                        case EVENT_ARCANE_STORM_P_1:
                            DoCastAOE(SPELL_ARCANE_STORM_P_I, false);
                            events.ScheduleEvent(EVENT_ARCANE_STORM_P_1, 10000);
                            break;
                        case EVENT_ARCANE_REINFORCEMENTS:
                            {
                                for (uint8 i = 0; i < (Is25ManRaid() ? 5 : 4); ++i)
                                    if (Creature* disk = me->SummonCreature(NPC_HOVER_DISK_CASTER, RangeHoverDisksSP[i]))
                                        if (disk->IsAIEnabled())
                                            disk->AI()->DoAction(ACTION_START_ENCOUNTER);

                                for (uint8 i = 0; i < 2; ++i)
                                {
                                    if (Creature* disk = me->SummonCreature(NPC_HOVER_DISK_MELEE, MeleeHoverDisksSP[i]))
                                    {
                                        disk->GetMotionMaster()->MoveSplinePath(i, true, true, 7.5f);
                                        disk->m_Events.AddEvent(new DelayEventDoAction(disk, ACTION_START_ENCOUNTER), disk->m_Events.CalculateTime(disk->GetSplineDuration()));
                                    }
                                }

                                if (Is25ManRaid())
                                    events.ScheduleEvent(EVENT_DELAYED_REINFORCEMENTS, 1000);
                            }
                            break;
                        case EVENT_DELAYED_REINFORCEMENTS:
                            {
                                for (uint8 i = 5; i < 8; ++i)
                                    if (Creature* disk = me->SummonCreature(NPC_HOVER_DISK_CASTER, RangeHoverDisksSP[i]))
                                        if (disk->IsAIEnabled())
                                            disk->AI()->DoAction(ACTION_START_ENCOUNTER);

                                for (uint8 i = 2; i < 4; ++i)
                                {
                                    if (Creature* disk = me->SummonCreature(NPC_HOVER_DISK_MELEE, MeleeHoverDisksSP[i]))
                                    {
                                        disk->GetMotionMaster()->MoveSplinePath(i, true, false, 10.f);
                                        disk->m_Events.AddEvent(new DelayEventDoAction(disk, ACTION_START_ENCOUNTER), disk->m_Events.CalculateTime(disk->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                                    }
                                }
                            }
                            break;
                        case EVENT_FLY_AROUND_PLATFORM:
                            me->GetMotionMaster()->MoveCirclePath(MalygosMovementPositions[3].GetPositionX(), MalygosMovementPositions[3].GetPositionY(), 283.2763f, 120.f, true, 16, true);
                            break;
                        case EVENT_SURGE_OF_POWER:
                            Talk(SAY_DEEP_BREATH);
                            executeEventsPreventer = true;
                            me->GetMotionMaster()->MoveSplinePoint(MalygosMovementPositions[3], 0.f, false, true);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_EXECUTE_SURGE_OF_POWER), me->m_Events.CalculateTime(me->GetSplineDuration()), true, DEFAULT_BASIC_EVENT_ID);
                            events.ScheduleEvent(EVENT_SURGE_OF_POWER, 60000);
                            break;
                        case EVENT_PREPARE_ARCANE_BOMB:
                            {
                                me->StopMoving();

                                if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                    me->SetFacingTo(me->GetAngle(bunny));

                                events.ScheduleEvent(EVENT_ARCANE_BOMB, 500);
                            }
                            break;
                        case EVENT_ARCANE_BOMB:
                            DoCast(me, SPELL_SUMMON_ARCANE_BOMB, false);
                            events.ScheduleEvent(EVENT_FLY_AROUND_PLATFORM, 3000);
                            events.ScheduleEvent(EVENT_PREPARE_ARCANE_BOMB, urand(15000, 16000));
                            break;
                        case EVENT_ARCANE_PULSE_INITIAL:
                            DoCastAOE(SPELL_ARCANE_PULSE, false);
                            events.ScheduleEvent(EVENT_ARCANE_PULSE_TRANSITIONAL, 7000);
                            break;
                        case EVENT_ARCANE_PULSE_TRANSITIONAL:
                            DoCastAOE(SPELL_ARCANE_PULSE, false);
                            events.ScheduleEvent(EVENT_ARCANE_PULSE_REGULAR, 7000);
                            break;
                        case EVENT_ARCANE_PULSE_REGULAR:
                            DoCastAOE(SPELL_ARCANE_PULSE, false);
                            events.ScheduleEvent(EVENT_ARCANE_PULSE_REGULAR, 2000);
                            break;
                        case EVENT_ARCANE_STORM_P_3:
                            DoCastAOE(SPELL_ARCANE_STORM_P_III, false);
                            events.ScheduleEvent(EVENT_ARCANE_STORM_P_3, urand(6000, 12000));
                            break;
                        case EVENT_SURGE_OF_POWER_P_THREE:
                            {
                                if (Is25ManRaid())
                                {
                                    surgeOfPowerTargets.clear();
                                    DoCastAOE(SPELL_SURGE_OF_POWER_WARNING_SELECTOR_25, false);
                                    DoCastAOE(SPELL_SURGE_OF_POWER_PHASE_3_25, false);
                                }
                                else
                                {
                                    if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, CreatureEntryTargetSelector(NPC_WYRMREST_SKYTALON)))
                                    {
                                        if (Vehicle* vehicle = target->GetVehicleKit())
                                        {
                                            if (Unit* passenger = vehicle->GetPassenger(0))
                                            {
                                                if (passenger->GetTypeId() == TYPEID_PLAYER)
                                                {
                                                    Talk(EMOTE_SURGE_OF_POWER_WARNING_P3, passenger->GetGUID(), true);
                                                    DoCast(target, SPELL_SURGE_OF_POWER_PHASE_3_10, false);
                                                }
                                            }
                                        }
                                    }
                                }

                                events.ScheduleEvent(EVENT_SURGE_OF_POWER_P_THREE, urand(9000, 18000));
                            }
                            break;
                        case EVENT_STATIC_FIELD:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, CreatureEntryTargetSelector(NPC_WYRMREST_SKYTALON)))
                                    DoCast(target, SPELL_STATIC_FIELD_MISSLE, false);

                                events.ScheduleEvent(EVENT_STATIC_FIELD, urand(15000, 30000));
                            }
                            break;
                        case EVENT_PREVENT_SAY_SPAM_ON_KILL:
                            slayAntiSpam = false;
                            break;
                    }
                }

                if (events.GetPhaseMask() == MALYGOS_STAGE_ONE_MASK)
                    DoMeleeAttackIfReady();
            }
        };
};

class npc_malygos_vortex : public CreatureScript
{
    public:
        npc_malygos_vortex() : CreatureScript("npc_malygos_vortex") { }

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
                SPELL_VORTEX_6 = 73040, // teleport - (cast to all raid), caster vortex bunnies, targets players.
            };

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(25.f, 0.f, 0.f, -3.141593f);
                        enterPos.Relocate(25.f, 0.f, 0.f, -3.141593f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-25.f, 0.f, 0.f, -3.141593f);
                        enterPos.Relocate(-25.f, 0.f, 0.f, -3.141593f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(0.f, 25.f, 0.f, -3.141593f);
                        enterPos.Relocate(0.f, 25.f, 0.f, -3.141593f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(0.f, -25.f, 0.f, -3.141593f);
                        enterPos.Relocate(0.f, -25.f, 0.f, -3.141593f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(15.f, 15.f, 0.f, -3.141593f);
                        enterPos.Relocate(15.f, 15.f, 0.f, -3.141593f);
                        break;
                }
            }

            void PassengerBoarded(Unit* passenger, int8 /*seat*/, bool apply) override
            {
                if (!apply)
                    me->m_Events.AddEvent(new DelayEventCastSpell(me, SPELL_VORTEX_6, passenger->GetGUID()), me->m_Events.CalculateTime(50));
            }
        };
};

class npc_malygos_power_spark : public CreatureScript
{
    public:
        npc_malygos_power_spark() : CreatureScript("npc_malygos_power_spark") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , activated(true)
            { }

            enum
            {
                EVENT_MOVE_TO_PLATFORM      = 1,
                EVENT_MOVE_TO_MALYGOS       = 2,
                EVENT_CHECK_MALYGOS         = 3,

                EMOTE_POWER_SPARK_SUMMONED  = 0,

                SPELL_POWER_SPARK_DEATH     = 55852,
                SPELL_POWER_SPARK_MALYGOS   = 56152,
            };

            EventMap events;
            bool activated;

            void InitializeAI()
            {
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                Talk(EMOTE_POWER_SPARK_SUMMONED);

                float x, y, z;
                me->GetPosition(x, y, z);
                me->GetMotionMaster()->MoveSplinePoint(x, y, z - 20.f, 0.f, true, true);

                events.ScheduleEvent(EVENT_MOVE_TO_PLATFORM, me->GetSplineDuration() + 250);
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PHASE_2_STARTED:
                        {
                            if (activated)
                                me->DespawnOrUnsummon();
                        }
                        break;
                    case ACTION_EXECUTE_VORTEX:
                        events.Reset();
                        me->StopMovingAndDisableMovementGenerators();
                        break;
                    case ACTION_RETURN_TO_FIGHT_AFTER_VORTEX:
                        events.ScheduleEvent(EVENT_MOVE_TO_MALYGOS, 0);
                        break;
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                events.Reset();

                if (activated)
                {
                    activated = false;
                    me->CastSpell(me, SPELL_POWER_SPARK_DEATH, false);
                }
            }

            void UpdateAI(uint32 diff) override
            {
                if (events.Empty())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_NOT_MOVE | UNIT_STATE_CASTING | UNIT_STATE_POSSESSED))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_MOVE_TO_PLATFORM:
                            {
                                if (InstanceScript* instance = me->GetInstanceScript())
                                {
                                    if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_ALEXSTRASZA_BUNNY_GUID)))
                                    {
                                        float x, y;

                                        bunny->GetNearPoint2D(x, y, 55.f, bunny->GetAngle(me), true);
                                        me->GetMotionMaster()->MoveSplinePoint(x, y, 269.f, 0.f, true, true);

                                        events.ScheduleEvent(EVENT_MOVE_TO_MALYGOS, me->GetSplineDuration() + 250);
                                    }
                                }
                            }
                            break;
                        case EVENT_MOVE_TO_MALYGOS:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    me->SetWalk(true);
                                    me->GetMotionMaster()->MoveFollow(summoner, 0.f, 0.f, MOTION_SLOT_ACTIVE, 0, true);
                                    events.ScheduleEvent(EVENT_CHECK_MALYGOS, 500);
                                }
                            }
                            break;
                        case EVENT_CHECK_MALYGOS:
                            {
                                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                                {
                                    if (me->GetExactDist(summoner) <= 5.f)
                                    {
                                        if (summoner->IsAIEnabled())
                                            summoner->GetAI()->DoAction(ACTION_POWER_SPARK);

                                        activated = false;
                                        me->StopMovingAndDisableMovementGenerators();
                                        me->RemoveAllAurasOnEvade();
                                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                                        me->CastSpell(summoner, SPELL_POWER_SPARK_MALYGOS, false);
                                        me->DespawnOrUnsummon(1500);
                                        return;
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHECK_MALYGOS, 500);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_malygos_hover_disk_melee : public CreatureScript
{
    public:
        npc_malygos_hover_disk_melee() : CreatureScript("npc_malygos_hover_disk_melee") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                SPELL_TELEPORT_VISUAL_ONLY = 41232, // Light blue animation cast by arcane NPCs when spawned on Hover Disks
            };

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                if (Creature* rider = summoner->SummonCreature(NPC_NEXUS_LORD, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                {
                    rider->EnterVehicle(me);
                    rider->CastSpell(rider, SPELL_TELEPORT_VISUAL_ONLY);
                }
            }

            void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply) override
            {
                if (apply)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SendMovementUpdate();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                }
                else if (!apply)
                {
                    me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->setFaction(35);

                    me->StopMovingAndDisableMovementGenerators();

                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    me->SendMovementUpdate();

                    float x, y, z, o;
                    me->GetPosition(x, y, z, o);
                    z = me->GetMap()->GetHeight(x, y, z);
                    me->SetHomePosition(x, y, z, o);

                    me->GetMotionMaster()->MoveSpot();
                    me->GetMotionMaster()->MoveFall();
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* rider = vehicle->GetPassenger(0))
                                    if (rider->IsAIEnabled() && rider->GetTypeId() == TYPEID_UNIT)
                                        rider->GetAI()->DoAction(ACTION_START_ENCOUNTER);
                        }
                        break;
                    case ACTION_DELAYED_DESPAWN:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (vehicle->GetPassenger(0) && vehicle->GetPassenger(0)->GetTypeId() == TYPEID_PLAYER)
                                    vehicle->RemoveAllPassengers();

                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(3000);
                        }
                        break;
                }
            }
        };
};

class npc_malygos_hover_disk_caster : public CreatureScript
{
    public:
        npc_malygos_hover_disk_caster() : CreatureScript("npc_malygos_hover_disk_caster") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                SPELL_TELEPORT_VISUAL_ONLY = 41232, // Light blue animation cast by arcane NPCs when spawned on Hover Disks
            };

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void IsSummonedBy(Unit* summoner) override
            {
                if (Creature* rider = summoner->SummonCreature(NPC_SCION_OF_ETERNITY, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 10000))
                {
                    rider->EnterVehicle(me);
                    rider->CastSpell(rider, SPELL_TELEPORT_VISUAL_ONLY);
                }
            }

            void PassengerBoarded(Unit* unit, int8 /*seat*/, bool apply) override
            {
                if (apply)
                {
                    me->SetCanFly(true);
                    me->SetDisableGravity(true);
                    me->SendMovementUpdate();
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                }
                else if (!apply)
                {
                    me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                    me->setFaction(35);

                    me->StopMovingAndDisableMovementGenerators();

                    me->SetCanFly(false);
                    me->SetDisableGravity(false);
                    me->SendMovementUpdate();

                    float x, y, z, o;
                    me->GetPosition(x, y, z, o);
                    z = me->GetMap()->GetHeight(x, y, z);
                    me->SetHomePosition(x, y, z, o);

                    me->GetMotionMaster()->MoveSpot();
                    me->GetMotionMaster()->MoveFall();
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        me->GetMotionMaster()->MoveCirclePath(MalygosMovementPositions[3].GetPositionX(), MalygosMovementPositions[3].GetPositionY(), 282.3402f, 35.f, true, 16, true, false, 5.f);
                        break;
                    case ACTION_DELAYED_DESPAWN:
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (vehicle->GetPassenger(0) && vehicle->GetPassenger(0)->GetTypeId() == TYPEID_PLAYER)
                                    vehicle->RemoveAllPassengers();

                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(3000);
                        }
                        break;
                }
            }
        };
};

class npc_malygos_nexus_lord : public CreatureScript
{
    public:
        npc_malygos_nexus_lord() : CreatureScript("npc_malygos_nexus_lord") { }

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
                EVENT_ARCANE_SHOCK      = 1,
                EVENT_HASTE_BUFF        = 2,
                EVENT_NUKE_DUMMY        = 3,

                SPELL_ARCANE_SHOCK      = 57058, // used by Nexus Lords
                SPELL_HASTE             = 57060, // used by Nexus Lords
                SPELL_ALIGN_DISK_AGGRO  = 61210,
                SPELL_DUMMY_NUKE        = 61215,
            };

            EventMap events;

            void InitializeAI()
            {
                SetImmuneToPullPushEffects(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_START_ENCOUNTER)
                {
                    events.ScheduleEvent(EVENT_NUKE_DUMMY, 1);
                    events.ScheduleEvent(EVENT_ARCANE_SHOCK, 2000);
                    events.ScheduleEvent(EVENT_HASTE_BUFF, 12000);
                }
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_MINION_DIED);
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
                        case EVENT_ARCANE_SHOCK:
                            {
                                if (Unit* victim = SelectTarget(SELECT_TARGET_RANDOM, 0, 5.f, true))
                                    DoCast(victim, SPELL_ARCANE_SHOCK);

                                events.ScheduleEvent(EVENT_ARCANE_SHOCK, urand(7000, 15000));
                            }
                            break;
                        case EVENT_HASTE_BUFF:
                            DoCast(me, SPELL_HASTE);
                            events.ScheduleEvent(EVENT_HASTE_BUFF, 15000);
                            break;
                        case EVENT_NUKE_DUMMY:
                            DoCastVictim(SPELL_DUMMY_NUKE, true);
                            DoCast(me, SPELL_ALIGN_DISK_AGGRO, true);
                            events.ScheduleEvent(EVENT_NUKE_DUMMY, 1000);
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_malygos_scion_of_eternity : public CreatureScript
{
    public:
        npc_malygos_scion_of_eternity() : CreatureScript("npc_malygos_scion_of_eternity") { }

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
                EVENT_ARCANE_BARRAGE = 1,

                SPELL_ARCANE_BARRAGE = 56397, // used by Scions of Eternity
            };

            EventMap events;

            void Reset() override
            {
                events.Reset();
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                events.ScheduleEvent(EVENT_ARCANE_BARRAGE, urand(14000, 29000));
            }

            void JustDied(Unit* /*killer*/) override
            {
                if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                    if (summoner->IsAIEnabled())
                        summoner->GetAI()->DoAction(ACTION_MINION_DIED);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_ARCANE_BARRAGE)
                {
                    DoCast(SPELL_ARCANE_BARRAGE);
                    events.ScheduleEvent(EVENT_ARCANE_BARRAGE, urand(3000, 6000));
                }
            }
        };
};

class npc_malygos_arcane_overload : public CreatureScript
{
    public:
        npc_malygos_arcane_overload() : CreatureScript("npc_malygos_arcane_overload") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetInstanceAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
            }

            void DoAction(int32 action) override
            {
                if (action == ACTION_DELAYED_DESPAWN)
                    me->DespawnOrUnsummon(6000);
            }

            void UpdateAI(uint32 /*diff*/) { }
        };
};

class npc_malygos_wyrmrest_skytalon : public CreatureScript
{
    public:
        npc_malygos_wyrmrest_skytalon() : CreatureScript("npc_malygos_wyrmrest_skytalon") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public VehicleAI
        {
            creature_script_impl(Creature* creature) : VehicleAI(creature) { }

            enum
            {
                ACTION_BOARD_SUMMONER           = 1,

                SPELL_RIDE_RED_DRAGON_TRIGGERED = 56072,
                SPELL_FLIGHT                    = 60534,
            };

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetCanFly(false);
                me->SetDisableGravity(true);
                me->SendMovementUpdate();
                Position pos = me->GetPosition();
                Position offset = { 0.f, 0.f, 90.f };
                pos.RelocateOffset(offset);
                me->GetMotionMaster()->MoveTakeoff(0, pos, 20.f);

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BOARD_SUMMONER), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_BOARD_SUMMONER)
                {
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        me->CastSpell(summoner, SPELL_RIDE_RED_DRAGON_TRIGGERED, true);
                    else
                        me->DespawnOrUnsummon();
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                if (seatId == 0)
                {
                    passenger->m_movementInfo.transport.pos.Relocate(0.7861f, 0.f, 2.9309f);
                    enterPos.Relocate(0.7861f, 0.f, 2.9309f);
                }
            }

            void PassengerBoarded(Unit* /*unit*/, int8 /*seat*/, bool apply) override
            {
                if (!apply)
                {
                    if (me->IsAlive())
                    {
                        Position pos = me->GetPosition();
                        Position offset = { 10.f, 10.f, 12.f };
                        pos.RelocateOffset(offset);
                        me->GetMotionMaster()->MoveSplinePoint(pos, 10.f, false, true);
                    }

                    me->DespawnOrUnsummon(2000);
                }
                else
                {
                    me->SetWalk(false);
                    me->SetCanFly(true);
                    me->SetDisableGravity(false);
                    me->SendMovementUpdate();
                    me->StopMoving();
                    me->GetMotionMaster()->MoveSpot();
                    me->CastSpell(me, SPELL_FLIGHT, false);
                }
            }
        };
};

const float AlexstraszaWP[3] = { 788.0663f, 1276.097f, 246.9205f };

const GOPosition AlexstraszasGiftSP = { 754.544f, 1301.71f, 220.f, -0.7504908f, 0.f, 0.f, -0.3665009f, 0.9304177f };

class npc_malygos_alexstrasza : public CreatureScript
{
    public:
        npc_malygos_alexstrasza() : CreatureScript("npc_malygos_alexstrasza") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return new creature_script_impl(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
            { }

            enum
            {
                ACTION_ACTIVATE_HEART               = 1,
                ACTION_APPEAR                       = 2,
                ACTION_MOVE_TO_CHEST                = 3,
                ACTION_SUMMON_GIFT                  = 4,
                ACTION_ACTIVATE_CHEST               = 5,
                ACTION_SAY_I_DID_WHAT_I_MUST        = 6,
                ACTION_SAY_SO_ENDS_THE_NEXUS_WAR    = 7,
                ACTION_SAY_THIS_RESOLUTION          = 8,
                ACTION_SAY_GOOD_JOB                 = 9,

                SAY_I_DID_WHAT_I_MUST               = 0,
                SAY_SO_ENDS_THE_NEXUS_WAR           = 1,
                SAY_THIS_RESOLUTION                 = 2,
                SAY_GOOD_JOB                        = 3,
            };

            InstanceScript* instance;

            void InitializeAI()
            {
                ASSERT(instance);
                me->SetVisible(false);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_HEART), me->m_Events.CalculateTime(2000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_HEART:
                        {
                            if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_HEART_OF_MAGIC_GUID)))
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE | GO_FLAG_INTERACT_COND);

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_APPEAR), me->m_Events.CalculateTime(5000));
                        }
                        break;
                    case ACTION_APPEAR:
                        me->SetVisible(true);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_I_DID_WHAT_I_MUST), me->m_Events.CalculateTime(1000));
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MOVE_TO_CHEST), me->m_Events.CalculateTime(1000));
                        break;
                    case ACTION_MOVE_TO_CHEST:
                        {
                            if (Creature* bunny = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_GIFT_BOX_BUNNY_GUID)))
                            {
                                me->GetMotionMaster()->MoveSplinePoint(AlexstraszaWP[0], AlexstraszaWP[1], AlexstraszaWP[2], 0.f, false, true, bunny);
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_GIFT), me->m_Events.CalculateTime(me->GetSplineDuration() + 250));
                            }
                        }
                        break;
                    case ACTION_SUMMON_GIFT:
                        me->GetMap()->SummonGameObject(Is25ManRaid() ? GO_ALEXSTRASZA_S_GIFT_25 : GO_ALEXSTRASZA_S_GIFT_10, AlexstraszasGiftSP);
                        me->CastSpell((Unit*)NULL, 61028, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATE_CHEST), me->m_Events.CalculateTime(2000));
                        break;
                    case ACTION_ACTIVATE_CHEST:
                        {
                            if (GameObject* go = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_ALEXSTRASZAS_CHEST_GUID)))
                                go->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                        }
                        break;
                    case ACTION_SAY_I_DID_WHAT_I_MUST:
                        Talk(SAY_I_DID_WHAT_I_MUST);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_SO_ENDS_THE_NEXUS_WAR), me->m_Events.CalculateTime(7000));
                        break;
                    case ACTION_SAY_SO_ENDS_THE_NEXUS_WAR:
                        Talk(SAY_SO_ENDS_THE_NEXUS_WAR);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_THIS_RESOLUTION), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_SAY_THIS_RESOLUTION:
                        Talk(SAY_THIS_RESOLUTION);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_GOOD_JOB), me->m_Events.CalculateTime(24000));
                        break;
                    case ACTION_SAY_GOOD_JOB:
                        Talk(SAY_GOOD_JOB);
                        break;
                }
            }
        };
};

class condition_malygos_vortex_vehicle : public ConditionScript
{
    public:
        condition_malygos_vortex_vehicle() : ConditionScript("condition_malygos_vortex_vehicle") { }

    private:
        bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo)
        {
            if (sourceInfo.mConditionTargets[0])
                if (const Creature* target = sourceInfo.mConditionTargets[0]->ToCreature())
                    if (Vehicle* vehicle = target->GetVehicleKit())
                        return vehicle->GetAvailableSeatCount() > 0;

            return false;
        }
};

class spell_malygos_select_portal : public SpellScriptLoader
{
    public:
        spell_malygos_select_portal() : SpellScriptLoader("spell_malygos_select_portal") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_PORTAL_BEAM = 56046,
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Creature* target = GetHitCreature();
                Unit* caster = GetCaster();

                if (target && caster)
                {
                    float x, y, z = target->GetPositionZ();
                    target->GetNearPoint2D(x, y, 30.f, target->GetAngle(caster));
                    caster->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true, target);
                    caster->m_Events.AddEvent(new DelayEventDoAction(caster, ACTION_STOP_PORTAL_BEAM), caster->m_Events.CalculateTime(caster->GetSplineDuration() + 10000), true, DEFAULT_BASIC_EVENT_ID);
                    caster->m_Events.AddEvent(new DelayEventCastSpell(caster, SPELL_PORTAL_BEAM, target->GetGUID()), caster->m_Events.CalculateTime(caster->GetSplineDuration() + 250), true, DEFAULT_BASIC_EVENT_ID);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_portal_beam : public SpellScriptLoader
{
    public:
        spell_malygos_portal_beam() : SpellScriptLoader("spell_malygos_portal_beam") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_PORTAL_VISUAL_CLOSED  = 55949,
                SPELL_PORTAL_OPENED         = 61236,
            };

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                {
                    target->RemoveAura(SPELL_PORTAL_VISUAL_CLOSED);
                    target->CastSpell(target, SPELL_PORTAL_OPENED);
                }
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                {
                    target->RemoveAura(SPELL_PORTAL_OPENED);
                    target->CastSpell(target, SPELL_PORTAL_VISUAL_CLOSED);
                }
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_malygos_vortex_dummy_trigger : public SpellScriptLoader
{
    public:
        spell_malygos_vortex_dummy_trigger() : SpellScriptLoader("spell_malygos_vortex_dummy_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_VORTEX_4 = 55853,
                SPELL_VORTEX_5 = 56263,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, RAND(SPELL_VORTEX_4, SPELL_VORTEX_5), true);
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

class spell_malygos_arcane_storm : public SpellScriptLoader
{
    public:
        spell_malygos_arcane_storm() : SpellScriptLoader("spell_malygos_arcane_storm") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_ARCANE_STORM_EXTRA_VISUAL = 57473,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                {
                    uint32 maxTargetsCount = caster->GetMap()->GetDifficulty() == RAID_DIFFICULTY_10MAN_NORMAL ? 4 : 10;

                    if (targets.size() > maxTargetsCount)
                        Trinity::Containers::RandomResizeList(targets, maxTargetsCount);
                }
            }

            void HandleVisual(SpellEffIndex /*effIndex*/)
            {
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (caster && target)
                    caster->CastSpell(target, SPELL_ARCANE_STORM_EXTRA_VISUAL, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectLaunchTarget += SpellEffectFn(spell_script_impl::HandleVisual, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class ExactDistanceCheck
{
    public:
        ExactDistanceCheck(Unit* source, float dist) : _source(source), _dist(dist) { }

        bool operator()(WorldObject* unit)
        {
            return _source->GetExactDist2d(unit) > _dist;
        }

    private:
        Unit* _source;
        float _dist;
};

class spell_malygos_arcane_overload : public SpellScriptLoader
{
    public:
        spell_malygos_arcane_overload() : SpellScriptLoader("spell_malygos_arcane_overload") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ResizeEffectRadiusTargetChecker(WorldObjectList& targets)
            {
                Creature* arcaneOverload = GetCaster()->ToCreature();
                targets.remove_if(ExactDistanceCheck(arcaneOverload,
                    GetSpellInfo()->Effects[EFFECT_0].CalcRadius(arcaneOverload) * arcaneOverload->GetObjectScale()));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::ResizeEffectRadiusTargetChecker, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_arcane_bomb_dummy_trigger : public SpellScriptLoader
{
    public:
        spell_malygos_arcane_bomb_dummy_trigger() : SpellScriptLoader("spell_malygos_arcane_bomb_dummy_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_ARCANE_BOMB_KNOCKBACK_DAMAGE  = 56431,
                SPELL_ARCANE_OVERLOAD_1             = 56432,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (caster && target)
                {
                    target->CastSpell((Unit*)NULL, SPELL_ARCANE_BOMB_KNOCKBACK_DAMAGE, true);
                    target->CastSpell(caster, SPELL_ARCANE_OVERLOAD_1, true);
                }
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

class spell_malygos_surge_of_power_periodic : public SpellScriptLoader
{
    public:
        spell_malygos_surge_of_power_periodic() : SpellScriptLoader("spell_malygos_surge_of_power_periodic") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void PeriodicTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    target->CastSpell((Unit*)NULL, GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, true, NULL, NULL, caster->GetGUID());
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::PeriodicTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_malygos_align_disk_aggro : public SpellScriptLoader
{
    public:
        spell_malygos_align_disk_aggro() : SpellScriptLoader("spell_malygos_align_disk_aggro") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->GetMotionMaster()->MoveChase(caster->GetVictim());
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

class spell_malygos_arcane_barrage_selector : public SpellScriptLoader
{
    public:
        spell_malygos_arcane_barrage_selector() : SpellScriptLoader("spell_malygos_arcane_barrage_selector") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_ARCANE_BARRAGE_DAMAGE = 63934,
            };

            void FilterMeleeHoverDiskPassangers(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                WorldObjectList playersWithoutDisk;

                for (auto target : targets)
                {
                    if (Unit* unit = target->ToUnit())
                    {
                        if (unit->GetVehicle())
                            continue;

                        playersWithoutDisk.push_back(target);
                    }
                }

                if (!playersWithoutDisk.empty() && roll_chance_i(75))
                    targets.swap(playersWithoutDisk);

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell(target, SPELL_ARCANE_BARRAGE_DAMAGE, true, NULL, NULL, GetCaster()->GetGUID());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterMeleeHoverDiskPassangers, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_destroy_platform : public SpellScriptLoader
{
    public:
        spell_malygos_destroy_platform() : SpellScriptLoader("spell_malygos_destroy_platform") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_RED_DRAGON_BUDDY = 56070,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SUMMON_RED_DRAGON_BUDDY, false);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_2, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_summon_red_dragon_buddy : public SpellScriptLoader
{
    public:
        spell_malygos_summon_red_dragon_buddy() : SpellScriptLoader("spell_malygos_summon_red_dragon_buddy") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellDestination& dest)
            {
                float x, y, z;
                dest._position.GetPosition(x, y, z);
                z = 180.f;
                dest._position.Relocate(x, y, z);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_0, TARGET_DEST_CASTER_RADIUS);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_ride_red_dragon_buddy_trigger : public SpellScriptLoader
{
    public:
        spell_malygos_ride_red_dragon_buddy_trigger() : SpellScriptLoader("spell_malygos_ride_red_dragon_buddy_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(GetCaster(), GetEffectValue(), true);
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

typedef boss_malygos::creature_script_impl MalygosAI;

class spell_malygos_surge_of_power_warning_selector_25 : public SpellScriptLoader
{
    public:
        spell_malygos_surge_of_power_warning_selector_25() : SpellScriptLoader("spell_malygos_surge_of_power_warning_selector_25") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                EMOTE_SURGE_OF_POWER_WARNING_P3 = 18,
            };

            class SurgeOfPowerSelector
            {
                public:
                    SurgeOfPowerSelector() { }

                    bool operator()(WorldObject* object) const
                    {
                        if (Unit* unit = object->ToUnit())
                            return unit->GetEntry() != NPC_WYRMREST_SKYTALON;

                        return true;
                    }
            };

            void SendThreeTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Creature* caster = GetCreatureCaster())
                {
                    targets.remove_if(SurgeOfPowerSelector());

                    if (targets.size() > 3)
                        Trinity::Containers::RandomResizeList(targets, 3);

                    for (auto target : targets)
                    {
                        if (MalygosAI* malygosAI = dynamic_cast<MalygosAI*>(caster->GetAI()))
                            malygosAI->AddSurgeOfPowerTarget(target->GetGUID());

                        if (Creature* creature = target->ToCreature())
                            if (Vehicle* vehicle = creature->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    if (passenger->GetTypeId() == TYPEID_PLAYER)
                                        sCreatureTextMgr->SendChat(caster, EMOTE_SURGE_OF_POWER_WARNING_P3, passenger->GetGUID());
                    }
                }
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SendThreeTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_surge_of_power_25 : public SpellScriptLoader
{
    public:
        spell_malygos_surge_of_power_25() : SpellScriptLoader("spell_malygos_surge_of_power_25") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class SurgeOfPowerSelector
            {
                public:
                    SurgeOfPowerSelector(MalygosAI* malygosAI)
                        : m_malygosAI(malygosAI)
                    { }

                    bool operator()(WorldObject* object) const
                    {
                        return !m_malygosAI->IsSurgeOfPowerTarget(object->GetGUID());
                    }

                private:
                    MalygosAI* m_malygosAI;
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (Unit* caster = GetCaster())
                    if (MalygosAI* malygosAI = dynamic_cast<MalygosAI*>(caster->GetAI()))
                        targets.remove_if(SurgeOfPowerSelector(malygosAI));
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_alexstraszas_gift_beam : public SpellScriptLoader
{
    public:
        spell_malygos_alexstraszas_gift_beam() : SpellScriptLoader("spell_malygos_alexstraszas_gift_beam") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL = 61023,
            };

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                    target->CastSpell(target, SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Creature* target = GetTarget()->ToCreature())
                    target->RemoveAura(SPELL_ALEXSTRASZAS_GIFT_BEAM_VISUAL);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class achievement_denyin_the_scion : public AchievementCriteriaScript
{
    public:
        achievement_denyin_the_scion() : AchievementCriteriaScript("achievement_denyin_the_scion") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* /*target*/) override
        {
            // Only melee disks can be used
            if (Unit* disk = source->GetVehicleBase())
                if (disk->GetEntry() == NPC_HOVER_DISK_MELEE)
                    return true;

            return false;
        }
};

class spell_malygos_surge_of_power : public SpellScriptLoader
{
    public:
        spell_malygos_surge_of_power() : SpellScriptLoader("spell_malygos_surge_of_power") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class VehicleFilter
            {
                public:
                    VehicleFilter() { };

                    bool operator()(WorldObject* target) const
                    {
                        if (Unit* unit = target->ToUnit())
                            return unit->GetVehicle();

                        return true;
                    }
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove_if(VehicleFilter());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_summon_power_spark : public SpellScriptLoader
{
    public:
        spell_malygos_summon_power_spark() : SpellScriptLoader("spell_malygos_summon_power_spark") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            WorldObjectList m_targets;

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);

                m_targets = targets;
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.swap(m_targets);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_malygos_vehicle_gear_scaling : public SpellScriptLoader
{
    public:
        spell_malygos_vehicle_gear_scaling() : SpellScriptLoader("spell_malygos_vehicle_gear_scaling") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void CalculateAmount(AuraEffect const* /*aurEff*/, int32& amount, bool& /*canBeRecalculated*/)
            {
                Unit* caster = GetCaster();
                Player* player = caster ? caster->ToPlayer() : NULL;

                if (player)
                {
                    float avgILvl = player->GetAverageItemLevel();

                    if (avgILvl <= 160)
                    {
                        amount = -90;
                    }
                    else if (avgILvl <= 170)
                    {
                        float amountPerLevel = 4.f;
                        amount = -90 + int32(amountPerLevel * (avgILvl - 160));
                    }
                    else if (avgILvl <= 180)
                    {
                        float amountPerLevel = 3.f;
                        amount = -50 + int32(amountPerLevel * (avgILvl - 170));
                    }
                    else if (avgILvl <= 190)
                    {
                        float amountPerLevel = 1.5f;
                        amount = -20 + int32(amountPerLevel * (avgILvl - 180));
                    }
                    else if (avgILvl <= 200)
                    {
                        float amountPerLevel = 0.5f;
                        amount = -5 + int32(amountPerLevel * (avgILvl - 190));
                    }
                    else if (avgILvl <= 205)
                    {
                        float amountPerLevel = 2.f;
                        amount = int32(amountPerLevel * (avgILvl - 200));
                    }
                    else if (avgILvl <= 210)
                    {
                        float amountPerLevel = 3.f;
                        amount = 10 + int32(amountPerLevel * (avgILvl - 205));
                    }
                    else if (avgILvl <= 215)
                    {
                        float amountPerLevel = 4.f;
                        amount = 25 + int32(amountPerLevel * (avgILvl - 210));
                    }
                    else if (avgILvl <= 220)
                    {
                        float amountPerLevel = 5.f;
                        amount = 45 + int32(amountPerLevel * (avgILvl - 215));
                    }
                    else if (avgILvl > 220)
                    {
                        float amountPerLevel = 1.f;
                        amount = 65 + int32(amountPerLevel * (avgILvl - 220));
                    }

                    if (amount > 100)
                        amount = 100;
                }
            }

            void Register() override
            {
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_0, SPELL_AURA_MOD_HEALING_PCT);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_DONE);
                DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_script_impl::CalculateAmount, EFFECT_2, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

void AddSC_boss_malygos()
{
    new boss_malygos();
    new npc_malygos_vortex();
    new npc_malygos_power_spark();
    new npc_malygos_hover_disk_melee();
    new npc_malygos_hover_disk_caster();
    new npc_malygos_nexus_lord();
    new npc_malygos_scion_of_eternity();
    new npc_malygos_arcane_overload();
    new npc_malygos_wyrmrest_skytalon();
    new npc_malygos_alexstrasza();

    new condition_malygos_vortex_vehicle();

    new spell_malygos_select_portal();
    new spell_malygos_portal_beam();
    new spell_malygos_vortex_dummy_trigger();
    new spell_malygos_arcane_storm();
    new spell_malygos_arcane_overload();
    new spell_malygos_arcane_bomb_dummy_trigger();
    new spell_malygos_surge_of_power_periodic();
    new spell_malygos_align_disk_aggro();
    new spell_malygos_arcane_barrage_selector();
    new spell_malygos_destroy_platform();
    new spell_malygos_summon_red_dragon_buddy();
    new spell_malygos_ride_red_dragon_buddy_trigger();
    new spell_malygos_surge_of_power_warning_selector_25();
    new spell_malygos_surge_of_power_25();
    new spell_malygos_alexstraszas_gift_beam();
    new spell_malygos_surge_of_power();
    new spell_malygos_summon_power_spark();
    new spell_malygos_vehicle_gear_scaling();

    new achievement_denyin_the_scion();
}
