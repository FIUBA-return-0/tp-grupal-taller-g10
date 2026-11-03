#include "window.h"

#include "../ui/constants.h"

Window::Window(const std::string& title, int width, int height):
        window(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height,
               SDL_WINDOW_RESIZABLE),
        renderer(window, -1, SDL_RENDERER_ACCELERATED) {
    SDL_SetWindowFullscreen(this->window.Get(), SDL_WINDOW_FULLSCREEN_DESKTOP);
    renderer.SetLogicalSize(UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
}

void Window::clear() {
    renderer.SetDrawColor(0, 0, 0, 255);
    renderer.Clear();
}

void Window::present() { renderer.Present(); }

SDL2pp::Renderer& Window::getRenderer() { return renderer; }
