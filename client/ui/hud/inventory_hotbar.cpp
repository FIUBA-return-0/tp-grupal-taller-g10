#include "inventory_hotbar.h"

#include <cstddef>
#include <memory>
#include <utility>

namespace {
constexpr int WIDTH = 676;
constexpr int HEIGHT = 88;
constexpr int TOP_GAP = 18;
constexpr int LEFT_GAP = 18;
constexpr int INNER_GAP = 8;
}  // namespace

InventoryHotbar::InventoryHotbar(int x, int y, TextureManager& textures, TextManager& texts,
                                 const ItemMap& item_map,
                                 std::function<void(uint8_t)> on_right_click):
        UIComponent(x, y, WIDTH, HEIGHT),
        background_image(x, y, WIDTH, HEIGHT, TextureID::HOTBAR_BACKGROUND, textures),
        on_right_click(std::move(on_right_click)) {
    for (std::size_t i = 0; i < slots.size(); ++i) {
        slots[i] = std::make_unique<InventorySlot>(0, 0, textures, texts, item_map);
    }

    updateChildrenPositions(x, y);
}

void InventoryHotbar::updateChildrenPositions(int x, int y) {
    background_image.setPosition(x, y);

    for (std::size_t i = 0; i < INVENTORY_SLOTS; i++) {
        slots[i]->setPosition(x + ((slots[i]->getWidth() + INNER_GAP) * i) + LEFT_GAP, y + TOP_GAP);
    }
}

void InventoryHotbar::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    this->updateChildrenPositions(x, y);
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

bool InventoryHotbar::handleEvent(const SDL_Event& event) {
    if (!isVisible() || !on_right_click)
        return false;

    uint8_t index = 0;
    for (auto& slot: slots) {
        if (slot->handleEvent(event)) {
            on_right_click(index);
            return true;
        }
        ++index;
    }

    return false;
}
