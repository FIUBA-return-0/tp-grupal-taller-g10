#include "chicken.h"

#include <cstdint>

Chicken::Chicken(const AnimalConfig& attributes): Animal(attributes), stacked_items(0) {}

std::optional<item_t> Chicken::onClick() {
    if (days_since_produced >= attributes.days_per_product) {
        auto res = item_t{ItemCategory::AnimalProducts, attributes.product_type,
                          days_since_produced,          ItemQuality::BASE,
                          attributes.product_price,     std::nullopt};
        days_since_produced = 0;
        return res;
    }
    return std::nullopt;
}

void Chicken::update() {
    if (days_since_produced < UINT8_MAX) {
        ++days_since_produced;
    }
}
