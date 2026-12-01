#ifndef BUTTON_H
#define BUTTON_H

#include <functional>

#include "../../resources/audio/sound_manager.h"
#include "../../resources/graphics/sprite_ref.h"
#include "../../resources/graphics/texture_id.h"
#include "../../resources/graphics/texture_manager.h"

#include "ui_component.h"

class Button: public UIComponent {
private:
    TextureManager& sprites_texture;
    SoundManager& sound_manager;
    SpriteRef sprite;
    SoundID sound_hover = SoundID::BUTTON_HOVER;
    SoundID sound_click;
    bool is_hovered = false;
    bool enabled = true;

    std::function<void()> on_click;

public:
    Button(int x, int y, int width, int height, TextureManager& sprites, TextureID sprite_type,
           std::function<void()> on_click, SoundManager& sound_manager,
           SoundID sound_click = SoundID::BUTTON);

    Button(int x, int y, int width, int height, TextureManager& sprites, SpriteRef sprite,
           std::function<void()> on_click, SoundManager& sound_manager,
           SoundID sound_click = SoundID::BUTTON);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void setEnabled(bool enabled);

    void setSprite(SpriteRef new_sprite);
    void setTexture(TextureID texture_id);
};

#endif
