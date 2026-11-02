#include "inventory_slot.h"

#include <string>

InventorySlot::InventorySlot(int x, int y, TextureManager& textures, TextManager& texts,
                             const ItemTextureMap& item_textures):

        UIComponent(x, y, 46, 36),
        textures(textures),
        item_textures(item_textures),
        quantity_label(x + 46 - 19, y + 36 - 19, "",
                       TextStyle{FontID::BODY, SDL2pp::Color(255, 255, 255, 255)}, texts) {}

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
        item_image.emplace(x, y, width, height, texture_id.value(), textures);
    }
}

void InventorySlot::draw(SDL2pp::Renderer& renderer) {
    // dibuja la textura del objeto si el slot tiene item
    if (item_image.has_value()) {
        item_image->setPosition(x, y);
        item_image->draw(renderer);
    }

    // dibuja el marco si el slot esta seleccionado
    if (selected) {
        renderer.SetDrawColor(255, 80, 65, 255);

        for (int i = 1; i <= 3; i++) {
            renderer.DrawRect(SDL2pp::Rect(x - i, y - i, width + i * 2, height + i * 2));
        }

        for (int i = 0; i <= 2; i++) {
            renderer.DrawRect(SDL2pp::Rect(x + i, y + i, width - i * 2, height - i * 2));
        }

        renderer.SetDrawColor(100, 0, 0, 100);
        renderer.FillRect(SDL2pp::Rect(x, y, width, height));
    }

    quantity_label.draw(renderer);
}
