#ifndef BUTTON_H
#define BUTTON_H

#include <functional>

#include "../../render/sprite_ref.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

#include "ui_component.h"

class Button: public UIComponent {
private:
    TextureManager& sprites_texture;
    SpriteRef sprite;
    bool is_hovered = false;

    std::function<void()> on_click;

public:
    Button(int x, int y, int width, int height, TextureManager& sprites, TextureID sprite_type,
           std::function<void()> on_click);

    Button(int x, int y, int width, int height, TextureManager& sprites, SpriteRef sprite,
           std::function<void()> on_click);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
