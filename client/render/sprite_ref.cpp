#include "sprite_ref.h"

SpriteRef::SpriteRef(TextureID texture_id, Kind kind, int col, int row):
        texture_id(texture_id), kind(kind), col(col), row(row) {}

SpriteRef SpriteRef::solid(TextureID texture_id) {
    return SpriteRef(texture_id, Kind::SOLID, 0, 0);
}

SpriteRef SpriteRef::sheet(TextureID texture_id, int col, int row) {
    return SpriteRef(texture_id, Kind::SHEET, col, row);
}

TextureID SpriteRef::getTextureID() const { return texture_id; }

SDL2pp::Optional<SDL2pp::Rect> SpriteRef::source(const Sprite& sprite) const {
    if (kind == Kind::SOLID)
        return SDL2pp::NullOpt;

    return SDL2pp::Rect(col * sprite.getFrameW(), row * sprite.getFrameH(), sprite.getFrameW(),
                        sprite.getFrameH());
}
