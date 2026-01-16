#ifndef MOCHA_H
#define MOCHA_H

#include "espresso_based.h"
#include "ingredient.h"
#include <memory>
#include <string>
#include <vector>

class Mocha : public EspressoBased {
    public:
    Mocha();
    Mocha(const Mocha &other);
    Mocha &operator=(const Mocha &other);
    ~Mocha() override;

    virtual std::string get_name() const override;
    virtual double price() override;

    void add_side_item(std::unique_ptr<Ingredient> side);
    std::vector<std::unique_ptr<Ingredient>> &get_side_items();

    std::unique_ptr<Ingredient> clone() override {
        return std::make_unique<Mocha>(*this);
    }

    private:
    std::vector<std::unique_ptr<Ingredient>> side_items;
};

#endif // MOCHA_H