/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Channel
*/

#include "ipc/Channel.hpp"

#include <stdexcept>
#include <sys/select.h>
#include <unistd.h>

Channel& Channel::operator=(Channel&& other) noexcept
{
    if (this != &other) {
        close();
        _readFd = std::exchange(other._readFd, -1);
        _writeFd = std::exchange(other._writeFd, -1);
    }
    return *this;
}

Channel& Channel::operator<<(const Message& msg)
{
    auto data = msg.pack();
    uint32_t size = static_cast<uint32_t>(data.size());

    if (::write(_writeFd, &size, sizeof(size)) != sizeof(size) ||
        ::write(_writeFd, data.data(), size) != static_cast<ssize_t>(size))
        throw std::runtime_error("Channel: write failed");
    return *this;
}

Channel& Channel::operator>>(Message& msg)
{
    uint32_t size = 0;

    if (::read(_readFd, &size, sizeof(size)) != sizeof(size))
        throw std::runtime_error("Channel: read failed (size)");
    std::vector<uint8_t> data(size);
    if (::read(_readFd, data.data(), size) != static_cast<ssize_t>(size))
        throw std::runtime_error("Channel: read failed (payload)");
    msg = Message::unpack(data);
    return *this;
}

bool Channel::tryRead(Message& msg, int timeoutMs) noexcept
{
    if (_readFd < 0)
        return false;
    fd_set rfds;
    FD_ZERO(&rfds);
    FD_SET(_readFd, &rfds);
    timeval tv{};
    tv.tv_sec = timeoutMs / 1000;
    tv.tv_usec = (timeoutMs % 1000) * 1000;

    int ret = ::select(_readFd + 1, &rfds, nullptr, nullptr, &tv);
    if (ret <= 0)
        return false;

    try {
        *this >> msg;
    } catch (...) {
        return false;
    }
    return true;
}

void Channel::closeRead() noexcept
{
    if (_readFd >= 0) {
        ::close(_readFd); _readFd = -1;
    }
}

void Channel::closeWrite() noexcept
{
    if (_writeFd >= 0) {
        ::close(_writeFd); _writeFd = -1;
    }
}

void Channel::close() noexcept
{
    closeRead();
    closeWrite();
}

std::pair<Channel, Channel> Channel::create()
{
    int p1[2];
    int p2[2];

    if (::pipe(p1) < 0 || ::pipe(p2) < 0)
        throw std::runtime_error("Channel::create: pipe() failed");
    return {Channel(p1[0], p2[1]), Channel(p2[0], p1[1])};
}
