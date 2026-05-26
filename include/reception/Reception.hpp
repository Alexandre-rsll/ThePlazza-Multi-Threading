/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Reception.hpp
*/

#ifndef RECEPTION_HPP
    #define RECEPTION_HPP

#include <chrono>
#include <string>

class Reception {
public:
    Reception(double multiplier, int cookCount,
              std::chrono::milliseconds restockInterval);

    void run();

private:
    void processOrder(const std::string& line);

    double _multiplier;
    int _cookCount;
    std::chrono::milliseconds _restockInterval;
};

#endif
