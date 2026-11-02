#include "inventory_hotbar.h"

#include <cstddef>
#include <memory>
#include <utility>

InventoryHotbar::InventoryHotbar(int x, int y, TextureManager& textures, TextManager& texts,
                                 const ItemTextureMap& item_textures):
        UIComponent(x, y, 46, 36),
        background_image(x, y, 502, 67, TextureID::HOTBAR_BACKGROUND, textures) {

    background_image.setPosition(x, y);
    for (std::size_t i = 0; i < INVENTORY_SLOTS; i++) {
        slots[i] = std::make_unique<InventorySlot>(x + ((this->width + 7) * i) + 13 + 3, y + 13 + 3,
                                                   textures, texts, item_textures);
    }
}

void InventoryHotbar::updateSlots(const InventoryDTO& inventory, std::uint8_t selected_slot) {
    for (std::size_t i = 0; i < INVENTORY_SLOTS; ++i) {
        slots[i]->updateData(inventory.slots[i], i == selected_slot);
    }
}

void InventoryHotbar::draw(SDL2pp::Renderer& renderer) {
    background_image.draw(renderer);

    for (const auto& slot: this->slots) {
        slot->draw(renderer);
    }
}
