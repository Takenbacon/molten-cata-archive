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

#ifndef TRINITY_RANDOMMOTIONGENERATOR_H
#define TRINITY_RANDOMMOTIONGENERATOR_H

#include "MovementGenerator.h"

namespace RMG
{
    inline void GenerateRandomCoordsFromHomePosition(Creature* creature, float wander_distance, float & destX, float & destY, float & destZ)
    {
        float respX, respY, respZ, respO, travelDistZ;
        creature->GetHomePosition(respX, respY, respZ, respO);
        Map const* map = creature->GetMap();

        // For 2D/3D system selection
        //bool is_land_ok  = creature.CanWalk();                // not used?
        //bool is_water_ok = creature.CanSwim();                // not used?
        bool is_air_ok = creature->CanFly();

        const float angle = float(rand_norm()) * static_cast<float>(M_PI*2.0f);
        const float range = float(rand_norm()) * wander_distance;
        const float distanceX = range * std::cos(angle);
        const float distanceY = range * std::sin(angle);

        destX = respX + distanceX;
        destY = respY + distanceY;

        // prevent invalid coordinates generation
        Trinity::NormalizeMapCoord(destX);
        Trinity::NormalizeMapCoord(destY);

        travelDistZ = distanceX*distanceX + distanceY*distanceY;

        if (is_air_ok)                                          // 3D system above ground and above water (flying mode)
        {
            // Limit height change
            const float distanceZ = float(rand_norm()) * sqrtf(travelDistZ) / 2.0f;
            destZ = respZ + distanceZ;
            float levelZ = map->GetWaterOrGroundLevel(destX, destY, destZ - 2.0f, (float*)0, false, 50.0f, creature->GetPhaseMask(), creature->GetTerrainswap());

            // Problem here, we must fly above the ground and water, not under. Let's try on next tick
            if (levelZ >= destZ)
                return;
        }
        //else if (is_water_ok)                                 // 3D system under water and above ground (swimming mode)
        else                                                    // 2D only
        {
            // 10.0 is the max that vmap high can check (MAX_CAN_FALL_DISTANCE)
            travelDistZ = travelDistZ >= 100.0f ? 10.0f : sqrtf(travelDistZ);

            // The fastest way to get an accurate result 90% of the time.
            // Better result can be obtained like 99% accuracy with a ray light, but the cost is too high and the code is too long.
            destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ + travelDistZ - 2.0f, false, 50.0, creature->GetTerrainswap());

            if (fabs(destZ - respZ) > travelDistZ)              // Map check
            {
                // Vmap Horizontal or above
                destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ - 2.0f, true, 50.0f, creature->GetTerrainswap());

                if (fabs(destZ - respZ) > travelDistZ)
                {
                    // Vmap Higher
                    destZ = map->GetHeight(creature->GetPhaseMask(), destX, destY, respZ + travelDistZ - 2.0f, true, 50.0f, creature->GetTerrainswap());

                    // let's forget this bad coords where a z cannot be find and retry at next tick
                    if (fabs(destZ - respZ) > travelDistZ)
                        return;
                }
            }
        }
    }
};

template<class T>
class RandomMovementGenerator : public MovementGeneratorMedium< T, RandomMovementGenerator<T> >
{
    public:
        RandomMovementGenerator(float spawn_dist = 0.f, bool walk = true)
            : i_nextMoveTime(0)
            , wander_distance(spawn_dist)
            , m_walk(walk)
        { }

        void _setRandomLocation(T*);
        void DoInitialize(T*);
        void DoFinalize(T*);
        void DoReset(T*);
        bool DoUpdate(T*, const uint32);
        bool GetResetPos(T*, float& x, float& y, float& z);
        MovementGeneratorType GetMovementGeneratorType() { return RANDOM_MOTION_TYPE; }
    private:
        TimeTrackerSmall i_nextMoveTime;

        uint32 i_nextMove;
        float wander_distance;
        bool m_walk;
};
#endif
