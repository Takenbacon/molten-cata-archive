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

/** \file
    \ingroup Trinityd
 */

#include "RARunnable.h"
#include "RASocket.h"
#include "Log.h"
#include "World.h"

#include <ace/Reactor.h>

#if defined (ACE_HAS_EVENT_POLL) || defined (ACE_HAS_DEV_POLL)
  #include <ace/Dev_Poll_Reactor.h>
  typedef ACE_Dev_Poll_Reactor ReactorImplType;
#else
  #include <ace/TP_Reactor.h>
  typedef ACE_TP_Reactor ReactorImplType;
#endif

#include <ace/Acceptor.h>
#include <ace/SOCK_Acceptor.h>

void RARunnable::run(std::string const &raIp, std::uint16_t raPort)
{
    ReactorImplType imp;
    imp.max_notify_iterations(128);
    imp.restart(1);

    ACE_Reactor reactor(&imp);

    ACE_Acceptor<RASocket, ACE_SOCK_ACCEPTOR> acceptor;
    if (acceptor.open(ACE_INET_Addr(raPort, raIp.c_str()), &reactor) == -1)
    {
        TC_LOG_ERROR("server.worldserver", "Trinity RA can not bind to port %d on %s", raPort, raIp.c_str());
        return;
    }

    TC_LOG_INFO("server.worldserver", "Starting Trinity RA on port %d on %s", raPort, raIp.c_str());

    while (!sWorld->IsStopped())
    {
        ACE_Time_Value interval(0, 100000);
        if (reactor.run_reactor_event_loop(interval) == -1)
            break;
    }

    TC_LOG_DEBUG("server.worldserver", "Trinity RA thread exiting");
}
