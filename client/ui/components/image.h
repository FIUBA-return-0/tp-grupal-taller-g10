#ifndef IMAGE_H
#define IMAGE_H

#include <SDL2pp/SDL2pp.hh>

#include "../../resources/graphics/sprite_ref.h"
#include "../../resources/graphics/texture_id.h"
#include "../../resources/graphics/texture_manager.h"

#include "ui_component.h"

class Image: public UIComponent {
private:
    SpriteRef sprite;
    TextureManager* textures;
    SDL2pp::Texture* direct_texture = nullptr;

public:
    Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures);

    Image(int x, int y, int width, int height, SpriteRef sprite, TextureManager& textures);

    Image(int x, int y, int width, int height, SDL2pp::Texture& texture);

    void setSprite(SpriteRef new_sprite);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
