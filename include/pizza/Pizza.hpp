/*
** EPITECH PROJECT, 2026
** G-CCP-400-PAR-4-1-theplazza-17
** File description:
** Pizza
*/

#ifndef PIZZA_HPP
    #define PIZZA_HPP

#include <chrono>
#include <string>
#include <vector>

enum class PizzaType : int {
    Regina = 1,
    Margarita = 2,
    Americana = 4,
    Fantasia = 8
};

enum class PizzaSize : int {
    S = 1,
    M = 2,
    L = 4,
    XL = 8,
    XXL = 16
};

enum class Ingredient {
    Dough,
    Tomato,
    Gruyere,
    Ham,
    Mushrooms,
    Steak,
    Eggplant,
    GoatCheese,
    ChiefLove,
    Count
};

class PizzaOrder {
public:
    PizzaOrder() = default;
    PizzaOrder(PizzaType type, PizzaSize size, int id);

    [[nodiscard]] PizzaType type() const noexcept;
    [[nodiscard]] PizzaSize size() const noexcept;
    [[nodiscard]] int id() const noexcept;

    [[nodiscard]] std::chrono::milliseconds cookingTime(double multiplier) const noexcept;
    [[nodiscard]] std::vector<Ingredient> ingredients() const;
    [[nodiscard]] std::string typeName() const noexcept;
    [[nodiscard]] std::string sizeName() const noexcept;

private:
    PizzaType _type;
    PizzaSize _size;
    int _id;
};

std::string ingredientName(Ingredient ing) noexcept;

#endif
