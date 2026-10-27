#include "button.h"

#include <utility>

Button::Button(int x, int y, int width, int height, TextureManager& sprites, SpriteType sprite_type,
               std::function<void()> on_click):
        x(x),
        y(y),
        width(width),
        height(height),
        sprites_texture(sprites),
        sprite_type(sprite_type),
        on_click(std::move(on_click)) {}


void Button::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Texture& texture = sprites_texture.get(sprite_type).getTexture();

    if (is_hovered) {
        texture.SetColorMod(200, 200, 200);
    }

    SDL2pp::Rect rect(x, y, width, height);
    renderer.Copy(texture, SDL2pp::NullOpt, rect);

    texture.SetColorMod(255, 255, 255);
}


bool Button::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_MOUSEMOTION) {
        is_hovered = isMouseOver(event.motion.x, event.motion.y);
        return false;
    }

    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        if (isMouseOver(event.button.x, event.button.y)) {
            on_click();
            return true;
        }
    }
    return false;
}


bool Button::isMouseOver(int pos_mouse_x, int pos_mouse_y) {
    return (pos_mouse_x >= x && pos_mouse_x < x + width && pos_mouse_y >= y &&
            pos_mouse_y < y + height);
}
