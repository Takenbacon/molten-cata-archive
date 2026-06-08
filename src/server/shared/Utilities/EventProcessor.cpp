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

#include "EventProcessor.h"

EventProcessor::EventProcessor() :
    m_time(), m_aborting()
{ }

EventProcessor::~EventProcessor()
{
    KillAllEvents(true);
}

void EventProcessor::Update(uint32 p_time)
{
    // update time
    m_time += p_time;

    // main event loop
    EventMap::iterator i;
    while (((i = m_events.begin()) != m_events.end()) && i->first <= m_time)
    {
        // get and remove event from queue
        BasicEvent* event = i->second;
        m_events.erase(i);

        if (!event->m_toAbort)
        {
            if (event->Execute(m_time, p_time))
            {
                // completely destroy event if it is not re-added
                delete event;
            }
        }
        else
        {
            event->Abort(m_time);
            delete event;
        }
    }
}

void EventProcessor::KillAllEvents(bool force)
{
    // prevent event insertions
    m_aborting = true;

    // first, abort all existing events
    for (EventMap::iterator i = m_events.begin(); i != m_events.end();)
    {
        EventMap::iterator i_old = i;
        ++i;

        i_old->second->m_toAbort = true;
        i_old->second->Abort(m_time);
        if (force || i_old->second->IsDeletable())
        {
            delete i_old->second;

            // need per-element cleanup
            if (!force)
                m_events.erase(i_old);
        }
    }

    // fast clear event list (in force case)
    if (force)
        m_events.clear();
}

void EventProcessor::DeleteEventId(uint32 eventId, bool force)
{
    // prevent event insertions
    m_aborting = true;

    for (EventMap::iterator i = m_events.begin(); i != m_events.end();)
    {
        EventMap::iterator i_old = i;
        ++i;

        if (i_old->second->eventId == eventId)
        {
            i_old->second->m_toAbort = true;
            i_old->second->Abort(m_time);

            if (force || i_old->second->IsDeletable())
            {
                delete i_old->second;
                m_events.erase(i_old);
            }
        }
    }

    m_aborting = false;
}
