#ifndef INVENTORY_SLOT_H
#define INVENTORY_SLOT_H

#include <optional>

#include "../../core/inventory_dto.h"
#include "../../render/item_texture_map.h"
#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/ui_component.h"

class InventorySlot: public UIComponent {
private:
    bool selected = false;

    TextureManager& textures;
    const ItemTextureMap& item_textures;

    Image background_image;
    std::optional<Image> item_image;
    Label quantity_label;

public:
    InventorySlot(int x, int y, int size, TextureManager& textures, TextManager& texts,
                  const ItemTextureMap& item_textures);

    void updateData(const SlotDTO& new_slot, bool is_selected);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
