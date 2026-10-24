#include "texture_manager.h"

#include <utility>

void TextureManager::load(SDL2pp::Renderer& renderer, SpriteType sprite_type,
                          const std::string& path, uint16_t frame_w, uint16_t frame_h,
                          uint16_t frame_count) {
    if (sprites.contains(sprite_type)) {  //! la imagen ya estaba cargada, no leemos del disco
        return;
    }
    sprites.emplace(sprite_type,
                    Sprite(SDL2pp::Texture(renderer, path), frame_w, frame_h, frame_count));
}

void TextureManager::load(SDL2pp::Renderer& renderer, SpriteType sprite_type,
                          const std::string& path) {
    if (sprites.contains(sprite_type)) {
        return;
    }
    SDL2pp::Texture texture(renderer, path);
    const uint16_t w = static_cast<uint16_t>(texture.GetWidth());
    const uint16_t h = static_cast<uint16_t>(texture.GetHeight());
    sprites.emplace(sprite_type, Sprite(std::move(texture), w, h, 1));
}

Sprite& TextureManager::get(SpriteType sprite_type) { return this->sprites.at(sprite_type); }
