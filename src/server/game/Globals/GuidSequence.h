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

#ifndef TRINITY_GUID_SEQUENCE_H
#define TRINITY_GUID_SEQUENCE_H

#include "Errors.h"

#include <list>
#include <mutex>
#include <utility>
#include <vector>

namespace Trinity {

template <typename T, T MaxValue>
class GuidSequence final
{
public:
    typedef T ValueType;

private:
    typedef std::mutex LockType;
    typedef std::lock_guard<LockType> GuardType;

    typedef std::pair<ValueType, ValueType> RangeType;
    typedef std::list<RangeType> StorageType;

public:
    template <typename ResultSetType>
    void initialize(ResultSetType result)
    {
        if (!result) {
            databasePool_.emplace_back(1, MaxValue);
            return;
        }

        ValueType last = 0;

        do {
            auto const fields = result->Fetch();

            auto const curr = fields[0].template Get<ValueType>();
            if (curr != last + 1)
                databasePool_.emplace_back(last + 1, curr - 1);
            last = curr;
        } while (result->NextRow());

        if (last < MaxValue)
            databasePool_.emplace_back(last + 1, MaxValue);
        else
            ASSERT(last == MaxValue);
    }

    void push(ValueType const &value)
    {
        GuardType guard(freePoolLock_);
        freePool_.push_back(value);
    }

    ValueType operator()()
    {
        {
            GuardType guard(freePoolLock_);

            if (!freePool_.empty()) {
                auto const value = freePool_.back();
                freePool_.pop_back();
                return value;
            }
        }

        {
            GuardType guard(databasePoolLock_);

            if (!databasePool_.empty()) {
                RangeType &range = databasePool_.front();
                auto const value = range.first++;
                if (value == range.second)
                    databasePool_.pop_front();
                return value;
            }
        }

        WPFatal(false, "value overflow");
        return MaxValue;
    }

private:
    StorageType databasePool_;
    LockType databasePoolLock_;

    std::vector<ValueType> freePool_;
    LockType freePoolLock_;
};

} // namespace Trinity

#endif // TRINITY_GUID_SEQUENCE_H
