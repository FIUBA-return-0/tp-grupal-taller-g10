#include "inventory_slot.h"

#include <string>

namespace {
constexpr int WIDTH = 64;
constexpr int HEIGHT = 52;
constexpr int LABEL_PADDING = 5;
constexpr int ITEM_SIZE = 39;
}  // namespace

InventorySlot::InventorySlot(int x, int y, TextureManager& textures, TextManager& texts,
                             const ItemTextureMap& item_textures):

        UIComponent(x, y, WIDTH, HEIGHT),
        textures(textures),
        item_textures(item_textures),
        quantity_label(x + WIDTH / 2, y + HEIGHT / 2, "",
                       TextStyle{FontID::SLOT, SDL2pp::Color(100, 100, 200, 255)}, texts) {}

void InventorySlot::updateLabelPosition() {
    quantity_label.setPosition(x + WIDTH - quantity_label.getWidth() - LABEL_PADDING,
                               y + HEIGHT - quantity_label.getHeight() + 5 - LABEL_PADDING);
}

void InventorySlot::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    updateLabelPosition();
}

void InventorySlot::updateData(const SlotDTO& new_slot, bool is_selected) {
    selected = is_selected;

    if (new_slot.type != ItemType::NONE && new_slot.quantity > 1) {
        quantity_label.setText(std::to_string(new_slot.quantity));
        updateLabelPosition();  // la position depende del numero
    } else {
        quantity_label.setText("");
    }

    const auto texture_id = item_textures.get(new_slot.type);

    if (!texture_id.has_value()) {
        item_image.reset();

    } else if (item_image.has_value()) {
        item_image->setTextureID(texture_id.value());

    } else {
        item_image.emplace(x + (WIDTH - ITEM_SIZE) / 2, y + (HEIGHT - ITEM_SIZE) / 2, ITEM_SIZE,
                           ITEM_SIZE, texture_id.value(), textures);
    }
}

void InventorySlot::draw(SDL2pp::Renderer& renderer) {
    // dibuja la textura del objeto si el slot tiene item
    if (item_image.has_value()) {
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

    if (quantity_label.getWidth() > 0) {
        renderer.SetDrawColor(255, 255, 255, 200);
        renderer.FillRect(SDL2pp::Rect(quantity_label.getX() - 2, quantity_label.getY() + 5 - 1,
                                       quantity_label.getWidth() + 4,
                                       quantity_label.getHeight() - 10 + 2));
        quantity_label.draw(renderer);
    }
}
