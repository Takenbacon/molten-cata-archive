#include "ReflectChanceTracker.h"
#include "Timer.h"

void ReflectChanceTracker::insert(uint32 spellId, uint32 schoolMask, int32 chance)
{
    ReflectInfo &reflectInfo = storage_[spellId];

    reflectInfo.timestamp_ = getMSTime();
    reflectInfo.schoolMask_ = schoolMask;
    reflectInfo.chance_ = chance;
}

int32 ReflectChanceTracker::chance(uint32 schoolMask, uint32 timestamp) const
{
    int32 chance = 0;
    for (StorageType::const_iterator i = storage_.begin(); i != storage_.end(); ++i)
    {
        ReflectInfo const &reflectInfo = i->second;
        if (reflectInfo.timestamp_ >= timestamp
                && (reflectInfo.schoolMask_ & schoolMask) != 0)
        {
            chance += reflectInfo.chance_;
        }
    }
    return chance;
}
