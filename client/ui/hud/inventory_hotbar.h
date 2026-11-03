#ifndef INVENTORY_HOTBAR_H
#define INVENTORY_HOTBAR_H

#include <array>
#include <cstdint>
#include <memory>

#include "../../network/inventory_dto.h"
#include "../../render/item_texture_map.h"
#include "../components/ui_component.h"

#include "inventory_slot.h"

class InventoryHotbar: public UIComponent {
private:
    std::array<std::unique_ptr<InventorySlot>, INVENTORY_SLOTS> slots{};
    Image background_image;

public:
    InventoryHotbar(int x, int y, TextureManager& textures, TextManager& texts,
                    const ItemTextureMap& item_textures);

    void setPosition(int x, int y) override;
    void updateChildrenPositions(int x, int y);

    void updateSlots(const InventoryDTO& inventory, std::uint8_t selected_slot);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
