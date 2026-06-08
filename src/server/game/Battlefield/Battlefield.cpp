#include "Battlefield.h"
#include "BattlegroundMgr.h"

Battlefield::Battlefield()
{
    m_battlefieldId = 0;
    m_zoneId = 0;
    m_mapId = 0;
}

void Battlefield::HandlePlayerEnterZone(Player* player)
{
    if (IsInProgress())
    {
        if (!IsBattlefieldTeamFull(player->GetTeamId())) // Vacant spaces
            InvitePlayerToWar(player);
        else // No vacant spaces
        {
            m_PlayersToBeKicked[player->GetTeamId()][player->GetGUID()] = time(NULL) + 10;
            InvitePlayerToQueue(player);
        }
    }
    else if (IsInPrepStage())
        InvitePlayerToQueue(player);

    m_playersInBattlefield.push_back(player->GetGUID());
}

void Battlefield::HandlePlayerLeaveZone(Player* player)
{
    m_playersInBattlefield.remove(player->GetGUID());

    PlayerTimerMap::iterator itr = m_InvitedPlayers[player->GetTeamId()].find(player->GetGUID());
    if (itr != m_InvitedPlayers[player->GetTeamId()].end())
    {
        player->GetSession()->SendBfLeaveMessage(GetGUID(), BF_LEAVE_REASON_EXITED);
        m_InvitedPlayers[player->GetTeamId()].erase(itr);
    }

    m_PlayersToBeKicked[player->GetTeamId()].erase(player->GetGUID());
    RemovePlayerFromResurrectQueue(player->GetGUID());
}

void Battlefield::Update(uint32 diff)
{
    if (IsDisabled())
    {
        if (IsInProgress())
            EndBattle();

        return;
    }

    switch (Timer.Update(diff))
    {
        case BATTLEFIELD_TIMER_STATE_PREP_STAGE:
            HandlePrepStage(Timer.GetPrepStage());
            break;
        case BATTLEFIELD_TIMER_STATE_START_BATTLE:
            StartBattle();
            break;
        case BATTLEFIELD_TIMER_STATE_END_BATTLE:
            EndBattle();
            break;
        case BATTLEFIELD_TIMER_STATE_NONE:
        default:
            break;
    }

    if (!IsInProgress())
        return;

    if (m_KickPlayersTimer <= diff)
    {
        time_t now = time(NULL);
        for (uint8 team = 0; team < TEAM_NEUTRAL; team++)
        {
            for (PlayerTimerMap::iterator itr = m_InvitedPlayers[team].begin(); itr != m_InvitedPlayers[team].end();)
            {
                if (itr->second <= now)
                {
                    KickPlayerFromBattlefield(itr->first, true);
                    itr = m_InvitedPlayers[team].erase(itr);
                }
                else
                    itr++;
            }

            for (PlayerTimerMap::iterator itr = m_PlayersToBeKicked[team].begin(); itr != m_PlayersToBeKicked[team].end();)
            {
                if (itr->second <= now)
                {
                    KickPlayerFromBattlefield(itr->first, false);
                    itr = m_PlayersToBeKicked[team].erase(itr);
                }
                else
                    itr++;
            }
        }

        InvitePlayersInQueueToWar();
        InvitePlayersInZoneToWar();
        m_KickPlayersTimer = 1000;
    }
    else
        m_KickPlayersTimer -= diff;
}

void Battlefield::HandlePrepStage(uint32 stage)
{
    OnPrepStage(stage);
}

void Battlefield::EndBattle()
{
    m_isInProgress = false;
    Timer.Start();
    OnBattleEnd();
}

void Battlefield::StartBattle()
{
    m_isInProgress = true;
    InvitePlayersInQueueToWar();
    InvitePlayersInZoneToWar();
    OnBattleStart();
}

Creature* Battlefield::SpawnCreature(uint32 entry, float x, float y, float z, float o)
{
    Map* map = sMapMgr->FindBaseNonInstanceMap(m_mapId);
    if (!map)
    {
        TC_LOG_ERROR("bg.battlefield", "Battlefield::SpawnCreature: Can't create creature entry: %u, map not found", entry);
        ASSERT(false);
    }

    Creature* creature = new Creature();
    if (!creature->Create(map->GenerateLowGuid<HighGuid::Unit>(), map, PHASEMASK_NORMAL, entry, 0, 0, x, y, z, o))
    {
        TC_LOG_ERROR("bg.battlefield", "Battlefield::SpawnCreature: Can't create creature entry: %u", entry);
        delete creature;
        ASSERT(false);
    }

    creature->SetHomePosition(x, y, z, o);

    ASSERT(sObjectMgr->GetCreatureTemplate(entry));

    map->AddToMap(creature);

    return creature;
}

// Method for spawning gameobject on map
GameObject* Battlefield::SpawnGameObject(uint32 entry, float x, float y, float z, float o, float rotation0, float rotation1, float rotation2, float rotation3, GOState state)
{
    Map* map = sMapMgr->FindBaseNonInstanceMap(m_mapId);
    if (!map)
        return 0;

    GameObject* go = new GameObject;
    if (!go->Create(map->GenerateLowGuid<HighGuid::GameObject>(), entry, map, PHASEMASK_NORMAL, x, y, z, o, 0, 0, 0, 0, 100, state))
    {
        TC_LOG_ERROR("bg.battlefield", "Battlefield::SpawnGameObject: Cannot create gameobject template %u", entry);
        delete go;
        ASSERT(false);
    }

    map->AddToMap(go);

    return go;
}

Player* Battlefield::GetPlayer(ObjectGuid guid)
{
    Map* map = sMapMgr->FindBaseNonInstanceMap(m_mapId);
    if (!map)
        return NULL;

    return map->GetPlayer(guid);
}

Creature* Battlefield::GetCreature(ObjectGuid guid)
{
    Map* map = sMapMgr->FindBaseNonInstanceMap(m_mapId);
    if (!map)
        return NULL;

    return map->GetCreature(guid);
}

GameObject* Battlefield::GetGameObject(ObjectGuid guid)
{
    Map* map = sMapMgr->FindBaseNonInstanceMap(m_mapId);
    if (!map)
        return NULL;

    return map->GetGameObject(guid);
}

void Battlefield::SendWorldStateUpdate(uint32 field, uint32 value)
{
    for (BattlefieldPlayers::iterator itr = m_playersInBattlefield.begin(); itr != m_playersInBattlefield.end(); itr++)
    {
        if (Player* player = GetPlayer((*itr)))
            player->SendUpdateWorldState(field, value);
    }
}

void Battlefield::InvitePlayersInZoneToQueue()
{
    for (ObjectGuid guid : m_playersInBattlefield)
        if (Player* player = GetPlayer(guid))
            InvitePlayerToQueue(player);
}

void Battlefield::InvitePlayerToQueue(Player* player)
{
    if (player->getLevel() < m_MinLevel || player->IsGameMaster())
        return;

    if (std::find(m_PlayersInQueue[player->GetTeamId()].begin(), m_PlayersInQueue[player->GetTeamId()].end(), player->GetGUID()) != m_PlayersInQueue[player->GetTeamId()].end())
        return;

    uint32 requiredPlayers = sBattlegroundMgr->isTesting() ? 1 : m_MinPlayer;
    if (m_PlayersInQueue[player->GetTeamId()].size() <= requiredPlayers || m_PlayersInQueue[player->GetTeamId() == TEAM_HORDE ? TEAM_ALLIANCE : TEAM_HORDE].size() >= requiredPlayers)
        player->GetSession()->SendBfInvitePlayerToQueue(GetGUID());
}

void Battlefield::InvitePlayersInQueueToWar()
{
    for (uint8 team = 0; team < TEAM_NEUTRAL; ++team)
    {
        for (GuidDeque::const_iterator itr = m_PlayersInQueue[team].begin(); itr != m_PlayersInQueue[team].end();)
        {
            if (Player* player = ObjectAccessor::FindPlayer(*itr))
            {
                if (!IsBattlefieldTeamFull(player->GetTeamId()))
                {
                    InvitePlayerToWar(player);
                    itr = m_PlayersInQueue[team].erase(itr);
                }
                else // Battlefield is full for this team, end this queue loop
                    break;
            }
            else // No player found
                ++itr;
        }
    }
}

void Battlefield::InvitePlayersInZoneToWar()
{
    for (ObjectGuid guid : m_playersInBattlefield)
    {
        if (Player* player = GetPlayer(guid))
        {
            if (m_PlayersInWar[player->GetTeamId()].count(player->GetGUID()) || m_InvitedPlayers[player->GetTeamId()].count(player->GetGUID()))
                continue;

            if (!IsBattlefieldTeamFull(player->GetTeamId()))
                InvitePlayerToWar(player);
            else // Battlefield is full of players
            {
                if (m_PlayersToBeKicked[player->GetTeamId()].count(player->GetGUID()) == 0)
                    m_PlayersToBeKicked[player->GetTeamId()][player->GetGUID()] = time(NULL) + 10;
            }
        }
    }
}

void Battlefield::InvitePlayerToWar(Player* player)
{
    if (!player)
        return;

    if (player->IsInFlight())
        return;

    if (player->InArena() || player->GetBattleground() || player->IsGameMaster())
        return;

    // If the player does not match minimal level requirements for the battlefield, kick him
    if (player->getLevel() < m_MinLevel)
    {
        if (m_PlayersToBeKicked[player->GetTeamId()].count(player->GetGUID()) == 0)
            m_PlayersToBeKicked[player->GetTeamId()][player->GetGUID()] = time(NULL) + 10;
        return;
    }

    // Check if player is not already in war
    if (m_PlayersInWar[player->GetTeamId()].count(player->GetGUID()) || m_InvitedPlayers[player->GetTeamId()].count(player->GetGUID()))
        return;

    m_PlayersToBeKicked[player->GetTeamId()].erase(player->GetGUID());
    m_InvitedPlayers[player->GetTeamId()][player->GetGUID()] = time(NULL) + 60;
    player->GetSession()->SendBfInvitePlayerToWar(GetGUID(), m_zoneId, 60);
}

void Battlefield::PlayerAcceptInviteToWar(Player* player)
{
    if (!IsInProgress())
        return;

    // Player was not invited to battlefield, but accepted invite
    if (m_InvitedPlayers[player->GetTeamId()].find(player->GetGUID()) == m_InvitedPlayers[player->GetTeamId()].end())
        return;

    if (AddOrSetPlayerToCorrectBfGroup(player))
    {
        player->GetSession()->SendBfEntered(GetGUID());
        m_PlayersInWar[player->GetTeamId()].insert(player->GetGUID());
        m_InvitedPlayers[player->GetTeamId()].erase(player->GetGUID());

        if (player->isAFK())
            player->ToggleAFK();

        OnPlayerJoinWar(player);
    }
}

// Called in WorldSession::HandleBfQueueInviteResponse
void Battlefield::PlayerAcceptInviteToQueue(Player* player)
{
    // Add player in queue
    m_PlayersInQueue[player->GetTeamId()].push_back(player->GetGUID());

    // Send notification
    player->GetSession()->SendBfQueueInviteResponse(GetGUID(), m_zoneId, true, IsBattlefieldTeamFull(player->GetTeamId()));
}

// Called in WorldSession::HandleBfExitRequest
void Battlefield::AskToLeaveQueue(Player* player)
{
    // Remove player from queue
    for (GuidDeque::iterator itr = m_PlayersInQueue[player->GetTeamId()].begin(); itr != m_PlayersInQueue[player->GetTeamId()].end();)
    {
        if ((*itr) == player->GetGUID())
            itr = m_PlayersInQueue[player->GetTeamId()].erase(itr);
        else
            ++itr;
    }

    player->GetSession()->SendBfQueueInviteResponse(GetGUID(), m_zoneId, false, IsBattlefieldTeamFull(player->GetTeamId()));
}

void Battlefield::KickPlayerFromBattlefield(ObjectGuid guid, bool sendMessage)
{
    if (Player* player = GetPlayer(guid))
    {
        if (player->GetZoneId() == GetZoneId() && !player->IsGameMaster() && !player->IsInFlight())
        {
            player->TeleportTo(GetKickLocation());
            if (sendMessage)
                player->GetSession()->SendBfLeaveMessage(GetGUID());
            return;
        }
    }
    return;
}

Group* Battlefield::GetFreeBfRaid(TeamId TeamId)
{
    for (GuidUnorderedSet::const_iterator itr = m_Groups[TeamId].begin(); itr != m_Groups[TeamId].end(); ++itr)
        if (Group* group = sGroupMgr->GetGroupByGUID(itr->GetCounter()))
            if (!group->IsFull())
                return group;

    return NULL;
}

bool Battlefield::AddOrSetPlayerToCorrectBfGroup(Player* player)
{
    if (!player->IsInWorld())
        return false;

    if (Group* group = player->GetGroup())
        group->RemoveMember(player->GetGUID());

    Group* group = GetFreeBfRaid(player->GetTeamId());
    if (!group)
    {
        group = new Group;
        group->SetBattlefieldGroup(this);
        group->Create(player);
        m_Groups[player->GetTeamId()].insert(group->GetGUID());
    }
    else if (group->IsMember(player->GetGUID()))
    {
        uint8 subgroup = group->GetMemberGroup(player->GetGUID());
        player->SetBattlegroundOrBattlefieldRaid(group, subgroup);
    }
    else
        group->AddMember(player);

    return true;
}

void BattlefieldTimer::Fill(std::vector<uint32> prepStages, uint32 waitTime, uint32 warTime)
{
    m_PreparationStages = prepStages;
    m_WaitTime = waitTime;
    m_WarTime = warTime;
    m_Running = false;
    m_Timer = waitTime;
}

BattlefieldTimerState BattlefieldTimer::Update(uint32 diff)
{
    if (!m_Timer)
        return BATTLEFIELD_TIMER_STATE_NONE;

    if (sBattlegroundMgr->isTesting() && !m_Running && m_Timer > 30000)
        m_Timer = 30000;

    if (m_Timer > diff)
    {
        m_Timer -= diff;

        if (!m_Running && m_PrepStage < m_PreparationStages.size() && m_Timer <= m_PreparationStages[m_PrepStage])
        {
            m_PrepStage++;
            return BATTLEFIELD_TIMER_STATE_PREP_STAGE;
        }
    }
    else
    {
        if (!m_Running)
        {
            m_Running = true;
            m_Timer = m_WarTime;
            return BATTLEFIELD_TIMER_STATE_START_BATTLE;
        }
        else
        {
            m_Running = false;
            m_Timer = sBattlegroundMgr->isTesting() ? 30000 : m_WaitTime;
            return BATTLEFIELD_TIMER_STATE_END_BATTLE;
        }
    }

    return BATTLEFIELD_TIMER_STATE_NONE;
}

WorldSafeLocsEntry const* Battlefield::GetClosestGraveYard(Player* player)
{
    return sObjectMgr->GetClosestGraveYard(player->GetPositionX(), player->GetPositionY(), player->GetPositionZ(), player->GetMapId(), player->GetTeam());
}

void BattlefieldTimer::Start()
{
    m_Timer = sBattlegroundMgr->isTesting() ? 30000 : m_WaitTime;
    m_Running = false;
    m_PrepStage = 0;
}