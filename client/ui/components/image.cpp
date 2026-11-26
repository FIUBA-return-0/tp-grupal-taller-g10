#include "image.h"

Image::Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures):
        Image(x, y, width, height, SpriteRef::solid(texture_id), textures) {}

Image::Image(int x, int y, int width, int height, SpriteRef sprite, TextureManager& textures):
        UIComponent(x, y, width, height), sprite(sprite), textures(&textures) {}

Image::Image(int x, int y, int width, int height, SDL2pp::Texture& texture):
        UIComponent(x, y, width, height),
        sprite(SpriteRef::solid(TextureID::MISSING_TEXTURE)),
        textures(nullptr),
        direct_texture(&texture) {}

void Image::setSprite(SpriteRef new_sprite) {
    this->sprite = new_sprite;
    this->direct_texture = nullptr;
}

void Image::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Rect rect(x, y, width, height);

    if (this->direct_texture) {
        renderer.Copy(*this->direct_texture, SDL2pp::NullOpt, rect);
        return;
    }

    Sprite& texture = textures->get(sprite.getTextureID());

    renderer.Copy(texture.getTexture(), sprite.source(texture), rect);
}
