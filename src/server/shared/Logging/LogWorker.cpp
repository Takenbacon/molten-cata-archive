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

#include "LogWorker.h"
#include "LogOperation.h"

LogWorker::LogWorker()
{
    m_thread = std::thread(&LogWorker::run, this);
}

LogWorker::~LogWorker()
{
    m_queue.freeze();
    m_thread.join();

    LogOperation *request;
    while (m_queue.try_pop(request))
    {
        request->call();
        delete request;
    }
}

void LogWorker::enqueue(LogOperation *op)
{
    if (!m_queue.push(op))
        delete op;
}

void LogWorker::run()
{
    LogOperation *request;
    while (m_queue.pop(request))
    {
        request->call();
        delete request;
    }
}
