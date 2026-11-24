#ifndef INVENTORY_DTO_H
#define INVENTORY_DTO_H

#include <array>

#include "../../common/inventory_rules.h"
#include "../../common/item_type.h"

struct SlotDTO {
    ItemType type = ItemType::NONE;
    ItemQuality quality = ItemQuality::BASE;
    uint8_t quantity = 0;
};

struct InventoryDTO {
    std::array<SlotDTO, INVENTORY_SLOTS> slots{};
};


#endif
