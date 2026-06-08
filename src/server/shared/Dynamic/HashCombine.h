#ifndef TRINITY_SHARED_HASHCOMBINE_H
#define TRINITY_SHARED_HASHCOMBINE_H

// Copyright 2005-2009 Daniel James.
// Distributed under the Boost Software License, Version 1.0. (See accompanying
// file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)

//  Based on Peter Dimov's proposal
//  http://www.open-std.org/JTC1/SC22/WG21/docs/papers/2005/n1756.pdf
//  issue 6.18.

#include <cstddef>
#include <functional>

namespace Trinity {

template <typename T>
void hash_combine(std::size_t &seed, T const &v)
{
    std::hash<T> hasher;
    seed ^= hasher(v) + 0x9e3779b9 + (seed<<6) + (seed>>2);
}

template <typename It>
std::size_t hash_range(It first, It last)
{
    std::size_t seed = 0;
    for(; first != last; ++first)
        hash_combine(seed, *first);
    return seed;
}

} // namespace Trinity

#undef HASH_NAMESPACE

#endif // TRINITY_SHARED_HASHCOMBINE_H
