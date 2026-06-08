#include "WorldUpdateMgr.h"
#include "World.h"
#include "AuctionHouseMgr.h"
#include "WeatherMgr.h"
#include "GuildMgr.h"
#include "GameEventMgr.h"
#include "WorldZoneScriptMgr.h"

// Executed from top to bottom in order, must match WorldTimers enum also
pEvent UpdateEventsList[WUPDATE_COUNT] =
{
    &WorldUpdateMgr::HandleAuctionsTimePassed,          // WUPDATE_AUCTIONS
    &WorldUpdateMgr::HandleWeatherTimePassed,           // WUPDATE_WEATHERS
    &WorldUpdateMgr::HandleUptimeTimePassed,            // WUPDATE_UPTIME
    &WorldUpdateMgr::HandleCorpsesTimePassed,           // WUPDATE_CORPSES
    &WorldUpdateMgr::HandleEventsTimePassed,            // WUPDATE_EVENTS
    &WorldUpdateMgr::HandleCleanDBTimePassed,           // WUPDATE_CLEANDB
    &WorldUpdateMgr::HandleAutoBroadcastTimePassed,     // WUPDATE_AUTOBROADCAST
    &WorldUpdateMgr::HandleMailboxQueueTimePassed,      // WUPDATE_MAILBOXQUEUE
    &WorldUpdateMgr::HandleDeleteCharsTimePassed,       // WUPDATE_DELETECHARS
    &WorldUpdateMgr::HandleQueueBroadcastTimePassed,    // WUPDATE_QUEUEBROADCAST
    &WorldUpdateMgr::HandleTransferCharsTimePassed,     // WUPDATE_TRANSFERCHARS
    &WorldUpdateMgr::HandleGuildSaveTimePassed,         // WUPDATE_GUILDSAVE
    &WorldUpdateMgr::HandleMailReturnTimePassed,        // WUPDATE_MAILRETURN
    &WorldUpdateMgr::HandleBansTimePassed,              // WUPDATE_BANS
    &WorldUpdateMgr::HandleCreatureDiffsTimePassed,     // WUPDATE_CREATURE_DIFFS
    &WorldUpdateMgr::HandleCompleteTicketTimePassed,    // WUPDATE_COMPLETETICKETS
    &WorldUpdateMgr::HandleUpdateDiffLogTimePassed,     // WUPDATE_UPDATE_DIFF_LOG
    &WorldUpdateMgr::HandlePdumpRequestsTimePassed,     // WUPDATE_PDUMPREQUESTS
    &WorldUpdateMgr::HandleWorldZoneScriptsTimePassed,  // WUPDATE_WORLDZONESCRIPTS
};

void WorldUpdateMgr::Init()
{
    AddEvent(WUPDATE_AUCTIONS,          MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_WEATHERS,          1 * IN_MILLISECONDS);
    AddEvent(WUPDATE_QUEUEBROADCAST,    sWorld->getIntConfig(CONFIG_QUEUE_BROADCAST_INTERVAL) * IN_MILLISECONDS);
    AddEvent(WUPDATE_UPTIME,            sWorld->getIntConfig(CONFIG_UPTIME_UPDATE) * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_MAILBOXQUEUE,      2 * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_CLEANDB,           sWorld->getIntConfig(CONFIG_LOGDB_CLEARINTERVAL) * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_AUTOBROADCAST,     sWorld->getIntConfig(CONFIG_AUTOBROADCAST_INTERVAL));
    AddEvent(WUPDATE_DELETECHARS,       DAY * IN_MILLISECONDS);
    AddEvent(WUPDATE_CORPSES,           20 * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_TRANSFERCHARS,     5 * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_GUILDSAVE,         sWorld->getIntConfig(CONFIG_GUILD_SAVE_INTERVAL) * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_BANS,              5 * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_CREATURE_DIFFS,    30 * IN_MILLISECONDS);
    AddEvent(WUPDATE_COMPLETETICKETS,   5 * MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_UPDATE_DIFF_LOG,   sWorld->getIntConfig(CONFIG_INTERVAL_LOG_UPDATE));
    AddEvent(WUPDATE_PDUMPREQUESTS,     MINUTE * IN_MILLISECONDS);
    AddEvent(WUPDATE_WORLDZONESCRIPTS,  WORLDZONESCRIPT_UPDATE_INTERVAL);

    // WUPDATE_EVENTS and WUPDATE_MAILRETURN added in World::SetInitialWorldSettings
}

void WorldUpdateMgr::UpdateEvents(uint32 diff)
{
    ///- Update the different timers
    for (uint32 i = 0; i < WUPDATE_COUNT; ++i)
    {
        if (m_timers[i].GetCurrent() >= 0)
            m_timers[i].Update(diff);
        else
            m_timers[i].SetCurrent(0);

        if (m_timers[i].Passed())
        {
            uint32 eventStart = getMSTime();
            (this->*UpdateEventsList[i])();
            uint32 eventEnd = GetMSTimeDiffToNow(eventStart);
            if (eventEnd > SLOW_EVENT_LOG_TIME)
                TC_LOG_ERROR("performance", "Event (id: %u) executed in %ums", i, eventEnd);

            m_timers[i].Reset();
        }
    }
}

void WorldUpdateMgr::HandleAuctionsTimePassed()
{
    ///- Handle expired auctions
    sAuctionMgr->Update();

    sWorld->UpdateLiveStats();
}

void WorldUpdateMgr::HandleMailReturnTimePassed()
{
    sObjectMgr->ReturnOrDeleteOldMails(true);
}

void WorldUpdateMgr::HandleWeatherTimePassed()
{
    WeatherMgr::Update(uint32(m_timers[WUPDATE_WEATHERS].GetInterval()));
}

void WorldUpdateMgr::HandleQueueBroadcastTimePassed()
{
    if (sWorld->m_QueuedPlayer.empty())
        return;

    uint32 position = 1;
    // update position from iter to end()
    // iter point to first not updated socket, position store new position
    World::Queue::const_iterator iter = sWorld->m_QueuedPlayer.begin();
    std::advance(iter, sWorld->m_QueuePosition);
    position += sWorld->m_QueuePosition;
    for (; iter != sWorld->m_QueuedPlayer.end(); ++iter, ++position)
        (*iter)->SendAuthWaitQue(position);

    sWorld->m_QueuePosition = 0;
}

void WorldUpdateMgr::HandleUptimeTimePassed()
{
    uint32 tmpDiff = uint32(sWorld->m_gameTime - sWorld->m_startTime);
    uint32 maxOnlinePlayers = sWorld->GetMaxPlayerCount();

    PreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_UPD_UPTIME_PLAYERS);

    stmt->setUInt32(0, tmpDiff);
    stmt->setUInt16(1, uint16(maxOnlinePlayers));
    stmt->setUInt32(2, realmID);
    stmt->setUInt32(3, uint32(sWorld->m_startTime));

    LoginDatabase.Execute(stmt);
}

void WorldUpdateMgr::HandleMailboxQueueTimePassed()
{
    sWorld->ProcessMailboxQueue();
}

void WorldUpdateMgr::HandleCleanDBTimePassed()
{
    if (!sWorld->getIntConfig(CONFIG_LOGDB_CLEARTIME)) // if not enabled, ignore the timer
        return;

    PreparedStatement* stmt = LoginDatabase.GetPreparedStatement(LOGIN_DEL_OLD_LOGS);

    stmt->setUInt32(0, sWorld->getIntConfig(CONFIG_LOGDB_CLEARTIME));
    stmt->setUInt32(1, uint32(time(0)));

    LoginDatabase.Execute(stmt);
}

void WorldUpdateMgr::HandleAutoBroadcastTimePassed()
{
    if (!sWorld->getBoolConfig(CONFIG_AUTOBROADCAST))
        return;

    sWorld->SendAutoBroadcast();
}

void WorldUpdateMgr::HandleDeleteCharsTimePassed()
{
    Player::DeleteOldCharacters();
}

void WorldUpdateMgr::HandleCorpsesTimePassed()
{
    sObjectAccessor->RemoveOldCorpses();
}

void WorldUpdateMgr::HandleEventsTimePassed()
{
    uint32 nextGameEvent = sGameEventMgr->Update();
    m_timers[WUPDATE_EVENTS].SetInterval(nextGameEvent);
    m_timers[WUPDATE_EVENTS].Reset();
}

void WorldUpdateMgr::HandleTransferCharsTimePassed()
{
    sWorld->ProcessRealmTransfers();
}

void WorldUpdateMgr::HandleGuildSaveTimePassed()
{
    sGuildMgr->SaveGuilds();
}

void WorldUpdateMgr::HandleBansTimePassed()
{
    // Why in the world are we using a transaction here
    SQLTransaction trans = CharacterDatabase.BeginTransaction();
    trans->Append(CharacterDatabase.GetPreparedStatement(CHAR_DEL_EXPIRED_BANS));
    CharacterDatabase.CommitTransaction(trans);
}

void WorldUpdateMgr::HandleCreatureDiffsTimePassed()
{
    // sWorld->diffTimePerEntry.clear();
}

void WorldUpdateMgr::HandleCompleteTicketTimePassed()
{
    sWorld->ProcessPendingTickets();
}

void WorldUpdateMgr::HandleUpdateDiffLogTimePassed()
{
    sWorld->m_updateTimeAverage = m_timers[WUPDATE_UPDATE_DIFF_LOG].GetInterval() / sWorld->m_updateTimeCount;
    sWorld->m_updateTimeCount = 0;
}

void WorldUpdateMgr::HandlePdumpRequestsTimePassed()
{
    sWorld->ProcessPdumpRequests();
}

void WorldUpdateMgr::HandleWorldZoneScriptsTimePassed()
{
    sWorldZoneScriptMgr->Update(m_timers[WUPDATE_WORLDZONESCRIPTS].GetCurrent());
}