#include "texture_manager.h"

void TextureManager::load(SDL2pp::Renderer& renderer, SpriteType sprite_type,
                          const std::string& path, uint16_t frame_w, uint16_t frame_h,
                          uint16_t frame_count) {
    sprites.emplace(sprite_type,
                    Sprite(SDL2pp::Texture(renderer, path), frame_w, frame_h, frame_count));
}

Sprite& TextureManager::get(SpriteType sprite_type) { return this->sprites.at(sprite_type); }
