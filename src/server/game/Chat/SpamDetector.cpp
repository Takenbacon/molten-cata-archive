#include "SpamDetector.h"
#include "BuzHash.h"

namespace {

// Emulates boost::iequals that is used in wotlk, but for our specific case only
template <typename Container, typename Iterator>
bool iequals(Container const &input, std::pair<Iterator, Iterator> const &test,
             std::locale const &loc)
{
    Iterator inputEnd = input.end();
    Iterator testEnd = test.second;

    Iterator it = input.begin();
    Iterator pit = test.first;

    for (; it != inputEnd && pit != testEnd; ++it, ++pit)
        if (std::toupper(*it, loc) != std::toupper(*pit, loc))
            return false;

    return pit == testEnd && it == inputEnd;
}

} // namespace

namespace Trinity {

SpamDetector::SpamDetector() { }

void SpamDetector::initialize()
{
    WriteGuardType guard(lock_);
    patternHolder_.loadFromDb();
}

bool SpamDetector::isSpamMessage(std::string const &text) const
{
    // filter all non readable characters (including spaces)
    std::string filtered;
    for (std::string::const_iterator itr = text.begin(); itr != text.end(); ++itr)
    {
        if ((*itr) >= '!' && (*itr) <= '~')
            filtered.push_back(toupper(*itr));
    }

    typedef Trinity::BuzHash::Hasher<Trinity::BuzHash::ToUpper> HasherType;
    typedef Trinity::PatternHolder::PatternRange RangeType;

    ReadGuardType guard(lock_);

    if (patternHolder_.minPatternLength() > filtered.size())
        return false;

    HasherType hasher(filtered, 0, patternHolder_.minPatternLength(), locale_);

    while (std::uint64_t hash = hasher()) {
        if (!patternHolder_.hasPatternWithHash(hash))
            continue;

        RangeType range = patternHolder_.getPatternsWithHash(hash);
        for (; range.first != range.second; ++range.first) {
            std::string const &pattern = range.first->second;

            if (filtered.size() - hasher.offset() >= pattern.size()) {
                std::string::const_iterator begin = filtered.begin() + hasher.offset();
                std::string::const_iterator end = begin + pattern.size();

                if (iequals(pattern, std::make_pair(begin, end), locale_))
                    return true;
            }
        }
    }

    return false;
}

} // namespace Trinity
