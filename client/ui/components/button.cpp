#include "button.h"

#include <utility>

#include "../constants.h"

namespace ButtonStyle {
// al pasar el mouse el boton se oscurece un poco (255 = color original)
constexpr uint8_t HOVER_TINT = 200;
constexpr uint8_t NO_TINT = 255;
}  // namespace ButtonStyle

Button::Button(int x, int y, int width, int height, TextureManager& sprites, TextureID texture_id,
               std::function<void()> on_click, SoundManager& sound_manager, SoundID sound_click):
        Button(x, y, width, height, sprites, SpriteRef::solid(texture_id), std::move(on_click),
               sound_manager, sound_click) {}

Button::Button(int x, int y, int width, int height, TextureManager& sprites, SpriteRef sprite,
               std::function<void()> on_click, SoundManager& sound_manager, SoundID sound_click):
        UIComponent(x, y, width, height),
        sprites_texture(sprites),
        sound_manager(sound_manager),
        sprite(sprite),
        sound_click(sound_click),
        on_click(std::move(on_click)) {}

void Button::draw(SDL2pp::Renderer& renderer) {
    if (!this->isVisible())
        return;

    Sprite& source = sprites_texture.get(sprite.getTextureID());
    SDL2pp::Texture& texture = source.getTexture();

    if (is_hovered) {
        texture.SetColorMod(ButtonStyle::HOVER_TINT, ButtonStyle::HOVER_TINT,
                            ButtonStyle::HOVER_TINT);
    }

    SDL2pp::Rect dst(x, y, width, height);
    renderer.Copy(texture, sprite.source(source), dst);

    if (!enabled) {
        renderer.SetDrawColor(UIColors::MENU_BACKDROP);
        renderer.FillRect(dst);
    }

    texture.SetColorMod(ButtonStyle::NO_TINT, ButtonStyle::NO_TINT, ButtonStyle::NO_TINT);
}

bool Button::handleEvent(const SDL_Event& event) {
    if (!enabled || !this->isVisible())
        return false;

    if (event.type == SDL_MOUSEMOTION) {
        bool was_hovered = is_hovered;
        is_hovered = isMouseOver(event.motion.x, event.motion.y);
        if (!was_hovered && is_hovered) {
            sound_manager.play(sound_hover);
        }
        return false;
    }

    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        if (isMouseOver(event.button.x, event.button.y)) {
            on_click();
            sound_manager.play(sound_click);
            this->is_hovered = false;
            return true;
        }
    }
    return false;
}

void Button::setEnabled(bool enabled) { this->enabled = enabled; }


void Button::setSprite(SpriteRef new_sprite) { this->sprite = new_sprite; }

void Button::setTexture(TextureID texture_id) { this->sprite = SpriteRef::solid(texture_id); }
