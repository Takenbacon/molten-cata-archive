#ifndef WORLDUPDATE_MGR_H_
#define WORLDUPDATE_MGR_H_

#define SLOW_EVENT_LOG_TIME 100

/// Timers for different object refresh rates
enum WorldTimers
{
    WUPDATE_AUCTIONS,
    WUPDATE_WEATHERS,
    WUPDATE_UPTIME,
    WUPDATE_CORPSES,
    WUPDATE_EVENTS,
    WUPDATE_CLEANDB,
    WUPDATE_AUTOBROADCAST,
    WUPDATE_MAILBOXQUEUE,
    WUPDATE_DELETECHARS,
    WUPDATE_QUEUEBROADCAST,
    WUPDATE_TRANSFERCHARS,
    WUPDATE_GUILDSAVE,
    WUPDATE_MAILRETURN,
    WUPDATE_BANS,
    WUPDATE_CREATURE_DIFFS,
    WUPDATE_COMPLETETICKETS,
    WUPDATE_UPDATE_DIFF_LOG,
    WUPDATE_PDUMPREQUESTS,
    WUPDATE_WORLDZONESCRIPTS,

    WUPDATE_COUNT
};

class WorldUpdateMgr
{
    WorldUpdateMgr() { }
    ~WorldUpdateMgr() { }

    public:
        static WorldUpdateMgr * instance()
        {
            static WorldUpdateMgr mgr;
            return &mgr;
        }

        void Init();
        void AddEvent(uint32 eventId, time_t interval = 0) { m_timers[eventId].SetInterval(interval); }
        void UpdateEvents(uint32 diff);
        IntervalTimer GetEvent(uint32 eventId) { return m_timers[eventId]; }

        void HandleAuctionsTimePassed();
        void HandleMailReturnTimePassed();
        void HandleWeatherTimePassed();
        void HandleQueueBroadcastTimePassed();
        void HandleUptimeTimePassed();
        void HandleMailboxQueueTimePassed();
        void HandleCleanDBTimePassed();
        void HandleAutoBroadcastTimePassed();
        void HandleDeleteCharsTimePassed();
        void HandleCorpsesTimePassed();
        void HandleEventsTimePassed();
        void HandleTransferCharsTimePassed();
        void HandleGuildSaveTimePassed();
        void HandleBansTimePassed();
        void HandleCreatureDiffsTimePassed();
        void HandleCompleteTicketTimePassed();
        void HandleUpdateDiffLogTimePassed();
        void HandlePdumpRequestsTimePassed();
        void HandleWorldZoneScriptsTimePassed();

    private:
        IntervalTimer m_timers[WUPDATE_COUNT];
};

typedef void(WorldUpdateMgr::*pEvent)();

#define sWorldUpdateMgr WorldUpdateMgr::instance()

#endif
