#include "DatabaseWorker.h"
#include "MySQLConnection.h"
#include "MySQLConnectionInfo.h"
#include "MySQLHelper.h"
#include "SQLOperation.h"

DatabaseWorker::DatabaseWorker(MySQLConnectionInfo const &connectionInfo, uint8 numThreads, MySQLConnectionInitHook initHookFnPtr)
{
    m_threads.reserve(numThreads);
    for (size_t i = 0; i < numThreads; ++i)
        m_threads.emplace_back(&DatabaseWorker::threadFunction, this, connectionInfo, initHookFnPtr);
}

DatabaseWorker::~DatabaseWorker()
{
    SQLOperation *op;
    while (m_queue.try_pop(op))
        delete op;
}

int DatabaseWorker::enqueue(SQLOperation *op)
{
    return (op && m_queue.push(op)) ? 0 : -1;
}

void DatabaseWorker::stop()
{
    m_queue.freeze();
    for (auto &thread : m_threads)
        thread.join();
}

void DatabaseWorker::threadFunction(MySQLConnectionInfo const &connectionInfo,
                                    MySQLConnectionInitHook initHookFnPtr)
{
    MySQLConnection thrConn;
    if (!thrConn.Open(connectionInfo, initHookFnPtr))
        return;

    SQLOperation *request;
    while (m_queue.pop(request))
    {
        request->execute(&thrConn);
        delete request;
    }

    MySQLHelper::stopThread();
}
