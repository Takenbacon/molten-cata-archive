#include "DBCStructure.h"
#include "World.h"

bool AreaTableEntry::IsPvPSanctuary() const
{
    if (!sWorld->getBoolConfig(CONFIG_PVP_REALM_FEATURES_ENABLE))
        return false;
    // add a config option evtl.
    return ID == 2252 || ID == 2251 || ID == 289 || ID == 339;
}
