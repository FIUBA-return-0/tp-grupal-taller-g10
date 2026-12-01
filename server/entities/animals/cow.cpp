
#include "cow.h"

#include <stdexcept>

#include "server/messages.h"

Cow::Cow(const AnimalConfig& attributes): Animal(attributes), ready(false) {}

std::optional<item_t> Cow::availableMilk() const {
    if (!ready) {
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
    if (!ready) {
        throw std::runtime_error(NO_MILK_AVAILABLE);
    }

    days_since_produced = 0;
    ready = false;
}

std::optional<item_t> Cow::onClick() {
    auto milk = availableMilk();

    if (milk) {
        collectMilk();
    }

    return milk;
}

void Cow::update() {
    if (days_since_produced < attributes.days_per_product) {
        ++days_since_produced;
    }

    ready = days_since_produced >= attributes.days_per_product;
}

bool Cow::productReady() const { return ready; }

void Cow::restoreState(const uint8_t days, const bool is_ready) {
    Animal::restoreState(days, is_ready);
    ready = is_ready;
}
