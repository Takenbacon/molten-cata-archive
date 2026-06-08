#include "BattlefieldTB.h"

void BattlefieldTB::Init()
{
    m_zoneId = BATTLEFIELD_TB_ZONEID;
    m_mapId = BATTLEFIELD_TB_MAPID;
    m_battlefieldId = BATTLEFIELDID_TB;
    m_RessurectTimer = BATTLEFIELD_TB_RESSURECT_TIME;
    m_MinLevel = BATTLEFIELD_TB_MINIMUM_LEVEL;
    m_MinPlayer = BATTLEFIELD_TB_MINIMUM_PLAYERS;
    m_MaxPlayer = BATTLEFIELD_TB_MAXIMUM_PLAYERS;
    m_KickPlayersTimer = 1000;
    m_BuildingsCaptured = 0;

    SetDefenderTeam(sWorld->getWorldState(WS_BATTLEFIELD_TB_DEFENDER) == 0 ? TEAM_ALLIANCE : TEAM_HORDE, false);

    if (Creature* announcer = SpawnCreature(BATTLEFIELD_TB_NPC_ANNOUNCER, TBAnnouncerPosition))
    {
        announcer->setActive(true);
        AnnouncerGUID = announcer->GetGUID();
    }

    for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_GATES; i++)
    {
        GameObject* gate = SpawnGameObject(TBGates[i].Entry, TBGates[i].Position, GO_STATE_ACTIVE);
        gate->setActive(true);
        Gates[i] = gate->GetGUID();
    }

    for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_SPIRES; i++)
    {
        GameObject* spire = SpawnGameObject(TBSpires[i].Entry, TBSpires[i].Position);
        Spires[i] = spire->GetGUID();
    }

    SpawnOrRespawnSpiritGuides(true);

    Timer.Fill(TBPrepStages, BATTLEFIELD_TB_WAIT_TIME, BATTLEFIELD_TB_WAR_TIME);
}

bool BattlefieldTB::IsDisabled()
{
    return !sWorld->getBoolConfig(CONFIG_BATTLEFIELD_TB_ENABLED);
}

void BattlefieldTB::HandlePlayerEnterZone(Player* player)
{
    Battlefield::HandlePlayerEnterZone(player);

    // Gates are closed for areas like D-Block or Cursed Depths, so need to teleport players that are inside them
    if (IsInProgress() || IsInPrepStage())
        TeleportPlayerIfNeeded(player);
}

void BattlefieldTB::HandlePlayerLeaveZone(Player* player)
{
    Battlefield::HandlePlayerLeaveZone(player);
}

void BattlefieldTB::OnPlayerJoinWar(Player* player)
{
    if (!player->IsAlive())
        player->ResurrectPlayer(1.0f);

    player->Dismount();

    if (player->GetTeamId() == GetDefenderTeam())
        player->TeleportTo(TBLocations[BATTLEFIELD_TB_DEFENDER_START_LOCATION]);
    else
        player->TeleportTo(TBLocations[BATTLEFIELD_TB_ATTACKER_START_LOCATION]);
}

void BattlefieldTB::OnPlayerLeaveWar(Player* player)
{
    // Remove all aura from WG /// @todo false we can go out of this zone on retail and keep Rank buff, remove on end of WG
    if (!player->GetSession()->PlayerLogout())
    {
        if (Creature* vehicle = player->GetVehicleCreatureBase())   // Remove vehicle of player if he logged out.
            vehicle->DespawnOrUnsummon();
    }

    player->RemoveAurasDueToSpell(BATTLEFIELD_TB_SPELL_VETERAN);
    player->RemoveAurasDueToSpell(BATTLEFIELD_TB_SPELL_RIDE_TOL_BARAD_VEHICLE);
}

WorldSafeLocsEntry const * BattlefieldTB::GetClosestGraveYard(Player* player)
{
    // If player is from the defending faction, he is teleported to Baradin Hold's
    // graveyard whether the battle is in progress or not
    if (player->GetTeamId() == GetDefenderTeam())
        return sWorldSafeLocsStore.LookupEntry(BATTLEFIELD_TB_WSL_BARADIN_HOLD);

    // If the battle is not in progress and player is not from the defending faction,
    // player is teleported to his faction's Tol Barad Peninsula graveyard
    if (!IsInProgress())
        return sWorldSafeLocsStore.LookupEntry(player->GetTeamId() == TEAM_ALLIANCE ? BATTLEFIELD_TB_WSL_ALLIANCE_DAILY : BATTLEFIELD_TB_WSL_HORDE_DAILY);

    // If the battle is in progress and the player is from the attacking faction,
    // find the nearest graveyard
    WorldSafeLocsEntry const* nearest = sWorldSafeLocsStore.LookupEntry(BATTLEFIELD_TB_WSL_IRONCLAD_GARRISON);
    float leastDist = player->GetDistance2d(nearest->x, nearest->y);
    for (uint8 i = uint8(BATTLEFIELD_TB_WSL_WEST_SPIRE); i < uint8(BATTLEFIELD_TB_WSL_BARADIN_HOLD); i++)
    {
        WorldSafeLocsEntry const* wsl = sWorldSafeLocsStore.LookupEntry(i);
        float dist = player->GetDistance2d(wsl->x, wsl->y);
        if (dist < leastDist)
        {
            leastDist = dist;
            nearest = wsl;
        }
    }

    return nearest;
}

void BattlefieldTB::HandleKill(Player* player, Unit* victim)
{
    if (player == victim)
        return;

    if (victim->GetTypeId() != TYPEID_PLAYER)
        return;
    
    if (player->GetTeamId() == victim->ToPlayer()->GetTeamId())
        return;

    // Check if they're in war

    player->CastSpell(player, BATTLEFIELD_TB_SPELL_VETERAN, true);
}

void BattlefieldTB::OnCreatureCreate(Creature* creature)
{
    if (creature->GetSpawnId() == 0)
        return;

    switch (creature->GetEntry())
    {
        case BATTLEFIELD_TB_NPC_TOWER_RANGE_FINDER:
        case BATTLEFIELD_TB_NPC_TOWER_CANNON_TARGET:
            return;
        // Alliance questgiver npcs
        case BATTLEFIELD_TB_NPC_BARADIN_GUARD_1:
        case BATTLEFIELD_TB_NPC_BARADIN_GUARD_2:
        case BATTLEFIELD_TB_NPC_WANSWORTH:
        case BATTLEFIELD_TB_NPC_PARKER:
        case BATTLEFIELD_TB_NPC_MAVEN_ZARA:
        case BATTLEFIELD_TB_NPC_BARADIN_GUARD:
        // Horde Infantry npcs
        case BATTLEFIELD_TB_NPC_H_DRUID_INFANTRY:
        case BATTLEFIELD_TB_NPC_H_MAGE_INFANTRY:
        case BATTLEFIELD_TB_NPC_H_ROGUE_INFANTRY:
        case BATTLEFIELD_TB_NPC_H_SHAMAN_INFANTRY:
            if (GetDefenderTeam() == TEAM_HORDE)
                HideNPC(creature, true);
            PrespawnedCreatures[TEAM_ALLIANCE].push_back(creature->GetGUID());
            break;
        // Horde questgiver npcs
        case BATTLEFIELD_TB_NPC_BARADIN_GRUNT_1:
        case BATTLEFIELD_TB_NPC_BARADIN_GRUNT_2:
        case BATTLEFIELD_TB_NPC_ZANOTH:
        case BATTLEFIELD_TB_NPC_GARNOTH:
        case BATTLEFIELD_TB_NPC_RHAGHA:
        case BATTLEFIELD_TB_NPC_HELLSCREAMS_SENTRY:
        // Alliance Infantry npcs
        case BATTLEFIELD_TB_NPC_A_HUNTER_INFANTRY:
        case BATTLEFIELD_TB_NPC_A_MAGE_INFANTRY:
        case BATTLEFIELD_TB_NPC_A_WARRIOR_INFANTRY:
        case BATTLEFIELD_TB_NPC_A_PALADIN_INFANTRY:
            if (GetDefenderTeam() == TEAM_ALLIANCE)
                HideNPC(creature, true);
            PrespawnedCreatures[TEAM_HORDE].push_back(creature->GetGUID());
            break;
        default:
            PrespawnedCreatures[TEAM_NEUTRAL].push_back(creature->GetGUID());
            break;
    }
}

void BattlefieldTB::OnGameObjectCreate(GameObject* go)
{
    if (go->GetSpawnId() == 0)
        return;

    switch (go->GetEntry())
    {
        case BATTLEFIELD_TB_GO_BARADINS_WARDENS_BANNER:
        case BATTLEFIELD_TB_GO_PORTAL_TO_STORMWIND:
            if (GetDefenderTeam() == TEAM_HORDE)
                HideGO(go, true);
            PrespawnedObjects[TEAM_ALLIANCE].push_back(go->GetGUID());
            break;
        case BATTLEFIELD_TB_GO_HELLSCREAMS_REACH_BANNER:
        case BATTLEFIELD_TB_GO_PORTAL_TO_ORGRIMMAR:
            if (GetDefenderTeam() == TEAM_ALLIANCE)
                HideGO(go, true);
            PrespawnedObjects[TEAM_HORDE].push_back(go->GetGUID());
            break;
        default:
            PrespawnedObjects[TEAM_NEUTRAL].push_back(go->GetGUID());
            break;
    }
}

void BattlefieldTB::FillOutOfZoneInitialWorldStates(WorldPacket& data)
{
    if (IsDisabled())
        return;

    data << uint32(BATTLEFIELD_TB_WORLDSTATE_BARADIN_HOLD_CONTROLLED_A) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
    data << uint32(BATTLEFIELD_TB_WORLDSTATE_BARADIN_HOLD_CONTROLLED_H) << uint32(GetDefenderTeam() == TEAM_HORDE);

    for (uint8 i = BATTLEFIELD_TB_GAMEOBJECT_WEST_SPIRE; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_SPIRES; i++)
    {
        if (GameObject* spire = GetGameObject(Spires[i]))
        {
            switch (spire->GetDestructibleState())
            {
                case GO_DESTRUCTIBLE_INTACT:
                    data << uint32(SpireAnnounce[i].WorldState[0]) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
                    data << uint32(SpireAnnounce[i].WorldState[1]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[2]) << uint32(GetDefenderTeam() == TEAM_HORDE);
                    data << uint32(SpireAnnounce[i].WorldState[3]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[4]) << uint32(0);
                    break;
                case GO_DESTRUCTIBLE_DAMAGED:
                    data << uint32(SpireAnnounce[i].WorldState[0]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[1]) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
                    data << uint32(SpireAnnounce[i].WorldState[2]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[3]) << uint32(GetDefenderTeam() == TEAM_HORDE);
                    data << uint32(SpireAnnounce[i].WorldState[4]) << uint32(0);
                    break;
                case GO_DESTRUCTIBLE_DESTROYED:
                    data << uint32(SpireAnnounce[i].WorldState[0]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[1]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[2]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[3]) << uint32(0);
                    data << uint32(SpireAnnounce[i].WorldState[4]) << uint32(1);
                    break;
            }
        }
    }

    if (IsInProgress())
    {
        uint32 timer = Timer.GetTime() / 1000;
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_TIME_REMAINING_TIMER) << uint32(time(NULL) + timer);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_ATTACKING) << uint32(GetDefenderTeam() == TEAM_HORDE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_HORDE_ATTACKING) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_SHOW_TIME_REMAINING_TIMER) << uint32(1);

        for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS; i++)
        {
            for (uint8 i = 0; i < CP_STATE_NONE; i++)
            {
                if (i == uint8(CapturePoint[i].GetLastState()))
                    data << uint32(CapturePointAnnounce[i].Message[i]) << uint32(1);
                else
                    data << uint32(CapturePointAnnounce[i].Message[i]) << uint32(0);
            }
        }
    }
    else
    {
        uint32 timer = Timer.GetTime() / 1000;
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_TIME_REMAINING_TIMER) << uint32(0);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_SHOW_TIME_REMAINING_TIMER) << uint32(0);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_NEXT_BATTLE_TIMER) << uint32(time(NULL) + timer);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_SHOW_NEXT_BATTLE_TIMER) << uint32(1);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_CONTROLLED) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_HORDE_CONTROLLED) << uint32(GetDefenderTeam() == TEAM_HORDE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_A) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_A) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_A) << uint32(GetDefenderTeam() == TEAM_ALLIANCE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_ICG_CONTROLLED_H) << uint32(GetDefenderTeam() == TEAM_HORDE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_WV_CONTROLLED_H) << uint32(GetDefenderTeam() == TEAM_HORDE);
        data << uint32(BATTLEFIELD_TB_WORLDSTATE_SW_CONTROLLED_H) << uint32(GetDefenderTeam() == TEAM_HORDE);
    }
}

void BattlefieldTB::FillInZoneInitialWorldStates(WorldPacket& data)
{
    if (IsDisabled())
        return;

    data << uint32(BATTLEFIELD_TB_WORLDSTATE_SHOW_BUILDINGS_CAPTURED) << uint32(IsInProgress());
    data << uint32(BATTLEFIELD_TB_WORLDSTATE_BUILDINGS_CAPTURED) << uint32(IsInProgress() ? m_BuildingsCaptured : 0);
}

void BattlefieldTB::OnPrepStage(uint32 stage)
{
    switch (stage)
    {
        case BATTLEFIELD_TB_PREP_STAGE_IN_5_MINUTES: // At 20 minutes
            Announce(BATTLEFIELD_TB_MESSAGE_PREP_IN_5);
            break;
        case BATTLEFIELD_TB_PREP_STAGE_IN_2_MINUTES: // At 17 minutes
            Announce(BATTLEFIELD_TB_MESSAGE_PREP_IN_2);
            break;
        case BATTLEFIELD_TB_PREP_STAGE_IN_1_MINUTE: // At 16 minutes
            Announce(BATTLEFIELD_TB_MESSAGE_PREP_IN_1);
            break;
        case BATTLEFIELD_TB_PREP_STAGE_START: // At 15 minutes
        {
            // Close gates
            HandleGates(false);

            // Hide mining nodes, npcs, etc
            HidePrespawnedObjectsAndNPCs(true);

            // Teleport all players in Baradin Hold
            WorldLocation pos = TBLocations[BATTLEFIELD_TB_BH_TELEPORT_LOCATION];
            sMapMgr->DoForAllMapsWithMapId(624, [pos](Map* map)
            {
                const Map::PlayerList& players = map->GetPlayers();
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    Player* player = itr->GetSource();
                    if (player)
                        player->TeleportTo(pos);
                }
            });

            // Gates are closed for areas like D-Block or Cursed Depths, so need to teleport players that are inside them.
            for (BattlefieldPlayers::iterator itr = m_playersInBattlefield.begin(); itr != m_playersInBattlefield.end(); itr++)
            {
                if (Player* player = ObjectAccessor::FindPlayer((*itr)))
                    TeleportPlayerIfNeeded(player);
            }

            InvitePlayersInZoneToQueue();
            break;
        }
        case BATTLEFIELD_TB_BATTLE_IN_1_MINUTE: // At 1 minute
            Announce(BATTLEFIELD_TB_MESSAGE_BATTLE_BEGIN_1_MIN);
            break;
        default:
            break;
    }
}

void BattlefieldTB::HidePrespawnedObjectsAndNPCs(bool apply)
{
    for (ObjectGuid guid : PrespawnedCreatures[TEAM_NEUTRAL])
    {
        if (Creature* creature = GetCreature(guid))
            HideNPC(creature, apply);
    }

    if (apply || (!apply && GetDefenderTeam() == TEAM_ALLIANCE))
    {
        for (ObjectGuid guid : PrespawnedCreatures[TEAM_ALLIANCE])
        {
            if (Creature* creature = GetCreature(guid))
                HideNPC(creature, apply);
        }
    }

    if (apply || (!apply && GetDefenderTeam() == TEAM_HORDE))
    {
        for (ObjectGuid guid : PrespawnedCreatures[TEAM_HORDE])
        {
            if (Creature* creature = GetCreature(guid))
                HideNPC(creature, apply);
        }
    }

    for (ObjectGuid guid : PrespawnedObjects[TEAM_NEUTRAL])
    {
        if (GameObject* go = GetGameObject(guid))
            HideGO(go, apply);
    }

    // Hide Baradin Wardens' Banners if the defenders are horde. only show them if the defenders are alliance
    if ((apply && GetDefenderTeam() == TEAM_HORDE) || (!apply && GetDefenderTeam() == TEAM_ALLIANCE))
    {
        for (ObjectGuid guid : PrespawnedObjects[TEAM_ALLIANCE])
        {
            if (GameObject* go = GetGameObject(guid))
                HideGO(go, apply);
        }
    }

    // Hide Hellscreams Reach' Banners if the defenders are alliance. only show them if the defenders are horde
    if ((apply && GetDefenderTeam() == TEAM_ALLIANCE) || (!apply && GetDefenderTeam() == TEAM_HORDE))
    {
        for (ObjectGuid guid : PrespawnedObjects[TEAM_HORDE])
        {
            if (GameObject* go = GetGameObject(guid))
                HideGO(go, apply);
        }
    }
}

void BattlefieldTB::OnBattleStart()
{
    Announce(BATTLEFIELD_TB_MESSAGE_BATTLE_STARTED);
    
    // DEBUG
    {
        HidePrespawnedObjectsAndNPCs(true);
        HandleGates(false);
    }

    // Spawn Capture Points
    for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS; i++)
    {
        GameObject* cp = SpawnGameObject(GetDefenderTeam() == TEAM_ALLIANCE ? TBCapturePoints[i].EntryA : TBCapturePoints[i].EntryH, TBCapturePoints[i].Position);
        CapturePoint[i] = TolbaradCapturePoint(cp, GetDefenderTeam(), this);
    }

    // Abandoned Siege Engines
    for (uint8 i = 0; i < 6; i++)
    {
        Creature* siegeEngine = SpawnCreature(BATTLEFIELD_TB_NPC_ABANDONED_SIEGE_ENGINE, AbandonedSiegeEnginePositions[i]);
        siegeEngine->setFaction(GetDefenderTeam() == TEAM_ALLIANCE ? 1735 : 1733);
        siegeEngine->setActive(true);
        SiegeEngines.push_back(siegeEngine->GetGUID());
    }

    // Global world state updates
    // @todo: I don't believe this lock is needed
    HashMapHolder<Player>::ReadGuardType guard(HashMapHolder<Player>::GetLock());
    for (HashMapHolder<Player>::MapType::const_iterator iter = sObjectAccessor->GetPlayers().begin(); iter != sObjectAccessor->GetPlayers().end(); iter++)
    {
        Player* player = iter->second;
        player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_TIME_REMAINING_TIMER, uint32(time(NULL) + (Timer.GetTime() / 1000)));
    }

    // Zone specific world state updates
    const Map::PlayerList& players = GetPlayersInMap();
    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
    {
        if (Player* player = itr->GetSource())
        {
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_NEXT_BATTLE_TIMER, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_TIME_REMAINING_TIMER, 1);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_BUILDINGS_CAPTURED, 1);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_BUILDINGS_CAPTURED, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_CONTROLLED, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_HORDE_CONTROLLED, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_ATTACKING, GetAttackerTeam() == TEAM_ALLIANCE);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_HORDE_ATTACKING, GetAttackerTeam() == TEAM_HORDE);
        }
    }
}

void BattlefieldTB::OnBattleEnd()
{
    if (m_BuildingsCaptured == BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS)
    {
        SetDefenderTeam(GetAttackerTeam());
        //Reward
    }

    for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS; i++)
        CapturePoint[i].Clear();

    for (ObjectGuid guid : SiegeEngines)
        if (Creature* siegeEngine = GetCreature(guid))
            siegeEngine->DespawnOrUnsummon();

    HidePrespawnedObjectsAndNPCs(false);
    HandleGates(true);
    SpawnOrRespawnSpiritGuides();
    RelocateDeadPlayers();

    // Global world state updates
    // @todo: I don't believe this lock is needed
    HashMapHolder<Player>::ReadGuardType guard(HashMapHolder<Player>::GetLock());
    for (HashMapHolder<Player>::MapType::const_iterator iter = sObjectAccessor->GetPlayers().begin(); iter != sObjectAccessor->GetPlayers().end(); iter++)
    {
        Player* player = iter->second;
        player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_TIME_REMAINING_TIMER, 0);
        player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_NEXT_BATTLE_TIMER, uint32(time(NULL) + (Timer.GetTime() / 1000)));
    }

    // Zone specific world state updates
    const Map::PlayerList& players = GetPlayersInMap();
    for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
    {
        if (Player* player = itr->GetSource())
        {
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_BUILDINGS_CAPTURED, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_TIME_REMAINING_TIMER, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_SHOW_NEXT_BATTLE_TIMER, 1);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_ATTACKING, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_HORDE_ATTACKING, 0);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_ALLIANCE_CONTROLLED, GetDefenderTeam() == TEAM_ALLIANCE);
            player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_HORDE_CONTROLLED, GetDefenderTeam() == TEAM_HORDE);
        }
    }
}

void BattlefieldTB::SetDefenderTeam(TeamId teamId, bool save)
{
    m_DefenderTeam = teamId;
    if (save)
        sWorld->setWorldState(WS_BATTLEFIELD_TB_DEFENDER, uint64(m_DefenderTeam));
}

void BattlefieldTB::Update(uint32 diff)
{
    Battlefield::Update(diff);

    if (IsDisabled())
        return;

    if (IsInProgress())
    {
        for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS; i++)
        {
            CapturePointState state = CapturePoint[i].Update(diff);
            if (state != CP_STATE_NONE)
            {
                if ((state == CP_STATE_ALLIANCE_GAINED_CONTROL && GetAttackerTeam() == TEAM_ALLIANCE) ||
                    (state == CP_STATE_HORDE_GAINED_CONTROL && GetAttackerTeam() == TEAM_HORDE))
                    m_BuildingsCaptured++;
                else if ((state == CP_STATE_ALLIANCE_LOST_CONTROL && GetAttackerTeam() == TEAM_ALLIANCE) ||
                    (state == CP_STATE_HORDE_LOST_CONTROL && GetAttackerTeam() == TEAM_HORDE))
                    m_BuildingsCaptured--;

                Announce(CapturePointAnnounce[i].Message[state]);

                const Map::PlayerList& players = GetPlayersInMap();
                for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
                {
                    if (Player* player = itr->GetSource())
                    {
                        for (uint8 i = 0; i < CP_STATE_NONE; i++)
                        {
                            if (i == state)
                                player->SendUpdateWorldState(CapturePointAnnounce[i].Message[i], 1);
                            else
                                player->SendUpdateWorldState(CapturePointAnnounce[i].Message[i], 0);
                        }

                        player->SendUpdateWorldState(BATTLEFIELD_TB_WORLDSTATE_BUILDINGS_CAPTURED, m_BuildingsCaptured);
                    }
                }

                if (m_BuildingsCaptured == BATTLEFIELD_TB_GAMEOBJECT_MAX_CAPTURE_POINTS)
                {
                    EndBattle();
                    break;
                }
            }
        }
    }

    if (m_RessurectTimer >= diff)
        m_RessurectTimer -= diff;
    else
    {
        for (ReviveQueue::iterator itr = m_ReviveQueue.begin(); itr != m_ReviveQueue.end(); itr++)
        {
            Creature* spiritGuide = GetCreature(itr->first);
            if (!spiritGuide)
                continue;

            spiritGuide->CastSpell(spiritGuide, BATTLEFIELD_TB_SPELL_SPIRIT_HEAL);
            spiritGuide->m_Events.AddEvent(new DelayEventCastSpell(spiritGuide, BATTLEFIELD_TB_SPELL_SLOW_FALL, itr->first, ObjectGuid::Empty, false), spiritGuide->m_Events.CalculateTime(1000));

            for (ObjectGuid playerGUID : itr->second)
            {
                Player* player = GetPlayer(playerGUID);
                if (!player || !player->IsInWorld())
                    continue;

                player->CastSpell(player, BATTLEFIELD_TB_SPELL_RESSURECTION_IMPACT_VISUAL, true);
                player->ResurrectPlayer(1.0f);
                player->CastSpell(player, 6962, true);
                player->CastSpell(player, 44535, true);
                player->CastSpell(player, BATTLEFIELD_TB_SPELL_SLOW_FALL, true);
            }
        }

        m_ReviveQueue.clear();
        m_RessurectTimer = BATTLEFIELD_TB_RESSURECT_TIME;
    }
}

void BattlefieldTB::SendAreaSpiritHealerQueryOpcode(Player* player, ObjectGuid guid)
{
    WorldPacket data(SMSG_AREA_SPIRIT_HEALER_TIME, 12);
    uint32 time = m_RessurectTimer;  // resurrect every 30 seconds

    data << guid << time;
    player->SendDirectMessage(&data);
}

void BattlefieldTB::AddPlayerToResurrectQueue(ObjectGuid spiritGuideGUID, ObjectGuid playerGUID)
{
    m_ReviveQueue[spiritGuideGUID].insert(playerGUID);

    if (Player* player = ObjectAccessor::FindPlayer(playerGUID))
        player->CastSpell(player, BATTLEFIELD_TB_SPELL_WAITING_TO_RESSURECT, true);
}

void BattlefieldTB::RemovePlayerFromResurrectQueue(ObjectGuid playerGUID)
{
    for (ReviveQueue::iterator itr = m_ReviveQueue.begin(); itr != m_ReviveQueue.end(); itr++)
        itr->second.erase(playerGUID);
}

void BattlefieldTB::RelocateDeadPlayers()
{
    WorldSafeLocsEntry const* wslBH = sWorldSafeLocsStore.LookupEntry(BATTLEFIELD_TB_WSL_BARADIN_HOLD);
    WorldSafeLocsEntry const* wslA = sWorldSafeLocsStore.LookupEntry(BATTLEFIELD_TB_WSL_ALLIANCE_DAILY);
    WorldSafeLocsEntry const* wslH = sWorldSafeLocsStore.LookupEntry(BATTLEFIELD_TB_WSL_HORDE_DAILY);
    WorldSafeLocsEntry const* wsl = nullptr;

    for (ReviveQueue::iterator itr = m_ReviveQueue.begin(); itr != m_ReviveQueue.end(); itr++)
    {
        for (ObjectGuid playerGUID : itr->second)
        {
            if (Player* player = GetPlayer(playerGUID))
            {
                if (player->GetTeamId() == GetDefenderTeam())
                    wsl = wslBH;
                else
                    wsl = player->GetTeamId() == TEAM_ALLIANCE ? wslA : wslH;

                player->TeleportTo(m_mapId, wsl->x, wsl->y, wsl->z, player->GetOrientation());
            }
        }
    }
}

void BattlefieldTB::Announce(uint8 message)
{
    if (Creature* announcer = GetCreature(AnnouncerGUID))
        sCreatureTextMgr->SendChat(announcer, message, ObjectGuid::Empty, CHAT_MSG_ADDON, LANG_ADDON, TEXT_RANGE_ZONE);
}

void BattlefieldTB::TeleportPlayerIfNeeded(Player* player)
{
    switch (player->GetAreaId())
    {
        case BATTLEFIELD_TB_AREA_D_BLOCK:
            TeleportPlayer(player, TBPlayerTeleportPositions[BATTLEFIELD_TB_PLAYER_TP_D_BLOCK]);
            break;
        case BATTLEFIELD_TB_AREA_THE_HOLE:
            TeleportPlayer(player, TBPlayerTeleportPositions[BATTLEFIELD_TB_PLAYER_TP_THE_HOLE]);
            break;
        case BATTLEFIELD_TB_AREA_CURSED_DEPTHS:
            TeleportPlayer(player, TBPlayerTeleportPositions[BATTLEFIELD_TB_PLAYER_TP_CURSED_DEPTHS]);
            break;
        case BATTLEFIELD_TB_AREA_BARADIN_HOLD:
            if (player->GetWMOAreaId() == BATTLEFIELD_TB_WMO_AREA_BH)
                player->TeleportTo(TBLocations[BATTLEFIELD_TB_BH_TELEPORT_LOCATION]);
            break;
    }
}

void BattlefieldTB::HandleGates(bool open)
{
    for (uint8 i = 0; i < BATTLEFIELD_TB_GAMEOBJECT_MAX_GATES; i++)
    {
        if (GameObject* gate = GetGameObject(Gates[i]))
            gate->SetGoState(open ? GO_STATE_ACTIVE : GO_STATE_READY);
    }
}

void BattlefieldTB::HideNPC(Creature* creature, bool apply)
{
    if (apply && creature->IsAlive() && creature->IsAIEnabled())
        creature->AI()->EnterEvadeMode();

    creature->SetPhaseMask(apply ? 2 : 1, true);
    creature->SetVisible(!apply);
}

void BattlefieldTB::HideGO(GameObject* go, bool apply)
{
    go->SetPhaseMask(apply ? 2 : 1, true);
    go->m_serverSideVisibility.SetValue(SERVERSIDE_VISIBILITY_GM, apply ? SEC_GAMEMASTER : SEC_PLAYER);
    go->UpdateObjectVisibility();
}

void BattlefieldTB::TeleportPlayer(Player* player, Position pos)
{
    player->TeleportTo(BATTLEFIELD_TB_MAPID, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation());
}

void BattlefieldTB::SpawnOrRespawnSpiritGuides(bool init)
{
    if (!init)
    {
        for (uint8 i = 0; i < 2; i++)
        {
            for (ObjectGuid guid : SpiritGuides[i])
            {
                if (Creature* spiritGuide = GetCreature(guid))
                    spiritGuide->DespawnOrUnsummon();
            }

            if (Creature* spiritGuide = GetCreature(PeninsulaSpiritGuides[i]))
                spiritGuide->DespawnOrUnsummon();

            SpiritGuides[i].clear();
            PeninsulaSpiritGuides[i].Clear();
        }
    }

    for (uint8 i = BATTLEFIELD_TB_SPIRIT_GUIDE_IRONCLAD_GARRISON; i < BATTLEFIELD_TB_SPIRIT_GUIDE_BARADIN_HOLD; i++)
    {
        Creature* spiritGuide = SpawnCreature(GetAttackerTeam() == TEAM_ALLIANCE ? TBSpiritGuide[i].EntryA : TBSpiritGuide[i].EntryH, TBSpiritGuide[i].Pos);
        spiritGuide->SetUInt32Value(UNIT_CHANNEL_SPELL, BATTLEFIELD_TB_SPELL_SPIRIT_HEAL_CHANNEL);
        SpiritGuides[GetAttackerTeam()].push_back(spiritGuide->GetGUID());
    }

    uint32 entry = GetDefenderTeam() == TEAM_ALLIANCE ? TBSpiritGuide[BATTLEFIELD_TB_SPIRIT_GUIDE_BARADIN_HOLD].EntryA : TBSpiritGuide[BATTLEFIELD_TB_SPIRIT_GUIDE_BARADIN_HOLD].EntryH;
    Creature* bhSpiritGuide = SpawnCreature(entry, TBSpiritGuide[BATTLEFIELD_TB_SPIRIT_GUIDE_BARADIN_HOLD].Pos);
    bhSpiritGuide->SetUInt32Value(UNIT_CHANNEL_SPELL, BATTLEFIELD_TB_SPELL_SPIRIT_HEAL_CHANNEL);
    SpiritGuides[GetDefenderTeam()].push_back(bhSpiritGuide->GetGUID());

    // Summon the Spirit Guides in Tol Barad Peninsula, only on Init()
    if (init)
    {
        for (uint8 i = 0; i < 2; i++)
        {
            Creature* spiritGuide = SpawnCreature(TBPeninsulaSpiritGuide[i].Entry, TBPeninsulaSpiritGuide[i].Pos);
            spiritGuide->SetUInt32Value(UNIT_CHANNEL_SPELL, BATTLEFIELD_TB_SPELL_SPIRIT_HEAL_CHANNEL);
            PeninsulaSpiritGuides[i] = spiritGuide->GetGUID();
        }
    }
}

void BattlefieldTB::OnGODestructibleStateChanged(GameObject * go, GameObjectDestructibleState state)
{
    switch (go->GetEntry())
    {
        case 204588: // BATTLEFIELD_TB_GAMEOBJECT_WEST_SPIRE
        case 204589: // BATTLEFIELD_TB_GAMEOBJECT_SOUTH_SPIRE
        case 204590: // BATTLEFIELD_TB_GAMEOBJECT_EAST_SPIRE
        {
            // Timer is extended by 5 minutes for each destroyed spire
            if (state == GO_DESTRUCTIBLE_DESTROYED)
                Timer.Extend(BATTLEFIELD_TB_SPIRE_DESTRUCTION_EXTEND_TIME);

            if (uint32 message = SpireAnnounce[go->GetEntry() - 204588].Message[state])
                Announce(message);

            const Map::PlayerList& players = GetPlayersInMap();
            for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            {
                if (Player* player = itr->GetSource())
                {
                    switch (state)
                    {
                        case GO_DESTRUCTIBLE_DAMAGED:
                            if (GetDefenderTeam() == TEAM_ALLIANCE)
                            {
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[0], 0);
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[1], 1);
                            }
                            else
                            {
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[2], 0);
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[3], 1);
                            }
                            break;
                        case GO_DESTRUCTIBLE_DESTROYED:
                            if (GetDefenderTeam() == TEAM_ALLIANCE)
                            {
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[1], 0);
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[4], 1);
                            }
                            else
                            {
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[3], 0);
                                player->SendUpdateWorldState(SpireAnnounce[go->GetEntry() - 204588].WorldState[4], 1);
                            }
                            break;
                        default:
                            break;
                    }
                }
            }
            break;
        }
        default:
            break;
    }
}

const Map::PlayerList& BattlefieldTB::GetPlayersInMap()
{
    Map* map = sMapMgr->FindMap(m_mapId, 0);
    ASSERT(map);
    return map->GetPlayers();
}

TolbaradCapturePoint::TolbaradCapturePoint(GameObject* flag, TeamId ownerTeam, BattlefieldTB* _tb) : m_FlagGUID(flag->GetGUID()), m_OwnerTeam(ownerTeam), m_Value(0), tb(_tb)
{
    flag->SetGoArtKit(ownerTeam == TEAM_ALLIANCE ? CP_ART_KIT_ALLIANCE : CP_ART_KIT_HORDE);

    GameObjectTemplate const* goinfo = flag->GetGOInfo();
    if (goinfo->type != GAMEOBJECT_TYPE_CAPTURE_POINT)
    {
        TC_LOG_ERROR("misc", "Tol Barad: GO %u is not capture point!", flag->GetEntry());
        return;
    }

    // get the needed values from goinfo
    m_MaxValue = goinfo->capturePoint.maxTime;
    m_MaxSpeed = m_MaxValue / (goinfo->capturePoint.minTime ? goinfo->capturePoint.minTime : 60);
    m_NeutralValuePct = goinfo->capturePoint.neutralPercent;
    m_MinValue = m_MaxValue * goinfo->capturePoint.neutralPercent / 100;

    if (m_OwnerTeam == TEAM_ALLIANCE)
    {
        m_Value = m_MaxValue;
        m_State = CP_STATE_ALLIANCE_GAINED_CONTROL;
    }
    else
    {
        m_Value = -m_MaxValue;
        m_State = CP_STATE_HORDE_GAINED_CONTROL;
    }
}

void TolbaradCapturePoint::Clear()
{
    if (GameObject* flag = tb->GetGameObject(m_FlagGUID))
    {
        for (uint8 i = 0; i < 2; i++)
        {
            for (ObjectGuid guid : m_PlayersInRange[i])
            {
                if (Player* player = tb->GetPlayer(guid))
                    player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldState1, 0);
            }
        }

        flag->Delete();
    }

    m_FlagGUID.Clear();
    m_PlayersInRange[TEAM_ALLIANCE].clear();
    m_PlayersInRange[TEAM_HORDE].clear();
}

CapturePointState TolbaradCapturePoint::Update(uint32 diff)
{
    if (GameObject* flag = tb->GetGameObject(m_FlagGUID))
    {
        for (ObjectGuid guid : tb->GetBattlefieldPlayers())
        {
            if (Player* player = tb->GetPlayer(guid))
            {
                if (player->IsOutdoorPvPActive() && player->IsWithinDistInMap(flag, flag->GetGOInfo()->capturePoint.radius))
                {
                    if (m_PlayersInRange[player->GetTeamId()].insert(guid).second)
                    {
                        player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldState1, 1);
                        player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldstate2, uint32(ceil((m_Value + m_MaxValue) / (2 * m_MaxValue) * 100.0f)));
                        player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldstate3, m_NeutralValuePct);
                    }
                }
                else if (m_PlayersInRange[player->GetTeamId()].count(guid) == 1)
                {
                    player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldState1, 0);
                    m_PlayersInRange[player->GetTeamId()].erase(guid);
                }
            }
        }

        // get the difference of numbers
        float fact_diff = ((float)m_PlayersInRange[0].size() - (float)m_PlayersInRange[1].size()) * diff / 1000;
        if (G3D::fuzzyEq(fact_diff, 0.0f))
            return CP_STATE_NONE;

        TeamId Challenger;
        float maxDiff = m_MaxSpeed * diff;

        if (fact_diff < 0) // Horde is majority
        {
            // Horde is already controlling completely
            if (m_OwnerTeam == TEAM_HORDE && m_Value <= -m_MaxValue)
                return CP_STATE_NONE;

            if (fact_diff < -maxDiff)
                fact_diff = -maxDiff;

            Challenger = TEAM_HORDE;
        }
        else // Alliance is majority
        {
            // Alliance is already controlling completely
            if (m_OwnerTeam == TEAM_ALLIANCE && m_Value >= m_MaxValue)
                return CP_STATE_NONE;

            if (fact_diff > maxDiff)
                fact_diff = maxDiff;

            Challenger = TEAM_ALLIANCE;
        }

        float oldValue = m_Value;
        CapturePointState oldState = m_State;
        TeamId oldTeam = m_OwnerTeam;

        m_Value += fact_diff;

        if (m_Value < -m_MinValue)                              // red
        {
            if (m_Value < -m_MaxValue)
                m_Value = -m_MaxValue;

            m_State = CP_STATE_HORDE_GAINED_CONTROL;
            m_OwnerTeam = TEAM_HORDE;
            flag->SetGoArtKit(CP_ART_KIT_HORDE);
        }
        else if (m_Value > m_MinValue)                          // blue
        {
            if (m_Value > m_MaxValue)
                m_Value = m_MaxValue;

            m_State = CP_STATE_ALLIANCE_GAINED_CONTROL;
            m_OwnerTeam = TEAM_ALLIANCE;
            flag->SetGoArtKit(CP_ART_KIT_ALLIANCE);
        }
        else                                                    // grey
        {
            if (m_OwnerTeam == TEAM_HORDE)
                m_State = CP_STATE_HORDE_LOST_CONTROL;
            else
                m_State = CP_STATE_ALLIANCE_LOST_CONTROL;

            m_OwnerTeam = TEAM_NEUTRAL;
            flag->SetGoArtKit(CP_ART_KIT_NEUTRAL);
        }

        if (G3D::fuzzyNe(m_Value, oldValue))
        {
            for (uint8 i = 0; i < 2; i++)
            {
                for (GuidUnorderedSet::iterator itr = m_PlayersInRange[i].begin(); itr != m_PlayersInRange[i].end();)
                {
                    if (Player* player = tb->GetPlayer(*itr))
                    {
                        player->SendUpdateWorldState(flag->GetGOInfo()->capturePoint.worldstate2, uint32(ceil((m_Value + m_MaxValue) / (2 * m_MaxValue) * 100.0f)));
                        itr++;
                    }
                    else
                        itr = m_PlayersInRange[i].erase(itr);
                }
            }
        }

        if (m_State != oldState)
            return m_State;
    }       

    return CP_STATE_NONE;
}