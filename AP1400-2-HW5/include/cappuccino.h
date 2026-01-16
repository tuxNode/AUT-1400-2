#ifndef CAPPUCCINO
#define CAPPUCCINO

#include "espresso_based.h"
#include <memory>
#include <vector>

class Cappuccino : public EspressoBased {
public:
  Cappuccino();
  Cappuccino(const Cappuccino &other);
  Cappuccino &operator=(const Cappuccino &other);
  ~Cappuccino() override;

  virtual std::string get_name() const override;
  virtual double price() override;

  void add_side_item(std::unique_ptr<Ingredient> side);
  std::vector<std::unique_ptr<Ingredient>> &get_side_items();

  std::unique_ptr<Ingredient> clone() override {
    return std::make_unique<Cappuccino>(*this);
}
private:
  std::vector<std::unique_ptr<Ingredient>> side_items;
};

#endif // CAPPUCCINO
