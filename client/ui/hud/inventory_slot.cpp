#include "inventory_slot.h"

#include <string>

namespace {
constexpr int IMAGE_MARGIN = 7;
constexpr int LABEL_MARGIN_X = 4;
constexpr int LABEL_BOTTOM_OFFSET = 18;
constexpr int SELECTION_MARGIN = 3;
}  // namespace

InventorySlot::InventorySlot(int x, int y, int size, TextureManager& textures, TextManager& texts,
                             const ItemTextureMap& item_textures):

        UIComponent(x, y, size, size),
        textures(textures),
        item_textures(item_textures),
        quantity_label(x + LABEL_MARGIN_X, y + size - LABEL_BOTTOM_OFFSET, "",
                       TextStyle{FontID::SLOT, SDL2pp::Color(255, 255, 255, 255)}, texts) {}

void InventorySlot::updateData(const SlotDTO& new_slot, bool is_selected) {
    selected = is_selected;

    if (new_slot.type != ItemType::NONE && new_slot.quantity > 1) {
        quantity_label.setText(std::to_string(new_slot.quantity));

    } else {
        quantity_label.setText("");
    }

    const auto texture_id = item_textures.get(new_slot.type);

    if (!texture_id.has_value()) {
        item_image.reset();

    } else if (item_image.has_value()) {
        item_image->setTextureID(texture_id.value());

    } else {
        item_image.emplace(x + IMAGE_MARGIN, y + IMAGE_MARGIN, width - 2 * IMAGE_MARGIN,
                           height - 2 * IMAGE_MARGIN, texture_id.value(), textures);
    }
}

void InventorySlot::draw(SDL2pp::Renderer& renderer) {
    // dibuja el marco si el slot esta seleccionado
    if (selected) {
        renderer.SetDrawColor(255, 80, 65, 255);
        renderer.DrawRect(SDL2pp::Rect(x + SELECTION_MARGIN, y + SELECTION_MARGIN,
                                       width - 2 * SELECTION_MARGIN,
                                       height - 2 * SELECTION_MARGIN));
    }
    // dibuja la textura del objeto si el slot tiene item
    if (item_image.has_value()) {
        item_image->setPosition(x + IMAGE_MARGIN, y + IMAGE_MARGIN);
        item_image->draw(renderer);
    }
    // la cantidad
    quantity_label.setPosition(x + LABEL_MARGIN_X, y + height - LABEL_BOTTOM_OFFSET);
    quantity_label.draw(renderer);
}
