#ifndef SPRITE_H
#define SPRITE_H

#include <cstdint>
#include <utility>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

class Sprite {
private:
    SDL2pp::Texture texture;
    uint16_t frame_w, frame_h;
    uint16_t frame_count;

public:
    Sprite(SDL2pp::Texture texture, uint16_t frame_w, uint16_t frame_h, uint16_t frame_count);

    SDL2pp::Texture& getTexture();
    uint16_t getFrameW() const;
    uint16_t getFrameH() const;
    uint16_t getFrameCount() const;
};

#endif
