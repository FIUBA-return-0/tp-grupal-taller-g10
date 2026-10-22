#ifndef SPRITE_CACHE_H
#define SPRITE_CACHE_H

#include <string>
#include <unordered_map>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "sprite.h"
#include "sprite_type.h"

class SpriteCache {
private:
    std::unordered_map<SpriteType, Sprite> sprites;

public:
    void load(SDL2pp::Renderer& renderer, SpriteType sprite_type, const std::string& path,
              uint16_t frame_w, uint16_t frame_h, uint16_t frame_count);

    Sprite& get(SpriteType sprite_type);
};

#endif
