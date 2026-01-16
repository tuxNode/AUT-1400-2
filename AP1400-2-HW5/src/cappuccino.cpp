#include "../include/cappuccino.h"
#include "../include/sub_ingredients.h"
#include "../include/ingredient.h"
#include <memory>
#include <string>
#include <vector>

Cappuccino::Cappuccino() : EspressoBased() {
    name = "Cappuccino";
    ingredients.push_back(std::make_unique<Espresso>(2));
    ingredients.push_back(std::make_unique<Milk>(2));
    ingredients.push_back(std::make_unique<MilkFoam>(1));
}

void Cappuccino::add_side_item(std::unique_ptr<Ingredient> side) {
    side_items.push_back(std::move(side));
}

Cappuccino::Cappuccino(const Cappuccino &other) : EspressoBased(other) {
    for(auto &ptr : other.side_items) {
        side_items.push_back(ptr->clone());
    }
}

Cappuccino::~Cappuccino() {
    for (auto &i : side_items) {
        i.reset();
    }
    side_items.clear();
}

Cappuccino &Cappuccino::operator=(const Cappuccino &other) {
    if (this == &other) return *this;

    for (auto &i : ingredients) i.reset();
    ingredients.clear();
    for (auto &i : side_items) i.reset();
    side_items.clear();

    for (auto &ptr : other.side_items) side_items.push_back(ptr->clone());
    for (auto &ptr : other.ingredients) ingredients.push_back(ptr->clone());

    return *this;
}

std::string Cappuccino::get_name() const {
    return name;
}

double Cappuccino::price() {
    double ret {};
    for (auto &i : ingredients) ret += i->price();
    for (auto &i : side_items) ret += i->price();
    return ret;
}

std::vector<std::unique_ptr<Ingredient>> &Cappuccino::get_side_items() { return side_items; }