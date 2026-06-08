/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2008 MaNGOS <http://getmangos.com/>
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

#ifndef LOCKEDQUEUE_H
#define LOCKEDQUEUE_H

#include <deque>
#include <mutex>

namespace Trinity {

template <class T, class LockType, typename StorageType = std::deque<T>>
class LockedQueue
{
    typedef std::lock_guard<LockType> GuardType;

public:
    //! Adds an item to the queue.
    void push_back(const T& item)
    {
        GuardType g(_lock);
        _queue.push_back(item);
    }

    void push_front(const T& item)
    {
        GuardType g(_lock);
        _queue.push_front(item);
    }

    T & front()
    {
        GuardType g(_lock);
        return _queue.front();
    }

    void pop_front()
    {
        GuardType g(_lock);
        _queue.pop_front();
    }

    ///! Checks if we're empty or not with locks held
    bool empty() const
    {
        GuardType g(_lock);
        return _queue.empty();
    }

private:
    //! Lock access to the queue.
    mutable LockType _lock;

    //! Storage backing the queue.
    StorageType _queue;
};

} // namespace Trinity

#endif
