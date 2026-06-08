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
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "ulduar.h"
#include "ObjectVisitors.hpp"

enum
{
    ACTION_PLAYER_ON_A_BOARD    = -1,
    ACTION_OVERLOAD             = -2,
    ACTION_REPAIRED             = -3,

    TYPE_PURSUED_TARGET         = 1,
    TYPE_ORBIT_ACHIEVEMENTS     = 2,
    TYPE_SHUTOUT                = 3,
    TYPE_MIMIRON_SIDE_ID        = 4,
    TYPE_HODIRS_FURY_PAIR       = 5,
    TYPE_HODIRS_FURY_VICTIM     = 6,

    DATA_MIMIRON_SIDE_ID_A      = 1,
    DATA_MIMIRON_SIDE_ID_B      = 2,
    DATA_MIMIRON_SIDE_ID_C      = 3,
    DATA_MIMIRON_SIDE_ID_D      = 4,
};

const Position LeviathanEngagePos = { 354.8771f, -12.90240f, 409.803650f, 3.141f };

const Position InfernoSP = { 390.93f, -13.91f, 411.81f, 0.f };

const Position FreyasBeaconSP[4] =
{
    { 156.9291f, 61.523060f, 409.8870f, 5.685874f },
    { 376.6410f, 68.613610f, 411.2287f, 3.859007f },
    { 383.6206f, -130.8576f, 410.7088f, 2.269026f },
    { 154.9095f, -137.4339f, 409.8870f, 0.790798f },
};

const Position RoomCenter = { 258.601f, -30.8588f, 409.454f, 0.f };

const Position ThorimsHammerSP[35] =
{
    { 245.302f, -2.6758f, 409.887f, 0.f },
    { 248.714f, -62.815f, 409.887f, 0.f },
    { 202.028f, 7.73253f, 409.653f, 0.f },
    { 219.232f, -95.175f, 409.887f, 0.f },
    { 356.268f, 32.7380f, 409.887f, 0.f },
    { 185.811f, -67.273f, 409.887f, 0.f },
    { 313.321f, -52.402f, 409.887f, 0.f },
    { 219.083f, -39.606f, 409.887f, 0.f },
    { 268.895f, 59.7068f, 409.888f, 0.f },
    { 343.797f, -28.447f, 409.887f, 0.f },
    { 210.032f, 50.2138f, 409.887f, 0.f },
    { 290.505f, -87.106f, 409.887f, 0.f },
    { 192.532f, 67.3635f, 409.887f, 0.f },
    { 91.6750f, -126.47f, 409.588f, 0.f },
    { 246.776f, -117.13f, 409.887f, 0.f },
    { 283.486f, -17.627f, 409.887f, 0.f },
    { 289.685f, 24.3299f, 409.887f, 0.f },
    { 349.098f, -102.89f, 409.887f, 0.f },
    { 182.866f, -15.722f, 409.887f, 0.f },
    { 224.674f, 35.8650f, 409.887f, 0.f },
    { 335.031f, 56.3004f, 409.893f, 0.f },
    { 183.410f, 25.8041f, 409.887f, 0.f },
    { 326.870f, -6.8829f, 409.803f, 0.f },
    { 307.907f, 9.42189f, 409.803f, 0.f },
    { 329.550f, -75.045f, 409.804f, 0.f },
    { 349.664f, -62.360f, 409.804f, 0.f },
    { 309.484f, -113.19f, 409.804f, 0.f },
    { 267.996f, -100.99f, 409.804f, 0.f },
    { 285.183f, -53.291f, 409.804f, 0.f },
    { 254.279f, -31.323f, 409.475f, 0.f },
    { 259.790f, 26.9372f, 409.587f, 0.f },
    { 223.569f, -10.805f, 409.802f, 0.f },
    { 320.611f, 30.2303f, 409.805f, 0.f },
    { 298.897f, 59.1118f, 409.805f, 0.f },
    { 356.751f, -1.3658f, 409.804f, 0.f },
};

const Position MimironFocusPointsASP[17] =
{
    { 256.195f, -136.819f, 409.804f },
    { 269.613f, -136.529f, 410.805f },
    { 300.224f, -136.778f, 410.974f },
    { 285.547f, -136.434f, 410.805f },
    { 324.164f, -138.106f, 411.111f },
    { 311.488f, -137.707f, 410.187f },
    { 332.660f, -138.032f, 409.804f },
    { 342.115f, -137.751f, 409.804f },
    { 350.837f, -138.185f, 409.819f },
    { 247.615f, -137.211f, 409.804f },
    { 238.579f, -137.056f, 409.567f },
    { 229.956f, -136.826f, 409.567f },
    { 220.575f, -136.657f, 409.571f },
    { 212.121f, -136.551f, 409.589f },
    { 202.446f, -136.429f, 409.589f },
    { 193.351f, -136.244f, 409.589f },
    { 184.613f, -136.488f, 409.589f },
};

const Position MimironFocusPointsBSP[19] =
{
    { 158.273f, -72.9500f, 409.804f },
    { 159.290f, 5.411000f, 410.929f },
    { 160.049f, -36.5048f, 410.929f },
    { 157.242f, 19.25170f, 410.929f },
    { 159.654f, -22.6624f, 410.929f },
    { 159.850f, -8.90348f, 410.929f },
    { 159.848f, -48.8266f, 410.929f },
    { 159.538f, -60.7553f, 409.804f },
    { 158.477f, -81.0658f, 409.804f },
    { 158.488f, -89.4637f, 409.804f },
    { 158.532f, -98.4757f, 409.804f },
    { 158.683f, -105.895f, 409.804f },
    { 158.417f, -114.418f, 409.804f },
    { 157.435f, 27.66120f, 409.804f },
    { 157.523f, 36.42020f, 409.804f },
    { 157.791f, 43.46400f, 409.819f },
    { 200.186f, 70.08410f, 409.805f },
    { 191.461f, 69.84900f, 409.805f },
    { 182.357f, 69.86770f, 409.804f },
};

const Position MimironFocusPointsCSP[15] =
{
    { 209.865f, 70.25590f, 410.929f },
    { 230.482f, 71.04590f, 410.929f },
    { 251.207f, 70.65060f, 410.858f },
    { 324.486f, 71.50200f, 411.503f },
    { 297.086f, 70.64000f, 412.033f },
    { 286.668f, 72.45510f, 411.706f },
    { 263.533f, 71.19570f, 409.804f },
    { 274.569f, 71.80320f, 409.804f },
    { 307.364f, 72.23290f, 410.211f },
    { 315.459f, 72.39480f, 410.061f },
    { 240.650f, 71.38790f, 409.804f },
    { 220.534f, 70.75040f, 409.805f },
    { 334.090f, 71.60320f, 412.044f },
    { 342.684f, 71.92360f, 412.765f },
    { 352.277f, 72.62490f, 412.369f },
};

const Position MimironFocusPointsDSP[19] =
{
    { 382.488f, -61.8654f, 410.929f },
    { 382.596f, -38.2565f, 410.929f },
    { 381.346f, -13.8473f, 410.929f },
    { 382.728f, -49.8004f, 410.929f },
    { 381.895f, -72.5257f, 410.929f },
    { 382.499f, -29.9621f, 409.805f },
    { 382.386f, -22.6361f, 409.806f },
    { 381.259f, -5.55773f, 409.805f },
    { 381.360f, 1.990680f, 409.805f },
    { 381.112f, 10.08690f, 409.805f },
    { 381.160f, 16.46850f, 409.805f },
    { 381.341f, 24.01510f, 409.805f },
    { 381.353f, 30.73050f, 409.816f },
    { 381.483f, 38.59990f, 409.820f },
    { 381.511f, 46.75620f, 410.225f },
    { 382.294f, -81.4356f, 409.804f },
    { 382.080f, -89.4709f, 409.804f },
    { 381.971f, -98.9515f, 409.804f },
    { 382.025f, -106.660f, 409.804f },
};

const Position OrbitalSupportSP = { 267.936005f, -41.6376f, 409.872009f };

class boss_flame_leviathan : public CreatureScript
{
    public:
        boss_flame_leviathan() : CreatureScript("boss_flame_leviathan") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public BossAI
        {
            creature_script_impl(Creature* creature)
                : BossAI(creature, BOSS_LEVIATHAN)
                , shutout(false)
            { }

            enum
            {
                EVENT_PURSUE                = 1,
                EVENT_MISSILE               = 2,
                EVENT_VENT                  = 3,
                EVENT_SPEED                 = 4,
                EVENT_BATTERING_RAM         = 5,
                EVENT_ANTI_EXPLOIT_EVADE    = 6,

                SPELL_PURSUED               = 62374,
                SPELL_GATHERING_SPEED       = 62375,
                SPELL_BATTERING_RAM         = 62376,
                SPELL_FLAME_VENTS           = 62396,
                SPELL_MISSILE_BARRAGE       = 62400,
                SPELL_SYSTEMS_SHUTDOWN      = 62475,
                SPELL_OVERLOAD_CIRCUIT      = 62399,
                SPELL_START_THE_ENGINE      = 62472,
                SPELL_SEARING_FLAME         = 62402,
                SPELL_SMOKE_TRAIL           = 63575,
                SPELL_ELECTROSHOCK          = 62522,

                SPELL_BUFF_TOWER_OF_STORMS  = 65076,
                SPELL_BUFF_TOWER_OF_FLAMES  = 65075,
                SPELL_BUFF_TOWER_OF_FR0ST   = 65077,
                SPELL_BUFF_TOWER_OF_LIFE    = 64482,

                NPC_MIMIRON_FOCUS_POINT     = 33835,
                NPC_THORIM_TARGET_BEACON    = 33364,
                NPC_MIMIRON_TARGET_BEACON   = 33369,
                NPC_HODIR_TARGET_BEACON     = 33108,
                NPC_FREYA_TARGET_BEACON     = 33366,
                NPC_MECHANOLIFT             = 33214,
                NPC_PYRITE_CONTAINER        = 33218,
                NPC_ORBITAL_SUPPORT         = 34286,
                NPC_TURRET                  = 33139,
                NPC_SEAT                    = 33114,

                ACTION_ENGAGE               = 1,
                ACTION_THORIMS_HAMMER       = 2,
                ACTION_MIMIRONS_INFERNO     = 3,
                ACTION_HODIRS_FURY          = 4,
                ACTION_FREYAS_WARD          = 5,
                ACTION_SHUTDOWN             = 6,
                ACTION_REPAIR_START         = 7,
                ACTION_REPAIR_DONE          = 8,
                ACTION_SAY_PLAYER_ON_BOARD  = 9,

                AREA_FORMATION_GROUNDS      = 4652,

                SAY_AGGRO                   = 0,
                SAY_SLAY                    = 1,
                SAY_DEATH                   = 2,
                SAY_TARGET                  = 3,
                SAY_HARDMODE                = 4,
                SAY_TOWER_NONE              = 5,
                SAY_TOWER_FROST             = 6,
                SAY_TOWER_FLAME             = 7,
                SAY_TOWER_NATURE            = 8,
                SAY_TOWER_STORM             = 9,
                SAY_PLAYER_RIDING           = 10,
                SAY_OVERLOAD                = 11,
                EMOTE_PURSUE                = 12,
                EMOTE_OVERLOAD              = 13,
                EMOTE_REPAIR                = 14,
                EMOTE_HODIRS_FURY           = 15,
                EMOTE_FREYAS_WARD           = 16,
                EMOTE_MIMIRONS_INFERNO      = 17,
                EMOTE_THORIMS_HAMMER        = 18,
            };

            GuidList seatGUID;
            ObjectGuid turretGUID;
            ObjectGuid pursueTargetGUID;
            ObjectGuid orbitalSupportGUID;
            uint8 activeTowersCount;
            uint8 overloadsCount;
            bool shutdown;
            bool shutout;
            bool playerOnBoard;
            bool exploitProtection;

            void InitializeAI() override
            {
                SetCombatMovement(false);

                if (Creature* support = me->SummonCreature(NPC_ORBITAL_SUPPORT, OrbitalSupportSP))
                    orbitalSupportGUID = support->GetGUID();

                if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_LEVIATHAN_ENGAGED)
                {
                    if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED)
                    {
                        if (Creature* support = ObjectAccessor::GetCreature(*me, orbitalSupportGUID))
                        {
                            if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED))
                                support->CastSpell(support, SPELL_BUFF_TOWER_OF_FR0ST, false);

                            if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED))
                                support->CastSpell(support, SPELL_BUFF_TOWER_OF_FLAMES, false);

                            if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED))
                                support->CastSpell(support, SPELL_BUFF_TOWER_OF_LIFE, false);

                            if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED))
                                support->CastSpell(support, SPELL_BUFF_TOWER_OF_STORMS, false);
                        }
                    }

                    me->SetHomePosition(LeviathanEngagePos);
                }
                else
                {
                    me->SetReactState(REACT_PASSIVE);
                    me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_STUNNED);
                }

                EnterEvadeMode();
            }

            void Reset() override
            {
                _Reset();
                activeTowersCount = 0;
                overloadsCount = 0;
                shutdown = false;
                playerOnBoard = false;
                exploitProtection = false;
                pursueTargetGUID.Clear();
                DespawnCreature(turretGUID);
                DespawnCreatureContainer(seatGUID);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(1033113);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_PURSUED);
            }

            void JustReachedHome() override
            {
                if (Creature* turret = me->SummonCreature(NPC_TURRET, *me))
                {
                    turretGUID = turret->GetGUID();
                    turret->EnterVehicle(me, 7);
                }

                static const uint8 seatId[4] = { 2, 3, 0, 1 };

                for (uint8 i = 0; i < RAID_MODE(2, 4); ++i)
                {
                    if (Creature* seat = me->SummonCreature(NPC_SEAT, *me))
                    {
                        seatGUID.push_back(seat->GetGUID());
                        seat->EnterVehicle(me, seatId[i]);
                    }
                }
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                switch (seatId)
                {
                    case 0:
                        passenger->m_movementInfo.transport.pos.Relocate(-6.5529f, 8.9496f, 14.841f, 5.759587f);
                        enterPos.Relocate(-6.5529f, 8.9496f, 14.841f, 5.759587f);
                        break;
                    case 1:
                        passenger->m_movementInfo.transport.pos.Relocate(-6.5529f, -9.0504f, 14.841f, 0.5235991f);
                        enterPos.Relocate(-6.5529f, -9.0504f, 14.841f, 0.5235991f);
                        break;
                    case 2:
                        passenger->m_movementInfo.transport.pos.Relocate(3.6471f, 4.7496f, 16.041f, 3.141593f);
                        enterPos.Relocate(3.6471f, 4.7496f, 16.041f, 3.141593f);
                        break;
                    case 3:
                        passenger->m_movementInfo.transport.pos.Relocate(3.6471f, -4.8504f, 16.041f, 3.141593f);
                        enterPos.Relocate(3.6471f, -4.8504f, 16.041f, 3.141593f);
                        break;
                    case 7:
                        passenger->m_movementInfo.transport.pos.Relocate(-8.352901f, -0.0504f, 16.041f);
                        enterPos.Relocate(-8.352901f, -0.0504f, 16.041f);
                        break;
                }
            }

            void JustSummoned(Creature* summoned) override
            {
                switch (summoned->GetEntry())
                {
                    case NPC_THORIM_TARGET_BEACON:
                    case NPC_MIMIRON_TARGET_BEACON:
                    case NPC_HODIR_TARGET_BEACON:
                    case NPC_FREYA_TARGET_BEACON:
                        summoned->CastSpell(summoned, 40031, false);
                        break;
                    case NPC_MECHANOLIFT:
                    case NPC_PYRITE_CONTAINER:
                        summons.Summon(summoned);
                        return;
                    case NPC_ORBITAL_SUPPORT:
                    case NPC_TURRET:
                    case NPC_SEAT:
                        return;
                }

                summons.Summon(summoned);

                if (me->IsInCombat())
                    summoned->SetInCombatWithZone();
                else
                    summoned->DespawnOrUnsummon();
            }

            uint32 GetData(uint32 type) const override
            {
                switch (type)
                {
                    case TYPE_SHUTOUT:
                        return shutout ? 1 : 0;
                    case TYPE_ORBIT_ACHIEVEMENTS:
                        return activeTowersCount;
                }

                return 0;
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_PURSUED_TARGET)
                {
                    // Remove pursue debuff from old pursue target if new target is different one
                    if (pursueTargetGUID != guid)
                        if (Unit* target = ObjectAccessor::GetCreature(*me, pursueTargetGUID))
                            target->RemoveAura(SPELL_PURSUED);

                    pursueTargetGUID = guid;
                    exploitProtection = false;
                    events.CancelEvent(EVENT_ANTI_EXPLOIT_EVADE);

                    if (Unit* target = ObjectAccessor::GetUnit(*me, pursueTargetGUID))
                    {
                        AttackStart(target);
                        me->GetMotionMaster()->MoveChase(target);

                        if (Player* rider = target->GetCharmerOrOwnerPlayerOrPlayerItself())
                            Talk(EMOTE_PURSUE, rider);
                        else
                            Talk(EMOTE_PURSUE, target);
                    }
                }
            }

            void DoAction(int32 action) override
            {
                switch (action)
                {
                    case ACTION_START_ENCOUNTER:
                        {
                            if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED)
                            {
                                if (Creature* support = ObjectAccessor::GetCreature(*me, orbitalSupportGUID))
                                {
                                    if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED))
                                        support->CastSpell(support, SPELL_BUFF_TOWER_OF_FR0ST, false);

                                    if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED))
                                        support->CastSpell(support, SPELL_BUFF_TOWER_OF_FLAMES, false);

                                    if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED))
                                        support->CastSpell(support, SPELL_BUFF_TOWER_OF_LIFE, false);

                                    if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED))
                                        support->CastSpell(support, SPELL_BUFF_TOWER_OF_STORMS, false);
                                }
                            }

                            me->SetHomePosition(LeviathanEngagePos);
                            me->GetMotionMaster()->MoveSplinePoint(LeviathanEngagePos, 42.f);
                            me->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_NOT_SELECTABLE | UNIT_FLAG_STUNNED);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_ENGAGE), me->m_Events.CalculateTime(11000));
                        }
                        break;
                    case ACTION_PROCESS_ENCOUNTER_SPECIAL:
                        {
                            if (Creature* support = ObjectAccessor::GetCreature(*me, orbitalSupportGUID))
                            {
                                support->RemoveAllAuras();

                                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED))
                                    support->CastSpell(support, SPELL_BUFF_TOWER_OF_FR0ST, false);

                                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED))
                                    support->CastSpell(support, SPELL_BUFF_TOWER_OF_FLAMES, false);

                                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED))
                                    support->CastSpell(support, SPELL_BUFF_TOWER_OF_LIFE, false);

                                if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED))
                                    support->CastSpell(support, SPELL_BUFF_TOWER_OF_STORMS, false);
                            }
                        }
                        break;

                    case ACTION_ENGAGE:
                        {
                            me->SetReactState(REACT_AGGRESSIVE);
                            DoCast(SPELL_PURSUED);

                            if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED
                                && !(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & (DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED
                                | DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED | DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED | DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED)))
                                Talk(SAY_HARDMODE);
                            else
                                Talk(SAY_TOWER_NONE);
                        }
                        break;
                    case ACTION_RELOAD:
                        shutout = false;
                        me->StopMovingAndDisableMovementGenerators();
                        me->RemoveAurasDueToSpell(SPELL_GATHERING_SPEED);
                        pursueTargetGUID.Clear();
                        break;
                    case ACTION_PLAYER_ON_A_BOARD:
                        {
                            if (!playerOnBoard)
                            {
                                playerOnBoard = true;
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SAY_PLAYER_ON_BOARD), me->m_Events.CalculateTime(2000), true, DEFAULT_BASIC_EVENT_ID);
                            }
                        }
                        break;
                    case ACTION_SAY_PLAYER_ON_BOARD:
                        Talk(SAY_PLAYER_RIDING);
                        break;
                    case ACTION_OVERLOAD:
                        {
                            ++overloadsCount;

                            if (overloadsCount == RAID_MODE(2, 4))
                            {
                                overloadsCount = 0;
                                events.Reset();
                                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SHUTDOWN), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                                return;
                            }
                        }
                        break;
                    case ACTION_SHUTDOWN:
                        {
                            if (Unit* target = ObjectAccessor::GetCreature(*me, pursueTargetGUID))
                            {
                                target->RemoveAura(SPELL_PURSUED);
                                pursueTargetGUID.Clear();
                            }

                            Talk(SAY_OVERLOAD);
                            Talk(EMOTE_OVERLOAD);
                            shutdown = true;
                            me->CastStop();
                            me->StopMovingAndDisableMovementGenerators();
                            me->CastSpell(me, SPELL_SYSTEMS_SHUTDOWN, false);
                            me->RemoveAurasDueToSpell(SPELL_OVERLOAD_CIRCUIT);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REPAIR_START), me->m_Events.CalculateTime(4000), true, DEFAULT_BASIC_EVENT_ID);
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REPAIR_DONE), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                        break;
                        case ACTION_REPAIR_START:
                            Talk(EMOTE_REPAIR);
                            break;
                        case ACTION_REPAIR_DONE:
                            {
                                for (auto guid : seatGUID)
                                    if (Creature* seat = ObjectAccessor::GetCreature(*me, guid))
                                        if (seat->IsAIEnabled())
                                            seat->AI()->DoAction(ACTION_REPAIRED);

                                me->RemoveAura(SPELL_SYSTEMS_SHUTDOWN);
                                DoCast(SPELL_PURSUED);
                                shutdown = false;
                                events.ScheduleEvent(EVENT_BATTERING_RAM, 0);
                                events.ScheduleEvent(EVENT_MISSILE, urand(1500, 4000));
                                events.ScheduleEvent(EVENT_SPEED, 15000);
                                events.ScheduleEvent(EVENT_VENT, 20000);
                                events.ScheduleEvent(EVENT_PURSUE, 30000);
                            }
                            break;
                    case ACTION_THORIMS_HAMMER:
                        {
                            Talk(SAY_TOWER_STORM);
                            Talk(EMOTE_THORIMS_HAMMER);

                            uint8 index[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34 };
                            std::random_shuffle(index, index + 35);
                            uint8 count = urand(20, 30);

                            for (uint8 i = 0; i < count; ++i)
                                me->SummonCreature(NPC_THORIM_TARGET_BEACON, ThorimsHammerSP[i]);
                        }
                        break;
                    case ACTION_MIMIRONS_INFERNO:
                        {
                            Talk(SAY_TOWER_FLAME);
                            Talk(EMOTE_MIMIRONS_INFERNO);

                            for (uint8 i = 0; i < 17; ++i)
                                if (Creature* point = me->SummonCreature(NPC_MIMIRON_FOCUS_POINT, MimironFocusPointsASP[i]))
                                    if (point->IsAIEnabled())
                                        point->AI()->SetData(TYPE_MIMIRON_SIDE_ID, DATA_MIMIRON_SIDE_ID_A);

                            for (uint8 i = 0; i < 19; ++i)
                                if (Creature* point = me->SummonCreature(NPC_MIMIRON_FOCUS_POINT, MimironFocusPointsBSP[i]))
                                    if (point->IsAIEnabled())
                                        point->AI()->SetData(TYPE_MIMIRON_SIDE_ID, DATA_MIMIRON_SIDE_ID_B);

                            for (uint8 i = 0; i < 15; ++i)
                                if (Creature* point = me->SummonCreature(NPC_MIMIRON_FOCUS_POINT, MimironFocusPointsCSP[i]))
                                    if (point->IsAIEnabled())
                                        point->AI()->SetData(TYPE_MIMIRON_SIDE_ID, DATA_MIMIRON_SIDE_ID_C);

                            for (uint8 i = 0; i < 19; ++i)
                                if (Creature* point = me->SummonCreature(NPC_MIMIRON_FOCUS_POINT, MimironFocusPointsDSP[i]))
                                    if (point->IsAIEnabled())
                                        point->AI()->SetData(TYPE_MIMIRON_SIDE_ID, DATA_MIMIRON_SIDE_ID_D);

                            me->SummonCreature(NPC_MIMIRON_TARGET_BEACON, InfernoSP);
                        }
                        break;
                    case ACTION_HODIRS_FURY:
                        {
                            Talk(SAY_TOWER_FROST);
                            Talk(EMOTE_HODIRS_FURY);

                            Creature* hodirsFury[2] = {NULL, NULL};

                            for (uint8 i = 0; i < 2; ++i)
                            {
                                float x, y, z;
                                float dist = frand(50.f, 100.f);
                                float angle = frand(0, float(2 * M_PI));
                                x = RoomCenter.GetPositionX() + dist * std::cos(angle);
                                y = RoomCenter.GetPositionY() + dist * std::sin(angle);
                                z = RoomCenter.GetPositionZ();

                                hodirsFury[i] = me->SummonCreature(NPC_HODIR_TARGET_BEACON, x, y, z + 1.5f);
                            }

                            if (hodirsFury[0] && hodirsFury[1] && hodirsFury[0]->IsAIEnabled() && hodirsFury[1]->IsAIEnabled())
                            {
                                hodirsFury[0]->AI()->SetGUID(hodirsFury[1]->GetGUID(), TYPE_HODIRS_FURY_PAIR);
                                hodirsFury[1]->AI()->SetGUID(hodirsFury[0]->GetGUID(), TYPE_HODIRS_FURY_PAIR);
                            }
                        }
                        break;
                    case ACTION_FREYAS_WARD:
                        {
                            Talk(SAY_TOWER_NATURE);
                            Talk(EMOTE_FREYAS_WARD);

                            for (int32 i = 0; i < 4; ++i)
                                me->SummonCreature(NPC_FREYA_TARGET_BEACON, FreyasBeaconSP[i]);
                        }
                        break;
                }
            }

            void SpellHit(Unit* /*caster*/, SpellInfo const* spell) override
            {
                if (spell->Id == SPELL_ELECTROSHOCK)
                    me->InterruptNonMeleeSpells(false);
            }

            void EnterCombat(Unit* who) override
            {
                _EnterCombat();
                Talk(SAY_AGGRO);
                events.ScheduleEvent(EVENT_BATTERING_RAM, 0);
                events.ScheduleEvent(EVENT_MISSILE, urand(1500, 4000));
                events.ScheduleEvent(EVENT_SPEED, 15000);
                events.ScheduleEvent(EVENT_VENT, 20000);
                events.ScheduleEvent(EVENT_PURSUE, 30000);

                for (uint8 i = 0; i < 25; ++i)
                {
                    float x, y, z;
                    float dist = frand(50.f, 100.f);
                    float angle = frand(0, float(2 * M_PI));
                    x = RoomCenter.GetPositionX() + dist * std::cos(angle);
                    y = RoomCenter.GetPositionY() + dist * std::sin(angle);
                    z = RoomCenter.GetPositionZ() + frand(75.f, 125.f);

                    if (Creature* lift = me->SummonCreature(NPC_MECHANOLIFT, x, y, z))
                        lift->GetMotionMaster()->MoveRandom(100.f);
                }

                if (instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_ACTIVATED)
                {
                    if (Creature* support = ObjectAccessor::GetCreature(*me, orbitalSupportGUID))
                    {
                        if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FROST_DESTROYED))
                        {
                            ++activeTowersCount;
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_HODIRS_FURY), me->m_Events.CalculateTime(20000), true, DEFAULT_BASIC_EVENT_ID);
                        }

                        if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_FLAMES_DESTROYED))
                        {
                            ++activeTowersCount;
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_MIMIRONS_INFERNO), me->m_Events.CalculateTime(30000), true, DEFAULT_BASIC_EVENT_ID);
                        }

                        if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_LIFE_DESTROYED))
                        {
                            ++activeTowersCount;
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_FREYAS_WARD), me->m_Events.CalculateTime(40000), true, DEFAULT_BASIC_EVENT_ID);
                        }

                        if (!(instance->GetData(TYPE_ULDUAR_GENERAL_EVENT) & DATA_GENERAL_EVENTS_TOWER_OF_STORMS_DESTROYED))
                        {
                            ++activeTowersCount;
                            me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIMS_HAMMER), me->m_Events.CalculateTime(60000), true, DEFAULT_BASIC_EVENT_ID);
                        }
                    }
                }
            }

            void JustDied(Unit* killer) override
            {
                _JustDied();
                Talk(SAY_DEATH);
                me->m_Events.DeleteEventId(DEFAULT_BASIC_EVENT_ID);
                instance->DoRemoveAurasDueToSpellOnPlayers(1033113);
                instance->DoRemoveAurasDueToSpellOnPlayers(SPELL_PURSUED);

                if (Creature* turret = ObjectAccessor::GetCreature(*me, turretGUID))
                    killer->Kill(turret);

                DespawnCreatureContainer(seatGUID);

                if (activeTowersCount >= 1)
                {
                    me->AddLootMode(LOOT_MODE_HARD_MODE_1);

                    if (Creature* support = ObjectAccessor::GetCreature(*me, orbitalSupportGUID))
                        support->RemoveAllAurasOnEvade();
                }

                if (activeTowersCount >= 2)
                    me->AddLootMode(LOOT_MODE_HARD_MODE_2);

                if (activeTowersCount >= 3)
                    me->AddLootMode(LOOT_MODE_HARD_MODE_3);

                if (activeTowersCount >= 4)
                    me->AddLootMode(LOOT_MODE_HARD_MODE_4);
            }

            bool UpdateVictim()
            {
                if (!me->IsInCombat())
                    return false;

                if (Unit* target = ObjectAccessor::GetUnit(*me, pursueTargetGUID))
                    if (target->GetAreaId() == AREA_FORMATION_GROUNDS && me->CanSeeOrDetect(target, true) &&
                        me->IsValidAttackTarget(target) && target->isInAccessiblePlaceFor(me))
                        return true;

                if (!pursueTargetGUID.IsEmpty())
                {
                    if (Unit* target = ObjectAccessor::GetUnit(*me, pursueTargetGUID))
                        target->RemoveAura(SPELL_PURSUED);

                    pursueTargetGUID.Clear();
                    me->StopMovingAndDisableMovementGenerators();
                }

                if (UpdatePlayerVictim())
                {
                    if (!shutdown)
                    {
                        if (!exploitProtection)
                        {
                            exploitProtection = true;
                            events.ScheduleEvent(EVENT_ANTI_EXPLOIT_EVADE, 5000);
                        }

                        DoCast(SPELL_PURSUED);
                        events.RescheduleEvent(EVENT_PURSUE, 30000);
                    }

                    return true;
                }

                EnterEvadeMode();
                return false;
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim() || !CheckInRoom())
                    return;

                events.Update(diff);

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;

                if (uint32 eventId = events.ExecuteEvent())
                {
                    switch (eventId)
                    {
                        case EVENT_BATTERING_RAM:
                            {
                                if (Unit* target = ObjectAccessor::GetCreature(*me, pursueTargetGUID))
                                    if (me->GetDistance(target) <= 30.f)
                                        DoCast(target, SPELL_BATTERING_RAM);

                                events.ScheduleEvent(EVENT_BATTERING_RAM, 2000);
                            }
                            break;
                        case EVENT_PURSUE:
                            {
                                Talk(SAY_TARGET);
                                DoCast(SPELL_PURSUED);
                                events.ScheduleEvent(EVENT_PURSUE, 30000);
                            }
                            break;
                        case EVENT_MISSILE:
                            DoCast(me, SPELL_MISSILE_BARRAGE, true);
                            events.ScheduleEvent(EVENT_MISSILE, 2000);
                            break;
                        case EVENT_VENT:
                            DoCastAOE(SPELL_FLAME_VENTS);
                            events.ScheduleEvent(EVENT_VENT, 20000);
                            break;
                        case EVENT_SPEED:
                            DoCastAOE(SPELL_GATHERING_SPEED);
                            events.ScheduleEvent(EVENT_SPEED, 15000);
                            break;
                        case EVENT_ANTI_EXPLOIT_EVADE:
                            EnterEvadeMode();
                            break;
                    }
                }
            }
        };
};

class npc_flame_leviathan_seat : public CreatureScript
{
    public:
        npc_flame_leviathan_seat() : CreatureScript("npc_flame_leviathan_seat") { }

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
                ACTION_SUMMON_PASSENGERS    = 1,
                SPELL_PARACHUTE             = 45472,
            };

            ObjectGuid turretGUID;
            ObjectGuid deviceGUID;

            void InitializeAI()
            {
                me->SetReactState(REACT_PASSIVE);
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_SUMMON_PASSENGERS), me->m_Events.CalculateTime(250));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_SUMMON_PASSENGERS:
                        {
                            if (Creature* turret = me->SummonCreature(33142, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1000))
                            {
                                turret->EnterVehicle(me, 1);
                                turretGUID = turret->GetGUID();
                            }

                            if (Creature* device = me->SummonCreature(33143, *me))
                            {
                                device->EnterVehicle(me, 2);
                                deviceGUID = device->GetGUID();
                            }
                        }
                        break;
                    case ACTION_REPAIRED:
                        {
                            if (Creature* turret = me->SummonCreature(33142, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 1000))
                            {
                                turret->EnterVehicle(me, 1);
                                turretGUID = turret->GetGUID();
                            }
                        }
                        break;
                }
            }

            void SummonedCreatureDies(Creature* summoned, Unit* /*who*/) override
            {
                if (summoned->GetEntry() == 33142)
                {
                    turretGUID.Clear();

                    if (Creature* device = ObjectAccessor::GetCreature(*me, deviceGUID))
                        device->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);
                }
            }

            void OnDespawn() override
            {
                DespawnCreature(turretGUID);
                DespawnCreature(deviceGUID);
            }

            void PassengerWillBoard(Unit* passenger, Position& enterPos, int8 seatId)
            {
                if (seatId == 2)
                {
                    passenger->m_movementInfo.transport.pos.Relocate(1.f, 0.f, 0.3f);
                    enterPos.Relocate(1.f, 0.f, 0.3f);
                }
            }

            void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
            {
                if (who->GetTypeId() == TYPEID_PLAYER && seatId == 0)
                {
                    if (apply)
                    {
                        if (Creature* leviathan = me->GetVehicleCreatureBase())
                            leviathan->AI()->DoAction(ACTION_PLAYER_ON_A_BOARD);

                        if (Creature* turret = ObjectAccessor::GetCreature(*me, turretGUID))
                        {
                            turret->setFaction(me->GetVehicleBase()->getFaction());
                            turret->RemoveFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                            if (turret->IsAIEnabled())
                                turret->AI()->AttackStart(who);
                        }

                        me->CastSpell(who, 1033113, true);
                    }
                    else
                    {
                        float angle = me->GetOrientation();
                        float dist = 0.f;

                        switch (me->GetTransSeat())
                        {
                            case 0:
                                dist = 8.f;
                                angle += float(M_PI / 2);
                                break;
                            case 1:
                                dist = 8.f;
                                angle -= float(M_PI / 2);
                                break;
                            case 2:
                                dist = 12.f;
                                angle -= float(M_PI / 1.5f);
                                break;
                            case 3:
                                dist = 12.f;
                                angle += float(M_PI / 1.5f);
                                break;
                        }

                        float x, y, z, o = who->GetOrientation();
                        x = me->GetPositionX() + dist * std::cos(angle);
                        y = me->GetPositionY() + dist * std::sin(angle);
                        z = me->GetPositionZ();

                        if (Creature* leviathan = me->GetVehicleCreatureBase())
                            o = leviathan->GetOrientation();

                        who->setVehicleEjectPos(x, y, z, o);
                        who->m_Events.AddEvent(new DelayEventRemoveAura(who, 1033113), who->m_Events.CalculateTime(15000));
                        who->m_Events.AddEvent(new DelayEventCastSpell(who, SPELL_PARACHUTE, who->GetGUID()), who->m_Events.CalculateTime(50));
                    }
                }
            }
        };
};

class npc_flame_leviathan_defense_turret : public CreatureScript
{
    public:
        npc_flame_leviathan_defense_turret() : CreatureScript("npc_flame_leviathan_defense_turret") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public TurretAI
        {
            creature_script_impl(Creature* creature) : TurretAI(creature) { }

            void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*proto = NULL*/, uint32* logDamage/* = nullptr*/)  override
            {
                if (attacker->GetVehicle() != me->GetVehicle())
                {
                    damage = 0;

                    if (logDamage)
                        *logDamage = damage;
                }
            }
        };
};

class npc_flame_leviathan_overload_device : public CreatureScript
{
    public:
        npc_flame_leviathan_overload_device() : CreatureScript("npc_flame_leviathan_overload_device") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public PassiveAI
        {
            creature_script_impl(Creature* creature) : PassiveAI(creature) { }

            void OnSpellClick(Unit* /*clicker*/, bool& result) override
            {
                me->SetFlag(UNIT_FIELD_FLAGS, UNIT_FLAG_NOT_SELECTABLE);

                if (InstanceScript* instance = me->GetInstanceScript())
                    if (Creature* leviathan = ObjectAccessor::GetCreature(*me, instance->GetGuidData(BOSS_LEVIATHAN)))
                        leviathan->AI()->DoAction(ACTION_OVERLOAD);
            }
        };
};

static void MovePointSmooth(Unit* me, float x, float y, float speed)
{
    // Creature current(start) position
    Movement::Location real_position(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());

    // Current position may differ if creature is moving
    if (!me->movespline->Finalized())
        real_position = me->movespline->ComputePosition();

    Movement::MoveSplineInit init(me);

    float diffDist = 5.f;
    float dist_ = 5.f;
    float angle_ = me->GetAngle(x, y);
    float controllZ_ = me->GetPositionZ() + 5.f;
    float controllMinZ_ = controllZ_;
    float controllMaxZ_ = controllZ_;
    float x_, y_, z_;

    // Total travel distance based on real creature position
    float dx = real_position.x - x;
    float dy = real_position.y - y;

    // dist between 2 last waypoints must be >= 5diffDistf
    float controllDist = sqrt(dx*dx + dy*dy) - diffDist;

    // Fake waypoint for spline system
    G3D::Vector3 fake_vertice(0.f, 0.f, 0.f);
    init.Path().push_back(fake_vertice);

    // Generate intermediate waypoints
    while (dist_ < controllDist)
    {
        x_ = real_position.x + dist_ * std::cos(angle_);
        y_ = real_position.y + dist_ * std::sin(angle_);

        z_ = me->GetMap()->GetHeight(me->GetPhaseMask(), x_, y_, controllZ_ + diffDist);

        dist_ += diffDist;
        controllZ_ = z_;

        if (controllZ_ > controllMaxZ_)
        {
            controllMaxZ_ = controllZ_;
            controllMinZ_ = controllZ_;
        }
        else
        {
            if (controllMaxZ_ - controllMinZ_ > 250.f)
                controllMinZ_ = controllMaxZ_;

            if (controllMinZ_ - controllZ_ > diffDist * 2)
                controllZ_ = controllMinZ_;
            else
                controllMinZ_ = controllZ_;
        }

        G3D::Vector3 vertice(x_, y_, z_ + 1.25f);
        init.Path().push_back(vertice);
    }

    // Add last waypoint
    x_ = x;
    y_ = y;
    z_ = me->GetMap()->GetHeight(me->GetPhaseMask(), x_, y_, controllZ_, true);

    G3D::Vector3 last_vertice(x_, y_, z_ + 1.25f);
    init.Path().push_back(last_vertice);
    init.SetFly();
    init.SetVelocity(5.f);
    init.SetOrientationFixed(true);
    init.Launch();
}

class npc_flame_leviathan_thorims_hammer_targetting_reticle : public CreatureScript
{
    public:
        npc_flame_leviathan_thorims_hammer_targetting_reticle() : CreatureScript("npc_flame_leviathan_thorims_hammer_targetting_reticle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void VehicleInstall(Vehicle* /*vehicle*/, bool install) override
            {
                if (install && me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* hammer = summoner->SummonCreature(33365, *me))
                            hammer->EnterVehicle(me);
            }
        };
};

class npc_flame_leviathan_thorims_hammer : public CreatureScript
{
    public:
        npc_flame_leviathan_thorims_hammer() : CreatureScript("npc_flame_leviathan_thorims_hammer") { }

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
                SPELL_THORIMS_HAMMER    = 62911,

                ACTION_THORIMS_HAMMER   = 1,
                ACTION_DESPAWN          = 2,
            };

            void InitializeAI()
            {
                me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_THORIMS_HAMMER), me->m_Events.CalculateTime(urand(2000, 20000)));
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_THORIMS_HAMMER:
                        me->CastSpell((Unit*)NULL, SPELL_THORIMS_HAMMER, false);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_DESPAWN), me->m_Events.CalculateTime(4000));
                        break;
                    case ACTION_DESPAWN:
                        {
                            if (Creature* vehicle = me->GetVehicleCreatureBase())
                            {
                                vehicle->RemoveAllAurasOnEvade();
                                vehicle->DespawnOrUnsummon(2000);
                            }
                        }
                        break;
                }
            }
        };
};

class npc_flame_leviathan_mimirons_inferno_targetting_reticle : public CreatureScript
{
    public:
        npc_flame_leviathan_mimirons_inferno_targetting_reticle() : CreatureScript("npc_flame_leviathan_mimirons_inferno_targetting_reticle") { }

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
                ACTION_REACHED_SIDE_A   = 1,
                ACTION_REACHED_SIDE_B   = 2,
                ACTION_REACHED_SIDE_C   = 3,
                ACTION_REACHED_SIDE_D   = 4,

                SPELL_TARGET_SEARCH_A   = 63761,
                SPELL_TARGET_SEARCH_B   = 63762,
                SPELL_TARGET_SEARCH_C   = 63763,
                SPELL_TARGET_SEARCH_D   = 63764,
            };

            void InitializeAI()
            {
                me->CastSpell((Unit*)NULL, SPELL_TARGET_SEARCH_A, false);
            }

            void VehicleInstall(Vehicle* /*vehicle*/, bool install) override
            {
                if (install && me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* inferno = summoner->SummonCreature(33370, *me))
                            inferno->EnterVehicle(me);
            }

            void SpellHitTarget(Unit* target, SpellInfo const* spell) override
            {
                switch (spell->Id)
                {
                    case SPELL_TARGET_SEARCH_A:
                        MovePointSmooth(me, target->GetPositionX(), target->GetPositionY(), 5.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_SIDE_A), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case SPELL_TARGET_SEARCH_B:
                        MovePointSmooth(me, target->GetPositionX(), target->GetPositionY(), 5.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_SIDE_B), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case SPELL_TARGET_SEARCH_C:
                        MovePointSmooth(me, target->GetPositionX(), target->GetPositionY(), 5.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_SIDE_C), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                    case SPELL_TARGET_SEARCH_D:
                        MovePointSmooth(me, target->GetPositionX(), target->GetPositionY(), 5.f);
                        me->m_Events.AddEvent(new DelayEventDoAction(me, ACTION_REACHED_SIDE_D), me->m_Events.CalculateTime(me->GetSplineDuration()));
                        break;
                }
            }

            void DoAction(int32 action)
            {
                switch (action)
                {
                    case ACTION_REACHED_SIDE_A:
                        me->CastSpell((Unit*)NULL, SPELL_TARGET_SEARCH_B, false);
                        break;
                    case ACTION_REACHED_SIDE_B:
                        me->CastSpell((Unit*)NULL, SPELL_TARGET_SEARCH_C, false);
                        break;
                    case ACTION_REACHED_SIDE_C:
                        me->CastSpell((Unit*)NULL, SPELL_TARGET_SEARCH_D, false);
                        break;
                    case ACTION_REACHED_SIDE_D:
                        me->CastSpell((Unit*)NULL, SPELL_TARGET_SEARCH_A, false);
                        break;
                }
            }
        };
};

class npc_flame_leviathan_mimirons_inferno : public CreatureScript
{
    public:
        npc_flame_leviathan_mimirons_inferno() : CreatureScript("npc_flame_leviathan_mimirons_inferno") { }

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
            { }

            enum
            {
                EVENT_INFERNO           = 1,

                SPELL_MIMIRONS_INFERNO  = 62909,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_INFERNO, 1000);
            }

            void JustSummonedDynObject(DynamicObject* obj)
            {
                obj->setActive(true);
            }

            void OnDespawn() override
            {
                me->RemoveAllDynObjects();
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_INFERNO)
                {
                    me->CastSpell((Unit*)NULL, SPELL_MIMIRONS_INFERNO, false);
                    events.ScheduleEvent(EVENT_INFERNO, 2500);
                }
            }
        };
};

class npc_flame_leviathan_mimirons_inferno_focus_point : public CreatureScript
{
    public:
        npc_flame_leviathan_mimirons_inferno_focus_point() : CreatureScript("npc_flame_leviathan_mimirons_inferno_focus_point") { }

    private:
        CreatureAI* GetAI(Creature* creature) const
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            uint8 sideId;

            void SetData(uint32 type, uint32 data) override
            {
                if (type == TYPE_MIMIRON_SIDE_ID)
                    sideId = data;
            }

            uint32 GetData(uint32 type) const override
            {
                if (type == TYPE_MIMIRON_SIDE_ID)
                    return sideId;

                return 0;
            }
        };
};

class UlduarVehiclesFilter
{
    public:
        enum
        {
            AREA_FORMATION_GROUNDS = 4652,
        };

        bool operator()(WorldObject* target) const
        {
            //! No players, only vehicles. Pursue is never cast on players.
            Creature* creatureTarget = target->ToCreature();

            if (!creatureTarget)
                return true;

            //! NPC entries must match
            if (creatureTarget->GetEntry() != NPC_SALVAGED_DEMOLISHER
                && creatureTarget->GetEntry() != NPC_SALVAGED_SIEGE_ENGINE
                && creatureTarget->GetEntry() != NPC_SALVAGED_CHOPPER)
                return true;

            //! Entity needs to be in appropriate area
            return target->GetAreaId() != AREA_FORMATION_GROUNDS;
        }
};

class VehicleControlledByPlayerFilter
{
    public:
        bool operator()(WorldObject* target) const
        {
            if (Creature* creatureTarget = target->ToCreature())
            {
                if (Vehicle* vehicle = creatureTarget->GetVehicleKit())
                {
                    bool playerFound = false;

                    for (auto seat : vehicle->Seats)
                        if (seat.second.Passenger.Guid.IsPlayer())
                            playerFound = true;

                    return !playerFound;
                }
            }

            return true;
        }
};

class npc_flame_leviathan_hodirs_fury_targetting_reticle : public CreatureScript
{
    public:
        npc_flame_leviathan_hodirs_fury_targetting_reticle() : CreatureScript("npc_flame_leviathan_hodirs_fury_targetting_reticle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        class FuryFilter
        {
            public:
                FuryFilter(ObjectGuid exceptGUID)
                    : m_exceptGUID(exceptGUID)
                { }

                bool operator()(WorldObject* target) const
                {
                    return target->GetGUID() == m_exceptGUID;
                }

            private:
                ObjectGuid m_exceptGUID;
        };

        class PlayerFilter
        {
            public:
                PlayerFilter() { };

                bool operator()(WorldObject* target) const
                {
                    return target->GetTypeId() != TYPEID_PLAYER;
                }
        };

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature)
                : ScriptedAI(creature)
                , aiming(false)
            { }

            enum
            {
                EVENT_CHASE_VICTIM      = 1,

                SPELL_HODIRS_FURY       = 62533,
            };

            EventMap events;
            ObjectGuid victimGUID;
            ObjectGuid hodirsFuryPairGUID;
            bool aiming;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_CHASE_VICTIM, 0);
            }

            void VehicleInstall(Vehicle* /*vehicle*/, bool install) override
            {
                if (install && me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* fury = summoner->SummonCreature(33212, *me))
                            fury->EnterVehicle(me);
            }

            void SetGUID(ObjectGuid guid, int32 type) override
            {
                if (type == TYPE_HODIRS_FURY_PAIR)
                    hodirsFuryPairGUID = guid;
            }

            ObjectGuid GetGUID(int32 type) const override
            {
                if (type == TYPE_HODIRS_FURY_VICTIM)
                    return victimGUID;

                return ObjectGuid::Empty;
            }

            Unit* GetTarget()
            {
                if (Unit* victim = ObjectAccessor::GetUnit(*me, victimGUID))
                    return victim;

                typedef std::list<Unit*> UnitList;

                UnitList targets;
                Trinity::AnyUnfriendlyUnitInObjectRangeCheck checker(me, me, 50.f);
                Trinity::UnitListSearcher<Trinity::AnyUnfriendlyUnitInObjectRangeCheck> searcher(me, targets, checker);
                Trinity::VisitAllNearbyObjects(me, 50.f, searcher);

                // There are two hodir's furies on the battlefield, don't let both chase same target
                if (Creature* furyPair = ObjectAccessor::GetCreature(*me, hodirsFuryPairGUID))
                    if (furyPair->IsAIEnabled())
                        targets.remove_if(FuryFilter(furyPair->AI()->GetGUID(TYPE_HODIRS_FURY_VICTIM)));

                // Now selection is same as for leviathan pursued spell
                if (!targets.empty())
                {
                    UnitList tempTargetsInitial = targets;
                    targets.remove_if(UlduarVehiclesFilter());

                    if (targets.size() > 1)
                    {
                        // Vehicles selected, now try to remove choppers
                        UnitList tempTargetsVehicles = targets;
                        targets.remove_if(CreatureEntryTargetSelector(NPC_SALVAGED_CHOPPER, true));

                        // Only choppers were in list
                        if (targets.empty())
                        {
                            targets = tempTargetsVehicles;

                            // Now try to select vehicle with player
                            targets.remove_if(VehicleControlledByPlayerFilter());

                            if (targets.empty())
                                targets = tempTargetsVehicles;
                        }
                        else
                        {
                            UnitList tempTargetsNoChoppers = targets;

                            // Now try to select vehicle with player
                            targets.remove_if(VehicleControlledByPlayerFilter());

                            if (targets.empty())
                                targets = tempTargetsNoChoppers;
                        }
                    }
                    else if (targets.empty())
                        targets.swap(tempTargetsInitial);

                    if (Unit* target = Trinity::Containers::SelectRandomContainerElement(targets))
                    {
                        victimGUID = target->GetGUID();
                        return target;
                    }
                }

                return NULL;
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_CHASE_VICTIM)
                {
                    if (Unit* victim = GetTarget())
                    {
                        if (me->GetExactDist2dSq(victim) > 1)
                        {
                            if (aiming)
                                aiming = false;

                            MovePointSmooth(me, victim->GetPositionX(), victim->GetPositionY(), 8.f);
                        }
                        else if (!aiming)
                            aiming = true;
                        else
                        {
                            if (Vehicle* vehicle = me->GetVehicleKit())
                                if (Unit* passenger = vehicle->GetPassenger(0))
                                    passenger->CastSpell((Unit*)NULL, SPELL_HODIRS_FURY, false);

                            aiming = false;
                            victimGUID.Clear();
                            events.RescheduleEvent(EVENT_CHASE_VICTIM, 5000);
                            return;
                        }
                    }

                    events.ScheduleEvent(EVENT_CHASE_VICTIM, 250);
                }
            }
        };
};

class npc_flame_leviathan_freyas_ward_targetting_reticle : public CreatureScript
{
    public:
        npc_flame_leviathan_freyas_ward_targetting_reticle() : CreatureScript("npc_flame_leviathan_freyas_ward_targetting_reticle") { }

    private:
        CreatureAI* GetAI(Creature* creature) const override
        {
            return GetUlduarAI<creature_script_impl>(creature);
        }

        struct creature_script_impl : public ScriptedAI
        {
            creature_script_impl(Creature* creature) : ScriptedAI(creature) { }

            void VehicleInstall(Vehicle* /*vehicle*/, bool install) override
            {
                if (install && me->IsSummon())
                    if (Unit* summoner = me->ToTempSummon()->GetSummoner())
                        if (Creature* ward = summoner->SummonCreature(33367, *me))
                            ward->EnterVehicle(me);
            }
        };
};

class npc_flame_leviathan_freyas_ward : public CreatureScript
{
    public:
        npc_flame_leviathan_freyas_ward() : CreatureScript("npc_flame_leviathan_freyas_ward") { }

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
            { }

            enum
            {
                EVENT_FREYAS_WARD = 1,

                SPELL_FREYAS_WARD = 62906,
            };

            InstanceScript* instance;
            EventMap events;

            void InitializeAI()
            {
                ASSERT(instance);
                events.ScheduleEvent(EVENT_FREYAS_WARD, 2000);
            }

            void UpdateAI(uint32 diff) override
            {
                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_FREYAS_WARD)
                {
                    me->CastSpell((Unit*)NULL, SPELL_FREYAS_WARD, false, NULL, NULL, instance->GetGuidData(BOSS_LEVIATHAN));
                    events.ScheduleEvent(EVENT_FREYAS_WARD, 20000);
                }
            }
        };
};

class npc_flame_leviathan_ward_of_life : public CreatureScript
{
    public:
        npc_flame_leviathan_ward_of_life() : CreatureScript("npc_flame_leviathan_ward_of_life") { }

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
                EVENT_LASH  = 1,

                SPELL_LASH  = 65062,
            };

            EventMap events;

            void InitializeAI()
            {
                events.ScheduleEvent(EVENT_LASH, urand(2500, 5000));
            }

            void UpdateAI(uint32 diff) override
            {
                if (!UpdateVictim())
                    return;

                events.Update(diff);

                if (events.ExecuteEvent() == EVENT_LASH)
                {
                    DoCast(SPELL_LASH);
                    events.ScheduleEvent(EVENT_LASH, urand(3000, 6000));
                }

                DoMeleeAttackIfReady();
            }
        };
};

class achievement_three_car_garage_demolisher : public AchievementCriteriaScript
{
    public:
        achievement_three_car_garage_demolisher() : AchievementCriteriaScript("achievement_three_car_garage_demolisher") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* /*target*/) override
        {
            if (Creature* vehicle = source->GetVehicleCreatureBase())
                return (vehicle->GetEntry() == NPC_SALVAGED_DEMOLISHER);

            return false;
        }
};

class achievement_three_car_garage_chopper : public AchievementCriteriaScript
{
    public:
        achievement_three_car_garage_chopper() : AchievementCriteriaScript("achievement_three_car_garage_chopper") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* /*target*/) override
        {
            if (Creature* vehicle = source->GetVehicleCreatureBase())
                return (vehicle->GetEntry() == NPC_SALVAGED_CHOPPER);

            return false;
        }
};

class achievement_three_car_garage_siege : public AchievementCriteriaScript
{
    public:
        achievement_three_car_garage_siege() : AchievementCriteriaScript("achievement_three_car_garage_siege") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* source, Unit* /*target*/) override
        {
            if (Creature* vehicle = source->GetVehicleCreatureBase())
                return (vehicle->GetEntry() == NPC_SALVAGED_SIEGE_ENGINE);

            return false;
        }
};

class achievement_shutout : public AchievementCriteriaScript
{
    public:
        achievement_shutout() : AchievementCriteriaScript("achievement_shutout") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && target->GetAI()->GetData(TYPE_SHUTOUT));
        }
};

class achievement_unbroken : public AchievementCriteriaScript
{
    public:
        achievement_unbroken() : AchievementCriteriaScript("achievement_unbroken") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            if (target)
                if (InstanceScript* instance = target->GetInstanceScript())
                    return instance->GetData(DATA_UNBROKEN) != 0;

            return false;
        }
};

class achievement_orbital_bombardment : public AchievementCriteriaScript
{
    public:
        achievement_orbital_bombardment() : AchievementCriteriaScript("achievement_orbital_bombardment") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && target->GetAI()->GetData(TYPE_ORBIT_ACHIEVEMENTS) >= 1);
        }
};

class achievement_orbital_devastation : public AchievementCriteriaScript
{
    public:
        achievement_orbital_devastation() : AchievementCriteriaScript("achievement_orbital_devastation") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && target->GetAI()->GetData(TYPE_ORBIT_ACHIEVEMENTS) >= 2);
        }
};

class achievement_nuked_from_orbit : public AchievementCriteriaScript
{
    public:
        achievement_nuked_from_orbit() : AchievementCriteriaScript("achievement_nuked_from_orbit") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && target->GetAI()->GetData(TYPE_ORBIT_ACHIEVEMENTS) >= 3);
        }
};

class achievement_orbit_uary : public AchievementCriteriaScript
{
    public:
        achievement_orbit_uary() : AchievementCriteriaScript("achievement_orbit_uary") { }

    private:
        bool OnCheck(uint32 /*criteriaId*/, uint64 /*miscValue*/, Player* /*source*/, Unit* target) override
        {
            return (target && target->IsAIEnabled() && target->GetAI()->GetData(TYPE_ORBIT_ACHIEVEMENTS) == 4);
        }
};

class spell_flame_leviathan_pursue : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_pursue() : SpellScriptLoader("spell_flame_leviathan_pursue") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

        public:
            spell_script_impl()
                : target(nullptr)
            { }

        private:
            enum
            {
                SPELL_PURSUED = 62374,
            };

            void FilterTargetsInitial(WorldObjectList& targets)
            {
                if (!targets.empty())
                {
                    WorldObjectList tempTargetsInitial = targets;

                    // Do not select old Pursue target if possible
                    targets.remove_if(Trinity::UnitAuraCheck(true, SPELL_PURSUED));

                    if (targets.empty())
                        targets = tempTargetsInitial;

                    targets.remove_if(UlduarVehiclesFilter());

                    if (targets.size() > 1)
                    {
                        // Vehicles selected, now try to remove choppers
                        WorldObjectList tempTargetsVehicles = targets;
                        targets.remove_if(CreatureEntryTargetSelector(NPC_SALVAGED_CHOPPER, true));

                        // Only choppers were in list
                        if (targets.empty())
                        {
                            targets = tempTargetsVehicles;

                            // Now try to select vehicle with player
                            targets.remove_if(VehicleControlledByPlayerFilter());

                            if (targets.empty())
                                targets = tempTargetsVehicles;
                        }
                        else
                        {
                            WorldObjectList tempTargetsNoChoppers = targets;

                            // Now try to select vehicle with player
                            targets.remove_if(VehicleControlledByPlayerFilter());

                            if (targets.empty())
                                targets = tempTargetsNoChoppers;
                        }
                    }
                    else if (targets.empty())
                        targets.swap(tempTargetsInitial);

                    target = Trinity::Containers::SelectRandomContainerElement(targets);
                    FillTargetsSubsequential(targets);
                }
                else
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void FillTargetsSubsequential(WorldObjectList& targets)
            {
                targets.clear();

                if (target)
                    targets.push_back(target);
            }

            void HandleScript(SpellEffIndex /*eff*/)
            {
                Unit* target = GetHitUnit();
                Unit* caster = GetCaster();

                if (target && caster && caster->IsAIEnabled())
                    caster->GetAI()->SetGUID(target->GetGUID(), TYPE_PURSUED_TARGET);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FilterTargetsInitial, EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::FillTargetsSubsequential, EFFECT_1, TARGET_UNIT_SRC_AREA_ENEMY);
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
            }

            WorldObject* target;
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_flame_leviathan_load_into_catapult : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_load_into_catapult() : SpellScriptLoader("spell_flame_leviathan_load_into_catapult") { }

    private:
        class aura_script_impl : public AuraScript
        {
            PrepareAuraScript(aura_script_impl);

            enum
            {
                SPELL_PASSENGER_LOADED = 62340,
            };

            void OnApply(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->CastSpell(target, SPELL_PASSENGER_LOADED, true);
            }

            void OnRemove(AuraEffect const* /*aurEff*/, AuraEffectHandleModes /*mode*/)
            {
                if (Unit* target = GetTarget())
                    target->RemoveAurasDueToSpell(SPELL_PASSENGER_LOADED);
            }

            void Register() override
            {
                OnEffectApply += AuraEffectApplyFn(aura_script_impl::OnApply, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL);
                OnEffectRemove += AuraEffectRemoveFn(aura_script_impl::OnRemove, EFFECT_0, SPELL_AURA_CONTROL_VEHICLE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new aura_script_impl();
        }
};

class spell_flame_leviathan_vehicle_throw_passenger : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_vehicle_throw_passenger() : SpellScriptLoader("spell_flame_leviathan_vehicle_throw_passenger") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            enum
            {
                AREA_FORMATION_GROUNDS = 4652,
            };

            void HandleScript(SpellEffIndex effIndex)
            {
                PreventHitDefaultEffect(effIndex);

                if (Unit* caster = GetCaster())
                {
                    if (Vehicle* vehicle = caster->GetVehicleKit())
                    {
                        float speedXY, speedZ;
                        Unit* const passenger = vehicle->GetPassenger(3);

                        if (passenger && passenger->GetTypeId() == TYPEID_PLAYER && GetTargetSpeedXYZ(speedXY, speedZ))
                        {
                            Position pos = *GetExplTargetDest();
                            Position startPos = *caster;
                            startPos.SetOrientation(startPos.GetAngle(&pos));

                            Unit* leviathan = NULL;
                            Unit* seat = NULL;

                            if (InstanceScript* instance = caster->GetInstanceScript())
                                if (instance->GetBossState(BOSS_LEVIATHAN) == IN_PROGRESS)
                                    leviathan = ObjectAccessor::GetCreature(*caster, instance->GetGuidData(BOSS_LEVIATHAN));

                            if (leviathan && startPos.HasInLine(leviathan, 5.f))
                            {
                                if (Vehicle* lVehicle = leviathan->GetVehicleKit())
                                {
                                    float dist = std::numeric_limits<float>::max();

                                    for (uint8 i = 0; i < 4; ++i)
                                    {
                                        if (Unit* lPassenger = lVehicle->GetPassenger(i))
                                        {
                                            if (Vehicle* sVehicle = lPassenger->GetVehicleKit())
                                            {
                                                float dist_ = startPos.GetExactDistSq(lPassenger);

                                                if (sVehicle->HasEmptySeat(0) && !sVehicle->HasEmptySeat(1) && dist_ < dist)
                                                {
                                                    dist = dist_;
                                                    seat = lPassenger;
                                                    break;
                                                }
                                            }
                                        }
                                    }
                                }
                            }

                            if (seat)
                            {
                                passenger->ExitVehicle();
                                passenger->EnterVehicle(seat, 0);
                            }
                            else if (passenger->GetBaseMap()->GetAreaId(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ()) == AREA_FORMATION_GROUNDS)
                            {
                                passenger->ExitVehicle();
                                passenger->GetMotionMaster()->MoveJump(pos, speedXY, speedZ);
                            }
                            else
                                passenger->ExitVehicle();
                        }
                    }
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_0, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_flame_leviathan_thorims_hammer : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_thorims_hammer() : SpellScriptLoader("spell_flame_leviathan_thorims_hammer") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            void HandleDamageCalc(SpellEffIndex effIndex)
            {
                if (Unit* target = GetHitUnit())
                    SetHitDamage(int32(target->CountPctFromMaxHealth(GetSpellInfo()->Effects[effIndex].CalcValue())));
            }

            void Register() override
            {
                OnEffectHitTarget += SpellEffectFn(spell_script_impl::HandleDamageCalc, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_flame_leviathan_mimirons_inferno_target_search : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_mimirons_inferno_target_search() : SpellScriptLoader("spell_flame_leviathan_mimirons_inferno_target_search") { }

    private:
        class spell_script_impl : public SpellScript
        {
            PrepareSpellScript(spell_script_impl);

            class TypeFilter
            {
                public:
                    TypeFilter(uint8 sideId)
                        : m_sideId(sideId)
                    { }

                    bool operator()(WorldObject* target)
                    {
                        if (Creature* creature = target->ToCreature())
                            if (creature->IsAIEnabled())
                                return creature->AI()->GetData(TYPE_MIMIRON_SIDE_ID) != m_sideId;

                        return true;
                    }

                private:
                    uint8 m_sideId;
            };

            void SelectTarget(WorldObjectList& targets)
            {
                targets.remove_if(TypeFilter(GetSpellInfo()->Effects[EFFECT_0].CalcValue()));

                if (targets.size() > 1)
                    Trinity::Containers::RandomResizeList(targets, 1);
                else if (targets.empty())
                    FinishCast(SPELL_FAILED_NO_VALID_TARGETS);
            }

            void Register() override
            {
                OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_script_impl::SelectTarget, EFFECT_0, TARGET_UNIT_DEST_AREA_ENTRY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

class spell_flame_leviathan_freyas_ward : public SpellScriptLoader
{
    public:
        spell_flame_leviathan_freyas_ward() : SpellScriptLoader("spell_flame_leviathan_freyas_ward") { }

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
                {
                    WorldLocation const* dest = GetHitDest();

                    float x, y, z;
                    dest->GetPosition(x, y, z);

                    for (uint8 i = 0; i < 5; ++i)
                        caster->CastSpell(x, y, z, GetSpellInfo()->Effects[effIndex].CalcValue(), true, NULL, NULL, originalCaster->GetGUID());
                }
            }

            void Register() override
            {
                OnEffectHit += SpellEffectFn(spell_script_impl::HandleScript, EFFECT_1, SPELL_EFFECT_DUMMY);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_script_impl();
        }
};

void AddSC_boss_flame_leviathan()
{
    new boss_flame_leviathan();
    new npc_flame_leviathan_seat();
    new npc_flame_leviathan_defense_turret();
    new npc_flame_leviathan_overload_device();
    new npc_flame_leviathan_thorims_hammer_targetting_reticle();
    new npc_flame_leviathan_thorims_hammer();
    new npc_flame_leviathan_mimirons_inferno_targetting_reticle();
    new npc_flame_leviathan_mimirons_inferno();
    new npc_flame_leviathan_mimirons_inferno_focus_point();
    new npc_flame_leviathan_hodirs_fury_targetting_reticle();
    new npc_flame_leviathan_freyas_ward_targetting_reticle();
    new npc_flame_leviathan_freyas_ward();
    new npc_flame_leviathan_ward_of_life();

    new achievement_three_car_garage_demolisher();
    new achievement_three_car_garage_chopper();
    new achievement_three_car_garage_siege();
    new achievement_shutout();
    new achievement_unbroken();
    new achievement_orbital_bombardment();
    new achievement_orbital_devastation();
    new achievement_nuked_from_orbit();
    new achievement_orbit_uary();

    new spell_flame_leviathan_pursue();
    new spell_flame_leviathan_load_into_catapult();
    new spell_flame_leviathan_vehicle_throw_passenger();
    new spell_flame_leviathan_thorims_hammer();
    new spell_flame_leviathan_mimirons_inferno_target_search();
    new spell_flame_leviathan_freyas_ward();
}
