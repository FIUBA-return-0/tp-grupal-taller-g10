#ifndef IMAGE_H
#define IMAGE_H

#include "../../render/sprite_ref.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"

#include "ui_component.h"

class Image: public UIComponent {
private:
    SpriteRef sprite;
    TextureManager& textures;

public:
    Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures);

    Image(int x, int y, int width, int height, SpriteRef sprite, TextureManager& textures);

    void setSprite(SpriteRef new_sprite);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
