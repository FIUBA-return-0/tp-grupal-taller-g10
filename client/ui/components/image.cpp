#include "image.h"

Image::Image(int x, int y, int width, int height, TextureID texture_id, TextureManager& textures):
        UIComponent(x, y, width, height), texture_id(texture_id), textures(textures) {}

void Image::setTextureID(TextureID new_texture_id) { texture_id = new_texture_id; }

void Image::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Texture& texture = textures.get(texture_id).getTexture();

    SDL2pp::Rect rect(x, y, width, height);
    renderer.Copy(texture, SDL2pp::NullOpt, rect);
}
