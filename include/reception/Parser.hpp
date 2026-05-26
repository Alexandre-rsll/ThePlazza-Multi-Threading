/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Parser.hpp
*/

#ifndef PARSER_HPP
    #define PARSER_HPP

#include <string>
#include <vector>
#include "pizza/Pizza.hpp"

class Parser {
public:
    [[nodiscard]] std::vector<PizzaOrder> parse(const std::string& line) const;

private:
    [[nodiscard]] PizzaType parseType(const std::string& s) const;
    [[nodiscard]] PizzaSize parseSize(const std::string& s) const;
    [[nodiscard]] int parseNumber(const std::string& s) const;
};

#endif
