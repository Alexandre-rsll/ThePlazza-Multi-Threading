/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Ingredients
*/

#include "kitchen/Ingredients.hpp"
#include <sstream>

Ingredients::Ingredients(std::chrono::milliseconds restockInterval)
    : _restockInterval(restockInterval)
{
    _stock.fill(InitialStock);
    _restockThread = Thread([this] {restockLoop(); });
}

Ingredients::~Ingredients()
{
    _stop = true;
    _stopCv.notify_all();
}

bool Ingredients::consume(const std::vector<Ingredient>& required)
{
    ScopedLock lock(_mutex);

    for (auto ing : required)
        if (_stock[static_cast<std::size_t>(ing)] <= 0)
            return false;
    for (auto ing : required)
        --_stock[static_cast<std::size_t>(ing)];
    return true;
}

std::string Ingredients::status() const
{
    ScopedLock lock(_mutex);
    std::ostringstream ss;

    for (std::size_t i = 0; i < _stock.size(); ++i)
        ss << ingredientName(static_cast<Ingredient>(i)) << ": " << _stock[i] << "\n";
    return ss.str();
}

void Ingredients::restockLoop()
{
    while (!_stop) {
        std::unique_lock<Mutex> lk(_stopMtx);
        _stopCv.wait_for(lk, _restockInterval, [this] { return _stop.load(); });
        if (_stop)
            break;
        ScopedLock lock(_mutex);
        for (auto& qty : _stock)
            ++qty;
    }
}
