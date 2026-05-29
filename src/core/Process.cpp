/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Process
*/

#include "core/Process.hpp"
#include <sys/wait.h>

Process& Process::operator=(Process&& other) noexcept
{
    if (this != &other) {
        _pid = other._pid;
        other._pid = -1;
    }
    return *this;
}

Process::~Process()
{
    if (_pid > 0)
        waitpid(_pid, nullptr, WNOHANG);
}

bool Process::isRunning() const noexcept
{
    if (_pid <= 0)
        return false;
    return kill(_pid, 0) == 0;
}
