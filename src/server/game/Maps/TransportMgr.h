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

#ifndef TRANSPORTMGR_H
#define TRANSPORTMGR_H

#include <G3D/Quat.h>
#include "Spline.h"
#include "DBCStores.h"
#include "ObjectGuid.h"
#include "DB2Structure.h"

struct KeyFrame;
struct GameObjectTemplate;
struct MOTransportTemplate;
struct SimpleTransportTemplate;
class Transport;
class MOTransport;
class SimpleTransport;
class Map;

typedef Movement::Spline<double>                            TransportSpline;
typedef std::vector<KeyFrame>                               KeyFrameVec;
typedef std::unordered_map<uint32, MOTransportTemplate>     MOTransportTemplates;
typedef std::unordered_map<uint32, SimpleTransportTemplate> SimpleTransportTemplates;
typedef std::set<uint32>                                    TransportSet;
typedef std::unordered_map<uint32, TransportSet>            TransportMap;

struct KeyFrame
{
    explicit KeyFrame(TaxiPathNodeEntry const& _node) : Index(0), Node(&_node), InitialOrientation(0.0f),
        DistSinceStop(-1.0f), DistUntilStop(-1.0f), DistFromPrev(-1.0f), TimeFrom(0.0f), TimeTo(0.0f),
        Teleport(false), ArriveTime(0), DepartureTime(0), Spline(NULL), NextDistFromPrev(0.0f), NextArriveTime(0)
    {
    }

    uint32 Index;
    TaxiPathNodeEntry const* Node;
    float InitialOrientation;
    float DistSinceStop;
    float DistUntilStop;
    float DistFromPrev;
    float TimeFrom;
    float TimeTo;
    bool Teleport;
    uint32 ArriveTime;
    uint32 DepartureTime;
    TransportSpline* Spline;

    // Data needed for next frame
    float NextDistFromPrev;
    uint32 NextArriveTime;

    bool IsTeleportFrame() const { return Teleport; }
    bool IsStopFrame() const { return Node->actionFlag == 2; }
};

struct MOTransportTemplate
{
    MOTransportTemplate()
        : inInstance(false)
        , pathTime(0)
        , accelTime(0.0f)
        , accelDist(0.0f)
        , entry(0)
    { }

    ~MOTransportTemplate();

    std::set<uint32> mapsUsed;
    bool inInstance;
    uint32 pathTime;
    KeyFrameVec keyFrames;
    float accelTime;
    float accelDist;
    uint32 entry;
};

struct SimpleTransportTemplate
{
    SimpleTransportTemplate()
        : guidLow(0)
        , mapId(0)
        , spawnMask(0)
        , phaseMask(0)
        , position_x(0)
        , position_y(0)
        , position_z(0)
        , orientation(0)
        , rotation0(0)
        , rotation1(0)
        , rotation2(0)
        , rotation3(0)
        , entry(0)
        , currLevel(0)
        , autoMove(true)
    { }

    ~SimpleTransportTemplate() { }

    uint32 guidLow;
    uint32 mapId;
    uint8 spawnMask;
    uint32 phaseMask;
    float position_x, position_y, position_z, orientation, rotation0, rotation1, rotation2, rotation3;
    uint32 entry;
    uint32 currLevel;
    bool autoMove;
};

typedef std::map<uint32, TransportAnimationEntry const*> TransportPathContainer;
typedef std::map<uint32, TransportRotationEntry const*> TransportPathRotationContainer;

struct TransportAnimation
{
    TransportPathContainer Path;
    TransportPathRotationContainer Rotations;

    TransportAnimationEntry const* GetAnimNode(uint32 nodeId) const;
    TransportRotationEntry const* GetRotationNode(uint32 nodeId) const;
    uint32 GetLastSegmentId() const { return Path.empty() ? 0 : Path.size() - 1; }
    uint32 GetLastRotationSegmentId() const { return Path.empty() ? 0 : Rotations.size() - 1; }
    uint32 GetTransportPeriod() const;
};

typedef std::map<uint32, TransportAnimation> TransportAnimationContainer;

class TransportMgr
{
        friend void LoadDBCStores(std::string const&);

    public:
        static TransportMgr* instance()
        {
            static TransportMgr instance;
            return &instance;
        }

        void Unload();

        void LoadTransportTemplates();

        // Creates a transport using given GameObject template entry, used for GAMEOBJECT_TYPE_MO_TRANSPORT
        MOTransport* CreateMOTransport(uint32 entry, uint32 guid = 0, Map* map = NULL, uint32 phaseMask = 0);

        // Creates a transport using given GameObject template entry, used for GAMEOBJECT_TYPE_SIMPLE_TRANSPORT
        SimpleTransport* CreateSimpleTransport(uint32 guid, uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, Map* map, uint32 phaseMask = 0, bool autoMove = true);
        SimpleTransport* CreateSimpleTransport(SimpleTransportTemplate const* tInfo);

        // Spawns all continent transports, used at core startup
        void SpawnContinentTransports();

        // creates all transports for instance
        void CreateInstanceTransports(Map* map);

        uint32 GetLowGUIDForInstance(Map* map, uint32 guidLow) const;

        MOTransportTemplate const* GetMOTransportTemplate(uint32 entry) const
        {
            MOTransportTemplates::const_iterator itr = moTransportTemplates_.find(entry);
            if (itr != moTransportTemplates_.end())
                return &itr->second;
            return NULL;
        }

        SimpleTransportTemplate const* GetSimpleTransportTemplate(uint32 guid) const
        {
            SimpleTransportTemplates::const_iterator itr = simpleTransportTemplates_.find(guid);
            if (itr != simpleTransportTemplates_.end())
                return &itr->second;
            return NULL;
        }

        TransportAnimation const* GetTransportAnimInfo(uint32 entry) const
        {
            TransportAnimationContainer::const_iterator itr = transportAnimations_.find(entry);
            if (itr != transportAnimations_.end())
                return &itr->second;

            return NULL;
        }

    private:
        TransportMgr();
        ~TransportMgr();
        TransportMgr(TransportMgr const&);
        TransportMgr& operator=(TransportMgr const&);

        // Generates and precaches a path for transport to avoid generation each time transport instance is created
        void GeneratePath(GameObjectTemplate const* goInfo, MOTransportTemplate* transport);

        void AddPathNodeToTransport(uint32 transportEntry, TransportAnimationEntry const* node);

        void AddPathRotationToTransport(uint32 transportEntry, TransportRotationEntry const* node)
        {
            transportAnimations_[transportEntry].Rotations[transportAnimations_[transportEntry].Rotations.size()] = node;
        }

        TransportAnimationContainer transportAnimations_;

        // Container storing mo transport templates
        MOTransportTemplates moTransportTemplates_;

        // Container storing mo transport entries to create for instanced maps
        TransportMap instanceMOTransports_;

        // Container storing transport templates
        SimpleTransportTemplates simpleTransportTemplates_;

        // Container storing transport entries to create for instanced maps
        TransportMap instanceSimpleTransports_;

        // Container storing transport entries to create for non-instanced maps
        TransportSet simpleTransports_;
};

#define sTransportMgr TransportMgr::instance()

#endif // TRANSPORTMGR_H
