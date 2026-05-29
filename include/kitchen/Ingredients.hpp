/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Ingredients
*/

#ifndef INGREDIENTS_HPP
    #define INGREDIENTS_HPP

#include <array>
#include <atomic>
#include <chrono>
#include <string>

#include "core/ConditionVariable.hpp"
#include "core/Mutex.hpp"
#include "core/Thread.hpp"
#include "pizza/Pizza.hpp"

class Ingredients {
public:
    explicit Ingredients(std::chrono::milliseconds restockInterval);
    ~Ingredients();

    bool consume(const std::vector<Ingredient>& required);
    std::string status() const;

private:
    void restockLoop();

    mutable Mutex _mutex;
    std::array<int, static_cast<std::size_t>(Ingredient::Count)> _stock{};
    std::chrono::milliseconds _restockInterval;
    Mutex _stopMtx;

    ConditionVariable _stopCv;
    std::atomic<bool> _stop{false};
    Thread _restockThread;

    static constexpr int InitialStock = 5;
};

#endif
