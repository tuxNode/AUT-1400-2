#include "../include/mocha.h"
#include "../include/espresso_based.h"
#include "../include/sub_ingredients.h"
#include <memory>
#include <string>
#include <vector>

Mocha::Mocha() : EspressoBased() {
    name = "Mocha";
    ingredients.push_back(std::make_unique<Espresso>(2));
    ingredients.push_back(std::make_unique<Milk>(2));
    ingredients.push_back(std::make_unique<MilkFoam>(1));
    ingredients.push_back(std::make_unique<Chocolate>(1));
}

void Mocha::add_side_item(std::unique_ptr<Ingredient> side) {
    side_items.push_back(std::move(side));
}

Mocha::~Mocha() {
    for (auto &i : side_items) {
        i.reset();
    }
    side_items.clear();
}

Mocha::Mocha(const Mocha &other) : EspressoBased(other) {
    for (auto &ptr : other.side_items) {
        side_items.push_back(ptr->clone());
    }
}

Mocha &Mocha::operator=(const Mocha &other) {
    if (this == &other) return *this;

    for (auto &i : ingredients) i.reset();
    ingredients.clear();
    for (auto &i : side_items) i.reset();
    side_items.clear();

    for (auto &ptr : other.ingredients) ingredients.push_back(ptr->clone());
    for (auto &ptr : other.side_items) side_items.push_back(ptr->clone());

    return *this;
}

std::string Mocha::get_name() const { return name; }

double Mocha::price() {
    double ret;
    for (auto &i : side_items) ret += i->price();
    for (auto &i : ingredients) ret += i->price();

    return ret;
}

std::vector<std::unique_ptr<Ingredient>> &Mocha::get_side_items() { return side_items; }