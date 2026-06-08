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
    ACTION_START_MKII               = -1,
    ACTION_HARDMODE_MKII            = -2,

    ACTION_ACTIVATE_VX001           = -8,
    ACTION_START_VX001              = -9,
    ACTION_HARDMODE_VX001           = -10,

    ACTION_ACTIVATE_AERIAL          = -11,
    ACTION_START_AERIAL             = -12,
    ACTION_HARDMODE_AERIAL          = -13,
    ACTION_MAGNETIC_CORE_APPLIED    = -14,
    ACTION_MAGNETIC_CORE_REMOVED    = -15,

    ACTION_ACTIVATE_V0L7R0N_1       = -16,
    ACTION_ASSEMBLED_COMBAT         = -18, // All 3 parts use this action, its done on purpose.

    ACTION_ACTIVATE_HARD_MODE       = -19,
    ACTION_ACTIVATE_COMPUTER        = -20,
    ACTION_DEACTIVATE_COMPUTER      = -21,
    ACTION_ACTIVATE_SELF_DESTRUCT   = -22,

    ACTION_ENCOUNTER_DONE           = -23,

    ACTION_MKII_SLAY                = -24,
    ACTION_VX001_SLAY               = -25,
    ACTION_AERIAL_SLAY              = -26,
    ACTION_V07TRON_SLAY             = -27,

    ACTION_LASER_BARRAGE_START      = -28,
    ACTION_LASER_BARRAGE_FINISH     = -29,

    DATA_SETUP_MINE                 = 1,
    DATA_SETUP_BOMB                 = 2,
    DATA_SETUP_ROCKET               = 3,
    DATA_NOT_SO_FRIENDLY_FIRE       = 4,
    DATA_FIREFIGHTER                = 5,
    DATA_WATERSPRAY                 = 6,
    DATA_MOVE_NEW                   = 7,

    PHASE_LEVIATHAN_MK_II           = 1,
    PHASE_VX_001                    = 2,
    PHASE_AERIAL_COMMAND_UNIT       = 3,
    PHASE_VOL7RON                   = 4,

    WP_MKII_P1_IDLE                 = 0,
    WP_AERIAL_P3_POS                = 1,
    WP_AERIAL_P4_POS                = 2,
};

Position const VehicleRelocation[3] =
{
    { 2792.07f, 2596.32f, 364.3136f }, // WP_MKII_P1_IDLE
    { 2743.32f, 2569.28f, 380.2812f }, // WP_AERIAL_P3_POS
    { 2744.62f, 2569.41f, 382.0000f }, // WP_AERIAL_P4_POS
};

Position const VX001SP = { 2744.431f, 2569.385f, 364.3968f, 3.141593f };

Position const AerialSP = { 2744.365f, 2569.303f, 392.2355f, 3.159046f };

Position const MkIISP = { 2744.649902f, 2569.459961f, 364.397003f, 3.14159f };

static bool IsEncounterCouldBeFinished(Unit* who)
{
    if (InstanceScript* instance = who->GetInstanceScript())
    {
        Creature* mkII = ObjectAccessor::GetCreature(*who, instance->GetGuidData(DATA_LEVIATHAN_MK_II));
        Creature* vx001 = ObjectAccessor::GetCreature(*who, instance->GetGuidData(DATA_VX_001));
        Creature* aerial = ObjectAccessor::GetCreature(*who, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT));

        if (!mkII || !vx001 || !aerial)
            return false;

        if (mkII->getStandState() == UNIT_STAND_STATE_DEAD && vx001->getStandState() == UNIT_STAND_STATE_DEAD && aerial->getStandState() == UNIT_STAND_STATE_DEAD)
        {
            who->Kill(mkII);
            who->Kill(vx001);
            who->Kill(aerial);

            mkII->DespawnOrUnsummon(120000);
            vx001->DespawnOrUnsummon(120000);
            aerial->DespawnOrUnsummon(120000);

            if (Creature* mimiron = ObjectAccessor::GetCreature(*who, instance->GetGuidData(BOSS_MIMIRON)))
                mimiron->AI()->JustDied(who);

            return true;
        }
    }

    return false;
}

class boss_mimiron : public CreatureScript
{
    public:
        boss_mimiron() : CreatureScript("boss_mimiron") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_MIMIRON)
                , fireFighter(false)
            { }

            enum
            {
                EVENT_INTRO_1                               = 1,
                EVENT_INTRO_2                               = 2,
                EVENT_INTRO_3                               = 3,

                EVENT_VX001_ACTIVATION_1                    = 4,
                EVENT_VX001_ACTIVATION_2                    = 5,
                EVENT_VX001_ACTIVATION_3                    = 6,
                EVENT_VX001_ACTIVATION_4                    = 7,
                EVENT_VX001_ACTIVATION_5                    = 8,
                EVENT_VX001_ACTIVATION_6                    = 9,
                EVENT_VX001_ACTIVATION_7                    = 10,
                EVENT_VX001_ACTIVATION_8                    = 11,
                EVENT_VX001_ACTIVATION_9                    = 12,

                EVENT_AERIAL_ACTIVATION_1                   = 13,
                EVENT_AERIAL_ACTIVATION_2                   = 14,
                EVENT_AERIAL_ACTIVATION_3                   = 15,
                EVENT_AERIAL_ACTIVATION_4                   = 16,
                EVENT_AERIAL_ACTIVATION_5                   = 17,
                EVENT_AERIAL_ACTIVATION_6                   = 18,

                EVENT_VOL7RON_ACTIVATION_1                  = 19,
                EVENT_VOL7RON_ACTIVATION_2                  = 20,
                EVENT_VOL7RON_ACTIVATION_3                  = 21,
                EVENT_VOL7RON_ACTIVATION_4                  = 22,
                EVENT_VOL7RON_ACTIVATION_5                  = 23,
                EVENT_VOL7RON_ACTIVATION_6                  = 24,
                EVENT_VOL7RON_ACTIVATION_7                  = 25,
                EVENT_VOL7RON_ACTIVATION_8                  = 26,

                EVENT_OUTTRO_1                              = 27,
                EVENT_OUTTRO_2                              = 28,
                EVENT_OUTTRO_3                              = 29,

                EVENT_SUMMON_FLAMES                         = 30,

                SPELL_WELD                                  = 63339, // Idle aura.
                SPELL_SEAT_1                                = 52391, // Cast on all vehicles, Cycled on MKII
                SPELL_SEAT_2                                = 63313, // Cast on MKII and VX-001, Cycled on MKII
                SPELL_SEAT_3                                = 63314, // Cast on MKII, Cycled on MKII
                SPELL_SEAT_5                                = 63316, // Cast on MKII and VX-001, Cycled on MKII
                SPELL_SEAT_6                                = 63344, // Cast on MKII
                SPELL_SEAT_7                                = 63345, // Cast on MKII
                SPELL_JETPACK                               = 63341,
                SPELL_DESPAWN_ASSAULT_BOTS                  = 64463, // only despawns assault bots... no equivalent spell for the other adds...
                SPELL_TELEPORT_VISUAL                       = 41232,
                SPELL_SLEEP_VISUAL_1                        = 64393,
                SPELL_SLEEP_VISUAL_2                        = 64394,
                SPELL_MOUNT_MKII                            = 64387,
                SPELL_TORSO_DISABLED                        = 64120,
                SPELL_SCRIPT_EFFECT_SUMMON_FLAMES_INITIAL   = 64567,
                SPELL_ELEVATOR_KNOCKBACK                    = 65096,
                SPELL_HALF_HEAL                             = 64188,
                SPELL_FREEZE_ANIM                           = 16245,
                SPELL_FREEZE_ANIM_STUN                      = 63354,
                SPELL_CLEAR_ALL_DEBUFFS                     = 34098,
                SPELL_MOUNT_VX_001                          = 64388,
                SPELL_BERSERK                               = 47008,

                NPC_LEVIATHAN_MK_II                         = 33432,

                SAY_AGGRO                                   = 0,
                SAY_HARDMODE_ON                             = 1,
                SAY_MKII_ACTIVATE                           = 2,
                SAY_MKII_SLAY                               = 3,
                SAY_MKII_DEATH                              = 4,
                SAY_VX001_ACTIVATE                          = 5,
                SAY_VX001_SLAY                              = 6,
                SAY_VX001_DEATH                             = 7,
                SAY_AERIAL_ACTIVATE                         = 8,
                SAY_AERIAL_SLAY                             = 9,
                SAY_AERIAL_DEATH                            = 10,
                SAY_V07TRON_ACTIVATE                        = 11,
                SAY_V07TRON_SLAY                            = 12,
                SAY_V07TRON_DEATH                           = 13,
                SAY_BERSERK                                 = 14,

                ACTION_RANDOM_CHANGE_SEAT                   = 1,
                ACTION_BERSERK                              = 2,
            };

            bool fireFighter;
            bool berserk;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                EnterEvadeMode();
            }

            void Reset() override
            {
                _Reset();
                me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                berserk = false;

                if (GameObject* elevator = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_MIMIRON_ELEVATOR)))
                    elevator->SetGoState(GO_STATE_ACTIVE);

                if (fireFighter)
                    if (Creature* computer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_COMPUTER)))
                        computer->AI()->DoAction(ACTION_DEACTIVATE_COMPUTER);

                if (GameObject* button = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_MIMIRON_BUTTON)))
                {
                    button->SetGoState(GO_STATE_READY);
                    button->RemoveFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
                }

                fireFighter = false;
                DoCast(me, SPELL_WELD);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);

                if (Creature* vx001 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VX_001)))
                    vx001->DespawnOrUnsummon();

                if (Creature* aerial = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                    aerial->DespawnOrUnsummon();

                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                    mkII->DespawnOrUnsummon();
            }

            void JustReachedHome() override
            {
                if (Creature* mkII = me->SummonCreature(NPC_LEVIATHAN_MK_II, MkIISP))
                    DoCast(mkII, SPELL_SEAT_3);

                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_CHANGE_SEAT), me->m_Events.CalculateTime(urand(7000, 14000)), true, DEFAULT_BASIC_EVENT_ID);
            }

            void EnterEvadeMode() override
            {
                me->ExitVehicle();
                BossAI::EnterEvadeMode();
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_VX001:
                        events.ScheduleEvent(EVENT_VX001_ACTIVATION_1, 1000);
                        break;
                    case ACTION_ACTIVATE_AERIAL:
                        events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_1, 5000);
                        break;
                    case ACTION_ACTIVATE_V0L7R0N_1:
                        {
                            Talk(SAY_AERIAL_DEATH);

                            if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                            {
                                mkII->GetMotionMaster()->MoveSplinePath(1, false, false, 0.f, false, false);
                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_1, mkII->GetSplineDuration() + 1000);
                            }
                        }
                        break;
                    case ACTION_ACTIVATE_HARD_MODE:
                        {
                            fireFighter = true;
                            me->SetInCombatWithZone();

                            if (!me->IsInCombat())
                                EnterEvadeMode();
                        }
                        break;
                    case ACTION_MKII_SLAY:
                        Talk(SAY_MKII_SLAY);
                        break;
                    case ACTION_VX001_SLAY:
                        Talk(SAY_VX001_SLAY);
                        break;
                    case ACTION_AERIAL_SLAY:
                        Talk(SAY_AERIAL_SLAY);
                        break;
                    case ACTION_V07TRON_SLAY:
                        Talk(SAY_V07TRON_SLAY);
                        break;
                    case ACTION_RANDOM_CHANGE_SEAT:
                        {
                            uint32 RepairSpells[4] =
                            {
                                SPELL_SEAT_1,
                                SPELL_SEAT_2,
                                SPELL_SEAT_3,
                                SPELL_SEAT_5,
                            };

                            if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                            {
                                std::random_shuffle(RepairSpells, RepairSpells + 4);

                                uint32 spellId = RepairSpells[0];

                                if (mkII->HasAura(spellId))
                                    spellId = RepairSpells[1];

                                me->CastSpell(mkII, spellId, false);
                            }

                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_RANDOM_CHANGE_SEAT), me->m_Events.CalculateTime(urand(7000, 14000)), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                    case ACTION_BERSERK:
                        {
                            Talk(SAY_BERSERK);
                            berserk = true;

                            if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                mkII->CastSpell(mkII, SPELL_BERSERK, true);

                            if (Unit* vx001 = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_VX_001)))
                                vx001->CastSpell(vx001, SPELL_BERSERK, true);

                            if (Unit* aerial = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                aerial->CastSpell(aerial, SPELL_BERSERK, true);
                        }
                        break;
                }
            }

            void EnterCombat(Unit* /*who*/) override
            {
                _EnterCombat();
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_BERSERK), me->m_Events.CalculateTime(900000), true, DEFAULT_BASIC_EVENT_ID);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                me->RemoveAurasDueToSpell(SPELL_WELD);

                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                    DoCast(mkII, SPELL_SEAT_6);

                if (GameObject* button = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_MIMIRON_BUTTON)))
                    button->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);

                if (fireFighter)
                    events.ScheduleEvent(EVENT_SUMMON_FLAMES, 3000);

                events.ScheduleEvent(EVENT_INTRO_1, 1500);
            }

            void JustDied(Unit* /*who*/) override
            {
                instance->SetBossState(BOSS_MIMIRON, DONE);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                events.Reset();
                me->CombatStop(true);
                me->SetDisableGravity(false);
                DoCast(me, SPELL_SLEEP_VISUAL_1);
                DoCastAOE(SPELL_DESPAWN_ASSAULT_BOTS);
                const Position exitPos  = { me->GetPositionX() + (10.f * std::cos(me->GetOrientation())), me->GetPositionY() + (10.f * std::sin(me->GetOrientation())), me->GetPositionZ() };
                me->ExitVehicle(&exitPos);
                events.ScheduleEvent(EVENT_OUTTRO_1, 7000);
            }

            void UpdateAI(uint32 diff) override
            {
                if ((!UpdateVictim() || !CheckInRoom()) && instance->GetBossState(BOSS_MIMIRON) != DONE)
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_INTRO_1:
                            Talk(fireFighter ? SAY_HARDMODE_ON : SAY_MKII_ACTIVATE);
                            events.ScheduleEvent(EVENT_INTRO_2, 5000);
                            break;
                        case EVENT_INTRO_2:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                {
                                    DoCast(mkII, SPELL_SEAT_7);
                                    mkII->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM);
                                    mkII->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM_STUN);
                                    mkII->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                                }

                                events.ScheduleEvent(EVENT_INTRO_3, 2000);
                            }
                            break;
                        case EVENT_INTRO_3:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                {
                                    mkII->AI()->DoAction(fireFighter ? ACTION_HARDMODE_MKII : ACTION_START_MKII);

                                    if (berserk)
                                        mkII->CastSpell(mkII, SPELL_BERSERK, true);
                                }
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_1:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                    mkII->SetFacingTo(3.686f);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_2, 1000);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_2:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                    DoCast(mkII, SPELL_SEAT_6);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_3, 1000);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_3:
                            Talk(SAY_MKII_DEATH);
                            events.ScheduleEvent(EVENT_VX001_ACTIVATION_4, 5000);
                            break;
                        case EVENT_VX001_ACTIVATION_4:
                            {
                                if (GameObject* elevator = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_MIMIRON_ELEVATOR)))
                                    elevator->SetGoState(GO_STATE_READY);

                                if (Unit* worldtrigger = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_MIMIRON_WORLD_TRIGGER)))
                                    worldtrigger->CastSpell(worldtrigger, SPELL_ELEVATOR_KNOCKBACK);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_5, 6000);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_5:
                            {
                                if (GameObject* elevator = ObjectAccessor::GetGameObject(*me, instance->GetGuidData(DATA_MIMIRON_ELEVATOR)))
                                    elevator->SetGoState(GO_STATE_ACTIVE_ALTERNATIVE);

                                if (Creature* vx001 = me->SummonCreature(NPC_VX_001, VX001SP, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 120000))
                                    vx001->CastSpell(vx001, SPELL_FREEZE_ANIM);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_6, 19000);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_6:
                            {
                                if (Unit* vx001 = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_VX_001)))
                                    DoCast(vx001, SPELL_SEAT_1);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_7, 3500);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_7:
                            Talk(SAY_VX001_ACTIVATE);
                            events.ScheduleEvent(EVENT_VX001_ACTIVATION_8, 4000);
                            break;
                        case EVENT_VX001_ACTIVATION_8:
                            {
                                if (Unit* vx001 = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_VX_001)))
                                    DoCast(vx001, SPELL_SEAT_2);

                                events.ScheduleEvent(EVENT_VX001_ACTIVATION_9, 3000);
                            }
                            break;
                        case EVENT_VX001_ACTIVATION_9:
                            {
                                if (Unit* vx001 = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_VX_001)))
                                {
                                    vx001->GetAI()->DoAction(fireFighter ? ACTION_HARDMODE_VX001 : ACTION_START_VX001);

                                    if (berserk)
                                        vx001->CastSpell(vx001, SPELL_BERSERK, true);
                                }
                            }
                            break;
                        case EVENT_AERIAL_ACTIVATION_1:
                            {
                                if (Unit* vx001 = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_VX_001)))
                                    DoCast(vx001, SPELL_SEAT_5);

                                events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_2, 2500);
                            }
                            break;
                        case EVENT_AERIAL_ACTIVATION_2:
                            Talk(SAY_VX001_DEATH);
                            events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_3, 5000);
                            break;
                        case EVENT_AERIAL_ACTIVATION_3:
                            {
                                if (Unit* aerial = me->SummonCreature(NPC_AERIAL_COMMAND_UNIT, AerialSP, TEMPSUMMON_MANUAL_DESPAWN))
                                    aerial->GetMotionMaster()->MoveSplinePoint(VehicleRelocation[WP_AERIAL_P3_POS], 2.5f, false, true);

                                events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_4, 5000);
                            }
                            break;
                        case EVENT_AERIAL_ACTIVATION_4:
                            {
                                if (Unit* aerial = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                    me->CastSpell(aerial, SPELL_SEAT_1);

                                events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_5, 2000);
                            }
                            break;
                        case EVENT_AERIAL_ACTIVATION_5:
                            Talk(SAY_AERIAL_ACTIVATE);
                            events.ScheduleEvent(EVENT_AERIAL_ACTIVATION_6, 8000);
                            break;
                        case EVENT_AERIAL_ACTIVATION_6:
                            {
                                if (Unit* aerial = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                {
                                    aerial->GetAI()->DoAction(fireFighter ? ACTION_HARDMODE_AERIAL : ACTION_START_AERIAL);

                                    if (berserk)
                                        aerial->CastSpell(aerial, SPELL_BERSERK, true);
                                }
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_1:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                    mkII->SetFacingTo(float(M_PI));

                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_2, 1000);
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_2:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                {
                                    if (Creature* vx001 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VX_001)))
                                    {
                                        vx001->RemoveAurasDueToSpell(SPELL_TORSO_DISABLED);
                                        vx001->CastSpell(mkII, SPELL_MOUNT_MKII);
                                    }
                                }

                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_3, 4500);
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_3:
                            {
                                if (Creature* mkII = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                                    mkII->GetMotionMaster()->MoveSplinePath(2, false, false, 0.f, false, false);

                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_4, 5000);
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_4:
                            {
                                if (Creature* vx001 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VX_001)))
                                {
                                    if (Creature* aerial = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                    {
                                        aerial->GetMotionMaster()->MoveLand(0, (aerial->GetPositionX(), aerial->GetPositionY(), aerial->GetPositionZ()));
                                        aerial->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                                        aerial->CastSpell(vx001, SPELL_MOUNT_VX_001);
                                    }
                                }

                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_5, 4000);
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_5:
                            Talk(SAY_V07TRON_ACTIVATE);
                            events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_6, 3000);
                            break;
                        case EVENT_VOL7RON_ACTIVATION_6:
                            {
                                if (Creature* vx001 = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_VX_001)))
                                    DoCast(vx001, SPELL_SEAT_2);

                                events.ScheduleEvent(EVENT_VOL7RON_ACTIVATION_7, 5000);
                            }
                            break;
                        case EVENT_VOL7RON_ACTIVATION_7:
                            {
                                for (size_t data = DATA_LEVIATHAN_MK_II; data <= DATA_AERIAL_COMMAND_UNIT; ++data)
                                {
                                    if (Creature* mimironVehicle = ObjectAccessor::GetCreature(*me, instance->GetGuidData(data)))
                                    {
                                        mimironVehicle->CastSpell(mimironVehicle, SPELL_HALF_HEAL);
                                        mimironVehicle->AI()->DoAction(ACTION_ASSEMBLED_COMBAT);

                                        if (berserk)
                                            mimironVehicle->CastSpell(mimironVehicle, SPELL_BERSERK, true);
                                    }
                                }
                            }
                            break;
                        case EVENT_OUTTRO_1:
                            me->RemoveAurasDueToSpell(SPELL_SLEEP_VISUAL_1);
                            DoCast(me, SPELL_SLEEP_VISUAL_2);
                            me->setFaction(35);
                            events.ScheduleEvent(EVENT_OUTTRO_2, 3000);
                            break;
                        case EVENT_OUTTRO_2:
                            {
                                Talk(SAY_V07TRON_DEATH);

                                if (fireFighter)
                                {
                                    if (Creature* computer = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_COMPUTER)))
                                        computer->AI()->DoAction(ACTION_DEACTIVATE_COMPUTER);

                                    me->SummonGameObject(RAID_MODE(GO_CACHE_OF_INNOVATION_FIREFIGHTER, GO_CACHE_OF_INNOVATION_FIREFIGHTER_HERO), 2744.040f, 2569.352f, 364.3135f, 3.124123f, 0.f, 0.f, 0.9999619f, 0.008734641f, 604800);
                                }
                                else
                                    me->SummonGameObject(RAID_MODE(GO_CACHE_OF_INNOVATION, GO_CACHE_OF_INNOVATION_HERO), 2744.040f, 2569.352f, 364.3135f, 3.124123f, 0.f, 0.f, 0.9999619f, 0.008734641f, 604800);

                                events.ScheduleEvent(EVENT_OUTTRO_3, 11000);
                            }
                            break;
                        case EVENT_OUTTRO_3:
                            DoCast(me, SPELL_TELEPORT_VISUAL);
                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(1000);
                            break;
                        case EVENT_SUMMON_FLAMES:
                            {
                                if (Unit* worldtrigger = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_MIMIRON_WORLD_TRIGGER)))
                                    worldtrigger->CastSpell((Unit*)NULL, SPELL_SCRIPT_EFFECT_SUMMON_FLAMES_INITIAL, false, NULL, NULL, me->GetGUID());

                                events.ScheduleEvent(EVENT_SUMMON_FLAMES, 28000);
                            }
                            break;
                    }
                }
            }
        };
};

class boss_leviathan_mk_ii : public CreatureScript
{
    public:
        boss_leviathan_mk_ii() : CreatureScript("boss_leviathan_mk_ii") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , summons(creature)
            { }

            enum
            {
                EVENT_PROXIMITY_MINE                = 1,
                EVENT_NAPALM_SHELL                  = 2,
                EVENT_PLASMA_BLAST                  = 3,
                EVENT_SHOCK_BLAST                   = 4,
                EVENT_FLAME_SUPPRESSANT_MK          = 5,

                SPELL_FLAME_SUPPRESSANT_MK          = 64570,
                SPELL_FORCE_CAST_NAPALM_SHELL       = 64539,
                SPELL_SCRIPT_EFFECT_PLASMA_BLAST    = 64542,
                SPELL_SHOCK_BLAST                   = 63631,
                SPELL_SHOCK_BLAST_AURA              = 63632, // Deprecated? It is never cast.
                SPELL_PROXIMITY_MINES               = 63027,
                SPELL_VEHICLE_DAMAGED               = 63415,
                SPELL_EMERGENCY_MODE                = 64582,
                SPELL_EMERGENCY_MODE_TURRET         = 65101,
                SPELL_SELF_REPAIR                   = 64383,
                SPELL_FREEZE_ANIM                   = 16245,
                SPELL_FREEZE_ANIM_STUN              = 63354,

                NPC_MKII_TURRET                     = 34071,
            };

            EventMap events;
            SummonList summons;
            bool fireFighter;
            bool setupMine;
            bool setupBomb;
            bool setupRocket;

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                fireFighter = false;
                setupMine = true;
                setupBomb = true;
                setupRocket = true;
                DoCast(me, SPELL_FREEZE_ANIM);
                DoCast(me, SPELL_FREEZE_ANIM_STUN);
                me->SetReactState(REACT_PASSIVE);
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_HARDMODE_MKII:
                        fireFighter = true;
                        DoCast(me, SPELL_EMERGENCY_MODE);
                        DoCastAOE(SPELL_EMERGENCY_MODE_TURRET);
                        events.ScheduleEvent(EVENT_FLAME_SUPPRESSANT_MK, 60000, 0, PHASE_LEVIATHAN_MK_II);
                        // Missing break intended.
                    case ACTION_START_MKII:
                        {
                            if (Unit* passenger = me->GetVehicleKit()->GetPassenger(3))
                                if (Creature* turret = passenger->ToCreature())
                                    turret->SetInCombatWithZone();

                            me->SetInCombatWithZone();
                            me->SetReactState(REACT_AGGRESSIVE);
                            events.SetPhase(PHASE_LEVIATHAN_MK_II);
                            events.ScheduleEvent(EVENT_PROXIMITY_MINE, 0);
                            events.ScheduleEvent(EVENT_NAPALM_SHELL, 3000, 0, PHASE_LEVIATHAN_MK_II);
                            events.ScheduleEvent(EVENT_PLASMA_BLAST, 15000, 0, PHASE_LEVIATHAN_MK_II);
                            events.ScheduleEvent(EVENT_SHOCK_BLAST, 18000);
                        }
                        break;
                    case ACTION_ASSEMBLED_COMBAT:
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.SetPhase(PHASE_VOL7RON);
                        events.ScheduleEvent(EVENT_PROXIMITY_MINE, 15000);
                        events.ScheduleEvent(EVENT_SHOCK_BLAST, 45000);
                        break;
                    case ACTION_LASER_BARRAGE_START:
                        me->SetReactState(REACT_PASSIVE);
                        AttackStop();
                        events.DelayEvents(14000);
                        break;
                    case ACTION_LASER_BARRAGE_FINISH:
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case DATA_SETUP_MINE:
                        return setupMine;
                    case DATA_SETUP_BOMB:
                        return setupBomb;
                    case DATA_SETUP_ROCKET:
                        return setupRocket;
                    case DATA_FIREFIGHTER:
                        return fireFighter;
                }

                return 0;
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-3.4478f, 1.5874f, 6.9175f);
                        enterPos.Relocate(-3.4478f, 1.5874f, 6.9175f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.8978f, 7.2374f, 5.1175f, 4.712389f);
                        enterPos.Relocate(-1.8978f, 7.2374f, 5.1175f, 4.712389f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(3.f, 5.3f, 0.f, 4.712389f);
                        enterPos.Relocate(3.f, 5.3f, 0.f, 4.712389f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.3191f, -0.0168f, 5.5699f);
                        enterPos.Relocate(-1.3191f, -0.0168f, 5.5699f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(6.f, -3.2f, 0.f, 2.443461f);
                        enterPos.Relocate(6.f, -3.2f, 0.f, 2.443461f);
                        break;
                    case 5:
                        passenger->m_movementInfo.transport.pos.Relocate(-5.1012f, -3.0882f, 3.7012f);
                        enterPos.Relocate(2.5012f, -1.1882f, 4.8012f);
                        break;
                    case 6:
                        passenger->m_movementInfo.transport.pos.Relocate(-3.6978f, 0.7374f, 0.5175f);
                        enterPos.Relocate(-3.6978f, 0.7374f, 0.5175f);
                        break;
                    case 7:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.3191f, -0.0168f, 5.0699f);
                        enterPos.Relocate(-1.3191f, -0.0168f, 5.0699f);
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_MKII_TURRET)
                    summoned->SetReactState(REACT_PASSIVE);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                        mimiron->GetAI()->DoAction(events.IsInPhase(PHASE_LEVIATHAN_MK_II) ? ACTION_MKII_SLAY : ACTION_V07TRON_SLAY);
            }

            void SetData(uint32 id, uint32 data) override
            {
                switch (id)
                {
                    case DATA_SETUP_MINE:
                        setupMine = data != 0;
                        break;
                    case DATA_SETUP_BOMB:
                        setupBomb = data != 0;
                        break;
                    case DATA_SETUP_ROCKET:
                        setupRocket = data != 0;
                        break;
                }
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->getThreatManager().resetAllAggro();
                    DoCast(me, SPELL_VEHICLE_DAMAGED, true);
                    me->RemoveAllAurasExceptType(SPELL_AURA_CONTROL_VEHICLE, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT);

                    if (events.IsInPhase(PHASE_LEVIATHAN_MK_II))
                    {
                        me->CastStop();

                        if (Unit* turret = me->GetVehicleKit()->GetPassenger(3))
                            turret->Kill(turret);

                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                        me->SetSpeed(MOVE_RUN, 1.5f, true);
                        me->GetMotionMaster()->MoveSplinePoint(VehicleRelocation[WP_MKII_P1_IDLE], 0.f, false);

                        if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                            mimiron->m_Events.AddEvent(new DelayEventDoAction(mimiron, ACTION_ACTIVATE_VX001), mimiron->m_Events.CalculateTime(me->GetSplineDuration()), false, DEFAULT_BASIC_EVENT_ID);
                    }
                    else if (events.IsInPhase(PHASE_VOL7RON))
                    {
                        me->SetStandState(UNIT_STAND_STATE_DEAD);

                        if (IsEncounterCouldBeFinished(attacker))
                            return;

                        me->CastStop();
                        DoCast(me, SPELL_SELF_REPAIR);
                    }

                    events.Reset();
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
                        case EVENT_PROXIMITY_MINE:
                            DoCastAOE(SPELL_PROXIMITY_MINES);
                            events.ScheduleEvent(EVENT_PROXIMITY_MINE, 35000);
                            break;
                        case EVENT_PLASMA_BLAST:
                            {
                                DoCastVictim(SPELL_SCRIPT_EFFECT_PLASMA_BLAST);
                                events.ScheduleEvent(EVENT_PLASMA_BLAST, urand(30000, 45000), 0, PHASE_LEVIATHAN_MK_II);

                                if (events.GetTimeUntilEvent(EVENT_NAPALM_SHELL) < 9000)
                                    events.ScheduleEvent(EVENT_NAPALM_SHELL, 9000, 0, PHASE_LEVIATHAN_MK_II); // The actual spell is cast by the turret, we should not let it interrupt itself.
                            }
                            break;
                        case EVENT_SHOCK_BLAST:
                            DoCastAOE(SPELL_SHOCK_BLAST);
                            events.ScheduleEvent(EVENT_SHOCK_BLAST, urand(34000, 36000));
                            break;
                        case EVENT_FLAME_SUPPRESSANT_MK:
                            DoCastAOE(SPELL_FLAME_SUPPRESSANT_MK);
                            events.ScheduleEvent(EVENT_FLAME_SUPPRESSANT_MK, 60000, 0, PHASE_LEVIATHAN_MK_II);
                            break;
                        case EVENT_NAPALM_SHELL:
                            {
                                DoCastAOE(SPELL_FORCE_CAST_NAPALM_SHELL);
                                events.ScheduleEvent(EVENT_NAPALM_SHELL, urand(6000, 15000), 0, PHASE_LEVIATHAN_MK_II);

                                if (events.GetTimeUntilEvent(EVENT_PLASMA_BLAST) < 2000)
                                    events.ScheduleEvent(EVENT_PLASMA_BLAST, 2000, 0, PHASE_LEVIATHAN_MK_II);  // The actual spell is cast by the turret, we should not let it interrupt itself.
                            }
                            break;
                    }
                }

                DoMeleeAttackIfReady();
            }
        };
};

class boss_vx_001 : public CreatureScript
{
    public:
        boss_vx_001() : CreatureScript("boss_vx_001") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
            { }

            enum
            {
                EVENT_RAPID_BURST               = 1,
                EVENT_SPINNING_UP_START         = 2,
                EVENT_SPINNING_UP_FINISH        = 3,
                EVENT_ROCKET_STRIKE             = 4,
                EVENT_HAND_PULSE                = 5,
                EVENT_FROST_BOMB                = 6,
                EVENT_FLAME_SUPPRESSANT_VX      = 7,
                EVENT_RELOAD                    = 8,

                SPELL_FLAME_SUPPRESSANT_VX      = 65192,
                SPELL_SPINNING_UP               = 63414,
                SPELL_HEAT_WAVE_AURA            = 63679,
                SPELL_HAND_PULSE_LEFT           = 64348,
                SPELL_HAND_PULSE_RIGHT          = 64352,
                SPELL_TORSO_DISABLED            = 64120,
                SPELL_RAPID_BURST               = 63382, // Cast by VX-001
                SPELL_RAPID_BURST_TARGET_ME     = 64841, // Cast by Burst Target
                SPELL_SUMMON_BURST_TARGET       = 64840, // Cast by VX-001
                SPELL_ROCKET_STRIKE_LEFT        = 64402, // Cast by VX-001
                SPELL_ROCKET_STRIKE_BOTH        = 65034, // Cast by VX-001
                SPELL_SCRIPT_EFFECT_FROST_BOMB  = 64623,
                SPELL_VEHICLE_DAMAGED           = 63415,
                SPELL_EMERGENCY_MODE            = 64582,
                SPELL_SELF_REPAIR               = 64383,
                SPELL_FREEZE_ANIM               = 16245,
            };

            InstanceScript* instance;
            EventMap events;
            SummonList summons;
            bool fireFighter;

            void InitializeAI() override
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                me->SetReactState(REACT_PASSIVE);
                me->SetDisableGravity(true);
                Reset();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                fireFighter = false;
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_HARDMODE_VX001:
                        fireFighter = true;
                        DoCast(me, SPELL_EMERGENCY_MODE);
                        events.ScheduleEvent(EVENT_FROST_BOMB, 1000);
                        events.ScheduleEvent(EVENT_FLAME_SUPPRESSANT_VX, 6000);
                        // Missing break intended.
                    case ACTION_START_VX001:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->RemoveAurasDueToSpell(SPELL_FREEZE_ANIM);
                        me->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE); // Remove emotestate.
                        DoCast(me, SPELL_HEAT_WAVE_AURA);
                        events.SetPhase(PHASE_VX_001);
                        events.ScheduleEvent(EVENT_ROCKET_STRIKE, 20000);
                        events.ScheduleEvent(EVENT_SPINNING_UP_START, urand(30000, 35000));
                        events.ScheduleEvent(EVENT_RAPID_BURST, 500, 0, PHASE_VX_001);
                        break;
                    case ACTION_ASSEMBLED_COMBAT:
                        {
                            me->SetStandState(UNIT_STAND_STATE_STAND);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                            events.SetPhase(PHASE_VOL7RON);
                            events.ScheduleEvent(EVENT_ROCKET_STRIKE, 20000);
                            events.ScheduleEvent(EVENT_SPINNING_UP_START, urand(30000, 35000));
                            events.ScheduleEvent(EVENT_HAND_PULSE, 500, 0, PHASE_VOL7RON);

                            if (fireFighter)
                                events.ScheduleEvent(EVENT_FROST_BOMB, 1000);
                        }
                        break;
                }
            }

            void EnterEvadeMode() override
            {
                summons.DespawnAll();
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(1.6684f, 0.f, 8.6453f);
                        enterPos.Relocate(1.6684f, 0.f, 8.6453f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(1.2947f, 0.f, 3.3339f);
                        enterPos.Relocate(1.2947f, 0.f, 3.3339f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(0.4796f, 0.f, 7.5637f);
                        enterPos.Relocate(0.4796f, 0.f, 7.5637f);
                        break;
                    case 4:
                        passenger->m_movementInfo.transport.pos.Relocate(1.6684f, 0.f, 8.6453f);
                        enterPos.Relocate(1.6684f, 0.f, 8.6453f);
                        break;
                    case 5:
                        passenger->m_movementInfo.transport.pos.Relocate(-1.8316f, 2.3f, 4.8953f);
                        enterPos.Relocate(-1.8316f, 2.3f, 4.8953f);
                        break;
                    case 6:
                        passenger->m_movementInfo.transport.pos.Relocate(1.8316f, -2.3f, 4.8953f);
                        enterPos.Relocate(-1.8316f, -2.3f, 4.8953f);
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (summoned->GetEntry() == NPC_BURST_TARGET)
                    summoned->CastSpell(me, SPELL_RAPID_BURST_TARGET_ME);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                        mimiron->GetAI()->DoAction(events.IsInPhase(PHASE_VX_001) ? ACTION_VX001_SLAY : ACTION_V07TRON_SLAY);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;
                    AttackStop();
                    DoCast(me, SPELL_VEHICLE_DAMAGED, true);
                    me->RemoveAllAurasExceptType(SPELL_AURA_CONTROL_VEHICLE, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT);

                    if (events.IsInPhase(PHASE_VX_001))
                    {
                        me->CastStop();
                        DoCast(me, SPELL_TORSO_DISABLED);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE);
                        me->getThreatManager().resetAllAggro();

                        if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                            mimiron->GetAI()->DoAction(ACTION_ACTIVATE_AERIAL);
                    }
                    else if (events.IsInPhase(PHASE_VOL7RON))
                    {
                        me->SetStandState(UNIT_STAND_STATE_DEAD);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);

                        if (IsEncounterCouldBeFinished(attacker))
                            return;

                        me->CastStop();
                        DoCast(me, SPELL_SELF_REPAIR);
                    }

                    events.Reset();
                }
            }

            void SpellHit(Unit* caster, SpellInfo const* /*spellProto*/) override
            {
                if (caster->GetEntry() == NPC_BURST_TARGET && !me->HasUnitState(UNIT_STATE_CASTING))
                    DoCast(caster, SPELL_RAPID_BURST);
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (Creature* channelTarget = ObjectAccessor::GetCreature(*me, me->GetChannelObjectGuid()))
                {
                    float angle = me->GetAngle(channelTarget);

                    if (Unit* vehicle = me->GetVehicleBase())
                        me->m_movementInfo.transport.pos.SetOrientation(angle - vehicle->GetOrientation());

                    me->SetOrientation(angle);
                    return;
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_RAPID_BURST:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 120.f, true))
                                    DoCast(target, SPELL_SUMMON_BURST_TARGET);

                                events.ScheduleEvent(EVENT_RAPID_BURST, 3000, 0, PHASE_VX_001);
                            }
                            break;
                        case EVENT_ROCKET_STRIKE:
                            DoCastAOE(events.IsInPhase(PHASE_VX_001) ? SPELL_ROCKET_STRIKE_LEFT : SPELL_ROCKET_STRIKE_BOTH);
                            events.ScheduleEvent(EVENT_RELOAD, 10000);
                            events.ScheduleEvent(EVENT_ROCKET_STRIKE, urand(20000, 25000));
                            break;
                        case EVENT_RELOAD:
                            {
                                for (size_t seat = 6; seat <= 7; seat++)
                                    if (Unit* rocket = me->GetVehicleKit()->GetPassenger(seat))
                                        rocket->SetDisplayId(rocket->GetNativeDisplayId());
                            }
                            break;
                        case EVENT_HAND_PULSE:
                            {
                                if (Unit* target = SelectTarget(SELECT_TARGET_RANDOM, 0, 120.f, true))
                                    DoCast(target, urand(0, 1) == 0 ? SPELL_HAND_PULSE_LEFT : SPELL_HAND_PULSE_RIGHT);

                                events.ScheduleEvent(EVENT_HAND_PULSE, urand(1500, 3000), 0, PHASE_VOL7RON);
                            }
                            break;
                        case EVENT_FROST_BOMB:
                            DoCastAOE(SPELL_SCRIPT_EFFECT_FROST_BOMB);
                            events.ScheduleEvent(EVENT_FROST_BOMB, 45000);
                            break;
                        case EVENT_SPINNING_UP_START:
                            {
                                if (Unit* mkII = me->GetVehicleBase())
                                {
                                    if (mkII->IsAIEnabled())
                                        mkII->GetAI()->DoAction(ACTION_LASER_BARRAGE_START);

                                    if (Unit* aerial = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                    {
                                        if (aerial->IsAIEnabled())
                                            aerial->GetAI()->DoAction(ACTION_LASER_BARRAGE_START);
                                    }
                                }

                                DoCastAOE(SPELL_SPINNING_UP);
                                events.DelayEvents(14000);
                                events.ScheduleEvent(EVENT_SPINNING_UP_FINISH, 14000);
                                events.ScheduleEvent(EVENT_SPINNING_UP_START, urand(55000, 65000));
                            }
                            break;
                        case EVENT_SPINNING_UP_FINISH:
                            {
                                if (Unit* mkII = me->GetVehicleBase())
                                {
                                    if (mkII->IsAIEnabled())
                                        mkII->GetAI()->DoAction(ACTION_LASER_BARRAGE_FINISH);

                                    if (Unit* aerial = ObjectAccessor::GetUnit(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                                    {
                                        if (aerial->IsAIEnabled())
                                            aerial->GetAI()->DoAction(ACTION_LASER_BARRAGE_FINISH);
                                    }
                                }

                                me->m_movementInfo.transport.pos.SetOrientation(0.f);
                            }
                            break;
                        case EVENT_FLAME_SUPPRESSANT_VX:
                            DoCastAOE(SPELL_FLAME_SUPPRESSANT_VX);
                            events.ScheduleEvent(EVENT_FLAME_SUPPRESSANT_VX, urand(10000, 12000), 0, PHASE_VX_001);
                            break;
                    }
                }
            }
        };
};

class boss_aerial_command_unit : public CreatureScript
{
    public:
        boss_aerial_command_unit() : CreatureScript("boss_aerial_command_unit") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , instance(creature->GetInstanceScript())
                , summons(creature)
            { }

            enum
            {
                EVENT_PLASMA_BALL                   = 1,
                EVENT_SUMMON_FIRE_BOTS              = 2,
                EVENT_SUMMON_JUNK_BOT               = 3,
                EVENT_SUMMON_ASSAULT_BOT            = 4,
                EVENT_SUMMON_BOMB_BOT               = 5,
                EVENT_CHASE_VICTIM                  = 6,
                EVENT_MAGNETIC_SPINNING             = 7,

                SPELL_PLASMA_BALL_P1                = 63689,
                SPELL_PLASMA_BALL_P2                = 65647,
                SPELL_SUMMON_FIRE_BOT_TRIGGER       = 64620,
                SPELL_SUMMON_JUNK_BOT_TRIGGER       = 63820,
                SPELL_SUMMON_ASSAULT_BOT_TRIGGER    = 64425,
                SPELL_SUMMON_BOMB_BOT               = 63811,
                SPELL_VEHICLE_DAMAGED               = 63415,
                SPELL_EMERGENCY_MODE                = 64582,
                SPELL_SELF_REPAIR                   = 64383,
                SPELL_MAGNETIC_CORE_VISUAL          = 64438,
            };

            InstanceScript* instance;
            EventMap events;
            SummonList summons;
            bool fireFigther;

            void InitializeAI() override
            {
                ASSERT(instance);
                ASSERT(me->IsSummon());
                SetCombatMovement(false);
                me->SetReactState(REACT_PASSIVE);
                EnterEvadeMode();
            }

            void Reset() override
            {
                events.Reset();
                summons.DespawnAll();
                fireFigther = false;
                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 33554432);
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_HARDMODE_AERIAL:
                        fireFigther = true;
                        DoCast(me, SPELL_EMERGENCY_MODE);
                        events.ScheduleEvent(EVENT_SUMMON_FIRE_BOTS, 1000, 0, PHASE_AERIAL_COMMAND_UNIT);
                        // Missing break intended.
                    case ACTION_START_AERIAL:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        me->SetReactState(REACT_AGGRESSIVE);
                        events.SetPhase(PHASE_AERIAL_COMMAND_UNIT);
                        events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
                        events.ScheduleEvent(EVENT_SUMMON_JUNK_BOT, 5000, 0, PHASE_AERIAL_COMMAND_UNIT);
                        events.ScheduleEvent(EVENT_SUMMON_ASSAULT_BOT, 9000, 0, PHASE_AERIAL_COMMAND_UNIT);
                        events.ScheduleEvent(EVENT_SUMMON_BOMB_BOT, 9000, 0, PHASE_AERIAL_COMMAND_UNIT);
                        break;
                    case ACTION_MAGNETIC_CORE_APPLIED:
                        {
                            if (events.IsInPhase(PHASE_AERIAL_COMMAND_UNIT))
                            {
                                me->CastStop();
                                me->AttackStop();
                                me->SetReactState(REACT_PASSIVE);
                                me->StopMoving();
                                me->GetMotionMaster()->MoveFall();
                                me->SetUInt32Value(UNIT_FIELD_BYTES_1, 0);
                                events.DelayEvents(23000);
                                events.ScheduleEvent(EVENT_MAGNETIC_SPINNING, me->GetSplineDuration() + 250);
                            }
                        }
                        break;
                    case ACTION_MAGNETIC_CORE_REMOVED:
                        {
                            me->SetReactState(REACT_AGGRESSIVE);
                            me->RemoveAura(SPELL_MAGNETIC_CORE_VISUAL);
                            me->SetUInt32Value(UNIT_FIELD_BYTES_1, 33554432);

                            float x, y, z;
                            me->GetPosition(x, y, z);
                            me->GetMotionMaster()->MoveTakeoff(0, x, y, z + 16.f, 10.f);
                        }
                        break;
                    case ACTION_ASSEMBLED_COMBAT:
                        me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_IMMUNE_TO_PC);
                        me->SetReactState(REACT_AGGRESSIVE);
                        me->SetStandState(UNIT_STAND_STATE_STAND);
                        events.SetPhase(PHASE_VOL7RON);
                        break;
                    case ACTION_LASER_BARRAGE_START:
                        me->SetReactState(REACT_PASSIVE);
                        me->CastStop();
                        AttackStop();
                        events.DelayEvents(14000);
                        me->SetTarget(instance->GetGuidData(DATA_MIMIRON_DB_TARGET));
                        break;
                    case ACTION_LASER_BARRAGE_FINISH:
                        me->SetTarget(ObjectGuid::Empty);
                        me->SetReactState(REACT_AGGRESSIVE);
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                if (fireFigther && (summoned->GetEntry() == NPC_ASSAULT_BOT || summoned->GetEntry() == NPC_JUNK_BOT))
                    summoned->CastSpell(summoned, SPELL_EMERGENCY_MODE);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();

                summons.Summon(summoned);
            }

            void OnDespawn() override
            {
                summons.DespawnAll();
            }

            void EnterCombat(Unit* /*who*/)
            {
                events.ScheduleEvent(EVENT_PLASMA_BALL, 2000);
            }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* /*logDamage = nullptr*/) override
            {
                if (damage >= me->GetHealth())
                {
                    damage = me->GetHealth() - 1;
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE);
                    me->SetUInt32Value(UNIT_FIELD_BYTES_1, 33554432);
                    me->SetReactState(REACT_PASSIVE);
                    AttackStop();
                    me->getThreatManager().resetAllAggro();
                    DoCast(me, SPELL_VEHICLE_DAMAGED, true);
                    me->RemoveAllAurasExceptType(SPELL_AURA_CONTROL_VEHICLE, SPELL_AURA_MOD_INCREASE_HEALTH_PERCENT);

                    if (events.IsInPhase(PHASE_AERIAL_COMMAND_UNIT))
                    {
                        me->StopMoving();
                        me->GetMotionMaster()->MoveSplinePoint(VehicleRelocation[WP_AERIAL_P4_POS], 0.f, false, true, NULL, 3.054326f);
                        me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                        if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                            mimiron->m_Events.AddEvent(new DelayEventDoAction(mimiron, ACTION_ACTIVATE_V0L7R0N_1), mimiron->m_Events.CalculateTime(me->GetSplineDuration() + 250), false, DEFAULT_BASIC_EVENT_ID);
                    }
                    else if (events.IsInPhase(PHASE_VOL7RON))
                    {
                        me->SetStandState(UNIT_STAND_STATE_DEAD);

                        if (IsEncounterCouldBeFinished(attacker))
                            return;

                        me->CastStop();
                        DoCast(me, SPELL_SELF_REPAIR);
                    }

                    events.Reset();
                }
            }

            void KilledUnit(Unit* victim) override
            {
                if (victim->GetTypeId() == TYPEID_PLAYER)
                    if (Unit* mimiron = me->ToTempSummon()->GetSummoner())
                        mimiron->GetAI()->DoAction(events.IsInPhase(PHASE_AERIAL_COMMAND_UNIT) ? ACTION_AERIAL_SLAY : ACTION_V07TRON_SLAY);
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                if (Unit* victim = SelectPlayerVictim())
                {
                    AttackStartNoMove(victim);
                    return true;
                }

                EnterEvadeMode();
                return false;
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
                        case EVENT_CHASE_VICTIM:
                            {
                                if (Unit* victim = me->GetVictim())
                                {
                                    if (me->GetExactDistSq(victim) > 1000.f)
                                    {
                                        float x, y, z;
                                        victim->GetNearPoint2D(x, y, 15.f, victim->GetAngle(me));
                                        z = victim->GetPositionZ() + 16.f;
                                        me->GetMotionMaster()->MoveSplinePoint(x, y, z, 0.f, false, true);
                                    }
                                }

                                events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                            }
                            break;
                        case EVENT_MAGNETIC_SPINNING:
                            me->CastSpell(me, SPELL_MAGNETIC_CORE_VISUAL, false);
                            break;
                        case EVENT_SUMMON_FIRE_BOTS:
                            me->CastCustomSpell(SPELL_SUMMON_FIRE_BOT_TRIGGER, SPELLVALUE_MAX_TARGETS, 3, NULL, true);
                            events.ScheduleEvent(EVENT_SUMMON_FIRE_BOTS, 45000, 0, PHASE_AERIAL_COMMAND_UNIT);
                            break;
                        case EVENT_SUMMON_JUNK_BOT:
                            me->CastCustomSpell(SPELL_SUMMON_JUNK_BOT_TRIGGER, SPELLVALUE_MAX_TARGETS, 1, NULL, true);
                            events.ScheduleEvent(EVENT_SUMMON_JUNK_BOT, urand(11000, 12000), 0, PHASE_AERIAL_COMMAND_UNIT);
                            break;
                        case EVENT_SUMMON_ASSAULT_BOT:
                            me->CastCustomSpell(SPELL_SUMMON_ASSAULT_BOT_TRIGGER, SPELLVALUE_MAX_TARGETS, 1, NULL, true);
                            events.ScheduleEvent(EVENT_SUMMON_ASSAULT_BOT, 30000, 0, PHASE_AERIAL_COMMAND_UNIT);
                            break;
                        case EVENT_SUMMON_BOMB_BOT:
                            DoCast(me, SPELL_SUMMON_BOMB_BOT);
                            events.ScheduleEvent(EVENT_SUMMON_BOMB_BOT, urand(15000, 20000), 0, PHASE_AERIAL_COMMAND_UNIT);
                            break;
                        case EVENT_PLASMA_BALL:
                            me->CastSpell(me->GetVictim(), events.IsInPhase(PHASE_AERIAL_COMMAND_UNIT) ? SPELL_PLASMA_BALL_P1 : SPELL_PLASMA_BALL_P2, false);
                            events.ScheduleEvent(EVENT_PLASMA_BALL, 2000);
                            break;
                    }
                }
            }
        };
};

class npc_mimiron_bomb_bot : public CreatureScript
{
    public:
        npc_mimiron_bomb_bot() : CreatureScript("npc_mimiron_bomb_bot") { }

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
                ACTION_ACTIVATION   = 1,
            };

            void InitializeAI() override
            {
                ASSERT(me->IsSummon());
            }

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->SetReactState(REACT_PASSIVE);
                me->GetMotionMaster()->MoveFall();
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ACTIVATION), me->m_Events.CalculateTime(me->GetSplineDuration() + 500));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_ACTIVATION)
                    me->SetReactState(REACT_AGGRESSIVE);
            }
        };
};

class npc_mimiron_assault_bot : public CreatureScript
{
    public:
        npc_mimiron_assault_bot() : CreatureScript("npc_mimiron_assault_bot") { }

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
                EVENT_MAGNETIC_FIELD    = 1,

                SPELL_MAGNETIC_FIELD    = 64668,
            };

            EventMap events;

            void Reset()
            {
                events.Reset();
            }

            void EnterCombat(Unit* /*who*/) override
            {
                events.ScheduleEvent(EVENT_MAGNETIC_FIELD, 14000);
            }

            void JustDied(Unit* /*who*/) override
            {
                events.Reset();
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_MAGNETIC_FIELD)
                {
                    DoCastVictim(SPELL_MAGNETIC_FIELD, true);
                    events.ScheduleEvent(EVENT_MAGNETIC_FIELD, 30000);
                }

                DoMeleeAttackIfReady();
            }
        };
};

class npc_mimiron_emergency_fire_bot : public CreatureScript
{
    public:
        npc_mimiron_emergency_fire_bot() : CreatureScript("npc_mimiron_emergency_fire_bot") { }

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
                EVENT_WATER_SPRAY
            };

            EventMap events;
            bool isWaterSprayReady;
            bool moveNew;

            void InitializeAI() override
            {
                me->SetReactState(REACT_PASSIVE);
                isWaterSprayReady = true;
                moveNew = true;
                events.ScheduleEvent(EVENT_WATER_SPRAY, 7000);
            }

            uint32 GetData(uint32 id) const override
            {
                if (id == DATA_WATERSPRAY)
                    return isWaterSprayReady;

                if (id == DATA_MOVE_NEW)
                    return moveNew;

                return 0;
            }

            void SetData(uint32 id, uint32 data) override
            {
                if (id == DATA_WATERSPRAY)
                    isWaterSprayReady = false;
                else if (id == DATA_MOVE_NEW)
                    moveNew = data ? true : false;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!isWaterSprayReady)
                    events.Update(diff);

                if (events.ExecuteEvent() == EVENT_WATER_SPRAY)
                {
                    isWaterSprayReady = true;
                    events.ScheduleEvent(EVENT_WATER_SPRAY, urand(7000, 9000));
                }
            }
        };
};

class npc_mimiron_computer : public CreatureScript
{
    public:
        npc_mimiron_computer() : CreatureScript("npc_mimiron_computer") { }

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
                EVENT_SELF_DESTRUCT_10          = 1,
                EVENT_SELF_DESTRUCT_9           = 2,
                EVENT_SELF_DESTRUCT_8           = 3,
                EVENT_SELF_DESTRUCT_7           = 4,
                EVENT_SELF_DESTRUCT_6           = 5,
                EVENT_SELF_DESTRUCT_5           = 6,
                EVENT_SELF_DESTRUCT_4           = 7,
                EVENT_SELF_DESTRUCT_3           = 8,
                EVENT_SELF_DESTRUCT_2           = 9,
                EVENT_SELF_DESTRUCT_1           = 10,
                EVENT_SELF_DESTRUCT_FINALIZED   = 11,

                SAY_SELF_DESTRUCT_INITIATED     = 0,
                SAY_SELF_DESTRUCT_TERMINATED    = 1,
                SAY_SELF_DESTRUCT_10            = 2,
                SAY_SELF_DESTRUCT_9             = 3,
                SAY_SELF_DESTRUCT_8             = 4,
                SAY_SELF_DESTRUCT_7             = 5,
                SAY_SELF_DESTRUCT_6             = 6,
                SAY_SELF_DESTRUCT_5             = 7,
                SAY_SELF_DESTRUCT_4             = 8,
                SAY_SELF_DESTRUCT_3             = 9,
                SAY_SELF_DESTRUCT_2             = 10,
                SAY_SELF_DESTRUCT_1             = 11,
                SAY_SELF_DESTRUCT_FINALIZED     = 12,

                SPELL_SELF_DESTRUCTION_AURA     = 64610,
                SPELL_SELF_DESTRUCTION_VISUAL   = 64613,
            };

            EventMap events;

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_ACTIVATE_COMPUTER:
                        Talk(SAY_SELF_DESTRUCT_INITIATED);
                        events.ScheduleEvent(EVENT_SELF_DESTRUCT_10, 3000);
                        break;
                    case ACTION_DEACTIVATE_COMPUTER:
                        Talk(SAY_SELF_DESTRUCT_TERMINATED);
                        me->RemoveAurasDueToSpell(SPELL_SELF_DESTRUCTION_AURA);
                        me->RemoveAurasDueToSpell(SPELL_SELF_DESTRUCTION_VISUAL);
                        events.Reset();
                        break;
                }
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_SELF_DESTRUCT_10:
                            {
                                if (InstanceScript* instance = me->GetInstanceScript())
                                    if (Creature* mimiron = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_MIMIRON)))
                                        mimiron->AI()->DoAction(ACTION_ACTIVATE_HARD_MODE);

                                Talk(SAY_SELF_DESTRUCT_10);
                                events.ScheduleEvent(EVENT_SELF_DESTRUCT_9, 60000);
                            }
                            break;
                        case EVENT_SELF_DESTRUCT_9:
                            Talk(SAY_SELF_DESTRUCT_9);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_8, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_8:
                            Talk(SAY_SELF_DESTRUCT_8);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_7, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_7:
                            Talk(SAY_SELF_DESTRUCT_7);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_6, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_6:
                            Talk(SAY_SELF_DESTRUCT_6);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_5, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_5:
                            Talk(SAY_SELF_DESTRUCT_5);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_4, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_4:
                            Talk(SAY_SELF_DESTRUCT_4);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_3, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_3:
                            Talk(SAY_SELF_DESTRUCT_3);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_2, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_2:
                            Talk(SAY_SELF_DESTRUCT_2);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_1, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_1:
                            Talk(SAY_SELF_DESTRUCT_1);
                            events.ScheduleEvent(EVENT_SELF_DESTRUCT_FINALIZED, 60000);
                            break;
                        case EVENT_SELF_DESTRUCT_FINALIZED:
                            {
                                if (InstanceScript* instance = me->GetInstanceScript())
                                    if (Creature* mimiron = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_MIMIRON)))
                                        mimiron->AI()->DoAction(ACTION_ACTIVATE_SELF_DESTRUCT);

                                Talk(SAY_SELF_DESTRUCT_FINALIZED);
                                DoCast(me, SPELL_SELF_DESTRUCTION_AURA);
                                DoCast(me, SPELL_SELF_DESTRUCTION_VISUAL);
                            }
                            break;
                    }
                }
            }
        };
};

class npc_mimiron_flames : public CreatureScript
{
    public:
        npc_mimiron_flames() : CreatureScript("npc_mimiron_flames") { }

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
                ACTION_SPREAD_FLAMES                = 1,
                SPELL_SUMMON_FLAMES_SPREAD_TRIGGER  = 64562,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SPREAD_FLAMES), me->m_Events.CalculateTime(4000));
            }

            void DoAction(int32 action)
            {
                if (action == ACTION_SPREAD_FLAMES)
                    me->CastSpell((Unit*)NULL, SPELL_SUMMON_FLAMES_SPREAD_TRIGGER, false);
            }

            void JustSummoned(Creature* summoned) override
            {
                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* mimiron = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_MIMIRON)))
                        if (mimiron->IsAIEnabled())
                            mimiron->AI()->JustSummoned(summoned);
            }
        };
};

class npc_mimiron_frost_bomb : public CreatureScript
{
    public:
        npc_mimiron_frost_bomb() : CreatureScript("npc_mimiron_frost_bomb") { }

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
                ACTION_FROST_BOMB_EXPLOSION     = 1,
                ACTION_FROST_BOMB_CLEAR_FIRES   = 2,

                SPELL_FROST_BOMB_EXPLOSION      = 64626,
                SPELL_CLEAR_FIRES               = 65354,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FROST_BOMB_EXPLOSION), me->m_Events.CalculateTime(10000));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_FROST_BOMB_EXPLOSION:
                        DoCastAOE(SPELL_FROST_BOMB_EXPLOSION);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FROST_BOMB_CLEAR_FIRES), me->m_Events.CalculateTime(3000));
                        break;
                    case ACTION_FROST_BOMB_CLEAR_FIRES:
                        DoCastAOE(SPELL_CLEAR_FIRES);
                        me->DespawnOrUnsummon(3000);
                        break;
                }
            }
        };
};

class npc_mimiron_proximity_mine : public CreatureScript
{
    public:
        npc_mimiron_proximity_mine() : CreatureScript("npc_mimiron_proximity_mine") { }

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
                ACTION_PROXIMITY_MINE_ARM               = 1,
                ACTION_PROXIMITY_MINE_DETONATION        = 2,

                SPELL_PROXIMITY_MINE_EXPLOSION          = 66351,
                SPELL_PROXIMITY_MINE_PERIODIC_TRIGGER   = 65345,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROXIMITY_MINE_ARM), me->m_Events.CalculateTime(1500));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_PROXIMITY_MINE_ARM:
                        DoCast(me, SPELL_PROXIMITY_MINE_PERIODIC_TRIGGER);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_PROXIMITY_MINE_DETONATION), me->m_Events.CalculateTime(33500));
                        break;
                    case ACTION_PROXIMITY_MINE_DETONATION:
                        {
                            if (me->HasAura(SPELL_PROXIMITY_MINE_PERIODIC_TRIGGER))
                                DoCastAOE(SPELL_PROXIMITY_MINE_EXPLOSION);

                            me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                            me->DespawnOrUnsummon(1000);
                        }
                        break;
                }
            }
        };
};

class npc_mimiron_magnetic_core : public CreatureScript
{
    public:
        npc_mimiron_magnetic_core() : CreatureScript("npc_mimiron_magnetic_core") { }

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
                SPELL_MAGNETIC_CORE = 64436,
            };

            void IsSummonedBy(Unit* /*summoner*/) override
            {
                me->CastSpell((Unit*)NULL, SPELL_MAGNETIC_CORE, false);

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* aerial = ObjectAccessor::GetCreature(*me, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT)))
                        if (aerial->IsAIEnabled())
                            aerial->AI()->JustSummoned(me);
            }

            void UpdateAI(uint32 diff) { }
        };
};

class go_mimiron_hardmode_button : public GameObjectScript
{
    public:
        go_mimiron_hardmode_button() : GameObjectScript("go_mimiron_hardmode_button") { }

    private:
        bool OnGossipHello(Player* /*player*/, GameObject* go) override
        {
            if (go->HasFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE))
                return false;

            InstanceScript* instance = go->GetInstanceScript();
            if (!instance)
                return false;

            if (Creature* computer = ObjectAccessor::GetCreature(*go, instance->GetGuidData(DATA_COMPUTER)))
                computer->AI()->DoAction(ACTION_ACTIVATE_COMPUTER);

            go->SetGoState(GO_STATE_ACTIVE);
            go->SetFlag(GAMEOBJECT_FLAGS, GO_FLAG_NOT_SELECTABLE);
            return true;
        }
};

// 63801 - Bomb Bot
class spell_mimiron_bomb_bot : public SpellScriptLoader
{
    public:
        spell_mimiron_bomb_bot() : SpellScriptLoader("spell_mimiron_bomb_bot") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                Player* player = GetHitPlayer();
                Unit* caster = GetCaster();
                InstanceScript* instance = caster ? caster->GetInstanceScript() : NULL;

                if (player && caster && instance && instance->GetBossState(BOSS_MIMIRON) == IN_PROGRESS)
                    if (Creature* mkII = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                        mkII->AI()->SetData(DATA_SETUP_BOMB, 0);
            }

            void HandleDespawn(SpellEffIndex /*effIndex*/)
            {
                if (Creature* target = GetHitCreature())
                {
                    target->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_PACIFIED);
                    target->DespawnOrUnsummon(2000);
                }
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDespawn, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 65192 - Flame Suppressant, 65224 - Clear Fires, 65354 - Clear Fires, 64619 - Water Spray
class spell_mimiron_clear_fires : public SpellScriptLoader
{
    public:
        spell_mimiron_clear_fires() : SpellScriptLoader("spell_mimiron_clear_fires") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* creature = GetHitCreature())
                    creature->DespawnOrUnsummon();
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

// 64463 - Despawn Assault Bots
class spell_mimiron_despawn_assault_bots : public SpellScriptLoader
{
    public:
        spell_mimiron_despawn_assault_bots() : SpellScriptLoader("spell_mimiron_despawn_assault_bots") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Creature* creature = GetHitCreature())
                    creature->DespawnOrUnsummon();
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

// 64618 - Fire Search
class spell_mimiron_fire_search : public SpellScriptLoader
{
    public:
        spell_mimiron_fire_search() : SpellScriptLoader("spell_mimiron_fire_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : noTarget(false)
            { }

            enum
            {
                SPELL_WATER_SPRAY = 64619,
            };

            bool noTarget;

            void FilterTargets(WorldObjectList& targets)
            {
                noTarget = targets.empty();

                if (noTarget)
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);
                targets.clear();
                targets.push_back(target);
            }

            void HandleAftercast()
            {
                if (noTarget)
                    if (Unit* caster = GetCaster())
                        caster->GetMotionMaster()->MoveRandom(15.0f);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    if (UnitAI* ai = caster->GetAI())
                    {
                        if (caster->GetDistance2d(GetHitUnit()) <= 15.0f && ai->GetData(DATA_WATERSPRAY))
                        {
                            caster->CastSpell(GetHitUnit(), SPELL_WATER_SPRAY, true);
                            ai->SetData(DATA_WATERSPRAY, 0);
                            ai->SetData(DATA_MOVE_NEW, 1);
                        }
                        else if (caster->GetAI()->GetData(DATA_MOVE_NEW))
                        {
                            caster->GetMotionMaster()->MoveChase(GetHitUnit());
                            ai->SetData(DATA_MOVE_NEW, 0);
                        }
                    }
                }
            }

            void Register() override
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAftercast);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_mimiron_magnetic_core_summon : public SpellScriptLoader
{
    public:
        spell_mimiron_magnetic_core_summon() : SpellScriptLoader("spell_mimiron_magnetic_core_summon") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void ModDestHeight(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                {
                    float x, y, z;
                    GetHitDest()->GetPosition(x, y, z);
                    z = caster->GetMap()->GetHeight(x, y, z);
                    const_cast<WorldLocation*>(GetExplTargetDest())->Relocate(x, y, z);
                    GetHitDest()->Relocate(x, y, z);
                }
            }

            void Register() override
            {
                OnEffectLaunch += SpellEffectFn(spell_script_impl::ModDestHeight, EFFECT_0, SPELL_EFFECT_SUMMON);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 64436 - Magnetic Core
class spell_mimiron_magnetic_core : public SpellScriptLoader
{
    public:
        spell_mimiron_magnetic_core() : SpellScriptLoader("spell_mimiron_magnetic_core") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_MAGNETIC_CORE_APPLIED);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (target->IsAIEnabled())
                        target->GetAI()->DoAction(ACTION_MAGNETIC_CORE_REMOVED);
            }

            void Register() override
            {
                AfterEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
                AfterEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_1, SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 63667 - Napalm Shell
class spell_mimiron_napalm_shell : public SpellScriptLoader
{
    public:
        spell_mimiron_napalm_shell() : SpellScriptLoader("spell_mimiron_napalm_shell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_NAPALM_SHELL = 63666,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);

                targets.remove_if(Trinity::AllWorldObjectsInRange(GetCaster(), 15.0f));

                if (!targets.empty())
                    target = Trinity::Containers::SelectRandomContainerElement(targets);

                targets.clear();
                targets.push_back(target);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, SPELL_NAPALM_SHELL, true);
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

// 64542 - Plasma Blast
class spell_mimiron_plasma_blast : public SpellScriptLoader
{
    public:
        spell_mimiron_plasma_blast() : SpellScriptLoader("spell_mimiron_plasma_blast") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_PLASMA_BLAST = 62997,
            };

            bool Load() override
            {
                return GetCaster()->GetVehicleKit() != nullptr;
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster()->GetVehicleKit()->GetPassenger(3))
                    caster->CastSpell(GetHitUnit(), SPELL_PLASMA_BLAST);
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

// 66351 - Explosion
class spell_mimiron_proximity_mines_explosion : public SpellScriptLoader
{
    public:
        spell_mimiron_proximity_mines_explosion() : SpellScriptLoader("spell_mimiron_proximity_mines_explosion") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_PROXIMITY_MINE_PERIODIC_TRIGGER = 65345,
            };

            void OnHit(SpellEffIndex /*effIndex*/)
            {
                Player* player = GetHitPlayer();
                Unit* caster = GetCaster();
                InstanceScript* instance = caster ? caster->GetInstanceScript() : NULL;

                if (player && caster && instance)
                    if (Creature* mkII = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                        mkII->AI()->SetData(DATA_SETUP_MINE, 0);
            }

            void HandleAura(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                    caster->RemoveAurasDueToSpell(SPELL_PROXIMITY_MINE_PERIODIC_TRIGGER);
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnHit, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleAura, EFFECT_1, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 63027 - Proximity Mines
class spell_mimiron_proximity_mines : public SpellScriptLoader
{
    public:
        spell_mimiron_proximity_mines() : SpellScriptLoader("spell_mimiron_proximity_mines") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_PROXIMITY_MINE = 65347,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                    for (size_t i = 0; i < 10; ++i)
                        caster->CastSpell(caster, SPELL_SUMMON_PROXIMITY_MINE, true);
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

// 65346 - Proximity Mine
class spell_mimiron_proximity_mines_trigger : public SpellScriptLoader
{
    public:
        spell_mimiron_proximity_mines_trigger() : SpellScriptLoader("spell_mimiron_proximity_mines_trigger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_PROXIMITY_MINE_EXPLOSION = 66351,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                targets.remove(GetExplTargetWorldObject());

                if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Unit* caster = GetCaster())
                    caster->CastSpell((Unit*)NULL, SPELL_PROXIMITY_MINE_EXPLOSION, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 63382 - Rapid Burst
class spell_mimiron_rapid_burst : public SpellScriptLoader
{
    public:
        spell_mimiron_rapid_burst() : SpellScriptLoader("spell_mimiron_rapid_burst") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_RAPID_BURST_LEFT  = 63387,
                SPELL_RAPID_BURST_RIGHT = 64019,
            };

            void AfterRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    if (TempSummon* summ = target->ToTempSummon())
                        summ->DespawnOrUnsummon();
            }

            void HandleDummyTick(AuraEffect const* aurEff)
            {
                Unit* caster = GetCaster();
                Unit* target = GetTarget();

                if (caster && target)
                    caster->CastSpell(target, aurEff->GetTickNumber() % 2 == 0 ? SPELL_RAPID_BURST_RIGHT : SPELL_RAPID_BURST_LEFT, true, NULL, aurEff);
            }

            void Register() override
            {
                AfterEffectRemove += AuraEffectApplyFn(aura_script_impl::AfterRemove, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY, AURA_EFFECT_HANDLE_REAL);
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleDummyTick, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 64402 - Rocket Strike, 65034 - Rocket Strike
class spell_mimiron_rocket_strike : public SpellScriptLoader
{
    public:
        spell_mimiron_rocket_strike() : SpellScriptLoader("spell_mimiron_rocket_strike") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SCRIPT_EFFECT_ROCKET_STRIKE   = 63681,
                SPELL_ROCKET_STRIKE_LEFT            = 64402,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                if (m_scriptSpellId == SPELL_ROCKET_STRIKE_LEFT && GetCaster()->IsVehicle())
                {
                    if (WorldObject* target = GetCaster()->GetVehicleKit()->GetPassenger(6))
                    {
                        targets.clear();
                        targets.push_back(target);
                    }
                }
            }

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    target->CastSpell((Unit*)NULL, SPELL_SCRIPT_EFFECT_ROCKET_STRIKE, true, NULL, NULL, caster->GetGUID());
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 63041 - Rocket Strike
class spell_mimiron_rocket_strike_damage : public SpellScriptLoader
{
    public:
        spell_mimiron_rocket_strike_damage() : SpellScriptLoader("spell_mimiron_rocket_strike_damage") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_NOT_SO_FRIENDLY_FIRE = 65040,
            };

            void HandleAfterCast()
            {
                if (TempSummon* summ = GetCaster()->ToTempSummon())
                    summ->DespawnOrUnsummon();
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Player* target = GetHitPlayer();
                InstanceScript* instance = caster ? caster->GetInstanceScript() : NULL;

                if (caster && target && instance)
                    if (Creature* mkII = ObjectAccessor::GetCreature(*GetCaster(), instance->GetGuidData(DATA_LEVIATHAN_MK_II)))
                        mkII->AI()->SetData(DATA_SETUP_ROCKET, 0);
            }

            void HandleFriendlyFire(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell((Unit*)NULL, SPELL_NOT_SO_FRIENDLY_FIRE, true);
            }

            void Register() override
            {
                AfterCast += SpellCastFn(spell_script_impl::HandleAfterCast);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleFriendlyFire, EFFECT_1, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 63681 - Rocket Strike
class spell_mimiron_rocket_strike_target_select : public SpellScriptLoader
{
    public:
        spell_mimiron_rocket_strike_target_select() : SpellScriptLoader("spell_mimiron_rocket_strike_target_select") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_ROCKET_STRIKE = 63036,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);

                targets.remove_if(Trinity::AllWorldObjectsInRange(GetCaster(), 15.0f));

                if (!targets.empty())
                    target = Trinity::Containers::SelectRandomContainerElement(targets);

                targets.clear();
                targets.push_back(target);
            }

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                InstanceScript* instance = caster ? caster->GetInstanceScript() : NULL;

                if (caster && target && instance)
                    caster->CastSpell(target, SPELL_SUMMON_ROCKET_STRIKE, true, NULL, NULL, instance->GetGuidData(DATA_VX_001));

                caster->SetDisplayId(11686);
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

// 64383 - Self Repair
class spell_mimiron_self_repair : public SpellScriptLoader
{
    public:
        spell_mimiron_self_repair() : SpellScriptLoader("spell_mimiron_self_repair") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleScript()
            {
                if (Unit* caster = GetCaster())
                    if (caster->IsAIEnabled())
                        caster->GetAI()->DoAction(ACTION_ASSEMBLED_COMBAT);
            }

            void Register() override
            {
                AfterHit += SpellHitFn(spell_script_impl::HandleScript);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 64426 - Summon Scrap Bot
class spell_mimiron_summon_assault_bot : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_assault_bot() : SpellScriptLoader("spell_mimiron_summon_assault_bot") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SUMMON_ASSAULT_BOT = 64427,
            };

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (instance->GetBossState(BOSS_MIMIRON) == IN_PROGRESS)
                            caster->CastSpell(caster, SPELL_SUMMON_ASSAULT_BOT, false, NULL, aurEff, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT));
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 64425 - Summon Scrap Bot Trigger
class spell_mimiron_summon_assault_bot_target : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_assault_bot_target() : SpellScriptLoader("spell_mimiron_summon_assault_bot_target") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_ASSAULT_BOT_DUMMY = 64426,
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SUMMON_ASSAULT_BOT_DUMMY, true);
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

// 64621 - Summon Fire Bot
class spell_mimiron_summon_fire_bot : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_fire_bot() : SpellScriptLoader("spell_mimiron_summon_fire_bot") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SUMMON_FIRE_BOT = 64622,
            };

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (instance->GetBossState(BOSS_MIMIRON) == IN_PROGRESS)
                            caster->CastSpell(caster, SPELL_SUMMON_FIRE_BOT, false, NULL, aurEff, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT));
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 64620 - Summon Fire Bot Trigger
class spell_mimiron_summon_fire_bot_target : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_fire_bot_target() : SpellScriptLoader("spell_mimiron_summon_fire_bot_target") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_FIRE_BOT_DUMMY = 64621,
            };

            void HandleDummy(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SUMMON_FIRE_BOT_DUMMY, true);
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

class spell_mimiron_summon_flames_initial : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_flames_initial() : SpellScriptLoader("spell_mimiron_summon_flames_initial") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_FLAMES = 64563,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();
                Unit* originalCaster = GetOriginalCaster();

                if (caster && target && originalCaster)
                    caster->CastSpell(target, SPELL_SUMMON_FLAMES, true, NULL, NULL, originalCaster->GetGUID());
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

// 64562 - Summon Flames Spread Trigger
class spell_mimiron_summon_flames_spread : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_flames_spread() : SpellScriptLoader("spell_mimiron_summon_flames_spread") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                // Flames must chase the closest player
                WorldObject* target = targets.front();

                for (WorldObjectList::const_iterator iter = targets.begin(); iter != targets.end(); ++iter)
                    if (GetCaster()->GetDistance2d(*iter) < GetCaster()->GetDistance2d(target))
                        target = *iter;

                targets.clear();
                targets.push_back(target);
            }

            void OnHit(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->SetInFront(target);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnHit, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }

        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_FLAMES_PERIODIC_TRIGGER   = 64561,
                SPELL_SUMMON_FLAMES_SPREAD      = 64564,
            };

            void HandleTick(AuraEffect const* /*aurEff*/)
            {
                PreventDefaultAction();

                if (Unit* caster = GetCaster())
                    if (caster->HasAura(SPELL_FLAMES_PERIODIC_TRIGGER))
                        caster->CastSpell(GetTarget(), SPELL_SUMMON_FLAMES_SPREAD, true);
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(aura_script_impl::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 64623 - Frost Bomb
class spell_mimiron_summon_frost_bomb_target : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_frost_bomb_target() : SpellScriptLoader("spell_mimiron_summon_frost_bomb_target") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_FROST_BOMB = 64627,
            };

            void FilterTargets(WorldObjectList& targets)
            {
                if (targets.empty())
                    return;

                targets.remove_if(Trinity::AllWorldObjectsInRange(GetCaster(), 15.0f));

                if (targets.empty())
                    return;

                WorldObject* target = Trinity::Containers::SelectRandomContainerElement(targets);

                targets.clear();
                targets.push_back(target);
            }

            void HandleScript(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->CastSpell(target, SPELL_SUMMON_FROST_BOMB, true);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargets, EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_SCRIPT_EFFECT);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

// 64398 - Summon Scrap Bot
class spell_mimiron_summon_junk_bot : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_junk_bot() : SpellScriptLoader("spell_mimiron_summon_junk_bot") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_SUMMON_JUNK_BOT = 63819,
            };

            void OnRemove(AuraEffect const* aurEff, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* caster = GetCaster())
                    if (InstanceScript* instance = caster->GetInstanceScript())
                        if (instance->GetBossState(BOSS_MIMIRON) == IN_PROGRESS)
                            caster->CastSpell(caster, SPELL_SUMMON_JUNK_BOT, false, NULL, aurEff, instance->GetGuidData(DATA_AERIAL_COMMAND_UNIT));
            }

            void Register() override
            {
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

// 63820 - Summon Scrap Bot Trigger
class spell_mimiron_summon_junk_bot_target : public SpellScriptLoader
{
    public:
        spell_mimiron_summon_junk_bot_target() : SpellScriptLoader("spell_mimiron_summon_junk_bot_target") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                SPELL_SUMMON_JUNK_BOT_DUMMY = 64398,
            };

            void HandleDummy(SpellEffIndex /*effIndex*/)
            {
                if (Unit* target = GetHitUnit())
                    target->CastSpell(target, SPELL_SUMMON_JUNK_BOT_DUMMY, true);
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

class spell_mimiron_p3wx2_laser_barrage_visual : public SpellScriptLoader
{
    public:
        spell_mimiron_p3wx2_laser_barrage_visual(const char* scriptName, Targets targetId)
            : SpellScriptLoader(scriptName)
            , m_targetId(targetId)
        { }

    private:
        Targets m_targetId;

        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl(Targets targetId)
                : m_targetId(targetId)
            { }

        private:
            Targets m_targetId;

            void ModDestHeight(SpellDestination& dest)
            {
                Position const offset = { 0.f, 0.f, 10.f, 0.f };
                dest.RelocateOffset(offset);
            }

            void Register() override
            {
                OnDestinationTargetSelect += SpellDestinationTargetSelectFn(spell_script_impl::ModDestHeight, EFFECT_1, m_targetId);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl(m_targetId);
        }
};

// 63274 - P3Wx2 Laser Barrage and 63414 - Spinning Up -- HACK! Core will currently not set UNIT_FIELD_CHANNEL_OBJECT automatially if the spell targets more than a single target.
class spell_mimiron_channeled_spell : public SpellScriptLoader
{
    public:
        spell_mimiron_channeled_spell() : SpellScriptLoader("spell_mimiron_channeled_spell") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void OnHit(SpellEffIndex /*effIndex*/)
            {
                Unit* caster = GetCaster();
                Unit* target = GetHitUnit();

                if (caster && target)
                    caster->SetChannelObjectGuid(target->GetGUID());
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::OnHit, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class achievement_setup_boom : public AchievementCriteriaScript
{
    public:
        achievement_setup_boom() : AchievementCriteriaScript("achievement_setup_boom") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(DATA_SETUP_BOMB);
        }
};

class achievement_setup_mine : public AchievementCriteriaScript
{
    public:
        achievement_setup_mine() : AchievementCriteriaScript("achievement_setup_mine") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(DATA_SETUP_MINE);
        }
};

class achievement_setup_rocket : public AchievementCriteriaScript
{
    public:
        achievement_setup_rocket() : AchievementCriteriaScript("achievement_setup_rocket") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(DATA_SETUP_ROCKET);
        }
};

class achievement_firefighter : public AchievementCriteriaScript
{
    public:
        achievement_firefighter() : AchievementCriteriaScript("achievement_firefighter") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target)
        {
            return target && target->GetAI()->GetData(DATA_FIREFIGHTER);
        }
};

void AddSC_boss_mimiron()
{
    new boss_mimiron();
    new boss_leviathan_mk_ii();
    new boss_vx_001();
    new boss_aerial_command_unit();
    new npc_mimiron_bomb_bot();
    new npc_mimiron_assault_bot();
    new npc_mimiron_emergency_fire_bot();
    new npc_mimiron_computer();
    new npc_mimiron_flames();
    new npc_mimiron_frost_bomb();
    new npc_mimiron_proximity_mine();
    new npc_mimiron_magnetic_core();

    new go_mimiron_hardmode_button();

    new achievement_setup_boom();
    new achievement_setup_mine();
    new achievement_setup_rocket();
    new achievement_firefighter();

    new spell_mimiron_bomb_bot();
    new spell_mimiron_clear_fires();
    new spell_mimiron_despawn_assault_bots();
    new spell_mimiron_fire_search();
    new spell_mimiron_magnetic_core_summon();
    new spell_mimiron_magnetic_core();
    new spell_mimiron_napalm_shell();
    new spell_mimiron_plasma_blast();
    new spell_mimiron_proximity_mines_explosion();
    new spell_mimiron_proximity_mines();
    new spell_mimiron_proximity_mines_trigger();
    new spell_mimiron_rapid_burst();
    new spell_mimiron_rocket_strike();
    new spell_mimiron_rocket_strike_damage();
    new spell_mimiron_rocket_strike_target_select();
    new spell_mimiron_self_repair();
    new spell_mimiron_summon_assault_bot();
    new spell_mimiron_summon_assault_bot_target();
    new spell_mimiron_summon_fire_bot();
    new spell_mimiron_summon_fire_bot_target();
    new spell_mimiron_summon_flames_initial();
    new spell_mimiron_summon_flames_spread();
    new spell_mimiron_summon_frost_bomb_target();
    new spell_mimiron_summon_junk_bot();
    new spell_mimiron_summon_junk_bot_target();
    new spell_mimiron_p3wx2_laser_barrage_visual("spell_mimiron_p3wx2_laser_barrage_visual_right", TARGET_DEST_DEST_RIGHT);
    new spell_mimiron_p3wx2_laser_barrage_visual("spell_mimiron_p3wx2_laser_barrage_visual_left", TARGET_DEST_DEST_LEFT);
    new spell_mimiron_channeled_spell();
}
