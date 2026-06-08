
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

#ifndef TRINITY_DEFINE_H
#define TRINITY_DEFINE_H

#include <boost/predef.h>

#include <cstddef>
#include <cstdint>

#if !BOOST_COMP_MSVC
#  include <cinttypes>
#else
#  include "Win32/inttypes.h"
#endif

#if defined(COREDEBUG) && !defined(TRINITY_DEBUG)
#  define TRINITY_DEBUG
#endif

#if BOOST_COMP_MSVC
#  if BOOST_COMP_MSVC < BOOST_VERSION_NUMBER(11, 0, 0)
#    error "MSVC >= 2012 is required for C++11 features used in this project"
#  endif
#  define TC_ATTRIBUTE_NORETURN __declspec(noreturn)
#  define TC_ATTRIBUTE_DEPRECATED __declspec(deprecated)
#  define TC_ATTRIBUTE_PRINTF(F, V)
#elif BOOST_COMP_CLANG
#  if BOOST_COMP_CLANG < BOOST_VERSION_NUMBER(3, 2, 0)
#    error "Clang >= 3.2 is required for C++11 features used in this project"
#  endif
#  define TC_ATTRIBUTE_NORETURN __attribute__((__noreturn__))
#  define TC_ATTRIBUTE_DEPRECATED __attribute__((__deprecated__))
#  define TC_ATTRIBUTE_PRINTF(F, V) __attribute__((__format__ (__printf__, F, V)))
#elif BOOST_PLAT_MINGW
#  if BOOST_COMP_GNUC < BOOST_VERSION_NUMBER(4, 7, 2)
#    error "GCC >= 4.7.2 is required for C++11 features used in this project"
#  endif
#  define TC_ATTRIBUTE_NORETURN __MINGW_ATTRIB_NORETURN
#  define TC_ATTRIBUTE_DEPRECATED __MINGW_ATTRIB_DEPRECATED
#  define TC_ATTRIBUTE_PRINTF(F, V) __attribute__((__format__ (__MINGW_PRINTF_FORMAT, F, V)))
#elif BOOST_COMP_GNUC
#  if BOOST_COMP_GNUC < BOOST_VERSION_NUMBER(4, 7, 2)
#    error "GCC >= 4.7.2 is required for C++11 features used in this project"
#  endif
#  define TC_ATTRIBUTE_NORETURN __attribute__((__noreturn__))
#  define TC_ATTRIBUTE_DEPRECATED __attribute__((__deprecated__))
#  define TC_ATTRIBUTE_PRINTF(F, V) __attribute__((__format__ (__printf__, F, V)))
#else
#  error "Only GCC, MSVC and Clang compilers are tested, see Define.h"
#endif

#if BOOST_ENDIAN_BIG_WORD || BOOST_ENDIAN_LITTLE_WORD
#  error "Middle-endian byte order is not tested, see ByteConverter.h and Define.h"
#elif !(BOOST_ENDIAN_BIG_BYTE || BOOST_ENDIAN_LITTLE_BYTE)
#  error "Byte order is not detected, see Define.h"
#endif

#define MAX_QUERY_LEN 32*1024

#define UI64FMTD "%" PRIu64
#define UI64LIT(N) UINT64_C(N)

#define SI64FMTD "%" PRId64
#define SI64LIT(N) INT64_C(N)

#define SZFMTD "%" PRIuPTR

typedef std::int64_t int64;
typedef std::int32_t int32;
typedef std::int16_t int16;
typedef std::int8_t int8;
typedef std::uint64_t uint64;
typedef std::uint32_t uint32;
typedef std::uint16_t uint16;
typedef std::uint8_t uint8;

#ifndef M_PI
#  define M_PI   3.14159265358979323846f
#  define M_PI_2 1.57079632679489661923
#  define M_PI_4 0.785398163397448309616
#endif

#if BOOST_COMP_MSVC
# if _MSC_VER < 1900
#  define snprintf _snprintf
#  define vsnprintf _vsnprintf
# endif
#  if BOOST_COMP_MSVC < BOOST_VERSION_NUMBER(12, 0, 0)
#    define va_copy(d, s) memcpy((void *)&(d),(void *)&(s),sizeof(va_list))
#  endif
#else
#  define stricmp strcasecmp
#  define strnicmp strncasecmp
#endif

enum DBCFormer
{
    FT_NA='x',                                              //not used or unknown, 4 byte size
    FT_NA_BYTE='X',                                         //not used or unknown, byte
    FT_STRING='s',                                          //char*
    FT_FLOAT='f',                                           //float
    FT_INT='i',                                             //uint32
    FT_BYTE='b',                                            //uint8
    FT_SORT='d',                                            //sorted by this field, field is not included
    FT_IND='n',                                             //the same, but parsed to data
    FT_SQL_PRESENT='p',                                     //Used in sql format to mark column present in sql dbc
    FT_SQL_ABSENT='a'                                       //Used in sql format to mark column absent in sql dbc
};

enum TimeConstants
{
    MINUTE          = 60,
    HOUR            = MINUTE*60,
    DAY             = HOUR*24,
    WEEK            = DAY*7,
    MONTH           = DAY*30,
    YEAR            = MONTH*12,
    IN_MILLISECONDS = 1000
};

enum AccountTypes
{
    SEC_PLAYER         = 0,
    SEC_MODERATOR      = 1,
    SEC_GAMEMASTER     = 2,
    SEC_ADMINISTRATOR  = 3,
    SEC_CONSOLE        = 4                                  // must be always last in list, accounts must have less security level always also
};

#if defined(__GNUC__)
#   define LIKELY(x) __builtin_expect((x), 1)
#   define UNLIKELY(x) __builtin_expect((x), 0)
#   define HOT_FUNCTION __attribute__((hot))
#else
#   define LIKELY
#   define UNLIKELY
#   define HOT_FUNCTION
#endif

#endif //TRINITY_DEFINE_H
