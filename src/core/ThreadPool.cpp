/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** ThreadPool
*/

#include "core/ThreadPool.hpp"

ThreadPool::ThreadPool(std::size_t workerCount)
    : _maxPending(workerCount * 2)
{
    _threads.reserve(workerCount);
    for (std::size_t i = 0; i < workerCount; ++i)
        _threads.emplace_back([this] { workerLoop(); });
}

ThreadPool::~ThreadPool()
{
    _running = false;
    _cv.notify_all();
}

bool ThreadPool::submit(Task task)
{
    if (static_cast<std::size_t>(_pending.load()) >= _maxPending)
        return false;
    {
        ScopedLock lk(_queueMtx);
        _queue.push_back(std::move(task));
    }
    ++_pending;
    _cv.notify_one();
    return true;
}

void ThreadPool::workerLoop()
{
    while (true) {
        Task task;
        {
            std::unique_lock<Mutex> lk(_queueMtx);
            _cv.wait(lk, [this] { return !_running || !_queue.empty(); });
            if (!_running && _queue.empty())
                return;
            task = std::move(_queue.front());
            _queue.pop_front();
        }
        if (task.cook)
            task.cook(task.order);
        --_pending;
    }
}
