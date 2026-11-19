#include "chicken.h"

#include <cstdint>

Chicken::Chicken(const AnimalConfig& attributes): Animal(attributes) {}

void Chicken::update() {
    if (days_since_produced < UINT8_MAX) {
        ++days_since_produced;
    }
}

std::optional<item_t> Chicken::dailyProduct() {
    if (days_since_produced < attributes.days_per_product) {
        return std::nullopt;
    }
    days_since_produced = 0;
    return item_t{ItemCategory::AnimalProducts,
                  attributes.product_type,
                  1,
                  ItemQuality::BASE,
                  attributes.product_price,
                  std::nullopt};
}
