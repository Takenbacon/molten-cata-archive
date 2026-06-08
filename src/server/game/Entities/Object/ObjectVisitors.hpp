#ifndef TRINITY_GAME_OBJECT_VISITORS_HPP
#define TRINITY_GAME_OBJECT_VISITORS_HPP

#include "MapVisitors.hpp"

namespace Trinity {

template <class NOTIFIER>
void VisitAllNearbyObjects(WorldObject const *obj, float x, float y, float radius, NOTIFIER &notifier)
{
    if (obj->IsInWorld())
        Trinity::VisitAllObjectsInMap(obj->GetMap(), x, y, radius, notifier);
}

template <class NOTIFIER>
void VisitAllNearbyObjects(WorldObject const *obj, float radius, NOTIFIER &notifier)
{
    VisitAllNearbyObjects(obj, obj->GetPositionX(), obj->GetPositionY(), radius, notifier);
}

template <class NOTIFIER>
void VisitNearbyGridObjects(WorldObject const *obj, float radius, NOTIFIER &notifier)
{
    if (obj->IsInWorld())
        Trinity::VisitGridObjectsInMap(obj->GetMap(), obj->GetPositionX(), obj->GetPositionY(), radius, notifier);
}

template <class NOTIFIER>
void VisitNearbyWorldObjects(WorldObject const *obj, float radius, NOTIFIER &notifier)
{
    if (obj->IsInWorld())
        Trinity::VisitWorldObjectsInMap(obj->GetMap(), obj->GetPositionX(), obj->GetPositionY(), radius, notifier);
}

} // namespace Trinity

#endif // TRINITY_GAME_OBJECT_VISITORS_HPP
