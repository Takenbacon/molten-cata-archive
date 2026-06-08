/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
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

#ifndef TRINITY_AI_EVENT_MAP_H
#define TRINITY_AI_EVENT_MAP_H

#include "Define.h"
#include <map>

class EventMap
{
    /**
    * Internal storage type.
    * Key: Time as uint32 when the event should occur.
    * Value: The event data as uint64.
    *
    * - Bit  0 - 31: Event Id.
    * - Bit 32 - 39: Group
    * - Bit 40 - 47: Phase
    * - bit 48 - 63: Unused
    * - Pattern: 0xUUUUPPGGEEEEEEEE
    */
    typedef std::multimap<uint32, uint64> EventStore;

    enum EventDataMask : uint64
    {
        EVENT_DATA_MASK_ID = 0x00000000FFFFFFFF,
        EVENT_DATA_MASK_GROUP = 0x000000FF00000000,
        EVENT_DATA_MASK_PHASE = 0x0000FF0000000000,
    };

    public:
        EventMap() : m_time(0), m_phase(0), m_lastEvent(0) { }

        /**
        * @name Reset
        * @brief Removes all scheduled events and resets time and phase.
        */
        void Reset()
        {
            m_eventMap.clear();
            m_time = 0;
            m_phase = 0;
        }

        /**
         * @name Update
         * @brief Updates the timer of the event map.
         * @param time Value to be added to time.
         */
        void Update(uint32 time)
        {
            m_time += time;
        }

        /**
        * @name GetTimer
        * @return Current timer value.
        */
        uint32 GetTimer() const
        {
            return m_time;
        }

        /**
        * @name GetPhaseMask
        * @return Active phases as mask.
        */
        uint8 GetPhaseMask() const
        {
            return m_phase;
        }

        /**
        * @name Empty
        * @return True, if there are no events scheduled.
        */
        bool Empty() const
        {
            return m_eventMap.empty();
        }

        /**
        * @name SetPhase
        * @brief Sets the phase of the map (absolute).
        * @param phase Phase which should be set. Values: 1 - 8. 0 resets phase.
        */
        void SetPhase(uint8 phase)
        {
            if (!phase)
                m_phase = 0;
            else if (phase <= 8)
                m_phase = (1 << (phase - 1));
        }

        /**
        * @name AddPhase
        * @brief Activates the given phase (bitwise).
        * @param phase Phase which should be activated. Values: 1 - 8
        */
        void AddPhase(uint8 phase)
        {
            if (phase && phase <= 8)
                m_phase |= (1 << (phase - 1));
        }

        /**
        * @name RemovePhase
        * @brief Deactivates the given phase (bitwise).
        * @param phase Phase which should be deactivated. Values: 1 - 8.
        */
        void RemovePhase(uint8 phase)
        {
            if (phase && phase <= 8)
                m_phase &= ~(1 << (phase - 1));
        }

        /**
        * @name ScheduleEvent
        * @brief Creates new event entry in map.
        * @param eventId The id of the new event.
        * @param time The time in milliseconds until the event occurs.
        * @param group The group which the event is associated to. Has to be between 1 and 8. 0 means it has no group.
        * @param phase The phase in which the event can occur. Has to be between 1 and 8. 0 means it can occur in all phases.
        */
        void ScheduleEvent(uint64 eventId, uint32 time, uint32 group = 0, uint8 phase = 0)
        {
            if (group && group <= 8)
                eventId |= (1LL << (group + 31));

            if (phase && phase <= 8)
                eventId |= (1LL << (phase + 39));

            m_eventMap.insert(EventStore::value_type(m_time + time, eventId));
        }

        /**
        * @name RescheduleEvent
        * @brief Cancels the given event and reschedules it.
        * @param eventId The id of the event.
        * @param time The time in milliseconds until the event occurs.
        * @param group The group which the event is associated to. Has to be between 1 and 8. 0 means it has no group.
        * @param phase The phase in which the event can occur. Has to be between 1 and 8. 0 means it can occur in all phases.
        */
        void RescheduleEvent(uint64 eventId, uint32 time, uint32 group = 0, uint8 phase = 0)
        {
            CancelEvent(eventId);
            ScheduleEvent(eventId, time, group, phase);
        }

        /**
        * @name RepeatEvent
        * @brief Repeats the mostly recently executed event.
        * @param time Time until the event occurs.
        */
        void Repeat(uint32 time)
        {
            m_eventMap.insert(EventStore::value_type(m_time + time, m_lastEvent));
        }

        /**
        * @name RepeatEvent
        * @brief Repeats the mostly recently executed event, Equivalent to Repeat(urand(minTime, maxTime).
        * @param minTime Minimum time until the event occurs.
        * @param maxTime Maximum time until the event occurs.
        */
        void Repeat(uint32 minTime, uint32 maxTime)
        {
            Repeat(urand(minTime, maxTime));
        }

        /**
        * @name PopEvent
        * @brief Remove the first event in the map.
        */
        void PopEvent()
        {
            if (!Empty())
                m_eventMap.erase(m_eventMap.begin());
        }

        /**
        * @name ExecuteEvent
        * @brief Returns the next event to execute and removes it from map.
        * @return Id of the event to execute.
        */
        uint32 ExecuteEvent()
        {
            while (!Empty())
            {
                EventStore::iterator itr = m_eventMap.begin();

                if (itr->first > m_time)
                    return 0;
                else if (m_phase && (itr->second & EVENT_DATA_MASK_PHASE) && !((itr->second >> 40) & m_phase))
                    m_eventMap.erase(itr);
                else
                {
                    uint32 eventId = (itr->second & EVENT_DATA_MASK_ID);
                    m_lastEvent = itr->second; // include phase/group
                    m_eventMap.erase(itr);
                    return eventId;
                }
            }

            return 0;
        }

        /**
        * @name GetEvent
        * @brief Returns the next event to execute.
        * @return Id of the event to execute.
        */
        uint32 GetEvent()
        {
            while (!Empty())
            {
                EventStore::iterator itr = m_eventMap.begin();

                if (itr->first > m_time)
                    return 0;
                else if (m_phase && (itr->second & 0xFF000000) && !(itr->second & (m_phase << 24)))
                    m_eventMap.erase(itr);
                else
                    return (itr->second & 0x0000FFFF);
            }

            return 0;
        }

        /**
        * @name DelayEvents
        * @brief Delay all events of the same group if specified, otherwise delay all events.
        * @param delay Amount of delay.
        * @param group Group of the events.
        */
        void DelayEvents(uint32 delay, uint32 group = 0)
        {
            if (group > 8 || Empty())
                return;

            if (m_time >= delay)
            {
                m_time -= delay;
                return;
            }

            EventStore delayed;

            for (EventStore::iterator itr = m_eventMap.begin(); itr != m_eventMap.end();)
            {
                if (!group || itr->second & (1LL << (group + 31)))
                {
                    delayed.insert(EventStore::value_type(itr->first + delay, itr->second));
                    itr = m_eventMap.erase(itr);
                }
                else
                    ++itr;
            }

            m_eventMap.insert(delayed.begin(), delayed.end());
        }

        /**
        * @name CancelEvent
        * @brief Cancels all events of the specified id.
        * @param eventId Event id to cancel.
        */
        void CancelEvent(uint64 eventId)
        {
            if (Empty())
                return;

            for (EventStore::iterator itr = m_eventMap.begin(); itr != m_eventMap.end();)
            {
                if (eventId == (itr->second & EVENT_DATA_MASK_ID))
                    m_eventMap.erase(itr++);
                else
                    ++itr;
            }
        }

        /**
        * @name CancelEventGroup
        * @brief Cancel events belonging to specified group.
        * @param group Group to cancel.
        */
        void CancelEventGroup(uint32 group)
        {
            if (!group || group > 8 || Empty())
                return;

            for (EventStore::iterator itr = m_eventMap.begin(); itr != m_eventMap.end();)
            {
                if (itr->second & (1LL << (group + 31)))
                    m_eventMap.erase(itr++);
                else
                    ++itr;
            }
        }

        /**
        * @name GetNextEventTime
        * @brief Returns closest occurence of specified event.
        * @param eventId Wanted event id.
        * @return Time of found event.
        */
        uint32 GetNextEventTime(uint64 eventId) const
        {
            if (Empty())
                return 0;

            for (EventStore::const_iterator itr = m_eventMap.begin(); itr != m_eventMap.end(); ++itr)
                if (eventId == (itr->second & EVENT_DATA_MASK_ID))
                    return itr->first;

            return 0;
        }

        /**
         * @name GetNextEventTime
         * @return Time of next event.
         */
        uint32 GetNextEventTime() const
        {
            return Empty() ? 0 : m_eventMap.begin()->first;
        }

        /**
        * @name IsInPhase
        * @brief Returns wether event map is in specified phase or not.
        * @param phase Wanted phase.
        * @return True, if phase of event map contains specified phase.
        */
        bool IsInPhase(uint8 phase)
        {
            return phase <= 8 && (!phase || m_phase & (1 << (phase - 1)));
        }

        /**
        * @name GetTimeUntilEvent
        * @brief Returns time in milliseconds until next event.
        * @param eventId of the event.
        * @return Time of next event.
        */
        uint32 GetTimeUntilEvent(uint64 eventId) const
        {
            for (EventStore::const_iterator itr = m_eventMap.begin(); itr != m_eventMap.end(); ++itr)
                if (eventId == (itr->second & EVENT_DATA_MASK_ID))
                    return itr->first - m_time;

            return std::numeric_limits<uint32>::max();
        }

    private:
        /**
        * @name m_time
        * @brief Internal timer.
        *
        * This does not represent the real date/time value.
        * It's more like a stopwatch: It can run, it can be stopped,
        * it can be resetted and so on. Events occur when this timer
        * has reached their time value. Its value is changed in the
        * Update method.
        */
        uint32 m_time;

        /**
        * @name m_phase
        * @brief Phase mask of the event map.
        *
        * Contains the phases the event map is in. Multiple
        * phases from 1 to 8 can be set with SetPhase or
        * AddPhase. RemovePhase deactives a phase.
        */
        uint8 m_phase;

        /**
        * @name m_eventMap
        * @brief Internal event storage map. Contains the scheduled events.
        *
        * See typedef at the beginning of the class for more
        * details.
        */
        EventStore m_eventMap;

        /**
        * @name m_lastEvent
        * @brief Stores information on the most recently executed event
        */
        uint64 m_lastEvent;
};

#endif
