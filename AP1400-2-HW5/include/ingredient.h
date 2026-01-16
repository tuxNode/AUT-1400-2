#ifndef ingredient_h
#define ingredient_h

#include <cstddef>
#include <memory>
#include <string>
class Ingredient {
public:
  double get_price_unit() { return price_unit; }
  size_t get_units() { return units; }
  virtual std::string get_name() const = 0;
  virtual std::unique_ptr<Ingredient> clone() = 0;
  virtual ~Ingredient() = default;

  double price() { return units * price_unit; }

protected:
  Ingredient() = default;
  Ingredient(double price_unit, size_t units)
      : price_unit(price_unit), units(units) {}
  Ingredient(std::unique_ptr<Ingredient> ptr)
      : price_unit(ptr->price_unit), units(ptr->units) {}
  Ingredient(const Ingredient &other) = default;

  double price_unit;
  size_t units;
  std::string name;
};

#endif // INGREDIENT_H
