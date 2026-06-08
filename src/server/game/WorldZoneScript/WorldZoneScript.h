#ifndef WORLDZONESCRIPT_H_
#define WORLDZONESCRIPT_H_

#include "Utilities/Util.h"
#include "SharedDefines.h"
#include "ZoneScript.h"

class Player;
class GameObject;
class WorldPacket;
class Creature;
class Unit;

class WorldZoneScript;

class WorldZoneScript : public ZoneScript
{
friend class WorldZoneScriptMgr;

public:
    WorldZoneScript();
    virtual ~WorldZoneScript();

    virtual void Initialize() { }

    bool LoadWorldZoneScriptData(uint32 zoneId, uint32 mapId, Map* map);

    void SendUpdateWorldState(uint32 field, uint32 value, uint32 areaId = 0);

    virtual void Update(uint32 /*diff*/) { }

    void HandlePlayerEnterZone(Player* player, uint32 zone);
    void HandlePlayerLeaveZone(Player* player, uint32 zone);

    void OnGameObjectCreate(GameObject*) { }
    void OnGameObjectRemove(GameObject*) { }

    void OnCreatureCreate(Creature*) { }
    void OnCreatureRemove(Creature*) { }

    Player* GetPlayer(ObjectGuid guid);
    Creature* GetCreature(ObjectGuid guid);
    GameObject* GetGameObject(ObjectGuid guid);

    bool HasPlayer(Player* player) const;
    void DoRemoveAurasDueToSpellOnPlayers(uint32 spell);

    uint32 GetZoneId() const { return m_ZoneId; }

    Map* GetMap() { return m_Map; }

    virtual void OnPlayerLeaveZone(Player* /*player*/) { }
    virtual void OnPlayerEnterZone(Player* /*player*/) { }
    virtual void OnPlayerEnterArea(Player* /*player*/, uint32 /*areaId*/) { }
    virtual void OnPlayerLeaveArea(Player* /*player*/, uint32 /*areaId*/) { }
    virtual void OnPlayerEnterWmoArea(Player* /*player*/,  uint32 /*wmoAreaId*/) { }
    virtual void OnPlayerLeaveWmoArea(Player* /*player*/,  uint32 /*wmoAreaId*/) { }

    template<typename Container>
    void DespawnGOContainer(Container & container)
    {
        for (auto guid : container)
            if (GameObject* go = GetGameObject(guid))
                go->Delete();

        container.clear();
    }

    template<typename Container>
    void DespawnCreatureContainer(Container & container)
    {
        for (auto guid : container)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();

        container.clear();
    }

    template <size_t N>
    void DespawnCreatureContainer(std::array<ObjectGuid, N> &container)
    {
        for (auto &guid : container)
        {
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();

            guid.Clear();
        }
    }

    void DespawnCreature(ObjectGuid & guid);
    void DespawnGO(ObjectGuid & guid);

protected:
    GuidSet m_players;
    uint32  m_ZoneId;
    uint32  m_MapId;
    Map*    m_Map;

    virtual void SendRemoveWorldStates(Player* /*player*/) { }
};

#endif
