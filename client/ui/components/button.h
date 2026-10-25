#ifndef BUTTON_H
#define BUTTON_H

#include "ui_component.h"

class Button: public UIComponent {
private:
    int x, y;
    int width, height;

    std::function<void()> on_click;

    bool isMouseOver(int pos_mouse_x, int pos_mouse_y);

public:
    Button(int x, int y, int width, int height, std::function<void()> on_click);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;
};

#endif
