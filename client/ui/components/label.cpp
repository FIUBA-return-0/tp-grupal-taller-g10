#include "label.h"

Label::Label(int x, int y, int width, int height, SDL2pp::Texture& text_texture):
        x(x), y(y), width(width), height(height), text_texture(text_texture) {}


void Label::draw(SDL2pp::Renderer& renderer) {
    SDL2pp::Rect rect(x, y, width, height);

    // copia la textura en la pantalla
    renderer.Copy(text_texture, SDL2pp::NullOpt, rect);
}


void Label::handleEvent(const SDL_Event& event) {}
