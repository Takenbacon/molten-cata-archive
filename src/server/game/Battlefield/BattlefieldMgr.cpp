#include "BattlefieldMgr.h"
#include "Player.h"
#include "BattlefieldTB.h"

BattlefieldMgr::~BattlefieldMgr()
{
    for (BattlefieldMap::iterator itr = m_BattlefieldMap.begin(); itr != m_BattlefieldMap.end(); ++itr)
        delete itr->second;
}

void BattlefieldMgr::InitBattlefields()
{
    Battlefield* bfTB = new BattlefieldTB();
    bfTB->Init();
    bfTB->SetGUID(ObjectGuid(HighGuid::Battleground, bfTB->GetBattlefieldId() ^ 0x20000));
    AddZone(bfTB->GetZoneId(), bfTB);
}

void BattlefieldMgr::AddZone(uint32 zoneid, Battlefield* bf)
{
    m_BattlefieldMap[zoneid] = bf;
}

void BattlefieldMgr::HandlePlayerEnterZone(Player* player, uint32 zoneid)
{
    BattlefieldMap::iterator itr = m_BattlefieldMap.find(zoneid);
    if (itr == m_BattlefieldMap.end())
        return;

    Battlefield* bf = itr->second;
    bf->HandlePlayerEnterZone(player);
}

void BattlefieldMgr::HandlePlayerLeaveZone(Player* player, uint32 zoneid)
{
    BattlefieldMap::iterator itr = m_BattlefieldMap.find(zoneid);
    if (itr == m_BattlefieldMap.end())
        return;

    Battlefield* bf = itr->second;
    bf->HandlePlayerLeaveZone(player);
}

Battlefield* BattlefieldMgr::GetBattlefieldByZoneId(uint32 zoneid)
{
    BattlefieldMap::iterator itr = m_BattlefieldMap.find(zoneid);
    if (itr != m_BattlefieldMap.end())
        return itr->second;

    return NULL;
}

Battlefield* BattlefieldMgr::GetBattlefieldByBattlefieldId(uint32 battlefieldid)
{
    for (BattlefieldMap::iterator itr = m_BattlefieldMap.begin(); itr != m_BattlefieldMap.end(); ++itr)
    {
        if (itr->second->GetBattlefieldId() == battlefieldid)
            return itr->second;
    }

    return NULL;
}

Battlefield* BattlefieldMgr::GetBattlefieldByBattlefieldGUID(ObjectGuid guid)
{
    for (BattlefieldMap::iterator itr = m_BattlefieldMap.begin(); itr != m_BattlefieldMap.end(); ++itr)
    {
        if (itr->second->GetGUID() == guid)
            return itr->second;
    }

    return NULL;
}

void BattlefieldMgr::Update(uint32 diff)
{
    for (BattlefieldMap::iterator itr = m_BattlefieldMap.begin(); itr != m_BattlefieldMap.end(); ++itr)
        itr->second->Update(diff);
}
