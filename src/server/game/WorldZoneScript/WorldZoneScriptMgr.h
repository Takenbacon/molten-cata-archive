#ifndef WORLDZONESCRIPT_MGR_H_
#define WORLDZONESCRIPT_MGR_H_

#include "WorldZoneScript.h"

class Player;
class ZoneScript;

struct WorldZoneScriptData
{
    uint32 zoneId;
    uint32 ScriptId;
};

enum WorldZoneScriptMgrData
{
    WORLDZONESCRIPT_UPDATE_INTERVAL = 1000
};

class WorldZoneScriptMgr
{
private:
    WorldZoneScriptMgr() { }
    ~WorldZoneScriptMgr();

public:
    static WorldZoneScriptMgr* instance()
    {
        static WorldZoneScriptMgr instance;
        return &instance;
    }

    void InitWorldZoneScripts();

    void Update(uint32 diff);

    void HandlePlayerEnterZone(Player* player, uint32 zoneId);
    void HandlePlayerLeaveZone(Player* player, uint32 zoneId);

    void HandlePlayerEnterArea(Player* player, uint32 zoneId, uint32 areaId);
    void HandlePlayerLeaveArea(Player* player, uint32 zoneId, uint32 areaId);

    void HandlePlayerEnterWmoArea(Player* player, uint32 zoneId, uint32 areaId);
    void HandlePlayerLeaveWmoArea(Player* player, uint32 zoneId, uint32 areaId);

    WorldZoneScript* GetWorldZoneScriptToZoneId(uint32 zoneId);
    ZoneScript* GetZoneScript(uint32 zoneId);

    void AddZone(uint32 zoneId, WorldZoneScript* wzs);

private:

    typedef std::vector<WorldZoneScript*> WorldZoneScriptSet;
    typedef std::map<uint32, WorldZoneScript*> WorldZoneScriptMap;
    typedef std::map<uint32, WorldZoneScriptData*> WorldZoneScriptDataMap;
    WorldZoneScriptSet _worldZoneScriptSet;
    WorldZoneScriptMap _worldZoneScriptMap;
    WorldZoneScriptDataMap _worldZoneScriptDatas;
};

#define sWorldZoneScriptMgr WorldZoneScriptMgr::instance()

#endif // WORLDZONESCRIPT_MGR_H_
