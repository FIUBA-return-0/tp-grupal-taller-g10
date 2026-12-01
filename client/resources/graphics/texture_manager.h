#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "sprite.h"
#include "texture_catalog.h"
#include "texture_id.h"

class TextureManager {
private:
    std::unordered_map<TextureID, Sprite> sprites;

public:
    TextureManager() = default;
    TextureManager(const TextureManager&) = delete;
    TextureManager& operator=(const TextureManager&) = delete;

    void loadTexture(SDL2pp::Renderer& renderer, TextureID texture_id, const std::string& path,
                     uint16_t frame_w, uint16_t frame_h, uint16_t frame_count);

    // el frame es la imagen entera
    void loadTexture(SDL2pp::Renderer& renderer, TextureID texture_id, const std::string& path);

    Sprite& get(TextureID texture_id);

    void loadAllPreloaded(SDL2pp::Renderer& renderer);
};

#endif
