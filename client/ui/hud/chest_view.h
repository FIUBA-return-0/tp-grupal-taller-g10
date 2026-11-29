#ifndef CHEST_VIEW_H
#define CHEST_VIEW_H

#include <array>
#include <cstdint>
#include <functional>
#include <memory>

#include "../../network/inventory_dto.h"
#include "../../render/sprite_maps/item_map.h"
#include "../components/image.h"
#include "../components/ui_component.h"
#include "../interfaces/i_focusable.h"

#include "inventory_hotbar.h"
#include "inventory_slot.h"

class ChestView: public UIComponent, public IFocusable {
public:
    static constexpr int WIDTH = 828;
    static constexpr int HEIGHT = 208;

private:
    Image background;
    std::array<std::unique_ptr<InventorySlot>, CHEST_SLOTS> slots{};
    InventoryHotbar& hotbar;

    std::function<void(uint8_t)> on_slot_click;  // click en un slot del cofre (para sacar)
    std::function<void()> on_close;

    void updateChildrenPositions(int x, int y);

public:
    ChestView(int x, int y, TextureManager& textures, const ItemMap& item_map,
              InventoryHotbar& hotbar, std::function<void(uint8_t)> on_slot_click,
              std::function<void()> on_close);

    void updateSlots(const std::array<SlotDTO, CHEST_SLOTS>& content);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;

    void looseFocus() override;
};

#endif
