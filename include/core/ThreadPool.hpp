/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** ThreadPool
*/

#ifndef THREADPOOL_HPP
    #define THREADPOOL_HPP

#include <atomic>
#include <deque>
#include <functional>
#include <vector>

#include "core/ConditionVariable.hpp"
#include "core/Mutex.hpp"
#include "core/Thread.hpp"
#include "pizza/Pizza.hpp"

class ThreadPool {
public:
    struct Task {
        PizzaOrder order;
        std::function<void(const PizzaOrder&)> cook;
    };

    explicit ThreadPool(std::size_t workerCount);
    ~ThreadPool();

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;

    bool submit(Task task);
    std::size_t pending() const noexcept { return static_cast<std::size_t>(_pending.load()); }
    std::size_t capacity() const noexcept { return _maxPending; }

private:
    void workerLoop();

    std::deque<Task> _queue;
    Mutex _queueMtx;
    ConditionVariable _cv;
    std::vector<Thread> _threads;
    std::atomic<bool> _running{true};
    std::atomic<int> _pending{0};
    const std::size_t _maxPending;
};

#endif
