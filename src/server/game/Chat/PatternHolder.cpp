#include "PatternHolder.h"
#include "DatabaseEnv.h"
#include "BuzHash.h"

#include <limits>
#include <vector>

namespace Trinity {

PatternHolder::PatternHolder()
    : minPatternLength_(std::numeric_limits<std::size_t>::max())
{ }

void PatternHolder::loadFromDb()
{
    typedef std::vector<std::string> KeywordStorageType;
    typedef Trinity::BuzHash::Hasher<Trinity::BuzHash::ToUpper> HasherType;

    patternMap_.clear();
    minPatternLength_ = std::numeric_limits<std::size_t>::max();

    QueryResult result = LoginDatabase.Query("SELECT keyword FROM spam_keywords");
    if (!result)
        return;

    KeywordStorageType keywords;
    keywords.reserve(result->GetRowCount());

    do {
        std::string msg = (*result)[0].GetString();

        if (msg.empty())
            continue;

        keywords.push_back(msg);
        minPatternLength_ = std::min(minPatternLength_, keywords.back().size());
    } while (result->NextRow());

    HasherType hasher;
    for (auto const &i : keywords) {
        hasher.reset(i, 0, minPatternLength_);
        patternMap_.insert(PatternMapType::value_type(hasher(), i));
    }
}

} // namespace Trinity
