#include "button.h"

#include <utility>

Button::Button(int x, int y, int width, int height, std::function<void()> on_click):
        x(x), y(y), width(width), height(height), on_click(std::move(on_click)) {}


void Button::draw(SDL2pp::Renderer& renderer) {
    SDL_Rect rect = {x, y, width, height};

    renderer.SetDrawColor(70, 120, 180, 255);
    renderer.FillRect(rect);

    renderer.SetDrawColor(255, 255, 255, 255);
    renderer.DrawRect(rect);
}


bool Button::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
        if (isMouseOver(event.button.x, event.button.y)) {
            on_click();
            return true;
        }
    }
    return false;
}


bool Button::isMouseOver(int pos_mouse_x, int pos_mouse_y) {
    return (pos_mouse_x >= x && pos_mouse_x < x + width && pos_mouse_y >= y &&
            pos_mouse_y < y + height);
}
