/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef _FIELD_H
#define _FIELD_H

#include "Define.h"
#include "MySQLFwd.h"

#include <string>

class Field
{
    struct InternalDataRep
    {
        std::size_t size;
        int32 type;             // Field type
        char *value;            // Actual data in memory
        uint8 raw;              // Raw bytes? (Prepared statement or ad hoc)
    };

public:
    Field();
    ~Field();

    void SetByteValue(char const *newValue, size_t newSize, int32 newType);
    void SetStructuredValue(char const *newValue, size_t newSize, int32 newType);

    bool IsNull() const { return m_data.value == NULL; }

    bool GetBool() const { return GetUInt8() == 1; }

    uint8 GetUInt8() const;
    int8 GetInt8() const;

    uint16 GetUInt16() const;
    int16 GetInt16() const;

    uint32 GetUInt32() const;
    int32 GetInt32() const;

    uint64 GetUInt64() const;
    int64 GetInt64() const;

    double GetDouble() const;
    float GetFloat() const;

    char const * GetCString() const { return m_data.value; }

    std::string GetString() const;

    template <typename T>
    T Get() const;

private:
    void CleanUp();

    InternalDataRep m_data;
};

template <> inline uint8 Field::Get<uint8>() const { return GetUInt8(); }
template <> inline int8 Field::Get<int8>() const { return GetInt8(); }

template <> inline uint16 Field::Get<uint16>() const { return GetUInt16(); }
template <> inline int16 Field::Get<int16>() const { return GetInt16(); }

template <> inline uint32 Field::Get<uint32>() const { return GetUInt32(); }
template <> inline int32 Field::Get<int32>() const { return GetInt32(); }

template <> inline uint64 Field::Get<uint64>() const { return GetUInt64(); }
template <> inline int64 Field::Get<int64>() const { return GetInt64(); }

template <> inline float Field::Get<float>() const { return GetFloat(); }
template <> inline double Field::Get<double>() const { return GetDouble(); }

template <> inline char const * Field::Get<char const *>() const { return GetCString(); }
template <> inline std::string Field::Get<std::string>() const { return GetString(); }

#endif
