/*
 * Copyright (C) 2008-2014 TrinityCore <http://www.trinitycore.org/>
 * Copyright (C) 2005-2008  MaNGOS <http://getmangos.com/>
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

/** \file WorldSocketMgr.cpp
*  \ingroup u2w
*  \author Derex <derex101@gmail.com>
*/

#include "WorldSocketMgr.h"
#include "Log.h"
#include "Common.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "WorldSocket.h"
#include "WorldSocketAcceptor.h"
#include "ScriptMgr.h"
#include "MySQLHelper.h"
#include "Errors.h"
#include "SpinLock.hpp"
#include "Profiler/ProbePoint.hpp"

#include <ace/ACE.h>
#include <ace/Reactor.h>
#include <ace/Reactor_Impl.h>
#include <ace/TP_Reactor.h>
#include <ace/Dev_Poll_Reactor.h>
#include <ace/os_include/arpa/os_inet.h>
#include <ace/os_include/netinet/os_tcp.h>
#include <ace/os_include/sys/os_types.h>
#include <ace/os_include/sys/os_socket.h>

#include <atomic>
#include <mutex>
#include <set>
#include <thread>

#include <cassert>

/**
* This is a helper class to WorldSocketMgr, that manages
* network threads, and assigning connections from acceptor thread
* to other network threads
*/
class ReactorRunnable
{
    typedef std::atomic<long> AtomicInt;
    typedef std::set<WorldSocket*> SocketSet;

    typedef Trinity::SpinLock LockType;
    typedef std::lock_guard<LockType> GuardType;

public:
    ReactorRunnable() :
        m_Reactor(0),
        m_Connections(0)
    {
        ACE_Reactor_Impl* imp;

#if defined (ACE_HAS_EVENT_POLL) || defined (ACE_HAS_DEV_POLL)
        imp = new ACE_Dev_Poll_Reactor();
        imp->restart (1);
#else
        imp = new ACE_TP_Reactor();
#endif
        imp->max_notify_iterations (128);

        m_Reactor = new ACE_Reactor (imp, 1);
    }

    ~ReactorRunnable()
    {
        Stop();
        Wait();

        delete m_Reactor;
    }

    void Stop()
    {
        m_Reactor->end_reactor_event_loop();
    }

    void Start()
    {
        if (!m_thread.joinable())
            m_thread = std::thread([this] { threadFunc(); });
    }

    void Wait()
    {
        if (m_thread.joinable())
            m_thread.join();
    }

    long Connections() const
    {
        return m_Connections.load();
    }

    int AddSocket (WorldSocket* sock)
    {
        sock->AddReference();
        sock->reactor(m_Reactor);

        {
            GuardType guard(m_NewSockets_Lock);
            m_NewSockets.insert(sock);
        }

        ++m_Connections;
        return 0;
    }

    ACE_Reactor* GetReactor()
    {
        return m_Reactor;
    }

private:

    void AddNewSockets()
    {
        decltype(m_NewSockets) socketsToAdd;

        {
            GuardType guard(m_NewSockets_Lock);
            if (!m_NewSockets.empty())
                std::swap(m_NewSockets, socketsToAdd);
        }

        for (auto &sock : socketsToAdd)
        {
            if (sock->IsClosed())
            {
                sock->RemoveReference();
                --m_Connections;
            }
            else
                m_Sockets.insert(sock);
        }
    }

    void threadFunc()
    {
        TC_LOG_DEBUG("misc", "Network Thread Starting");

        assert(m_Reactor);

        SocketSet::iterator i, t;

        while (!m_Reactor->reactor_event_loop_done())
        {
            TC_PROBE1(worldserver, world_socket_mgr.thread.begin, this);

            // dont be too smart to move this outside the loop
            // the run_reactor_event_loop will modify interval
            ACE_Time_Value interval (0, 10000);

            if (m_Reactor->run_reactor_event_loop (interval) == -1)
                break;
            TC_PROBE1(worldserver, world_socket_mgr.event_loop.end, this);

            AddNewSockets();
            TC_PROBE1(worldserver, world_socket_mgr.new_sockets.end, this);

            for (i = m_Sockets.begin(); i != m_Sockets.end();)
            {
                if ((*i)->Update() == -1)
                {
                    t = i;
                    ++i;

                    (*t)->CloseSocket();
                    (*t)->RemoveReference();
                    --m_Connections;

                    m_Sockets.erase (t);
                }
                else
                    ++i;
            }

            TC_PROBE1(worldserver, world_socket_mgr.update.end, this);
        }

        TC_LOG_DEBUG("misc", "Network Thread exits");

        MySQLHelper::stopThread();
    }

    std::thread m_thread;

    ACE_Reactor* m_Reactor;
    AtomicInt m_Connections;

    SocketSet m_Sockets;

    SocketSet m_NewSockets;
    LockType m_NewSockets_Lock;
};

WorldSocketMgr::WorldSocketMgr() :
    m_NetThreads(0),
    m_NetThreadsCount(0),
    m_SockOutKBuff(-1),
    m_SockOutUBuff(65536),
    m_UseNoDelay(true),
    m_Acceptor (0) { }

WorldSocketMgr::~WorldSocketMgr()
{
    delete [] m_NetThreads;
    delete m_Acceptor;
}

int
WorldSocketMgr::StartReactiveIO (std::uint16_t port, const char* address)
{
    m_UseNoDelay = sConfigMgr->GetBoolDefault ("Network.TcpNodelay", true);

    int num_threads = sConfigMgr->GetIntDefault ("Network.Threads", 1);

    if (num_threads <= 0)
    {
        TC_LOG_ERROR("misc", "Network.Threads is wrong in your config file");
        return -1;
    }

    m_NetThreadsCount = static_cast<size_t> (num_threads + 1);

    m_NetThreads = new ReactorRunnable[m_NetThreadsCount];

    TC_LOG_DEBUG("misc", "Max allowed socket connections %d", ACE::max_handles());

    // -1 means use default
    m_SockOutKBuff = sConfigMgr->GetIntDefault ("Network.OutKBuff", -1);

    m_SockOutUBuff = sConfigMgr->GetIntDefault ("Network.OutUBuff", 65536);

    if (m_SockOutUBuff <= 0)
    {
        TC_LOG_ERROR("misc", "Network.OutUBuff is wrong in your config file");
        return -1;
    }

    m_Acceptor = new WorldSocketAcceptor;

    ACE_INET_Addr listen_addr (port, address);

    if (m_Acceptor->open(listen_addr, m_NetThreads[0].GetReactor(), ACE_NONBLOCK) == -1)
    {
        TC_LOG_ERROR("misc", "Failed to open acceptor, check if the port is free");
        return -1;
    }

    for (size_t i = 0; i < m_NetThreadsCount; ++i)
        m_NetThreads[i].Start();

    return 0;
}

int
WorldSocketMgr::StartNetwork (std::uint16_t port, const char* address)
{
    if (StartReactiveIO(port, address) == -1)
        return -1;
    return 0;
}

void
WorldSocketMgr::StopNetwork()
{
    if (m_Acceptor)
    {
        m_Acceptor->close();
    }

    if (m_NetThreadsCount != 0)
    {
        for (size_t i = 0; i < m_NetThreadsCount; ++i)
            m_NetThreads[i].Stop();
    }

    Wait();
}

void
WorldSocketMgr::Wait()
{
    if (m_NetThreadsCount != 0)
    {
        for (size_t i = 0; i < m_NetThreadsCount; ++i)
            m_NetThreads[i].Wait();
    }
}

int
WorldSocketMgr::OnSocketOpen (WorldSocket* sock)
{
    // set some options here
    if (m_SockOutKBuff >= 0)
    {
        if (sock->peer().set_option (SOL_SOCKET,
            SO_SNDBUF,
            (void*) & m_SockOutKBuff,
            sizeof (int)) == -1 && errno != ENOTSUP)
        {
            TC_LOG_ERROR("misc", "WorldSocketMgr::OnSocketOpen set_option SO_SNDBUF");
            return -1;
        }
    }

    static const int ndoption = 1;

    // Set TCP_NODELAY.
    if (m_UseNoDelay)
    {
        if (sock->peer().set_option (ACE_IPPROTO_TCP,
            TCP_NODELAY,
            (void*)&ndoption,
            sizeof (int)) == -1)
        {
            TC_LOG_ERROR("misc", "WorldSocketMgr::OnSocketOpen: peer().set_option TCP_NODELAY errno = %s", ACE_OS::strerror (errno));
            return -1;
        }
    }

    sock->m_OutBufferSize = static_cast<size_t> (m_SockOutUBuff);

    // we skip the Acceptor Thread
    size_t min = 1;

    assert(m_NetThreadsCount >= 1);

    for (size_t i = 1; i < m_NetThreadsCount; ++i)
        if (m_NetThreads[i].Connections() < m_NetThreads[min].Connections())
            min = i;

    return m_NetThreads[min].AddSocket (sock);
}
