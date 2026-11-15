#ifndef CHICKEN_H
#define CHICKEN_H

#include "animal.h"

class Chicken: public Animal {
public:
    explicit Chicken(const AnimalConfig& attributes);
    std::optional<item_t> onClick() override;
    void update() override;

private:
    [[maybe_unused]] uint8_t stacked_items;
};

#endif
