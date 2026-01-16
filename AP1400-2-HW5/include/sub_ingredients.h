#ifndef SUB_INGREDIENTS_H
#define SUB_INGREDIENTS_H

#include "ingredient.h"

#define DEFCLASS(className, price_unit)                                        \
  class className : public Ingredient {                                        \
  public:                                                                      \
    className(size_t units) : Ingredient(price_unit, units) {                  \
      this->name = #className;                                                 \
    }                                                                          \
    std::string get_name() const override { return this->name; }                     \
    std::unique_ptr<Ingredient> clone() override {                             \
      return std::make_unique<className>(*this);                               \
    }                                                                          \
  };

DEFCLASS(Cinnamon, 5);
DEFCLASS(Chocolate, 5);
DEFCLASS(Sugar, 1);
DEFCLASS(Cookie, 10);
DEFCLASS(Espresso, 15);
DEFCLASS(Milk, 10);
DEFCLASS(MilkFoam, 5);
DEFCLASS(Water, 1);
#endif // SUB_INGREDIENTS_H
