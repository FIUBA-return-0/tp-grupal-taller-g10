#include "inventory_hotbar.h"

#include <cstddef>
#include <memory>
#include <utility>

InventoryHotbar::InventoryHotbar(int x, int y, int slot_size, TextureManager& textures,
                                 TextManager& texts, const ItemTextureMap& item_textures):
        CenteredLayout(x, y, static_cast<int>(INVENTORY_SLOTS) * slot_size, slot_size),
        background_image(x, y, 504, 67, TextureID::HOTBAR_BACKGROUND, textures) {

    for (std::size_t i = 0; i < INVENTORY_SLOTS; ++i) {
        auto slot =
                std::make_unique<InventorySlot>(0, 0, slot_size, textures, texts, item_textures);
        slots[i] = slot.get();
        addComponent(std::move(slot));
    }
}

void InventoryHotbar::updateSlots(const InventoryDTO& inventory, std::uint8_t selected_slot) {
    for (std::size_t i = 0; i < INVENTORY_SLOTS; ++i) {
        slots[i]->updateData(inventory.slots[i], i == selected_slot);
    }
}

void InventoryHotbar::draw(SDL2pp::Renderer& renderer) {
    background_image.setPosition(x, y);
    background_image.draw(renderer);

    CenteredLayout::draw(renderer);
}
