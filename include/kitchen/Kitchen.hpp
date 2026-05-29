/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Kitchen
*/

#ifndef KITCHEN_HPP
    #define KITCHEN_HPP

#include <chrono>

#include "core/Mutex.hpp"
#include "core/ThreadPool.hpp"
#include "ipc/Channel.hpp"
#include "kitchen/Ingredients.hpp"

class Kitchen {
public:
    Kitchen(int cookCount,
            std::chrono::milliseconds restockInterval,
            double multiplier,
            Channel channel);

    void run();

private:
    void cookPizza(const PizzaOrder& order);

    double _multiplier;
    Channel _channel;
    Ingredients _ingredients;
    ThreadPool _pool;
    Mutex _writeMtx;

    static constexpr auto IdleTimeout = std::chrono::seconds(5);
};

#endif
