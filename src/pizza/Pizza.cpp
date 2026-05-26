/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Pizza.cpp
*/

#include "pizza/Pizza.hpp"

PizzaOrder::PizzaOrder(PizzaType type, PizzaSize size, int id)
    : _type(type), _size(size), _id(id)
{}

PizzaType PizzaOrder::type() const noexcept
{
    return _type;
}

PizzaSize PizzaOrder::size() const noexcept
{
    return _size;
}

int PizzaOrder::id() const noexcept
{
    return _id;
}

std::chrono::milliseconds PizzaOrder::cookingTime(double multiplier) const noexcept
{
    int baseMs = 0;

    switch (_type) {
        case PizzaType::Margarita:
            baseMs = 1000;
            break;
        case PizzaType::Regina:
            baseMs = 2000;
            break;
        case PizzaType::Americana:
            baseMs = 2000;
            break;
        case PizzaType::Fantasia:
            baseMs = 4000;
            break;
    }
    return std::chrono::milliseconds(static_cast<long long>(baseMs * multiplier));
}

std::vector<Ingredient> PizzaOrder::ingredients() const
{
    switch (_type) {
        case PizzaType::Margarita:
            return {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere};
        case PizzaType::Regina:
            return {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
                    Ingredient::Ham, Ingredient::Mushrooms};
        case PizzaType::Americana:
            return {Ingredient::Dough, Ingredient::Tomato, Ingredient::Gruyere,
                    Ingredient::Steak};
        case PizzaType::Fantasia:
            return {Ingredient::Dough, Ingredient::Tomato,
                    Ingredient::Eggplant, Ingredient::GoatCheese,
                    Ingredient::ChiefLove};
    }
    return {};
}

std::string PizzaOrder::typeName() const noexcept
{
    switch (_type) {
        case PizzaType::Regina:
            return "Regina";
        case PizzaType::Margarita:
            return "Margarita";
        case PizzaType::Americana:
            return "Americana";
        case PizzaType::Fantasia:
            return "Fantasia";
    }
    return "Unknown";
}

std::string PizzaOrder::sizeName() const noexcept
{
    switch (_size) {
        case PizzaSize::S:
            return "S";
        case PizzaSize::M:
            return "M";
        case PizzaSize::L:
            return "L";
        case PizzaSize::XL:
            return "XL";
        case PizzaSize::XXL:
            return "XXL";
    }
    return "?";
}

std::string ingredientName(Ingredient ing) noexcept
{
    switch (ing) {
        case Ingredient::Dough:
            return "Dough";
        case Ingredient::Tomato:
            return "Tomato";
        case Ingredient::Gruyere:
            return "Gruyere";
        case Ingredient::Ham:
            return "Ham";
        case Ingredient::Mushrooms:
            return "Mushrooms";
        case Ingredient::Steak:
            return "Steak";
        case Ingredient::Eggplant:
            return "Eggplant";
        case Ingredient::GoatCheese:
            return "GoatCheese";
        case Ingredient::ChiefLove:
            return "ChiefLove";
        default:
            return "Unknown";
    }
}
