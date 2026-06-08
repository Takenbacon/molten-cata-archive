#include "WorldZoneScript.h"
#include "WorldZoneScriptMgr.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Map.h"
#include "Pet.h"
#include "MapManager.h"

WorldZoneScript::WorldZoneScript()
{
    m_Map    = nullptr;
    m_MapId  = 0;
    m_ZoneId = 0;
}

WorldZoneScript::~WorldZoneScript()
{
    m_Map    = nullptr;
    m_MapId  = 0;
    m_ZoneId = 0;

    m_players.clear();
}

bool WorldZoneScript::LoadWorldZoneScriptData(uint32 zoneId, uint32 mapId, Map* map)
{
    if (GetZoneId())
    {
        TC_LOG_ERROR("wzs", "WorldZoneScript::LoadWorldZoneScriptData: Could not load worldzonescript zoneId %u, because its loaded already.", GetZoneId());
        return false;
    }

    m_ZoneId = zoneId;
    m_MapId  = mapId;
    m_Map    = map;
    return true;
}

void WorldZoneScript::HandlePlayerEnterZone(Player* player, uint32 zoneId)
{
    m_players.insert(player->GetGUID());
    OnPlayerEnterZone(player);
}

void WorldZoneScript::HandlePlayerLeaveZone(Player* player, uint32 /*zone*/)
{
    m_players.erase(player->GetGUID());
    SendRemoveWorldStates(player);
    OnPlayerLeaveZone(player);
}

void WorldZoneScript::SendUpdateWorldState(uint32 field, uint32 value, uint32 areaId)
{
    for (GuidSet::iterator itr = m_players.begin(); itr != m_players.end(); ++itr)
    {
        if (Player* player = ObjectAccessor::FindPlayer(*itr))
        {
            if (areaId)
            {
                if (player->GetAreaId() != areaId)
                    continue;
            }

            player->SendUpdateWorldState(field, value);
        }
    }
}

void WorldZoneScript::DoRemoveAurasDueToSpellOnPlayers(uint32 spell)
{
    for (GuidSet::iterator itr = m_players.begin(); itr != m_players.end(); ++itr)
    {
        if (Player* player = ObjectAccessor::FindPlayer(*itr))
        {
            player->RemoveAurasDueToSpell(spell);

            if (Pet* pet = player->GetPet())
                pet->RemoveAurasDueToSpell(spell);
        }
    }
}

bool WorldZoneScript::HasPlayer(Player* player) const
{
    return m_players.find(player->GetGUID()) != m_players.end();
}

Player* WorldZoneScript::GetPlayer(ObjectGuid guid)
{
    if (!m_Map)
        return NULL;

    return m_Map->GetPlayer(guid);
}

Creature* WorldZoneScript::GetCreature(ObjectGuid guid)
{
    if (!m_Map)
        return NULL;

    return m_Map->GetCreature(guid);
}

GameObject* WorldZoneScript::GetGameObject(ObjectGuid guid)
{
    if (!m_Map)
        return NULL;

    return m_Map->GetGameObject(guid);
}

void WorldZoneScript::DespawnCreature(ObjectGuid & guid)
{
    if (guid.IsEmpty())
        return;

    if (Creature* creature = GetCreature(guid))
        creature->DespawnOrUnsummon();

    guid.Clear();
}

void WorldZoneScript::DespawnGO(ObjectGuid & guid)
{
    if (guid.IsEmpty())
        return;

    if (GameObject* go = GetGameObject(guid))
        go->Delete();

    guid.Clear();
}
