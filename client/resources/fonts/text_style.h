#ifndef TEXT_STYLE_H
#define TEXT_STYLE_H

#include <SDL2pp/SDL2pp.hh>

enum class FontID { TITLE, BODY, BUTTON, SLOT, HUD, CHAT };

struct TextStyle {
    FontID font;
    SDL2pp::Color color;
};

#endif
