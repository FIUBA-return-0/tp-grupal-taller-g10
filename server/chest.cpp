#include "chest.h"

#include <algorithm>
#include <iterator>
#include <ranges>
#include <stdexcept>

#include "server/messages.h"

Chest::Chest(): items{}, first_available_cell() {}

bool Chest::isCellOccupied(const uint8_t index) {
    return index < items.size() && items[index].quantity.has_value() && *items[index].quantity > 0;
}

void Chest::updateFirstAvailable() {
    first_available_cell = static_cast<uint8_t>(items.size());
    for (uint8_t i = 0; i < items.size(); ++i) {
        if (!isCellOccupied(i)) {
            first_available_cell = i;
            return;
        }
    }
}

bool Chest::isFull() { return first_available_cell >= items.size(); }

item_t* Chest::findStackable(const item_t& item) {
    for (uint8_t i = 0; i < items.size(); ++i) {
        if (isCellOccupied(i) && items[i] == item && *items[i].quantity < MAX_STACK) {
            return &items[i];
        }
    }
    return nullptr;
}

item_t Chest::getItem(Player& player, const uint8_t index) {
    if (!isCellOccupied(index)) {
        throw std::invalid_argument(EMPTY_CHEST_SLOT);
    }

    item_t one = items[index];
    one.quantity = 1;

    if (player.receive(one) == 0) {
        throw std::invalid_argument(HOTBAR_FULL);
    }

    *items[index].quantity -= 1;
    if (*items[index].quantity == 0) {
        items[index] = item_t{};
    }
    updateFirstAvailable();
    return one;
}

void Chest::putItem(Player& player, const uint8_t slot) {
    const item_t* from = player.getSlot(slot);
    if (!from) {
        throw std::invalid_argument(EMPTY_HOTBAR_SLOT);
    }

    item_t one = *from;
    one.quantity = 1;

    item_t* target = findStackable(one);
    if (!target && isFull()) {
        throw std::invalid_argument(CHEST_FULL);
    }

    player.consumeItem(slot);

    if (target) {
        *target->quantity += 1;
    } else {
        items[first_available_cell] = one;
        updateFirstAvailable();
    }
}

bool Chest::isEmpty() const {
    return std::ranges::none_of(items, [](const item_t& item) {
        return item.quantity.has_value() && *item.quantity > 0;
    });
}

const std::array<item_t, CHEST_SLOTS>& Chest::getItems() const { return items; }

void Chest::restoreItem(const uint8_t index, const item_t& item) {
    if (index >= items.size()) {
        throw std::invalid_argument(CHEST_SLOT_OUT_OF_RANGE);
    }
    items[index] = item;
    updateFirstAvailable();
}
