#ifndef INVENTORY_SLOT_H
#define INVENTORY_SLOT_H

#include <optional>
#include <string>

#include "../../network/inventory_dto.h"
#include "../../render/item_map.h"
#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/image.h"
#include "../components/ui_component.h"

class InventorySlot: public UIComponent {
private:
    bool selected = false;

    TextureManager& textures;
    const ItemMap& item_map;

    std::optional<Image> item_image;
    std::string quantity;

    void drawQuantity(SDL2pp::Renderer& renderer);

    void drawSelectionFrame(SDL2pp::Renderer& renderer);

public:
    InventorySlot(int x, int y, TextureManager& textures, const ItemMap& item_map);

    void updateData(const SlotDTO& new_slot, bool is_selected);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
