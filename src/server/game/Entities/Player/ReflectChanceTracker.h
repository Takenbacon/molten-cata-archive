#ifndef REFLECTCHANCETRACKER_H
#define REFLECTCHANCETRACKER_H

#include "Define.h"

#include <map>

class ReflectChanceTracker
{
    struct ReflectInfo
    {
        uint32 timestamp_;
        uint32 schoolMask_;
        int32 chance_;
    };

    typedef std::map<uint32, ReflectInfo> StorageType;

public:
    void insert(uint32 spellId, uint32 schoolMask, int32 chance);

    void erase(uint32 spellId);

    int32 chance(uint32 schoolMask, uint32 timestamp) const;

private:
    StorageType storage_;
};

inline void ReflectChanceTracker::erase(uint32 spellId)
{
    storage_.erase(spellId);
}

#endif // REFLECTCHANCETRACKER_H
