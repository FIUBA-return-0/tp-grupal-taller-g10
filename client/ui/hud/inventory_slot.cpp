#include "inventory_slot.h"

#include <string>

namespace {
constexpr int WIDTH = 64;
constexpr int HEIGHT = 52;

constexpr int ITEM_SIZE = 39;

constexpr int DIGIT_SCALE = 2;
constexpr int QUANTITY_PADDING = 2;

constexpr int FRAME_THICKNESS = 4;
const SDL2pp::Color FRAME_COLOR(170, 0, 35, 255);
const SDL2pp::Color SELECTION_FILL_COLOR(170, 0, 35, 96);
}  // namespace

InventorySlot::InventorySlot(int x, int y, TextureManager& textures, const ItemMap& item_map):
        UIComponent(x, y, WIDTH, HEIGHT), textures(textures), item_map(item_map) {}

void InventorySlot::updateData(const SlotDTO& new_slot, bool is_selected) {
    selected = is_selected;

    if (new_slot.type != ItemType::NONE && new_slot.quantity > 1)
        quantity = std::to_string(new_slot.quantity);
    else
        quantity.clear();

    const auto sprite = item_map.getSprite(new_slot.type, new_slot.quality);

    if (!sprite.has_value()) {
        item_image.reset();

    } else if (item_image.has_value()) {
        item_image->setSprite(sprite.value());

    } else {
        item_image.emplace(x + (WIDTH - ITEM_SIZE) / 2, y + (HEIGHT - ITEM_SIZE) / 2, ITEM_SIZE,
                           ITEM_SIZE, sprite.value(), textures);
    }
}

void InventorySlot::drawSelectionFrame(SDL2pp::Renderer& renderer) {
    const SDL_BlendMode previous_blend_mode = renderer.GetDrawBlendMode();
    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderer.SetDrawColor(SELECTION_FILL_COLOR);
    renderer.FillRect(SDL2pp::Rect(x, y, width, height));
    renderer.SetDrawBlendMode(previous_blend_mode);

    renderer.SetDrawColor(FRAME_COLOR.r, FRAME_COLOR.g, FRAME_COLOR.b, FRAME_COLOR.a);

    for (int i = 0; i < FRAME_THICKNESS; ++i) {
        const int offset = FRAME_THICKNESS - i;
        renderer.DrawRect(
                SDL2pp::Rect(x - offset, y - offset, width + offset * 2, height + offset * 2));
    }
}


void InventorySlot::drawQuantity(SDL2pp::Renderer& renderer) {
    Sprite& digits = textures.get(TextureID::SLOT_DIGITS);

    const int png_w = digits.getFrameW();
    const int png_h = digits.getFrameH();
    const int digit_w = png_w * DIGIT_SCALE;
    const int digit_h = png_h * DIGIT_SCALE;

    const int digit_count = static_cast<int>(quantity.size());
    int digit_x = x + WIDTH - digit_count * digit_w - QUANTITY_PADDING;
    const int digit_y = y + HEIGHT - digit_h - QUANTITY_PADDING;

    for (const char c: quantity) {
        const int digit = c - '0';

        const SDL2pp::Rect from_png(digit * png_w, 0, png_w, png_h);
        const SDL2pp::Rect on_screen(digit_x, digit_y, digit_w, digit_h);
        renderer.Copy(digits.getTexture(), from_png, on_screen);

        digit_x += digit_w;
    }
}

void InventorySlot::draw(SDL2pp::Renderer& renderer) {
    if (selected)
        drawSelectionFrame(renderer);

    // dibuja la textura del objeto si el slot tiene item
    if (item_image.has_value()) {
        item_image->draw(renderer);
    }

    if (!quantity.empty())
        drawQuantity(renderer);
}

bool InventorySlot::handleEvent(const SDL_Event& event) {
    if (!isVisible() || event.type != SDL_MOUSEBUTTONDOWN)
        return false;

    return event.button.button == SDL_BUTTON_LEFT && isMouseOver(event.button.x, event.button.y);
}
