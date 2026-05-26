/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** main.cpp
*/

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <string>

#include "reception/Reception.hpp"

static void usage(const char *prog)
{
    std::cerr << "Usage: " << prog
              << " <multiplier> <cooks_per_kitchen> <restock_ms>\n"
              << "  multiplier         cooking-time multiplier (float, > 0)\n"
              << "  cooks_per_kitchen  number of cook threads per kitchen\n"
              << "  restock_ms         ingredient restock interval (ms)\n";
}

int main(int argc, char **argv)
{
    double multiplier = 0;
    int cookCount = 0;
    int restockMs = 0;

    if (argc != 4) {
        usage(argv[0]);
        return 84;
    }
    try {
        multiplier = std::stod(argv[1]);
        cookCount = std::stoi(argv[2]);
        restockMs = std::stoi(argv[3]);
    } catch (...) {
        std::cerr << "Error: invalid argument\n";
        usage(argv[0]);
        return 84;
    }
    if (multiplier <= 0 || cookCount <= 0 || restockMs <= 0) {
        std::cerr << "Error: all arguments must be strictly positive\n";
        usage(argv[0]);
        return 84;
    }
    signal(SIGCHLD, SIG_IGN);
    try {
        Reception reception(multiplier, cookCount, std::chrono::milliseconds(restockMs));
        reception.run();
    } catch (const std::exception& e) {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 84;
    }
    return 0;
}
