#ifndef BATTLEFIELD_MGR_H_
#define BATTLEFIELD_MGR_H_

#include "Battlefield.h"

typedef std::map<uint32 /* zoneid */, Battlefield*> BattlefieldMap;

// class to handle player enter / leave / areatrigger / GO use events
class BattlefieldMgr
{
    BattlefieldMgr() { }
    ~BattlefieldMgr();

public:
    static BattlefieldMgr* instance()
    {
        static BattlefieldMgr mgr;
        return &mgr;
    }

    // create battlefield events
    void InitBattlefields();
    // called when a player enters an battlefield area
    void HandlePlayerEnterZone(Player* player, uint32 zoneid);
    // called when player leaves an battlefield area
    void HandlePlayerLeaveZone(Player* player, uint32 zoneid);
    // return assigned battlefield
    Battlefield* GetBattlefieldByZoneId(uint32 zoneid);
    Battlefield* GetBattlefieldByBattlefieldId(uint32 battlefieldid);
    Battlefield* GetBattlefieldByBattlefieldGUID(ObjectGuid guid);
    BattlefieldMap& GetBattlefieldMap() { return m_BattlefieldMap; }

    void Update(uint32 diff);

private:
    void AddZone(uint32 zoneid, Battlefield* bf);

    // maps the zone ids to an battlefield event
    // used in player event handling
    BattlefieldMap m_BattlefieldMap;
};

#define sBattlefieldMgr BattlefieldMgr::instance()

#endif
