#include "texture_manager.h"

#include <utility>

#include "common/paths.h"

void TextureManager::loadTexture(SDL2pp::Renderer& renderer, TextureID texture_id,
                                 const std::string& path, uint16_t frame_w, uint16_t frame_h,
                                 uint16_t frame_count) {
    if (sprites.contains(texture_id)) {  //! la imagen ya estaba cargada, no leemos del disco
        return;
    }
    sprites.emplace(texture_id, Sprite(SDL2pp::Texture(renderer, paths::data(path)), frame_w,
                                       frame_h, frame_count));
}

void TextureManager::loadTexture(SDL2pp::Renderer& renderer, TextureID texture_id,
                                 const std::string& path) {
    if (sprites.contains(texture_id)) {
        return;
    }
    SDL2pp::Texture texture(renderer, paths::data(path));
    const uint16_t w = static_cast<uint16_t>(texture.GetWidth());
    const uint16_t h = static_cast<uint16_t>(texture.GetHeight());
    sprites.emplace(texture_id, Sprite(std::move(texture), w, h, 1));
}

Sprite& TextureManager::get(TextureID texture_id) {
    auto it = sprites.find(texture_id);

    if (it != sprites.end()) {
        return it->second;
    }

    return sprites.at(TextureID::MISSING_TEXTURE);
}

void TextureManager::loadAllPreloaded(SDL2pp::Renderer& renderer) {
    for (const auto& d: TEXTURE_CATALOG) {
        if (d.frame_w == 0)
            loadTexture(renderer, d.id, d.path);
        else
            loadTexture(renderer, d.id, d.path, d.frame_w, d.frame_h, d.frames);
    }
}
