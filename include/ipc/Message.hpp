/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Message
*/

#ifndef MESSAGE_HPP
    #define MESSAGE_HPP

#include <cstdint>
#include "pizza/Pizza.hpp"

enum class MessageType : uint8_t {
    Order,
    StatusRequest,
    Close,
    OrderComplete,
    StatusReply,
    Refuse,
};

struct StatusInfo {
    int cooksBusy;
    int pizzasPending;
    int stock[static_cast<int>(Ingredient::Count)];
};

struct Message {
    MessageType type{};
    PizzaOrder order{};
    StatusInfo status{};
    std::vector<uint8_t> pack() const;
    static Message unpack(const std::vector<uint8_t>& data);
};

#endif
