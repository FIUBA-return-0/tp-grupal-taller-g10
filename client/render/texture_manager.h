#ifndef TEXTURE_MANAGER_H
#define TEXTURE_MANAGER_H

#include <string>
#include <unordered_map>

#include <SDL2pp/SDL2pp.hh>

#include "sprite.h"
#include "sprite_type.h"

class TextureManager {
private:
    std::unordered_map<SpriteType, Sprite> sprites;

public:
    void load(SDL2pp::Renderer& renderer, SpriteType sprite_type, const std::string& path,
              uint16_t frame_w, uint16_t frame_h, uint16_t frame_count);

    // el frame es la imagen entera
    void load(SDL2pp::Renderer& renderer, SpriteType sprite_type, const std::string& path);

    Sprite& get(SpriteType sprite_type);
};

#endif
