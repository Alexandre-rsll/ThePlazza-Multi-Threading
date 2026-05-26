/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Reception.cpp
*/

#include "reception/Reception.hpp"
#include "reception/Parser.hpp"

#include <iostream>

Reception::Reception(double multiplier, int cookCount, std::chrono::milliseconds restockInterval)
    : _multiplier(multiplier)
    , _cookCount(cookCount)
    , _restockInterval(restockInterval)
{}

void Reception::run()
{
    std::cout << "Plazza – type an order, 'status', or 'exit'\n";
    std::string line;

    while (std::getline(std::cin, line)) {
        if (line.empty())
            continue;
        if (line == "exit" || line == "quit")
            break;
        if (line == "status") {
            std::cout << "No kitchens open yet.\n";
            continue;
        }
        try {
            processOrder(line);
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
    }
}

void Reception::processOrder(const std::string& line)
{
    Parser parser;
    auto orders = parser.parse(line);
    std::cout << "[Reception] " << orders.size() << " pizza(s) ordered:\n";

    for (auto& order : orders)
        std::cout << "  - " << order.typeName() << " " << order.sizeName() << "\n";

    //TODO dispatch dans les cuisine
}
