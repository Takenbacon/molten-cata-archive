#ifndef TRINITY_SHARED_UTILITIES_ISFINITE_HPP
#define TRINITY_SHARED_UTILITIES_ISFINITE_HPP

#include "Define.h"
#include <type_traits>

#if !BOOST_COMP_MSVC
#  include <cmath>
#else
#  include <float.h>
#endif

namespace Trinity {

template <typename T>
inline typename std::enable_if<std::is_floating_point<T>::value, bool>::type
isFinite(T value)
{
#if !BOOST_COMP_MSVC
    return std::isfinite(value);
#else
    return _finite(static_cast<double>(value));
#endif
}

} // namespace Trinity

#endif // TRINITY_SHARED_UTILITIES_ISFINITE_HPP
