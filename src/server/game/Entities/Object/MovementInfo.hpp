#ifndef TRINITY_GAME_OBJECT_MOVEMENT_INFO_HPP
#define TRINITY_GAME_OBJECT_MOVEMENT_INFO_HPP

#include "Define.h"
#include "Position.hpp"

#include <bitset>

struct MovementInfo final
{
    struct Bit final
    {
        enum Flag
        {
            MovementFlags,
            MovementFlags2,
            Timestamp,
            Orientation,
            TransportData,
            TransportTime2,
            TransportTime3,
            Pitch,
            FallData,
            FallDirection,
            SplineElevation,

            // Do not forget to update when enum is changed
            Last = SplineElevation
        };
    };

    struct TransportInfo final
    {
        void Reset()
        {
            guid.Clear();
            pos.Relocate(0.0f, 0.0f, 0.0f, 0.0f);
            seat = -1;
            time = 0;
            time2 = 0;
            time3 = 0;
        }

        ObjectGuid guid;
        Position pos;
        int8 seat;
        uint32 time;
        uint32 time2;
        uint32 time3;
    };

    struct JumpInfo final
    {
        void Reset()
        {
            fallTime = 0;
            zspeed = sinAngle = cosAngle = xyspeed = 0.0f;
        }

        uint32 fallTime;
        float zspeed, sinAngle, cosAngle, xyspeed;
    };

    typedef std::bitset<Bit::Last + 1> BitSet;

    MovementInfo()
        : guid()
        , flags()
        , flags2()
        , pos()
        , time()
        , pitch()
        , splineElevation()
    {
        transport.Reset();
        jump.Reset();
    }

    uint32 GetMovementFlags() const
    {
        return flags;
    }

    void SetMovementFlags(uint32 flag)
    {
        flags = flag;
    }

    void AddMovementFlag(uint32 flag)
    {
        flags |= flag;
    }

    void RemoveMovementFlag(uint32 flag)
    {
        flags &= ~flag;
    }

    bool HasMovementFlag(uint32 flag) const
    {
        return flags & flag;
    }

    uint16 GetExtraMovementFlags() const
    {
        return flags2;
    }

    void SetExtraMovementFlags(uint16 flag)
    {
        flags2 = flag;
    }

    void AddExtraMovementFlag(uint16 flag)
    {
        flags2 |= flag;
    }

    void RemoveExtraMovementFlag(uint16 flag)
    {
        flags2 &= ~flag;
    }

    bool HasExtraMovementFlag(uint16 flag) const
    {
        return flags2 & flag;
    }

    void SetFallTime(uint32 time)
    {
        jump.fallTime = time;
    }

    void ResetTransport()
    {
        transport.Reset();
    }

    void ResetJump()
    {
        jump.Reset();
    }

    BitSet bits;

    // common
    ObjectGuid guid;
    uint32 flags;
    uint16 flags2;
    Position pos;
    uint32 time;

    // transport
    TransportInfo transport;

    // swimming/flying
    float pitch;

    // jumping
    JumpInfo jump;

    // spline
    float splineElevation;
};

#endif // TRINITY_GAME_OBJECT_MOVEMENT_INFO_HPP
