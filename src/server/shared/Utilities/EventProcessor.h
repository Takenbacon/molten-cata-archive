/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2009 MaNGOS <http://getmangos.com/>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef __EVENTPROCESSOR_H
#define __EVENTPROCESSOR_H

#include "Define.h"

#include <map>

// Note. All times are in milliseconds here.

struct BasicEvent
{
    BasicEvent() : m_toAbort() { }

    // override destructor to perform some actions on event removal
    virtual ~BasicEvent() { }

    // this method executes when the event is triggered
    // return false if event does not want to be deleted
    // e_time is execution time, p_time is update interval
    virtual bool Execute(uint64 /*e_time*/, uint32 /*p_time*/) = 0;

    // this event can be safely deleted
    virtual bool IsDeletable() const { return true; }

    // this method executes when the event is aborted
    virtual void Abort(uint64 /*e_time*/) { }

    // set by externals when the event is aborted, aborted events don't execute
    // and get Abort call when deleted
    bool m_toAbort;

    // these can be used for time offset control

    // time when the event was added to queue, filled by event handler
    uint64 m_addTime;

    // planned time of next execution, filled by event handler
    uint64 m_execTime;

    uint32 eventId;
};

class EventProcessor
{
    typedef std::multimap<uint64, BasicEvent*> EventMap;

public:
    EventProcessor();
    ~EventProcessor();

    void Update(uint32 time);
    void KillAllEvents(bool force);
    void AddEvent(BasicEvent* event, uint64 time, bool setAddTime = true, uint32 eventId = 0);
    void UpdateEventTime(BasicEvent* event, uint64 time);
    uint64 CalculateTime(uint64 offset) const;

    void DeleteEventId(uint32 eventId, bool force = true);

private:
    uint64 m_time;
    EventMap m_events;
    bool m_aborting;
};

inline void EventProcessor::AddEvent(BasicEvent* event, uint64 time, bool setAddTime, uint32 eventId)
{
    if (setAddTime)
        event->m_addTime = m_time;
    event->m_execTime = time;
    event->eventId = eventId;
    m_events.insert(EventMap::value_type(time, event));
}

inline void EventProcessor:: UpdateEventTime(BasicEvent* event, uint64 time)
{
    for (EventMap::const_iterator itr = m_events.begin(); itr != m_events.end(); ++itr)
    {
        if (itr->second == event)
        {
            event->m_execTime = time;
            m_events.erase(itr);
            m_events.insert(EventMap::value_type(time, event));
            return;
        }
    }
}

inline uint64 EventProcessor::CalculateTime(uint64 offset) const
{
    return m_time + offset;
}

#endif
