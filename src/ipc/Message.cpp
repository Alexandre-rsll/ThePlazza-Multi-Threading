/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Message
*/

#include "ipc/Message.hpp"

#include <cstring>
#include <stdexcept>

std::vector<uint8_t> Message::pack() const
{
    std::vector<uint8_t> buf(sizeof(Message));
    std::memcpy(buf.data(), this, sizeof(Message));
    return buf;
}

Message Message::unpack(const std::vector<uint8_t>& data)
{
    if (data.size() < sizeof(Message))
        throw std::runtime_error("Message::unpack: buffer too small");
    Message msg;
    std::memcpy(&msg, data.data(), sizeof(Message));
    return msg;
}
