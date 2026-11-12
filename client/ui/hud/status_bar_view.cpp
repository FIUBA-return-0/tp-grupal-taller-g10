#include "status_bar_view.h"

#include "../../render/texture_id.h"

namespace {
const SDL2pp::Color HEALTH_COLOR{204, 55, 55, 255};
const SDL2pp::Color ENERGY_COLOR{57, 255, 20, 255};
const SDL2pp::Rect HEALTH_FILL_AREA{12, 44, 24, 176};
const SDL2pp::Rect ENERGY_FILL_AREA{12, 52, 24, 168};
}  // namespace

StatusBar::StatusBar(int x, int y, int width, int height, StatusBarType type,
                     std::uint8_t max_value, TextureManager& textures):
        UIComponent(x, y, width, height),
        image_frame(x, y, width, height,
                    type == StatusBarType::HEALTH ? TextureID::HEALTH_BAR : TextureID::ENERGY_BAR,
                    textures),
        fill_color(type == StatusBarType::HEALTH ? HEALTH_COLOR : ENERGY_COLOR),
        fill_area(type == StatusBarType::HEALTH ? HEALTH_FILL_AREA : ENERGY_FILL_AREA),
        max_value(max_value),
        current_value(max_value) {}

void StatusBar::setValue(std::uint8_t new_value) { current_value = new_value; }

void StatusBar::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    image_frame.setPosition(x, y);
}

void StatusBar::draw(SDL2pp::Renderer& renderer) {
    image_frame.draw(renderer);

    const int filled_height = (fill_area.h * current_value) / max_value;
    const int empty_height = (fill_area.h - filled_height);

    renderer.SetDrawColor(fill_color);

    if (filled_height > 0) {
        renderer.FillRect(SDL2pp::Rect(x + fill_area.x, y + fill_area.y + empty_height, fill_area.w,
                                       filled_height));
    }
}
