#ifndef TRINITY_GAME_CHAT_PATTERNHOLDER_H
#define TRINITY_GAME_CHAT_PATTERNHOLDER_H

#include "Define.h"

#include <string>
#include <unordered_map>

namespace Trinity {

class PatternHolder
{
    typedef std::unordered_multimap<uint64, std::string> PatternMapType;

public:
    typedef std::pair<PatternMapType::const_iterator, PatternMapType::const_iterator> PatternRange;

public:
    PatternHolder();

    void loadFromDb();

    std::size_t minPatternLength() const;

    bool hasPatternWithHash(uint64 hash) const;

    PatternRange getPatternsWithHash(uint64 hash) const;

private:
    PatternMapType patternMap_;
    std::size_t minPatternLength_;
};

inline std::size_t PatternHolder::minPatternLength() const
{
    return minPatternLength_;
}

inline bool PatternHolder::hasPatternWithHash(uint64 hash) const
{
    return patternMap_.find(hash) != patternMap_.end();
}

inline PatternHolder::PatternRange PatternHolder::getPatternsWithHash(uint64 hash) const
{
    return patternMap_.equal_range(hash);
}

} // namespace Trinity

#endif // TRINITY_GAME_CHAT_PATTERNHOLDER_H
