#include "cow.h"

Cow::Cow(const AnimalConfig& attributes): Animal(attributes), ready(false) {}


std::optional<item_t> Cow::availableMilk() const {
    if (days_since_produced < attributes.days_per_product) {
        return std::nullopt;
    }

    return item_t{ItemCategory::AnimalProducts,
                  attributes.product_type,
                  1,
                  ItemQuality::BASE,
                  attributes.product_price,
                  std::nullopt};
}

void Cow::collectMilk() {
    if (days_since_produced < attributes.days_per_product) {
        throw std::runtime_error("Cow has no milk available");
    }

    days_since_produced = 0;
    ready = false;
}

void Cow::update() {
    days_since_produced++;
    if (days_since_produced == attributes.days_per_product)
        ready = true;
}
