#include "sprite_ref.h"

SpriteRef::SpriteRef(TextureID texture_id, Kind kind, int col, int row, const SDL2pp::Rect& area):
        texture_id(texture_id), kind(kind), col(col), row(row), area(area) {}

SpriteRef SpriteRef::solid(TextureID texture_id) {
    return SpriteRef(texture_id, Kind::SOLID, 0, 0, SDL2pp::Rect());
}

SpriteRef SpriteRef::sheet(TextureID texture_id, int col, int row) {
    return SpriteRef(texture_id, Kind::SHEET, col, row, SDL2pp::Rect());
}

SpriteRef SpriteRef::region(TextureID texture_id, const SDL2pp::Rect& area) {
    return SpriteRef(texture_id, Kind::REGION, 0, 0, area);
}

TextureID SpriteRef::getTextureID() const { return texture_id; }

SDL2pp::Optional<SDL2pp::Rect> SpriteRef::source(const Sprite& sprite) const {
    switch (kind) {
        case Kind::SOLID:
            return SDL2pp::NullOpt;
        case Kind::REGION:
            return area;
        case Kind::SHEET:
        default:
            return SDL2pp::Rect(col * sprite.getFrameW(), row * sprite.getFrameH(),
                                sprite.getFrameW(), sprite.getFrameH());
    }
}
