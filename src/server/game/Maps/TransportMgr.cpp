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

#include "TransportMgr.h"
#include "Transport.h"
#include "InstanceScript.h"
#include "MoveSpline.h"
#include "MapManager.h"

MOTransportTemplate::~MOTransportTemplate()
{
    // Collect shared pointers into a set to avoid deleting the same memory more than once
    std::set<TransportSpline*> splines;
    for (size_t i = 0; i < keyFrames.size(); ++i)
        splines.insert(keyFrames[i].Spline);

    for (auto itr = splines.begin(); itr != splines.end(); ++itr)
        delete *itr;
}

TransportMgr::TransportMgr() { }

TransportMgr::~TransportMgr() { }

void TransportMgr::Unload()
{
    moTransportTemplates_.clear();
}

void TransportMgr::LoadTransportTemplates()
{
    uint32 oldMSTime = getMSTime();

    QueryResult result = WorldDatabase.Query("SELECT entry FROM gameobject_template WHERE type = 15 ORDER BY entry ASC");
    uint32 count = 0;

    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 entry = fields[0].GetUInt32();
            GameObjectTemplate const* goInfo = sObjectMgr->GetGameObjectTemplate(entry);

            if (goInfo == NULL)
            {
                TC_LOG_ERROR("sql.sql", "Transport %u has no associated GameObjectTemplate from `gameobject_template` , skipped.", entry);
                continue;
            }

            if (goInfo->moTransport.taxiPathId >= sTaxiPathNodesByPath.size())
            {
                TC_LOG_ERROR("sql.sql", "Transport %u (name: %s) has an invalid path specified in `gameobject_template`.`Data0` (%u) field, skipped.", entry, goInfo->name.c_str(), goInfo->moTransport.taxiPathId);
                continue;
            }

            if (!goInfo->moTransport.taxiPathId)
                continue;

            // paths are generated per template, saves us from generating it again in case of instanced transports
            MOTransportTemplate& transport = moTransportTemplates_[entry];
            transport.entry = entry;
            GeneratePath(goInfo, &transport);

            // transports in instance are only on one map
            if (transport.inInstance)
                instanceMOTransports_[*transport.mapsUsed.begin()].insert(entry);

            ++count;
        } while (result->NextRow());
    }
    else
        TC_LOG_INFO("server.loading", ">> Loaded 0 MO transport templates. DB table `gameobject_template` has no MO transports!");

    result = WorldDatabase.Query("SELECT `guid`,`entry`,`map`,`spawnMask`,`phaseMask`,`position_x`,`position_y`,`position_z`,`orientation`,`rotation0`,`rotation1`,`rotation2`,`rotation3`, `currLevel`, `autoMove` FROM transports_simple ORDER BY guid");

    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 guidLow = fields[0].GetUInt32();
            uint32 entry = fields[1].GetUInt32();
            uint32 mapId = fields[2].GetUInt32();
            uint8 spawnMask = fields[3].GetUInt8();
            uint32 phaseMask = fields[4].GetUInt32();
            float position_x = fields[5].GetFloat();
            float position_y = fields[6].GetFloat();
            float position_z = fields[7].GetFloat();
            float orientation = fields[8].GetFloat();
            float rotation0 = fields[9].GetFloat();
            float rotation1 = fields[10].GetFloat();
            float rotation2 = fields[11].GetFloat();
            float rotation3 = fields[12].GetFloat();
            uint32 currLevel = fields[13].GetUInt32();
            bool autoMove = fields[14].GetBool();

            GameObjectTemplate const* goInfo = sObjectMgr->GetGameObjectTemplate(entry);

            if (goInfo == NULL)
            {
                TC_LOG_ERROR("sql.sql", "Transport %u has no associated GameObjectTemplate from `gameobject_template` , skipped.", entry);
                continue;
            }

            SimpleTransportTemplate& transport = simpleTransportTemplates_[guidLow];
            transport.guidLow = guidLow;
            transport.entry = entry;
            transport.mapId = mapId;
            transport.spawnMask = spawnMask;
            transport.phaseMask = phaseMask;
            transport.position_x = position_x;
            transport.position_y = position_y;
            transport.position_z = position_z;
            transport.orientation = orientation;
            transport.rotation0 = rotation0;
            transport.rotation1 = rotation1;
            transport.rotation2 = rotation2;
            transport.rotation3 = rotation3;
            transport.currLevel = currLevel;
            transport.autoMove = autoMove;

            if (sMapStore.LookupEntry(mapId)->Instanceable())
                instanceSimpleTransports_[mapId].insert(guidLow);
            else
                simpleTransports_.insert(guidLow);

            ++count;
        } while (result->NextRow());
    }
    else
        TC_LOG_INFO("server.loading", ">> Loaded 0 transport templates. DB table `gameobject_template` has no transports!");

    TC_LOG_INFO("server.loading", ">> Loaded %u transport templates in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

class SplineRawInitializer
{
    public:
        SplineRawInitializer(Movement::PointsArray& points) : points_(points) { }

        void operator()(uint8& mode, bool& cyclic, Movement::PointsArray& points, size_t& lo, size_t& hi) const
        {
            mode = Movement::SplineBase::ModeCatmullrom;
            cyclic = false;
            points.assign(points_.begin(), points_.end());
            lo = 1;
            hi = points.size() - 2;
        }

        Movement::PointsArray& points_;
};

void TransportMgr::GeneratePath(GameObjectTemplate const* goInfo, MOTransportTemplate* transport)
{
    uint32 pathId = goInfo->moTransport.taxiPathId;
    TaxiPathNodeList path = sTaxiPathNodesByPath[pathId];
    std::vector<KeyFrame>& keyFrames = transport->keyFrames;
    Movement::PointsArray splinePath, allPoints;
    bool mapChange = false;

    for (size_t i = 0; i < path.size(); ++i)
        allPoints.push_back(G3D::Vector3(path[i].x, path[i].y, path[i].z));

    // Add extra points to allow derivative calculations for all path nodes
    allPoints.insert(allPoints.begin(), allPoints.front().lerp(allPoints[1], -0.2f));
    allPoints.push_back(allPoints.back().lerp(allPoints[allPoints.size() - 2], -0.2f));
    allPoints.push_back(allPoints.back().lerp(allPoints[allPoints.size() - 2], -1.0f));

    SplineRawInitializer initer(allPoints);
    TransportSpline orientationSpline;
    orientationSpline.init_spline_custom(initer);
    orientationSpline.initLengthsDef();

    for (size_t i = 0; i < path.size(); ++i)
    {
        if (!mapChange)
        {
            TaxiPathNodeEntry const& node_i = path[i];
            if (i != path.size() - 1 && (node_i.actionFlag & 1 || node_i.mapid != path[i + 1].mapid))
            {
                keyFrames.back().Teleport = true;
                mapChange = true;
            }
            else
            {
                KeyFrame k(node_i);
                G3D::Vector3 h;
                orientationSpline.evaluate_derivative(i + 1, 0.0f, h);
                k.InitialOrientation = Position::NormalizeOrientation(std::atan2(h.y, h.x) + float(M_PI));

                keyFrames.push_back(k);
                splinePath.push_back(G3D::Vector3(node_i.x, node_i.y, node_i.z));
                transport->mapsUsed.insert(k.Node->mapid);
            }
        }
        else
            mapChange = false;
    }

    if (splinePath.size() >= 2)
    {
        splinePath.erase(splinePath.begin());
        keyFrames.erase(keyFrames.begin());

        splinePath.pop_back();
        keyFrames.pop_back();
    }

    ASSERT(!keyFrames.empty());

    if (transport->mapsUsed.size() > 1)
    {
        for (auto itr = transport->mapsUsed.begin(); itr != transport->mapsUsed.end(); ++itr)
            ASSERT(!sMapStore.LookupEntry(*itr)->Instanceable());

        transport->inInstance = false;
    }
    else
        transport->inInstance = sMapStore.LookupEntry(*transport->mapsUsed.begin())->Instanceable();

    // last to first is always "teleport", even for closed paths
    keyFrames.back().Teleport = true;

    const float speed = float(goInfo->moTransport.moveSpeed);
    const float accel = float(goInfo->moTransport.accelRate);
    const float accel_dist = 0.5f * speed * speed / accel;

    transport->accelTime = speed / accel;
    transport->accelDist = accel_dist;

    int32 firstStop = -1;
    int32 lastStop = -1;

    // first cell is arrived at by teleportation :S
    keyFrames[0].DistFromPrev = 0;
    keyFrames[0].Index = 1;
    if (keyFrames[0].IsStopFrame())
    {
        firstStop = 0;
        lastStop = 0;
    }

    // find the rest of the distances between key points
    // Every path segment has its own spline
    size_t start = 0;
    for (size_t i = 1; i < keyFrames.size(); ++i)
    {
        if (keyFrames[i - 1].Teleport || i + 1 == keyFrames.size())
        {
            size_t extra = !keyFrames[i - 1].Teleport ? 1 : 0;
            TransportSpline* spline = new TransportSpline();
            spline->init_spline(&splinePath[start], i - start + extra, Movement::SplineBase::ModeCatmullrom);
            spline->initLengthsDef();
            for (size_t j = start; j < i + extra; ++j)
            {
                keyFrames[j].Index = j - start + 1;
                keyFrames[j].DistFromPrev = float(spline->length(j - start, j + 1 - start));
                if (j > 0)
                    keyFrames[j - 1].NextDistFromPrev = keyFrames[j].DistFromPrev;
                keyFrames[j].Spline = spline;
            }

            if (keyFrames[i - 1].Teleport)
            {
                keyFrames[i].Index = i - start + 1;
                keyFrames[i].DistFromPrev = 0.0f;
                keyFrames[i - 1].NextDistFromPrev = 0.0f;
                keyFrames[i].Spline = spline;
            }

            start = i;
        }

        if (keyFrames[i].IsStopFrame())
        {
            // remember first stop frame
            if (firstStop == -1)
                firstStop = i;
            lastStop = i;
        }
    }

    keyFrames.back().NextDistFromPrev = keyFrames.front().DistFromPrev;

    if (firstStop == -1 || lastStop == -1)
        firstStop = lastStop = 0;

    // at stopping keyframes, we define distSinceStop == 0,
    // and distUntilStop is to the next stopping keyframe.
    // this is required to properly handle cases of two stopping frames in a row (yes they do exist)
    float tmpDist = 0.0f;
    for (size_t i = 0; i < keyFrames.size(); ++i)
    {
        int32 j = (i + lastStop) % keyFrames.size();
        if (keyFrames[j].IsStopFrame() || j == lastStop)
            tmpDist = 0.0f;
        else
            tmpDist += keyFrames[j].DistFromPrev;
        keyFrames[j].DistSinceStop = tmpDist;
    }

    tmpDist = 0.0f;
    for (int32 i = int32(keyFrames.size()) - 1; i >= 0; i--)
    {
        int32 j = (i + firstStop) % keyFrames.size();
        tmpDist += keyFrames[(j + 1) % keyFrames.size()].DistFromPrev;
        keyFrames[j].DistUntilStop = tmpDist;
        if (keyFrames[j].IsStopFrame() || j == firstStop)
            tmpDist = 0.0f;
    }

    for (size_t i = 0; i < keyFrames.size(); ++i)
    {
        float total_dist = keyFrames[i].DistSinceStop + keyFrames[i].DistUntilStop;
        if (total_dist < 2 * accel_dist) // won't reach full speed
        {
            if (keyFrames[i].DistSinceStop < keyFrames[i].DistUntilStop) // is still accelerating
            {
                // calculate accel+brake time for this short segment
                float segment_time = 2.0f * std::sqrt((keyFrames[i].DistUntilStop + keyFrames[i].DistSinceStop) / accel);
                // substract acceleration time
                keyFrames[i].TimeTo = segment_time - std::sqrt(2 * keyFrames[i].DistSinceStop / accel);
            }
            else // slowing down
                keyFrames[i].TimeTo = std::sqrt(2 * keyFrames[i].DistUntilStop / accel);
        }
        else if (keyFrames[i].DistSinceStop < accel_dist) // still accelerating (but will reach full speed)
        {
            // calculate accel + cruise + brake time for this long segment
            float segment_time = (keyFrames[i].DistUntilStop + keyFrames[i].DistSinceStop) / speed + (speed / accel);
            // substract acceleration time
            keyFrames[i].TimeTo = segment_time - std::sqrt(2 * keyFrames[i].DistSinceStop / accel);
        }
        else if (keyFrames[i].DistUntilStop < accel_dist) // already slowing down (but reached full speed)
            keyFrames[i].TimeTo = std::sqrt(2 * keyFrames[i].DistUntilStop / accel);
        else // at full speed
            keyFrames[i].TimeTo = (keyFrames[i].DistUntilStop / speed) + (0.5f * speed / accel);
    }

    // calculate tFrom times from tTo times
    float segmentTime = 0.0f;
    for (size_t i = 0; i < keyFrames.size(); ++i)
    {
        int32 j = (i + lastStop) % keyFrames.size();
        if (keyFrames[j].IsStopFrame() || j == lastStop)
            segmentTime = keyFrames[j].TimeTo;
        keyFrames[j].TimeFrom = segmentTime - keyFrames[j].TimeTo;
    }

    // calculate path times
    keyFrames[0].ArriveTime = 0;
    float curPathTime = 0.0f;
    if (keyFrames[0].IsStopFrame())
    {
        curPathTime = float(keyFrames[0].Node->delay);
        keyFrames[0].DepartureTime = uint32(curPathTime * IN_MILLISECONDS);
    }

    for (size_t i = 1; i < keyFrames.size(); ++i)
    {
        curPathTime += keyFrames[i - 1].TimeTo;
        if (keyFrames[i].IsStopFrame())
        {
            keyFrames[i].ArriveTime = uint32(curPathTime * IN_MILLISECONDS);
            keyFrames[i - 1].NextArriveTime = keyFrames[i].ArriveTime;
            curPathTime += float(keyFrames[i].Node->delay);
            keyFrames[i].DepartureTime = uint32(curPathTime * IN_MILLISECONDS);
        }
        else
        {
            curPathTime -= keyFrames[i].TimeTo;
            keyFrames[i].ArriveTime = uint32(curPathTime * IN_MILLISECONDS);
            keyFrames[i - 1].NextArriveTime = keyFrames[i].ArriveTime;
            keyFrames[i].DepartureTime = keyFrames[i].ArriveTime;
        }
    }

    keyFrames.back().NextArriveTime = keyFrames.back().DepartureTime;

    transport->pathTime = keyFrames.back().DepartureTime;
}

void TransportMgr::AddPathNodeToTransport(uint32 transportEntry, TransportAnimationEntry const* node)
{
    TransportAnimation& animNode = transportAnimations_[transportEntry];
    animNode.Path[animNode.Path.size()] = node;
}

MOTransport* TransportMgr::CreateMOTransport(uint32 entry, uint32 guid /*= 0*/, Map* map /*= NULL*/, uint32 phaseMask /*= 0*/)
{
    // instance case, execute GetGameObjectEntry hook
    if (map)
    {
        // SetZoneScript() is called after adding to map, so fetch the script using map
        if (map->IsDungeon())
            if (InstanceScript* instance = static_cast<InstanceMap*>(map)->GetInstanceScript())
                entry = instance->GetGameObjectEntry(0, entry);

        // Generate unique guid for instance map, used for correct save & load player on transport in instance
        if (guid && map->Instanceable())
            guid = GetLowGUIDForInstance(map, guid);

        if (!entry)
            return NULL;
    }

    MOTransportTemplate const* tInfo = GetMOTransportTemplate(entry);
    if (!tInfo)
    {
        TC_LOG_ERROR("sql.sql", "Transport %u will not be loaded, `transport_template` missing", entry);
        return NULL;
    }

    // create transport...
    MOTransport* trans = new MOTransport();

    // ...at first waypoint
    TaxiPathNodeEntry const* startNode = tInfo->keyFrames.begin()->Node;
    uint32 mapId = startNode->mapid;
    float x = startNode->x;
    float y = startNode->y;
    float z = startNode->z;
    float o = tInfo->keyFrames.begin()->InitialOrientation;

    // initialize the gameobject base
    ObjectGuid::LowType guidLow = guid ? guid : sObjectMgr->GetGenerator<HighGuid::Mo_Transport>().Generate();
    if (!trans->Create(guidLow, entry, mapId, x, y, z, o, 255))
    {
        delete trans;
        return NULL;
    }

    if (phaseMask)
        trans->SetPhaseMask(phaseMask, true);

    if (MapEntry const* mapEntry = sMapStore.LookupEntry(mapId))
    {
        if (mapEntry->Instanceable() != tInfo->inInstance)
        {
            TC_LOG_ERROR("entities.transport", "Transport %u (name: %s) attempted creation in instance map (id: %u) but it is not an instanced transport!", entry, trans->GetName().c_str(), mapId);
            delete trans;
            return NULL;
        }
    }

    // use preset map for instances (need to know which instance)
    trans->SetMap(map ? map : sMapMgr->CreateMap(mapId, NULL));
    trans->SetZoneScript();

    // Passengers will be loaded once a player is near
    HashMapHolder<Transport>::Insert(trans);
    trans->GetMap()->AddToMap<Transport>(trans);
    return trans;
}

SimpleTransport* TransportMgr::CreateSimpleTransport(uint32 guid, uint32 entry, float x, float y, float z, float ang, float rotation0, float rotation1, float rotation2, float rotation3, Map* map, uint32 phaseMask/* = 0*/, bool autoMove/* = true*/)
{
    uint32 originalGUID = guid;

    // instance case, execute GetGameObjectEntry hook
    if (map)
    {
        // SetZoneScript() is called after adding to map, so fetch the script using map
        if (map->IsDungeon())
            if (InstanceScript* instance = static_cast<InstanceMap*>(map)->GetInstanceScript())
                entry = instance->GetGameObjectEntry(0, entry);

        // Generate unique guid for instance map, used for correct save & load player on transport in instance
        if (guid && map->Instanceable())
            guid = GetLowGUIDForInstance(map, guid);

        if (!entry)
            return NULL;
    }
    else
        return NULL;

    // create transport...
    SimpleTransport* trans = new SimpleTransport();

    // initialize the gameobject base
    uint32 guidLow = guid ? guid : sObjectMgr->GetGenerator<HighGuid::Simple_Transport>().Generate();

    if (!trans->Create(originalGUID, guidLow, entry, x, y, z, ang, rotation0, rotation1, rotation2, rotation3, autoMove))
    {
        delete trans;
        return NULL;
    }

    if (phaseMask)
        trans->SetPhaseMask(phaseMask, true);

    trans->SetMap(map);
    trans->SetZoneScript();

    // Passengers will be loaded once a player is near
    HashMapHolder<Transport>::Insert(trans);
    trans->GetMap()->AddToMap<Transport>(trans);
    return trans;
}

SimpleTransport* TransportMgr::CreateSimpleTransport(SimpleTransportTemplate const* tInfo)
{
    if (MapEntry const* mapEntry = sMapStore.LookupEntry(tInfo->mapId))
    {
        if (mapEntry->Instanceable())
        {
            TC_LOG_ERROR("entities.transport", "Transport %u (name: %s) attempted creation in instance map (id: %u) but it is allowed for this overloaded function", tInfo->entry, tInfo->mapId);
            return NULL;
        }
    }

    if (Map* map = sMapMgr->CreateMap(tInfo->mapId, NULL))
        return CreateSimpleTransport(tInfo->guidLow, tInfo->entry, tInfo->position_x, tInfo->position_y, tInfo->position_z, tInfo->orientation, tInfo->rotation0,
        tInfo->rotation1, tInfo->rotation2, tInfo->rotation3, map, tInfo->phaseMask, tInfo->autoMove);

    return NULL;
}

void TransportMgr::SpawnContinentTransports()
{
    if (moTransportTemplates_.empty())
        return;

    uint32 oldMSTime = getMSTime();

    QueryResult result = WorldDatabase.Query("SELECT guid, entry, phaseMask FROM transports_mo");

    uint32 count = 0;
    if (result)
    {
        do
        {
            Field* fields = result->Fetch();
            uint32 guid = fields[0].GetUInt64();
            uint32 entry = fields[1].GetUInt32();
            uint32 phaseMask = fields[2].GetUInt32();

            if (MOTransportTemplate const* tInfo = GetMOTransportTemplate(entry))
                if (!tInfo->inInstance)
                    if (CreateMOTransport(entry, guid, NULL, phaseMask))
                        ++count;

        } while (result->NextRow());
    }

    for (auto itr = simpleTransports_.begin(); itr != simpleTransports_.end(); ++itr)
        if (SimpleTransportTemplate const* tInfo = GetSimpleTransportTemplate(*itr))
            if (CreateSimpleTransport(tInfo))
                ++count;

    TC_LOG_INFO("server.loading", ">> Spawned %u continent transports in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

uint32 TransportMgr::GetLowGUIDForInstance(Map* map, uint32 guidLow) const
{
    return map->GetInstanceId() * 1000 + guidLow;
}

void TransportMgr::CreateInstanceTransports(Map* map)
{
    auto mapMOTransports = instanceMOTransports_.find(map->GetId());

    // create mo transports
    if (!(mapMOTransports == instanceMOTransports_.end() || mapMOTransports->second.empty()))
    {
        for (auto entry : mapMOTransports->second)
        {
            if (InstanceMap* instanceMap = map->ToInstanceMap())
                if (InstanceScript* instance = instanceMap->GetInstanceScript())
                    if (!instance->CanSpawnMOTransport(entry))
                        continue;

            CreateMOTransport(entry, 0, map);
        }
    }

    auto mapSimpleTransports = instanceSimpleTransports_.find(map->GetId());

    // Generate unique guid for instance map, used for correct save & load player on transport in instance
    if (!(mapSimpleTransports == instanceSimpleTransports_.end() || mapSimpleTransports->second.empty()))
        for (auto itr = mapSimpleTransports->second.begin(); itr != mapSimpleTransports->second.end(); ++itr)
            if (SimpleTransportTemplate const* tInfo = GetSimpleTransportTemplate(*itr))
                CreateSimpleTransport(tInfo->guidLow, tInfo->entry, tInfo->position_x, tInfo->position_y, tInfo->position_z, tInfo->orientation, tInfo->rotation0,
                tInfo->rotation1, tInfo->rotation2, tInfo->rotation3, map,  tInfo->phaseMask, tInfo->autoMove);
}

TransportAnimationEntry const* TransportAnimation::GetAnimNode(uint32 nodeId) const
{
    if (Path.empty())
        return NULL;

    auto itr = Path.find(nodeId);

    if (itr != Path.end())
        return itr->second;

    return NULL;
}

TransportRotationEntry const* TransportAnimation::GetRotationNode(uint32 nodeId) const
{
    if (Rotations.empty())
        return NULL;

    auto itr = Rotations.find(nodeId);

    if (itr != Rotations.end())
        return itr->second;

    return NULL;
}

uint32 TransportAnimation::GetTransportPeriod() const
{
    if (Path.empty())
        return 0;

    if (TransportAnimationEntry const* lastNode = GetAnimNode(Path.size() - 1))
        return lastNode->TimeSeg;

    return 0;
}
