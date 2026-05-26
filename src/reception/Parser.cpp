/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Parser.cpp
*/

#include "reception/Parser.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <sstream>
#include <stdexcept>

static std::string toLower(std::string s)
{
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

static std::string trim(const std::string& s)
{
    auto first = s.find_first_not_of(" \t\r\n");

    if (first == std::string::npos)
        return {};

    auto last = s.find_last_not_of(" \t\r\n");

    return s.substr(first, last - first + 1);
}

PizzaType Parser::parseType(const std::string& s) const
{
    for (char c : s)
        if (!std::isalpha(static_cast<unsigned char>(c)))
            throw std::invalid_argument("Invalid pizza type: '" + s + "'");

    auto lower = toLower(s);

    if (lower == "regina")
        return PizzaType::Regina;
    if (lower == "margarita")
        return PizzaType::Margarita;
    if (lower == "americana")
        return PizzaType::Americana;
    if (lower == "fantasia")
        return PizzaType::Fantasia;
    throw std::invalid_argument("Unknown pizza type: '" + s + "'");
}

PizzaSize Parser::parseSize(const std::string& s) const
{
    if (s == "S")
        return PizzaSize::S;
    if (s == "M")
        return PizzaSize::M;
    if (s == "L")
        return PizzaSize::L;
    if (s == "XL")
        return PizzaSize::XL;
    if (s == "XXL")
        return PizzaSize::XXL;
    throw std::invalid_argument("Invalid pizza size: '" + s + "'");
}

int Parser::parseNumber(const std::string& s) const
{
    if (s.size() < 2 || s[0] != 'x')
        throw std::invalid_argument("Invalid number format (expected xN): '" + s + "'");

    std::string digits = s.substr(1);

    if (digits[0] < '1' || digits[0] > '9')
        throw std::invalid_argument("Number must start with 1-9: '" + s + "'");

    for (char c : digits)
        if (!std::isdigit(static_cast<unsigned char>(c)))
            throw std::invalid_argument("Non-digit in number: '" + s + "'");

    return std::stoi(digits);
}

std::vector<PizzaOrder> Parser::parse(const std::string& line) const
{
    std::vector<PizzaOrder> orders;
    static std::atomic<int> nextId{0};
    std::istringstream iss(line);
    std::string segment;

    while (std::getline(iss, segment, ';')) {
        segment = trim(segment);
        if (segment.empty())
            continue;
        std::istringstream seg(segment);
        std::string typeStr;
        std::string sizeStr;
        std::string numStr;
        std::string extra;
        seg >> typeStr >> sizeStr >> numStr;
        if (typeStr.empty() || sizeStr.empty() || numStr.empty())
            throw std::invalid_argument("Incomplete order: '" + segment + "'");
        if (seg >> extra)
            throw std::invalid_argument("Unexpected token '" + extra + "' in: '" + segment + "'");
        auto type = parseType(typeStr);
        auto size = parseSize(sizeStr);
        int count = parseNumber(numStr);
        for (int i = 0; i < count; ++i)
            orders.emplace_back(type, size, nextId.fetch_add(1));
    }
    if (orders.empty())
        throw std::invalid_argument("Empty order");
    return orders;
}
