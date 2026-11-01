#ifndef INVENTORY_HOTBAR_H
#define INVENTORY_HOTBAR_H

#include <array>
#include <cstdint>

#include "../../core/inventory_dto.h"
#include "../../render/item_texture_map.h"
#include "../components/centered_layout.h"

#include "inventory_slot.h"

class InventoryHotbar: public CenteredLayout {
private:
    std::array<InventorySlot*, INVENTORY_SLOTS> slots{};
    Image background_image;

public:
    InventoryHotbar(int x, int y, int slot_size, TextureManager& textures, TextManager& texts,
                    const ItemTextureMap& item_textures);

    void updateSlots(const InventoryDTO& inventory, std::uint8_t selected_slot);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
