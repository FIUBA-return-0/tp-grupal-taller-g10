#include "status_bar.h"

StatusBar::StatusBar(int x, int y, int width, int height, TextureID frame_texture,
                     std::uint8_t max_value, TextureManager& textures):
        UIComponent(x, y, width, height),
        image_frame(x, y, width, height, frame_texture, textures),
        frame_texture(frame_texture),
        max_value(max_value),
        current_value(max_value) {}

void StatusBar::setValue(std::uint8_t new_value) { current_value = new_value; }

void StatusBar::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    image_frame.setPosition(x, y);
}

void StatusBar::draw(SDL2pp::Renderer& renderer) {
    image_frame.draw(renderer);

    const SDL2pp::Rect fill_area = fillArea(frame_texture);

    const int filled_height = (fill_area.h * current_value) / max_value;
    const int empty_height = (fill_area.h - filled_height);

    if (frame_texture == TextureID::HEALTH_BAR) {
        renderer.SetDrawColor(204, 55, 55, 255);
    } else {
        renderer.SetDrawColor(57, 255, 20, 255);
    }

    if (filled_height > 0) {
        renderer.FillRect(SDL2pp::Rect(x + fill_area.x, y + fill_area.y + empty_height, fill_area.w,
                                       filled_height));
    }
}

SDL2pp::Rect StatusBar::fillArea(TextureID frame_texture) {
    return (frame_texture == TextureID::HEALTH_BAR) ? SDL2pp::Rect(12, 44, 24, 176) :
                                                      SDL2pp::Rect(12, 52, 24, 168);
}
