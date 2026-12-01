#include "chest_view.h"

#include <utility>

namespace ChestLayout {
constexpr int COLUMNS = 10;
constexpr int GRID_X = 80;
constexpr int BORDER = 18;
constexpr int CELL_STEP_X = 72;
constexpr int CELL_STEP_Y = 60;
}  // namespace ChestLayout

ChestView::ChestView(int x, int y, TextureManager& textures, const ItemMap& item_map,
                     InventoryHotbar& hotbar, std::function<void(uint8_t)> on_slot_click,
                     std::function<void()> on_close):
        UIComponent(x, y, WIDTH, HEIGHT),
        background(x, y, WIDTH, HEIGHT, TextureID::CHEST_BACKGROUND, textures),
        hotbar(hotbar),
        on_slot_click(std::move(on_slot_click)),
        on_close(std::move(on_close)) {

    for (auto& slot: slots) {
        slot = std::make_unique<InventorySlot>(0, 0, textures, item_map);
    }
    updateChildrenPositions(x, y);
}

void ChestView::updateChildrenPositions(int x, int y) {
    background.setPosition(x, y);

    for (std::size_t i = 0; i < CHEST_SLOTS; ++i) {
        const int column = static_cast<int>(i) % ChestLayout::COLUMNS;
        const int row = static_cast<int>(i) / ChestLayout::COLUMNS;
        slots[i]->setPosition(
                x + ChestLayout::GRID_X + ChestLayout::BORDER + column * ChestLayout::CELL_STEP_X,
                y + ChestLayout::BORDER + row * ChestLayout::CELL_STEP_Y);
    }
}

void ChestView::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    updateChildrenPositions(x, y);
}

void ChestView::updateSlots(const std::array<SlotDTO, CHEST_SLOTS>& content) {
    for (std::size_t i = 0; i < CHEST_SLOTS; ++i) {
        slots[i]->updateData(content[i], false);
    }
}

void ChestView::draw(SDL2pp::Renderer& renderer) {
    if (!isVisible())
        return;

    background.draw(renderer);
    for (const auto& slot: slots) {
        slot->draw(renderer);
    }
}

bool ChestView::handleEvent(const SDL_Event& event) {
    if (!isVisible())
        return false;

    if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
        on_close();
        return true;
    }

    for (std::size_t i = 0; i < CHEST_SLOTS; ++i) {
        if (slots[i]->handleEvent(event)) {
            on_slot_click(static_cast<uint8_t>(i));
            return true;
        }
    }

    // click en la hotbar -> la hotbar llama a su callback (guardar en el cofre)
    hotbar.handleEvent(event);

    return true;
}

void ChestView::getFocus() {}

void ChestView::looseFocus() {}
