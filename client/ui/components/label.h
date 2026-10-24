#ifndef LABEL_H
#define LABEL_H

#include "ui_component.h"

class Label: public UIComponent {

private:
    int x, y;
    int width, height;

    SDL2pp::Texture& text_texture;

public:
    Label(int x, int y, int width, int height, SDL2pp::Texture& text_texture);

    void draw(SDL2pp::Renderer& renderer) override;

    void handleEvent(const SDL_Event& event) override;
};

#endif
