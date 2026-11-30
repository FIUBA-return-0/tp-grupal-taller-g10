#include "sprite.h"

Sprite::Sprite(SDL2pp::Texture texture, uint16_t frame_w, uint16_t frame_h, uint16_t frame_count):
        texture(std::move(texture)), frame_w(frame_w), frame_h(frame_h), frame_count(frame_count) {}

SDL2pp::Texture& Sprite::getTexture() { return this->texture; }
uint16_t Sprite::getFrameW() const { return this->frame_w; }
uint16_t Sprite::getFrameH() const { return this->frame_h; }
uint16_t Sprite::getFrameCount() const { return this->frame_count; }
