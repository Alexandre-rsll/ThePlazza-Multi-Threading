/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Mutex
*/

#ifndef MUTEX_HPP
    #define MUTEX_HPP

#include <mutex>

class Mutex {
public:
    void lock() { _m.lock(); }
    void unlock() { _m.unlock(); }
    bool try_lock() { return _m.try_lock(); }

private:
    std::mutex _m;
};

class ScopedLock {
public:
    explicit ScopedLock(Mutex& m) : _m(m) { _m.lock(); }
    ~ScopedLock() { _m.unlock(); }

    ScopedLock(const ScopedLock&) = delete;
    ScopedLock& operator=(const ScopedLock&) = delete;

private:
    Mutex& _m;
};

#endif
