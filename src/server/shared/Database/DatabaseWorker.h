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

#ifndef _WORKERTHREAD_H
#define _WORKERTHREAD_H

#include "Define.h"
#include "MySQLFwd.h"
#include "SynchronizedQueue.h"

#include <thread>
#include <vector>

class SQLOperation;

class DatabaseWorker
{
    typedef Trinity::SynchronizedQueue<SQLOperation*> OperationQueue;

public:
    DatabaseWorker(MySQLConnectionInfo const &connectionInfo, uint8 numThreads,
                   MySQLConnectionInitHook initHookFnPtr);
    ~DatabaseWorker();

    int enqueue(SQLOperation *op);

    void stop();

private:
    void threadFunction(MySQLConnectionInfo const &connectionInfo,
                        MySQLConnectionInitHook initHookFnPtr);

    std::vector<std::thread> m_threads;
    OperationQueue m_queue;
};

#endif
