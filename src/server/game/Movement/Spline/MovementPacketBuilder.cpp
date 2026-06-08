/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2011 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA
 */

#include "MovementPacketBuilder.h"
#include "MoveSpline.h"
#include "WorldPacket.h"
#include "Unit.h"

#include <G3D/Vector3.h>

namespace Movement
{
    inline void operator << (ByteBuffer& b, const G3D::Vector3& v)
    {
        b << v.x << v.y << v.z;
    }

    inline void operator >> (ByteBuffer& b, G3D::Vector3& v)
    {
        b >> v.x >> v.y >> v.z;
    }

    enum MonsterMoveType
    {
        MonsterMoveNormal       = 0,
        MonsterMoveStop         = 1,
        MonsterMoveFacingSpot   = 2,
        MonsterMoveFacingTarget = 3,
        MonsterMoveFacingAngle  = 4
    };

    void PacketBuilder::WriteCommonMonsterMovePart(const MoveSpline& move_spline, WorldPacket& data)
    {
        MoveSplineFlag splineflags = move_spline.splineflags;

        data << uint8(0);                                       // sets/unsets MOVEMENTFLAG2_UNK7 (0x40)
        data << move_spline.spline.getPoint(move_spline.spline.first());
        data << move_spline.GetId();

        switch (splineflags & MoveSplineFlag::Mask_Final_Facing)
        {
            case MoveSplineFlag::Final_Target:
                data << uint8(MonsterMoveFacingTarget);
                data << move_spline.facing.target;
                break;
            case MoveSplineFlag::Final_Angle:
                data << uint8(MonsterMoveFacingAngle);
                data << move_spline.facing.angle;
                break;
            case MoveSplineFlag::Final_Point:
                data << uint8(MonsterMoveFacingSpot);
                data << move_spline.facing.f.x << move_spline.facing.f.y << move_spline.facing.f.z;
                break;
            default:
                data << uint8(MonsterMoveNormal);
                break;
        }

        // add fake Enter_Cycle flag - needed for client-side cyclic movement (client will erase first spline vertex after first cycle done)
        // Enter_Cycle flag is mandatory for all cyclic pathes on client side
        // This modification doesn't effect server-side flags
        splineflags.enter_cycle = move_spline.isCyclic();

        data << uint32(splineflags & uint32(~MoveSplineFlag::Mask_No_Monster_Move));

        if (splineflags.animation)
        {
            data << splineflags.getAnimationId();
            data << static_cast<int32>(move_spline.effect_start_time);
        }

        data << static_cast<int32>(move_spline.Duration());

        if (splineflags.parabolic)
        {
            data << move_spline.vertical_acceleration;
            data << static_cast<int32>(move_spline.effect_start_time);
        }
    }

    void PacketBuilder::WriteStopMovement(G3D::Vector3 const& pos, uint32 splineId, ByteBuffer& data)
    {
        data << uint8(0);                                       // sets/unsets MOVEMENTFLAG2_UNK7 (0x40)
        data << pos;
        data << splineId;
        data << uint8(MonsterMoveStop);
    }

    void WriteLinearPath(Spline<int32> const& spline, ByteBuffer& data)
    {
        uint32 last_idx = spline.getPointCount() - 3;
        G3D::Vector3 const* real_path = &spline.getPoint(1);

        data << last_idx;
        data << real_path[last_idx];   // destination
        if (last_idx > 1)
        {
            G3D::Vector3 middle = (real_path[0] + real_path[last_idx]) / 2.f;
            G3D::Vector3 offset;
            // first and last points already appended
            for (uint32 i = 1; i < last_idx; ++i)
            {
                offset = middle - real_path[i];
                data.appendPackXYZ(offset.x, offset.y, offset.z);
            }
        }
    }

    void WriteUncompressedPath(Spline<int32> const& spline, ByteBuffer& data)
    {
        uint32 count = spline.getPointCount() - 3;
        data << count;
        data.append<G3D::Vector3>(&spline.getPoint(2), count);
    }

    void WriteUncompressedCyclicPath(Spline<int32> const& spline, ByteBuffer& data, bool enterCycle = false)
    {
        uint32 count = spline.getPointCount() - 3;

        if (enterCycle)
        {
            data << uint32(count);
            data.append<G3D::Vector3>(&spline.getPoint(1), count);
        }
        else
        {
            data << uint32(count + 1);
            data.append<G3D::Vector3>(&spline.getPoint(1), count);
            data << spline.getPoint(1); // fake point, client will erase it from the spline after first cycle done
        }
    }

    void PacketBuilder::WriteMonsterMove(const MoveSpline& move_spline, WorldPacket& data, Unit * unit)
    {
        WriteCommonMonsterMovePart(move_spline, data);

        Spline<int32> const * spline = &move_spline.spline;
        MoveSplineFlag splineflags = move_spline.splineflags;

        Spline<int32> splineCopy;

        if (unit->HasUnitMovementFlag(MOVEMENTFLAG_HOVER))
        {
            if (float offset = unit->GetFloatValue(UNIT_FIELD_HOVERHEIGHT))
            {
                splineCopy = move_spline.spline;
                spline = &splineCopy;

                for (uint32 i = 0; i < splineCopy.getPointCount(); ++i)
                    const_cast<G3D::Vector3&>(splineCopy.getPoint(i)).z += offset;
            }
        }

        if (splineflags & MoveSplineFlag::UncompressedPath)
        {
            if (!splineflags.cyclic)
                WriteUncompressedPath(*spline, data);
            else
                WriteUncompressedCyclicPath(*spline, data, splineflags.enter_cycle);
        }
        else
            WriteLinearPath(*spline, data);
    }

    void PacketBuilder::WriteCreateBits(MoveSpline const& moveSpline, ByteBuffer& data)
    {
        if (!data.WriteBit(!moveSpline.Finalized()))
            return;

        data.WriteBits(uint8(moveSpline.spline.mode()), 2);
        data.WriteBit(moveSpline.splineflags & (MoveSplineFlag::Parabolic | MoveSplineFlag::Animation));
        data.WriteBits(moveSpline.getPath().size(), 22);

        switch (moveSpline.splineflags & MoveSplineFlag::Mask_Final_Facing)
        {
            case MoveSplineFlag::Final_Target:
            {
                ObjectGuid targetGuid(moveSpline.facing.target);
                data.WriteBits(2, 2);
                data.WriteBit(targetGuid.bit(4));
                data.WriteBit(targetGuid.bit(3));
                data.WriteBit(targetGuid.bit(7));
                data.WriteBit(targetGuid.bit(2));
                data.WriteBit(targetGuid.bit(6));
                data.WriteBit(targetGuid.bit(1));
                data.WriteBit(targetGuid.bit(0));
                data.WriteBit(targetGuid.bit(5));
                break;
            }
            case MoveSplineFlag::Final_Angle:
                data.WriteBits(0, 2);
                break;
            case MoveSplineFlag::Final_Point:
                data.WriteBits(1, 2);
                break;
            default:
                data.WriteBits(3, 2);
                break;
        }

        data.WriteBit((moveSpline.splineflags & MoveSplineFlag::Parabolic) && moveSpline.effect_start_time < moveSpline.Duration());
        data.WriteBits(moveSpline.splineflags.raw(), 25);
    }

    void PacketBuilder::WriteCreateData(MoveSpline const& moveSpline, ByteBuffer& data)
    {
        if (!moveSpline.Finalized())
        {
            MoveSplineFlag const& splineFlags = moveSpline.splineflags;

            if ((splineFlags & MoveSplineFlag::Parabolic) && moveSpline.effect_start_time < moveSpline.Duration())
                data << moveSpline.vertical_acceleration;   // added in 3.1

            data << static_cast<int32>(moveSpline.timePassed());

            if (splineFlags.final_angle)
                data << moveSpline.facing.angle;
            else if (splineFlags.final_target)
            {
                ObjectGuid facingGuid(moveSpline.facing.target);
                data.WriteByteSeq(facingGuid.bit(5));
                data.WriteByteSeq(facingGuid.bit(3));
                data.WriteByteSeq(facingGuid.bit(7));
                data.WriteByteSeq(facingGuid.bit(1));
                data.WriteByteSeq(facingGuid.bit(6));
                data.WriteByteSeq(facingGuid.bit(4));
                data.WriteByteSeq(facingGuid.bit(2));
                data.WriteByteSeq(facingGuid.bit(0));
            }

            for (size_t i = 0; i < moveSpline.getPath().size(); ++i)
            {
                data << float(moveSpline.getPath()[i].z);
                data << float(moveSpline.getPath()[i].x);
                data << float(moveSpline.getPath()[i].y);
            }

            if (splineFlags.final_point)
                data << moveSpline.facing.f.x << moveSpline.facing.f.z << moveSpline.facing.f.y;

            data << float(1.f);                             // splineInfo.duration_mod_next; added in 3.1
            data << static_cast<int32>(moveSpline.Duration());
            if (splineFlags & (MoveSplineFlag::Parabolic | MoveSplineFlag::Animation))
                data << static_cast<int32>(moveSpline.effect_start_time);       // added in 3.1

            data << float(1.f);                             // splineInfo.duration_mod; added in 3.1
        }

        if (!moveSpline.isCyclic())
        {
            G3D::Vector3 const &dest = moveSpline.FinalDestination();
            data << float(dest.z);
            data << float(dest.x);
            data << float(dest.y);
        }
        else
            data << G3D::Vector3::zero();

        data << moveSpline.GetId();
    }
}
