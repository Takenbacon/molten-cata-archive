/*
* Copyright (C) 2008-2015 TrinityCore <http://www.trinitycore.org/>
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

#ifndef TRINITY_OBJECTACCESSOR_H
#define TRINITY_OBJECTACCESSOR_H

#include <mutex>
#include <set>
#include <unordered_map>
#include <ting/shared_mutex.hpp>

#include "Define.h"
#include "GridDefines.h"
#include "UpdateData.h"
#include "Object.h"

class Creature;
class Corpse;
class Unit;
class GameObject;
class DynamicObject;
class WorldObject;
class Vehicle;
class Map;
struct WorldRunnable;
class Transport;
class Grid;

template <class T>
class HashMapHolder
{
public:
    typedef std::unordered_map<uint64, T*> MapType;

    typedef ting::shared_mutex LockType;
    typedef std::lock_guard<LockType> WriteGuardType;
    typedef ting::shared_lock<LockType> ReadGuardType;

    static void Insert(T* o)
    {
        WriteGuardType guard(i_lock);
        m_objectMap[o->GetGUID()] = o;
    }

    static void Remove(T* o)
    {
        WriteGuardType guard(i_lock);
        m_objectMap.erase(o->GetGUID());
    }

    static T* Find(uint64 guid)
    {
        ReadGuardType guard(i_lock);
        typename MapType::iterator itr = m_objectMap.find(guid);
        return (itr != m_objectMap.end()) ? itr->second : NULL;
    }

    static MapType & GetContainer() { return m_objectMap; }

    static LockType & GetLock() { return i_lock; }

private:
    //Non instanceable only static
    HashMapHolder() { }

    static LockType i_lock;
    static MapType m_objectMap;
};

class ObjectAccessor
{
    typedef ting::shared_mutex CorpseLock;
    typedef std::lock_guard<CorpseLock> CorpseReadGuard;
    typedef ting::shared_lock<CorpseLock> CorpseWriteGuard;

private:
    ObjectAccessor();
    ~ObjectAccessor();
    ObjectAccessor(const ObjectAccessor&);
    ObjectAccessor& operator=(const ObjectAccessor&);

public:
    /// @todo: Override these template functions for each holder type and add assertions

    static ObjectAccessor* instance()
    {
        static ObjectAccessor instance;
        return &instance;
    }

    // these functions return objects only if in map of specified object
    static WorldObject* GetWorldObject(WorldObject const&, ObjectGuid const&);
    static Object* GetObjectByTypeMask(WorldObject const&, ObjectGuid const&, uint32 typemask);
    static Corpse* GetCorpse(WorldObject const& u, ObjectGuid const& guid);
    static AreaTrigger* GetAreaTrigger(WorldObject const& u, ObjectGuid const& guid);
    static GameObject* GetGameObject(WorldObject const& u, ObjectGuid const& guid);
    static Transport* GetTransport(WorldObject const& u, ObjectGuid const& guid);
    static DynamicObject* GetDynamicObject(WorldObject const& u, ObjectGuid const& guid);
    static Unit* GetUnit(WorldObject const&, ObjectGuid const& guid);
    static Creature* GetCreature(WorldObject const& u, ObjectGuid const& guid);
    static Pet* GetPet(WorldObject const&, ObjectGuid const& guid);
    static Player* GetPlayer(Map const*, ObjectGuid const& guid);
    static Player* GetPlayer(WorldObject const&, ObjectGuid const& guid);
    static Creature* GetCreatureOrPetOrVehicle(WorldObject const&, ObjectGuid const&);

    // these functions return objects if found in whole world
    // ACCESS LIKE THAT IS NOT THREAD SAFE
    static Player* FindPlayer(ObjectGuid const&);
    static Player* FindPlayerByName(std::string const& name);

    // this returns Player even if he is not in world, for example teleporting
    static Player* FindConnectedPlayer(ObjectGuid const&);
    static Player* FindConnectedPlayerByName(std::string const& name);

    // when using this, you must use the hashmapholder's lock
    static HashMapHolder<Player>::MapType const& GetPlayers()
    {
        return HashMapHolder<Player>::GetContainer();
    }

    template<class T> static void AddObject(T* object)
    {
        HashMapHolder<T>::Insert(object);
    }

    template<class T> static void RemoveObject(T* object)
    {
        HashMapHolder<T>::Remove(object);
    }

    static void SaveAllPlayers();

    //non-static functions

    //Thread safe
    Corpse* GetCorpseForPlayerGUID(ObjectGuid const& guid);
    void RemoveCorpse(Corpse* corpse);
    void RemoveAllMapCorpses(uint32 mapId, uint32 instanceId);
    void AddCorpse(Corpse* corpse);
    void AddCorpsesToGrid(GridCoord const& gridpair, Grid& grid, Map* map);
    Corpse* ConvertCorpseForPlayer(ObjectGuid const& player_guid, bool insignia = false);

    //Thread unsafe
    void RemoveOldCorpses();
    void UnloadAll();

private:
    typedef std::unordered_map<ObjectGuid, Corpse*> Player2CorpsesMapType;
    typedef std::unordered_map<Player*, UpdateData>::value_type UpdateDataValueType;

    Player2CorpsesMapType i_player2corpse;

    CorpseLock  _corpseLock;
};

#define sObjectAccessor ObjectAccessor::instance()
#endif