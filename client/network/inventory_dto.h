#ifndef INVENTORY_DTO_H
#define INVENTORY_DTO_H

#include <array>

#include "../../common/item_type.h"

inline constexpr std::size_t INVENTORY_SLOTS = 9;
inline constexpr uint8_t MAX_STACK = 50;

struct SlotDTO {
    ItemType type = ItemType::NONE;
    ItemQuality quality = ItemQuality::BASE;
    uint8_t quantity = 0;
};

struct InventoryDTO {
    std::array<SlotDTO, INVENTORY_SLOTS> slots{};
};


#endif
