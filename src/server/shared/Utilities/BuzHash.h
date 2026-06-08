#ifndef TRINITY_SHARED_UTILITIES_BUZHASH_H
#define TRINITY_SHARED_UTILITIES_BUZHASH_H

#include "Define.h"

#include <cstddef>
#include <locale>
#include <string>

namespace Trinity {
namespace BuzHash {

namespace Detail {

struct HasherBase
{
    enum { HashTableSize = 256 };

    void resetBase(std::string const &text, std::size_t offset, std::size_t windowSize);

    static uint64 cyclicRotate(uint64 value, int shift);

    static uint64 const hashTable_[HashTableSize];

    std::string const *text_;
    std::size_t offset_;
    std::size_t windowSize_;
};

inline uint64 HasherBase::cyclicRotate(uint64 value, int shift)
{
    shift %= 64;
    return (value << shift) | (value >> (64 - shift));
}

} // namespace Detail

struct Default
{
    template <typename ValueType>
    ValueType operator()(ValueType value, std::locale const &) const
    {
        return value;
    }
};

struct ToLower
{
    template <typename ValueType>
    ValueType operator()(ValueType value, std::locale const &loc) const
    {
        return std::tolower<ValueType>(value, loc);
    }
};

struct ToUpper
{
    template <typename ValueType>
    ValueType operator()(ValueType value, std::locale const &loc) const
    {
        return std::toupper<ValueType>(value, loc);
    }
};

template <typename CasePolicy = Default>
class Hasher : private Detail::HasherBase
{
    typedef CasePolicy CasePolicyType;

public:
    explicit Hasher(std::string const &text, std::size_t offset = 0, std::size_t windowSize = 0,
                    std::locale const &loc = std::locale())
        : locale_(loc)
        , hash_(0)
    {
        resetBase(text, offset, windowSize);
    }

    explicit Hasher(std::locale const &loc = std::locale())
        : locale_(loc)
        , hash_(0)
    { }

    void reset(std::string const &text, std::size_t offset = 0, std::size_t windowSize = 0)
    {
        resetBase(text, offset, windowSize);
        hash_ = 0;
    }

    void reset(std::string const &text, std::size_t offset, std::size_t windowSize, std::locale const &loc)
    {
        reset(text, offset, windowSize);
        locale_ = loc;
    }

    uint64 operator()()
    {
        if (hash_ == 0) {
            // First round, compute hash of windowSize_ characters starting at offset_
            // in string text_
            std::string::const_iterator const begin = text_->begin() + offset_;
            hash_ = computeHash(begin, begin + windowSize_);
            return hash_;
        }

        // We've reached end of string, return zero as terminate marker
        if (offset_ + windowSize_ == text_->size())
            return 0;

        // Move window one character to the right and compute rolling hash

        char const charToDel = caseConverter_((*text_)[offset_], locale_);
        uint64 const charToDelHash = hashTable_[static_cast<uint8>(charToDel)];

        char const charToAdd = caseConverter_((*text_)[offset_++ + windowSize_], locale_);
        uint64 const charToAddHash = hashTable_[static_cast<uint8>(charToAdd)];

        hash_ = cyclicRotate(hash_, 1) ^ cyclicRotate(charToDelHash, windowSize_) ^ charToAddHash;
        return hash_;
    }

    std::size_t offset() const
    {
        return offset_;
    }

    std::locale const & locale() const
    {
        return locale_;
    }

private:
    uint64 computeHash(std::string::const_iterator begin, std::string::const_iterator end)
    {
        uint64 hash = 0;
        while (begin != end) {
            char const charToHash = caseConverter_(*begin++, locale_);
            hash = cyclicRotate(hash, 1) ^ hashTable_[static_cast<uint8>(charToHash)];
        }
        return hash;
    }

    CasePolicyType caseConverter_;
    std::locale locale_;
    uint64 hash_;
};

} // namespace BuzHash
} // namespace Trinity

#endif // TRINITY_SHARED_UTILITIES_BUZHASH_H
