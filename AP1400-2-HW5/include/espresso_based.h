#ifndef ESPRESSO_BASED_H
#define ESPRESSO_BASED_H

#include "ingredient.h"

#include <memory>
#include <string>
#include <vector>
class EspressoBased : public Ingredient {
public:
  virtual std::string get_name() const override = 0;
  virtual double price() = 0;

  void brew();

  std::vector<std::unique_ptr<Ingredient>> &get_ingredients();
  virtual std::unique_ptr<Ingredient> clone() override = 0;

  virtual ~EspressoBased();

protected:
  EspressoBased() : Ingredient{}, name{""} {}
  EspressoBased(const EspressoBased &other);
  EspressoBased &operator=(const EspressoBased &other);

  std::vector<std::unique_ptr<Ingredient>> ingredients;
  std::string name;
};

#endif // ESPRESSO_BASED_H
