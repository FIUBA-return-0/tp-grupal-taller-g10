#include "cow.h"

Cow::Cow(const AnimalConfig& attributes): Animal(attributes), ready(false) {}

std::optional<item_t> Cow::onClick() {
    if (days_since_produced >= attributes.days_per_product) {
        days_since_produced = 0;
        ready = false;
        return item_t{ItemCategory::AnimalProducts,
                      attributes.product_type,
                      1,
                      ItemQuality::BASE,
                      attributes.product_price,
                      std::nullopt};
    }
    return std::nullopt;
}

void Cow::update() {
    days_since_produced++;
    if (days_since_produced == attributes.days_per_product)
        ready = true;
}
