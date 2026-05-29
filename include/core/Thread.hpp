/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Thread
*/

#ifndef THREAD_HPP
    #define THREAD_HPP

#include <thread>

class Thread {
public:
    Thread() = default;

    template<typename F, typename... Args>
    explicit Thread(F&& f, Args&&... args)
        : _thread(std::forward<F>(f), std::forward<Args>(args)...)
    {}

    Thread(const Thread&) = delete;
    Thread& operator=(const Thread&) = delete;

    Thread(Thread&&) noexcept = default;
    Thread& operator=(Thread&&) noexcept = default;

    ~Thread()
    {
        if (_thread.joinable())
            _thread.join();
    }

    [[nodiscard]] bool joinable() const noexcept { return _thread.joinable(); }
    void join() { _thread.join(); }

private:
    std::thread _thread;
};

#endif
