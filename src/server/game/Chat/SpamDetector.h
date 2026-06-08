#ifndef TRINITY_SPAM_DETECTOR_H
#define TRINITY_SPAM_DETECTOR_H

#include "PatternHolder.h"

#include <ting/shared_mutex.hpp>

#include <locale>
#include <string>

namespace Trinity {

class SpamDetector
{
    typedef ting::shared_mutex LockType;
    typedef ting::shared_lock<LockType> ReadGuardType;
    typedef std::lock_guard<LockType> WriteGuardType;

    SpamDetector();

public:
    static SpamDetector * instance();

    void initialize();

    bool isSpamMessage(std::string const &text) const;

private:
    Trinity::PatternHolder patternHolder_;
    std::locale locale_;

    mutable LockType lock_;
};

inline SpamDetector * SpamDetector::instance()
{
    static SpamDetector instance;
    return &instance;
}

} // namespace Trinity

#define sSpamDetector Trinity::SpamDetector::instance()

#endif // TRINITY_SPAM_DETECTOR_H
