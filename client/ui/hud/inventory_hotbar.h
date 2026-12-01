#ifndef INVENTORY_HOTBAR_H
#define INVENTORY_HOTBAR_H

#include <array>
#include <cstdint>
#include <functional>
#include <memory>

#include "../../network/inventory_dto.h"
#include "../../render/sprite_maps/item_map.h"
#include "../components/ui_component.h"

#include "inventory_slot.h"

class InventoryHotbar: public UIComponent {
private:
    std::array<std::unique_ptr<InventorySlot>, INVENTORY_SLOTS> slots{};
    Image background_image;
    std::function<void(uint8_t)> on_right_click;

public:
    static constexpr int WIDTH = 676;
    static constexpr int HEIGHT = 88;

    InventoryHotbar(int x, int y, TextureManager& textures, const ItemMap& item_map,
                    std::function<void(uint8_t)> on_right_click = {});

    void setPosition(int x, int y) override;
    void updateChildrenPositions(int x, int y);

    void updateSlots(const InventoryDTO& inventory, std::uint8_t selected_slot);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
