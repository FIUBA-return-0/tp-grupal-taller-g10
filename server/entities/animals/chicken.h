#ifndef CHICKEN_H
#define CHICKEN_H

#include "animal.h"

class Chicken: public Animal {
public:
    explicit Chicken(const AnimalConfig& attributes);
    void update() override;
    std::optional<item_t> dailyProduct() override;
};

#endif
