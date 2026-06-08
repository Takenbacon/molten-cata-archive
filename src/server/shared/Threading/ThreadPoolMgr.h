#ifndef THREAD_POOL_MGR_H
#define THREAD_POOL_MGR_H

#include "SynchronizedQueue.h"

#include <condition_variable>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

#include <cstddef>

class ThreadPoolMgr final
{
    typedef std::mutex LockType;

    typedef std::unique_lock<LockType> GuardType;

    typedef std::function<void()> FunctorType;

    typedef Trinity::SynchronizedQueue<FunctorType> QueueType;

private:
    ThreadPoolMgr();

public:
    static ThreadPoolMgr * instance()
    {
        static ThreadPoolMgr mgr;
        return &mgr;
    }

    void start(std::size_t numThreads);

    void stop();

    template <typename RequestType>
    void schedule(RequestType request)
    {
        GuardType g(lock_);
        if (queue_.push(std::move(request)))
            ++requestCount_;
    }

    void wait();

private:
    void threadFunc();

    QueueType queue_;

    std::vector<std::thread> threads_;

    int requestCount_;

    LockType lock_;

    std::condition_variable waitCond_;
};

#define sThreadPoolMgr ThreadPoolMgr::instance()

#endif //THREAD_POOL_MGR_H
