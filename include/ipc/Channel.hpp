/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Channel
*/

#ifndef CHANNEL_HPP
    #define CHANNEL_HPP

#include <utility>
#include "ipc/Message.hpp"

class Channel {
public:
    Channel() = default;
    Channel(int readFd, int writeFd) noexcept : _readFd(readFd), _writeFd(writeFd) {}

    Channel(const Channel&) = delete;
    Channel& operator=(const Channel&) = delete;

    Channel(Channel&& other) noexcept
        : _readFd(std::exchange(other._readFd, -1))
        , _writeFd(std::exchange(other._writeFd, -1))
    {}
    Channel& operator=(Channel&& other) noexcept;

    ~Channel() { close(); }

    Channel& operator<<(const Message& msg);
    Channel& operator>>(Message& msg);

    bool tryRead(Message& msg, int timeoutMs = 100) noexcept;
    int readFd() const noexcept { return _readFd; }
    int writeFd() const noexcept { return _writeFd; }
    void closeRead() noexcept;
    void closeWrite() noexcept;
    void close() noexcept;

    static std::pair<Channel, Channel> create();

private:
    int _readFd = -1;
    int _writeFd = -1;
};

#endif
