#include "WorldZoneScriptMgr.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"

WorldZoneScriptMgr::~WorldZoneScriptMgr()
{
    for (WorldZoneScriptSet::iterator itr = _worldZoneScriptSet.begin(); itr != _worldZoneScriptSet.end(); ++itr)
        delete *itr;

    for (WorldZoneScriptDataMap::iterator itr = _worldZoneScriptDatas.begin(); itr != _worldZoneScriptDatas.end(); ++itr)
        delete itr->second;

    _worldZoneScriptDatas.clear();
    _worldZoneScriptMap.clear();
}

void WorldZoneScriptMgr::InitWorldZoneScripts()
{
    uint32 oldMSTime = getMSTime();

    //                                                 0       1 
    QueryResult result = WorldDatabase.Query("SELECT zoneId, ScriptName FROM worldzonescript_template");

    if (!result)
    {
        TC_LOG_ERROR("server.loading", ">> Loaded 0 worldzonescripts. DB table `worldzonescript_template` is empty.");
        return;
    }

    uint32 count = 0;
    uint32 zoneID = 0;

    do
    {
        Field* fields = result->Fetch();

        zoneID = fields[0].GetUInt32();

        WorldZoneScriptData* data = new WorldZoneScriptData();
        data->zoneId = zoneID;
        data->ScriptId = sObjectMgr->GetScriptId(fields[1].GetCString());

        _worldZoneScriptDatas[zoneID] = data;

        ++count;
    } while (result->NextRow());

    if (!_worldZoneScriptDatas.empty())
    {
        WorldZoneScript* wzs;

        for (auto wzsData : _worldZoneScriptDatas)
        {
            WorldZoneScriptDataMap::iterator iter = _worldZoneScriptDatas.find(wzsData.first);
            if (iter == _worldZoneScriptDatas.end())
            {
                TC_LOG_ERROR("sql.sql", "Could not initialize worldzonescript object for zoneID %u; No entry in database.", uint32(wzsData.first));
                continue;
            }

            wzs = sScriptMgr->CreateWorldZoneScript(iter->second);
            if (wzs)
            {
                if (AreaTableEntry const* areaEntry = GetAreaEntryByAreaID(iter->second->zoneId))
                {
                    if (!areaEntry || areaEntry->zone)
                    {
                        TC_LOG_ERROR("wzs", "Could not initialize worldzonescript object for zoneID %u; Bad zoneId.", iter->second->zoneId);
                        delete wzs;
                        continue;
                    }

                    if (!wzs->LoadWorldZoneScriptData(areaEntry->ID, areaEntry->mapid, sMapMgr->FindMap(areaEntry->mapid, 0)))
                    {
                        delete wzs;
                        continue;
                    }
                    else
                        AddZone(areaEntry->ID, wzs);
                }

                wzs->Initialize();
                _worldZoneScriptSet.push_back(wzs);
            }
            else
            {
                TC_LOG_ERROR("wzs", "Could not initialize worldzonescript object for zoneID %u; Got NULL pointer from script.", uint32(wzsData.first));
                continue;
            }
        }
    }

    TC_LOG_INFO("server.loading", ">> Loaded %u worldzonescript definitions in %u ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void WorldZoneScriptMgr::AddZone(uint32 zoneId, WorldZoneScript* wzs)
{
    _worldZoneScriptMap[zoneId] = wzs;
}

void WorldZoneScriptMgr::HandlePlayerEnterZone(Player* player, uint32 zoneId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (wzs->HasPlayer(player))
        return;

    wzs->HandlePlayerEnterZone(player, zoneId);
    TC_LOG_DEBUG("wzs", "Player %u entered worldzonescript, ZoneId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId());
}

void WorldZoneScriptMgr::HandlePlayerLeaveZone(Player* player, uint32 zoneId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (!wzs->HasPlayer(player))
        return;

    wzs->HandlePlayerLeaveZone(player, zoneId);
    TC_LOG_DEBUG("wzs", "Player %u left worldzonescript, ZoneId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId());
}

void WorldZoneScriptMgr::HandlePlayerEnterArea(Player* player, uint32 zoneId, uint32 areaId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (!wzs)
        return;

    wzs->OnPlayerEnterArea(player, areaId);
    TC_LOG_DEBUG("wzs", "Player %u entered worldzonescript area, ZoneId %u, AreaId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId(), areaId);
}

void WorldZoneScriptMgr::HandlePlayerLeaveArea(Player* player, uint32 zoneId, uint32 areaId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (!wzs)
        return;

    wzs->OnPlayerLeaveArea(player, areaId);
    TC_LOG_DEBUG("wzs", "Player %u left worldzonescript area, ZoneId %u, AreaId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId(), areaId);
}

void WorldZoneScriptMgr::HandlePlayerEnterWmoArea(Player* player, uint32 zoneId, uint32 wmoAreaId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (!wzs)
        return;

    wzs->OnPlayerEnterWmoArea(player, wmoAreaId);
    TC_LOG_DEBUG("wzs", "Player %u entered worldzonescript WMO area, ZoneId %u, AreaId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId(), wmoAreaId);
}

void WorldZoneScriptMgr::HandlePlayerLeaveWmoArea(Player* player, uint32 zoneId, uint32 wmoAreaId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
        return;

    WorldZoneScript* wzs = itr->second;
    if (!wzs)
        return;

    wzs->OnPlayerLeaveWmoArea(player, wmoAreaId);
    TC_LOG_DEBUG("wzs", "Player %u left worldzonescript WMO area, ZoneId %u, AreaId %u", player->GetGUID().GetCounter(), itr->second->GetZoneId(), wmoAreaId);
}

void WorldZoneScriptMgr::Update(uint32 diff)
{
    for (WorldZoneScriptSet::iterator itr = _worldZoneScriptSet.begin(); itr != _worldZoneScriptSet.end(); ++itr)
        (*itr)->Update(diff);
}

WorldZoneScript* WorldZoneScriptMgr::GetWorldZoneScriptToZoneId(uint32 zoneId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
    {
        // no handle for this zone, return
        return NULL;
    }

    return itr->second;
}

ZoneScript* WorldZoneScriptMgr::GetZoneScript(uint32 zoneId)
{
    WorldZoneScriptMap::iterator itr = _worldZoneScriptMap.find(zoneId);
    if (itr == _worldZoneScriptMap.end())
    {
        // no handle for this zone, return
        return NULL;
    }

    return itr->second;
}