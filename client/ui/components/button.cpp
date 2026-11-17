#include "button.h"

#include <utility>

Button::Button(int x, int y, int width, int height, TextureManager& sprites, TextureID texture_id,
               std::function<void()> on_click):
        Button(x, y, width, height, sprites, SpriteRef::solid(texture_id), std::move(on_click)) {}

Button::Button(int x, int y, int width, int height, TextureManager& sprites, SpriteRef sprite,
               std::function<void()> on_click):
        UIComponent(x, y, width, height),
        sprites_texture(sprites),
        sprite(sprite),
        on_click(std::move(on_click)) {}

void Button::draw(SDL2pp::Renderer& renderer) {
    Sprite& source = sprites_texture.get(sprite.getTextureID());
    SDL2pp::Texture& texture = source.getTexture();

    if (is_hovered) {
        texture.SetColorMod(200, 200, 200);
    }

    SDL2pp::Rect rect(x, y, width, height);
    renderer.Copy(texture, sprite.source(source), rect);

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
