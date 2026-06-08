/*
* Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
* Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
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

#ifndef _MOVEMENT_STRUCTURES_H
#define _MOVEMENT_STRUCTURES_H

#include "OpcodesEnum.h"
#include "ObjectGuid.h"

class ByteBuffer;
class Unit;

enum MovementStatusElements
{
    MSEHasGuidByte0,
    MSEHasGuidByte1,
    MSEHasGuidByte2,
    MSEHasGuidByte3,
    MSEHasGuidByte4,
    MSEHasGuidByte5,
    MSEHasGuidByte6,
    MSEHasGuidByte7,
    MSEHasMovementFlags,
    MSEHasMovementFlags2,
    MSEHasTimestamp,
    MSEHasOrientation,
    MSEHasTransportData,
    MSEHasTransportGuidByte0,
    MSEHasTransportGuidByte1,
    MSEHasTransportGuidByte2,
    MSEHasTransportGuidByte3,
    MSEHasTransportGuidByte4,
    MSEHasTransportGuidByte5,
    MSEHasTransportGuidByte6,
    MSEHasTransportGuidByte7,
    MSEHasTransportTime2,
    MSEHasTransportTime3,
    MSEHasPitch,
    MSEHasFallData,
    MSEHasFallDirection,
    MSEHasSplineElevation,
    MSEHasSpline,

    MSEGuidByte0,
    MSEGuidByte1,
    MSEGuidByte2,
    MSEGuidByte3,
    MSEGuidByte4,
    MSEGuidByte5,
    MSEGuidByte6,
    MSEGuidByte7,
    MSEMovementFlags,
    MSEMovementFlags2,
    MSETimestamp,
    MSEPositionX,
    MSEPositionY,
    MSEPositionZ,
    MSEOrientation,
    MSETransportGuidByte0,
    MSETransportGuidByte1,
    MSETransportGuidByte2,
    MSETransportGuidByte3,
    MSETransportGuidByte4,
    MSETransportGuidByte5,
    MSETransportGuidByte6,
    MSETransportGuidByte7,
    MSETransportPositionX,
    MSETransportPositionY,
    MSETransportPositionZ,
    MSETransportOrientation,
    MSETransportSeat,
    MSETransportTime,
    MSETransportTime2,
    MSETransportTime3,
    MSEPitch,
    MSEFallTime,
    MSEFallVerticalSpeed,
    MSEFallCosAngle,
    MSEFallSinAngle,
    MSEFallHorizontalSpeed,
    MSESplineElevation,

    MSECounter,

    // Special
    MSEZeroBit,         // writes bit value 1 or skips read bit
    MSEOneBit,          // writes bit value 0 or skips read bit
    MSEEnd,             // marks end of parsing
    MSEExtraElement,    // Used to signalize reading into ExtraMovementStatusElement, element sequence inside it is declared as separate array
                        // Allowed internal elements are: GUID markers (not transport), MSEExtraFloat, MSEExtraInt8
    MSEExtraFloat,
    MSEExtraInt8,
};

extern MovementStatusElements const CastSpellEmbeddedMovement[];
extern MovementStatusElements const ChangeSeatsOnControlledVehicle[];
extern MovementStatusElements const DismissControlledVehicle[];
extern MovementStatusElements const ForceMoveRootAck[];
extern MovementStatusElements const ForceMoveUnrootAck[];
extern MovementStatusElements const MoveChngTransport[];
extern MovementStatusElements const MoveFeatherFall[];
extern MovementStatusElements const MoveGravityDisable[];
extern MovementStatusElements const MoveGravityEnable[];
extern MovementStatusElements const MoveLandWalk[];
extern MovementStatusElements const MoveNormalFall[];
extern MovementStatusElements const MoveNotActiveMover[];
extern MovementStatusElements const MoveRoot[];
extern MovementStatusElements const MoveSetCanFly[];
extern MovementStatusElements const MoveSetCollisionHeight[];
extern MovementStatusElements const MoveSetFlightBackSpeed[];
extern MovementStatusElements const MoveSetFlightSpeed[];
extern MovementStatusElements const MoveSetHover[];
extern MovementStatusElements const MoveSetPitchRate[];
extern MovementStatusElements const MoveSetRunBackSpeed[];
extern MovementStatusElements const MoveSetRunSpeed[];
extern MovementStatusElements const MoveSetSwimBackSpeed[];
extern MovementStatusElements const MoveSetSwimSpeed[];
extern MovementStatusElements const MoveSetTurnRate[];
extern MovementStatusElements const MoveSetWalkSpeed[];
extern MovementStatusElements const MoveSplineDone[];
extern MovementStatusElements const MoveUnroot[];
extern MovementStatusElements const MoveUnsetCanFly[];
extern MovementStatusElements const MoveUnsetHover[];
extern MovementStatusElements const MoveUpdateTeleport[];
extern MovementStatusElements const MoveWaterWalk[];
extern MovementStatusElements const MovementFallLand[];
extern MovementStatusElements const MovementFallReset[];
extern MovementStatusElements const MovementFeatherFallAck[];
extern MovementStatusElements const MovementForceFlightSpeedChangeAck[];
extern MovementStatusElements const MovementForceRunBackSpeedChangeAck[];
extern MovementStatusElements const MovementForceRunSpeedChangeAck[];
extern MovementStatusElements const MovementForceSwimSpeedChangeAck[];
extern MovementStatusElements const MovementForceWalkSpeedChangeAck[];
extern MovementStatusElements const MovementGravityDisableAck[];
extern MovementStatusElements const MovementGravityEnableAck[];
extern MovementStatusElements const MovementHeartBeat[];
extern MovementStatusElements const MovementHoverAck[];
extern MovementStatusElements const MovementJump[];
extern MovementStatusElements const MovementKnockBackAck[];
extern MovementStatusElements const MovementSetCanFlyAck[];
extern MovementStatusElements const MovementSetCanFly[];
extern MovementStatusElements const MovementSetCanTransitionBetweenSwimAndFlyAck[];
extern MovementStatusElements const MovementSetCollisionHeightAck[];
extern MovementStatusElements const MovementSetFacing[];
extern MovementStatusElements const MovementSetPitch[];
extern MovementStatusElements const MovementSetRunMode[];
extern MovementStatusElements const MovementSetWalkMode[];
extern MovementStatusElements const MovementStartAscend[];
extern MovementStatusElements const MovementStartBackward[];
extern MovementStatusElements const MovementStartDescend[];
extern MovementStatusElements const MovementStartForward[];
extern MovementStatusElements const MovementStartPitchDown[];
extern MovementStatusElements const MovementStartPitchUp[];
extern MovementStatusElements const MovementStartStrafeLeft[];
extern MovementStatusElements const MovementStartStrafeRight[];
extern MovementStatusElements const MovementStartSwim[];
extern MovementStatusElements const MovementStartTurnLeft[];
extern MovementStatusElements const MovementStartTurnRight[];
extern MovementStatusElements const MovementStopAscend[];
extern MovementStatusElements const MovementStopPitch[];
extern MovementStatusElements const MovementStopStrafe[];
extern MovementStatusElements const MovementStopSwim[];
extern MovementStatusElements const MovementStopTurn[];
extern MovementStatusElements const MovementStop[];
extern MovementStatusElements const MovementUpdateCollisionHeight[];
extern MovementStatusElements const MovementUpdateFlightSpeed[];
extern MovementStatusElements const MovementUpdateKnockBack[];
extern MovementStatusElements const MovementUpdateRunBackSpeed[];
extern MovementStatusElements const MovementUpdateRunSpeed[];
extern MovementStatusElements const MovementUpdateSwimSpeed[];
extern MovementStatusElements const MovementUpdateWalkSpeed[];
extern MovementStatusElements const MovementWaterWalkAck[];
extern MovementStatusElements const PlayerMove[];
extern MovementStatusElements const SplineMoveGravityDisable[];
extern MovementStatusElements const SplineMoveGravityEnable[];
extern MovementStatusElements const SplineMoveRoot[];
extern MovementStatusElements const SplineMoveSetCanTransitionBetweenSwimAndFly[];
extern MovementStatusElements const SplineMoveSetFeatherFall[];
extern MovementStatusElements const SplineMoveSetFlightBackSpeed[];
extern MovementStatusElements const SplineMoveSetFlightSpeed[];
extern MovementStatusElements const SplineMoveSetFlying[];
extern MovementStatusElements const SplineMoveSetHover[];
extern MovementStatusElements const SplineMoveSetLandWalk[];
extern MovementStatusElements const SplineMoveSetNormalFall[];
extern MovementStatusElements const SplineMoveSetPitchRate[];
extern MovementStatusElements const SplineMoveSetRunBackSpeed[];
extern MovementStatusElements const SplineMoveSetRunMode[];
extern MovementStatusElements const SplineMoveSetRunSpeed[];
extern MovementStatusElements const SplineMoveSetSwimBackSpeed[];
extern MovementStatusElements const SplineMoveSetSwimSpeed[];
extern MovementStatusElements const SplineMoveSetTurnRate[];
extern MovementStatusElements const SplineMoveSetWalkMode[];
extern MovementStatusElements const SplineMoveSetWalkSpeed[];
extern MovementStatusElements const SplineMoveSetWaterWalk[];
extern MovementStatusElements const SplineMoveStartSwim[];
extern MovementStatusElements const SplineMoveStopSwim[];
extern MovementStatusElements const SplineMoveUnroot[];
extern MovementStatusElements const SplineMoveUnsetCanTransitionBetweenSwimAndFly[];
extern MovementStatusElements const SplineMoveUnsetFlying[];
extern MovementStatusElements const SplineMoveUnsetHover[];

namespace Movement
{
    class PacketSender;

    class ExtraMovementStatusElement
    {
        friend class PacketSender;

    public:
        ExtraMovementStatusElement(MovementStatusElements const* elements) : _elements(elements), _index(0) { }

        void ReadNextElement(ByteBuffer& packet);
        void WriteNextElement(ByteBuffer& packet);

        struct
        {
            ObjectGuid guid;
            float floatData;
            int8  byteData;
        } Data;

    protected:
        void ResetIndex() { _index = 0; }

    private:
        MovementStatusElements const* _elements;
        uint32 _index;
    };

    class PacketSender
    {
    public:
        PacketSender(Unit* unit, Opcodes serverControl, Opcodes playerControl, Opcodes broadcast = SMSG_MOVE_UPDATE, ExtraMovementStatusElement* extras = NULL, bool resetIndex = true);

        void Send() const;

    private:
        ExtraMovementStatusElement* _extraElements;
        Unit* _unit;
        Opcodes _selfOpcode;
        Opcodes _broadcast;
        bool _resetIndex;
    };

    bool PrintInvalidSequenceElement(MovementStatusElements element, char const* function);
}

inline MovementStatusElements const* GetMovementStatusElementsSequence(Opcodes opcode)
{
    switch (opcode)
    {
        case MSG_MOVE_FALL_LAND:
            return MovementFallLand;
        case MSG_MOVE_HEARTBEAT:
            return MovementHeartBeat;
        case MSG_MOVE_JUMP:
            return MovementJump;
        case MSG_MOVE_SET_FACING:
            return MovementSetFacing;
        case MSG_MOVE_SET_PITCH:
            return MovementSetPitch;
        case MSG_MOVE_START_ASCEND:
            return MovementStartAscend;
        case MSG_MOVE_START_BACKWARD:
            return MovementStartBackward;
        case MSG_MOVE_START_DESCEND:
            return MovementStartDescend;
        case MSG_MOVE_START_FORWARD:
            return MovementStartForward;
        case MSG_MOVE_START_PITCH_DOWN:
            return MovementStartPitchDown;
        case MSG_MOVE_START_PITCH_UP:
            return MovementStartPitchUp;
        case MSG_MOVE_START_STRAFE_LEFT:
            return MovementStartStrafeLeft;
        case MSG_MOVE_START_STRAFE_RIGHT:
            return MovementStartStrafeRight;
        case MSG_MOVE_START_SWIM:
            return MovementStartSwim;
        case MSG_MOVE_START_TURN_LEFT:
            return MovementStartTurnLeft;
        case MSG_MOVE_START_TURN_RIGHT:
            return MovementStartTurnRight;
        case MSG_MOVE_STOP:
            return MovementStop;
        case MSG_MOVE_STOP_ASCEND:
            return MovementStopAscend;
        case MSG_MOVE_STOP_PITCH:
            return MovementStopPitch;
        case MSG_MOVE_STOP_STRAFE:
            return MovementStopStrafe;
        case MSG_MOVE_STOP_SWIM:
            return MovementStopSwim;
        case MSG_MOVE_STOP_TURN:
            return MovementStopTurn;
        case SMSG_MOVE_UPDATE:
            return PlayerMove;
        case CMSG_MOVE_CHNG_TRANSPORT:
            return MoveChngTransport;
        case CMSG_MOVE_SPLINE_DONE:
            return MoveSplineDone;
        case CMSG_MOVE_NOT_ACTIVE_MOVER:
            return MoveNotActiveMover;
        case CMSG_DISMISS_CONTROLLED_VEHICLE:
            return DismissControlledVehicle;
        case SMSG_MOVE_UPDATE_TELEPORT:
            return MoveUpdateTeleport;
        case CMSG_FORCE_MOVE_ROOT_ACK:
            return ForceMoveRootAck;
        case CMSG_FORCE_MOVE_UNROOT_ACK:
            return ForceMoveUnrootAck;
        case CMSG_MOVE_FALL_RESET:
            return MovementFallReset;
        case CMSG_MOVE_FEATHER_FALL_ACK:
            return MovementFeatherFallAck;
        case CMSG_MOVE_FORCE_FLIGHT_SPEED_CHANGE_ACK:
            return MovementForceFlightSpeedChangeAck;
        case CMSG_MOVE_FORCE_RUN_BACK_SPEED_CHANGE_ACK:
            return MovementForceRunBackSpeedChangeAck;
        case CMSG_MOVE_FORCE_RUN_SPEED_CHANGE_ACK:
            return MovementForceRunSpeedChangeAck;
        case CMSG_MOVE_FORCE_SWIM_SPEED_CHANGE_ACK:
            return MovementForceSwimSpeedChangeAck;
        case CMSG_MOVE_FORCE_WALK_SPEED_CHANGE_ACK:
            return MovementForceWalkSpeedChangeAck;
        case CMSG_MOVE_GRAVITY_DISABLE_ACK:
            return MovementGravityDisableAck;
        case CMSG_MOVE_GRAVITY_ENABLE_ACK:
            return MovementGravityEnableAck;
        case CMSG_MOVE_HOVER_ACK:
            return MovementHoverAck;
        case CMSG_MOVE_KNOCK_BACK_ACK:
            return MovementKnockBackAck;
        case CMSG_MOVE_SET_CAN_FLY:
            return MovementSetCanFly;
        case CMSG_MOVE_SET_CAN_FLY_ACK:
            return MovementSetCanFlyAck;
        case CMSG_MOVE_SET_CAN_TRANSITION_BETWEEN_SWIM_AND_FLY_ACK:
            return MovementSetCanTransitionBetweenSwimAndFlyAck;
        case SMSG_MOVE_SET_COLLISION_HEIGHT:
            return MoveSetCollisionHeight;
        case CMSG_MOVE_SET_COLLISION_HEIGHT_ACK:
            return MovementSetCollisionHeightAck;
        case SMSG_MOVE_UPDATE_COLLISION_HEIGHT:
            return MovementUpdateCollisionHeight;
        case CMSG_MOVE_WATER_WALK_ACK:
            return MovementWaterWalkAck;
        case MSG_MOVE_SET_RUN_MODE:
            return MovementSetRunMode;
        case MSG_MOVE_SET_WALK_MODE:
            return MovementSetWalkMode;
        case SMSG_MOVE_UPDATE_FLIGHT_SPEED:
            return MovementUpdateFlightSpeed;
        case SMSG_MOVE_UPDATE_RUN_SPEED:
            return MovementUpdateRunSpeed;
        case SMSG_MOVE_UPDATE_KNOCK_BACK:
            return MovementUpdateKnockBack;
        case SMSG_MOVE_UPDATE_RUN_BACK_SPEED:
            return MovementUpdateRunBackSpeed;
        case SMSG_MOVE_UPDATE_SWIM_SPEED:
            return MovementUpdateSwimSpeed;
        case SMSG_MOVE_UPDATE_WALK_SPEED:
            return MovementUpdateWalkSpeed;
        case SMSG_SPLINE_MOVE_SET_WALK_SPEED:
            return SplineMoveSetWalkSpeed;
        case SMSG_SPLINE_MOVE_SET_RUN_SPEED:
            return SplineMoveSetRunSpeed;
        case SMSG_SPLINE_MOVE_SET_RUN_BACK_SPEED:
            return SplineMoveSetRunBackSpeed;
        case SMSG_SPLINE_MOVE_SET_SWIM_SPEED:
            return SplineMoveSetSwimSpeed;
        case SMSG_SPLINE_MOVE_SET_SWIM_BACK_SPEED:
            return SplineMoveSetSwimBackSpeed;
        case SMSG_SPLINE_MOVE_SET_TURN_RATE:
            return SplineMoveSetTurnRate;
        case SMSG_SPLINE_MOVE_SET_FLIGHT_SPEED:
            return SplineMoveSetFlightSpeed;
        case SMSG_SPLINE_MOVE_SET_FLIGHT_BACK_SPEED:
            return SplineMoveSetFlightBackSpeed;
        case SMSG_SPLINE_MOVE_SET_PITCH_RATE:
            return SplineMoveSetPitchRate;
        case SMSG_MOVE_SET_WALK_SPEED:
            return MoveSetWalkSpeed;
        case SMSG_MOVE_SET_RUN_SPEED:
            return MoveSetRunSpeed;
        case SMSG_MOVE_SET_RUN_BACK_SPEED:
            return MoveSetRunBackSpeed;
        case SMSG_MOVE_SET_SWIM_SPEED:
            return MoveSetSwimSpeed;
        case SMSG_MOVE_SET_SWIM_BACK_SPEED:
            return MoveSetSwimBackSpeed;
        case SMSG_MOVE_SET_TURN_RATE:
            return MoveSetTurnRate;
        case SMSG_MOVE_SET_FLIGHT_SPEED:
            return MoveSetFlightSpeed;
        case SMSG_MOVE_SET_FLIGHT_BACK_SPEED:
            return MoveSetFlightBackSpeed;
        case SMSG_MOVE_SET_PITCH_RATE:
            return MoveSetPitchRate;
        case SMSG_SPLINE_MOVE_SET_WALK_MODE:
            return SplineMoveSetWalkMode;
        case SMSG_SPLINE_MOVE_SET_RUN_MODE:
            return SplineMoveSetRunMode;
        case SMSG_SPLINE_MOVE_GRAVITY_DISABLE:
            return SplineMoveGravityDisable;
        case SMSG_SPLINE_MOVE_GRAVITY_ENABLE:
            return SplineMoveGravityEnable;
        case SMSG_SPLINE_MOVE_SET_HOVER:
            return SplineMoveSetHover;
        case SMSG_SPLINE_MOVE_UNSET_HOVER:
            return SplineMoveUnsetHover;
        case SMSG_SPLINE_MOVE_START_SWIM:
            return SplineMoveStartSwim;
        case SMSG_SPLINE_MOVE_STOP_SWIM:
            return SplineMoveStopSwim;
        case SMSG_SPLINE_MOVE_SET_FLYING:
            return SplineMoveSetFlying;
        case SMSG_SPLINE_MOVE_UNSET_FLYING:
            return SplineMoveUnsetFlying;
        case SMSG_SPLINE_MOVE_SET_WATER_WALK:
            return SplineMoveSetWaterWalk;
        case SMSG_SPLINE_MOVE_SET_LAND_WALK:
            return SplineMoveSetLandWalk;
        case SMSG_SPLINE_MOVE_SET_FEATHER_FALL:
            return SplineMoveSetFeatherFall;
        case SMSG_SPLINE_MOVE_SET_NORMAL_FALL:
            return SplineMoveSetNormalFall;
        case SMSG_SPLINE_MOVE_ROOT:
            return SplineMoveRoot;
        case SMSG_SPLINE_MOVE_UNROOT:
            return SplineMoveUnroot;
        case SMSG_MOVE_SET_CAN_FLY:
            return MoveSetCanFly;
        case SMSG_MOVE_UNSET_CAN_FLY:
            return MoveUnsetCanFly;
        case SMSG_MOVE_SET_HOVER:
            return MoveSetHover;
        case SMSG_MOVE_UNSET_HOVER:
            return MoveUnsetHover;
        case SMSG_MOVE_WATER_WALK:
            return MoveWaterWalk;
        case SMSG_MOVE_LAND_WALK:
            return MoveLandWalk;
        case SMSG_MOVE_FEATHER_FALL:
            return MoveFeatherFall;
        case SMSG_MOVE_NORMAL_FALL:
            return MoveNormalFall;
        case SMSG_MOVE_ROOT:
            return MoveRoot;
        case SMSG_MOVE_UNROOT:
            return MoveUnroot;
        case CMSG_CHANGE_SEATS_ON_CONTROLLED_VEHICLE:
            return ChangeSeatsOnControlledVehicle;
        case CMSG_CAST_SPELL:
        case CMSG_PET_CAST_SPELL:
        case CMSG_USE_ITEM:
            return CastSpellEmbeddedMovement;
        case SMSG_MOVE_GRAVITY_DISABLE:
            return MoveGravityDisable;
        case SMSG_MOVE_GRAVITY_ENABLE:
            return MoveGravityEnable;
        case SMSG_MOVE_SET_CAN_TRANSITION_BETWEEN_SWIM_AND_FLY:
            return SplineMoveSetCanTransitionBetweenSwimAndFly;
        case SMSG_MOVE_UNSET_CAN_TRANSITION_BETWEEN_SWIM_AND_FLY:
            return SplineMoveUnsetCanTransitionBetweenSwimAndFly;
        // have sniffs but missing structure
//      case SMSG_MOVE_UPDATE_FLIGHT_BACK_SPEED:
        // missing sniffs and structure
//      case SMSG_MOVE_UPDATE_PITCH_RATE:
//      case SMSG_MOVE_UPDATE_SWIM_BACK_SPEED:
//        case SMSG_MOVE_UPDATE_TURN_RATE:
        default:
            return NULL;
    }
}

#endif
