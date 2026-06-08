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

#ifndef TRINITY_POINTMOVEMENTGENERATOR_H
#define TRINITY_POINTMOVEMENTGENERATOR_H

#include "MovementGenerator.h"
#include "FollowerReference.h"
#include "PathGenerator.h"

template<class T>
class PointMovementGenerator : public MovementGeneratorMedium< T, PointMovementGenerator<T> >
{
    public:
        PointMovementGenerator(uint32 id, float x, float y, float z,
                                bool generatePath, float speed = 0.0f, uint64 targetGuid = 0) :
            i_id(id), i_pathGen(NULL), i_x(x), i_y(y), i_z(z), i_speed(speed),
            i_generatePath(generatePath), i_recalculateSpeed(false),
            i_totalDistanceToTarget(0.0f), i_chargeRecalculationCount(0),
            i_targetGuid(targetGuid)
        { }

        PointMovementGenerator(uint32 id, PathGenerator const &pathGen,
                                float speed = 0.0f, uint64 targetGuid = 0) :
            i_id(id), i_pathGen(&pathGen), i_x(pathGen.GetActualEndPosition().x),
            i_y(pathGen.GetActualEndPosition().y),
            i_z(pathGen.GetActualEndPosition().z), i_speed(speed),
            i_generatePath(false), i_recalculateSpeed(false),
            i_totalDistanceToTarget(0.0f), i_chargeRecalculationCount(0),
            i_targetGuid(targetGuid)
        { }

        void DoInitialize(T*);
        void DoFinalize(T*);
        void DoReset(T*);
        bool DoUpdate(T*, uint32);

        void MovementInform(T*);

        void unitSpeedChanged() { i_recalculateSpeed = true; }

        MovementGeneratorType GetMovementGeneratorType() { return POINT_MOTION_TYPE; }

        void GetDestination(float& x, float& y, float& z) const { x = i_x; y = i_y; z = i_z; }
    private:
        uint32 i_id;
        PathGenerator const *i_pathGen;
        float i_x, i_y, i_z;
        float i_speed;
        bool i_generatePath;
        bool i_recalculateSpeed;
        float i_totalDistanceToTarget;
        uint32 i_chargeRecalculationCount;
        ObjectGuid i_targetGuid;
};

class AssistanceMovementGenerator : public PointMovementGenerator<Creature>
{
    public:
        AssistanceMovementGenerator(float _x, float _y, float _z) :
            PointMovementGenerator<Creature>(0, _x, _y, _z, true) { }

        MovementGeneratorType GetMovementGeneratorType() { return ASSISTANCE_MOTION_TYPE; }
        void Finalize(Unit*);
};

// Does almost nothing - just doesn't allows previous movegen interrupt current effect.
class EffectMovementGenerator : public MovementGenerator
{
    public:
        explicit EffectMovementGenerator(uint32 Id) : m_Id(Id), m_timer(250) { }
        void Initialize(Unit*) { }
        void Finalize(Unit*);
        void Reset(Unit*) { }
        bool Update(Unit*, uint32);
        MovementGeneratorType GetMovementGeneratorType() { return EFFECT_MOTION_TYPE; }
    private:
        uint32 m_Id;
        uint32 m_timer;
};

#endif
