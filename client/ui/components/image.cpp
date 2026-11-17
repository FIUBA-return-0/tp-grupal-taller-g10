#include "image.h"

Image::Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures):
        Image(x, y, width, height, SpriteRef::solid(texture_id), textures) {}

Image::Image(int x, int y, int width, int height, SpriteRef sprite, TextureManager& textures):
        UIComponent(x, y, width, height), sprite(sprite), textures(textures) {}

void Image::setSprite(SpriteRef new_sprite) { sprite = new_sprite; }

void Image::draw(SDL2pp::Renderer& renderer) {
    Sprite& texture = textures.get(sprite.getTextureID());

    SDL2pp::Rect rect(x, y, width, height);
    renderer.Copy(texture.getTexture(), sprite.source(texture), rect);
}
