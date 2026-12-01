#ifndef CHEST_H
#define CHEST_H

#include <array>
#include <cstdint>

#include "../common/inventory_rules.h"
#include "../common/types_temp.h"
#include "entities/player.h"

class Chest {
private:
    std::array<item_t, CHEST_SLOTS> items;
    uint8_t first_available_cell = 0;

    [[nodiscard]] bool isFull() const;
    [[nodiscard]] bool isCellOccupied(uint8_t index) const;
    void updateFirstAvailable();
    item_t* findStackable(const item_t& item);

public:
    Chest();
    item_t getItem(Player& player, uint8_t index);
    void putItem(Player& player, uint8_t slot);
    [[nodiscard]] bool isEmpty() const;
    [[nodiscard]] const std::array<item_t, CHEST_SLOTS>& getItems() const;
    void restoreItem(uint8_t index, const item_t& item);
};

#endif
