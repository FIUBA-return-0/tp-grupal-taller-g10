#ifndef SPRITE_REF_H
#define SPRITE_REF_H

#include <SDL2pp/SDL2pp.hh>

#include "sprite.h"
#include "texture_id.h"

class SpriteRef {
public:
    // SOLID  -> textura imagen suelta se dibuja entera
    // SHEET  -> textura en un spritesheet y se dibuja en base a una celda
    // REGION -> recorte libre cada sprite tiene un tamano distinto
    enum class Kind { SOLID, SHEET, REGION };

private:
    TextureID texture_id;
    Kind kind;
    int col;
    int row;
    SDL2pp::Rect area;

    SpriteRef(TextureID texture_id, Kind kind, int col, int row, const SDL2pp::Rect& area);

public:
    static SpriteRef solid(TextureID texture_id);
    static SpriteRef sheet(TextureID texture_id, int col, int row);
    static SpriteRef region(TextureID texture_id, const SDL2pp::Rect& area);

    TextureID getTextureID() const;

    // parte de la textura que hay que copiar
    SDL2pp::Optional<SDL2pp::Rect> source(const Sprite& sprite) const;
};

#endif
