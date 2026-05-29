/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Process
*/

#ifndef PROCESS_HPP
    #define PROCESS_HPP

#include <sys/types.h>

class Process {
public:
    explicit Process(pid_t pid) noexcept : _pid(pid) {}
    ~Process();

    Process(const Process&) = delete;
    Process& operator=(const Process&) = delete;
    Process(Process&& other) noexcept : _pid(other._pid) { other._pid = -1; }
    Process& operator=(Process&&) noexcept;

    pid_t pid() const noexcept { return _pid; }
    bool isRunning() const noexcept;

private:
    pid_t _pid;
};

#endif
