#include "window.h"

#include "../ui/constants.h"

Window::Window(const std::string& title, int width, int height):
        window(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height,
               SDL_WINDOW_RESIZABLE),
        renderer(window, -1, SDL_RENDERER_ACCELERATED),
        is_full_screen(true) {
    SDL_SetWindowFullscreen(this->window.Get(), SDL_WINDOW_FULLSCREEN_DESKTOP);
    renderer.SetLogicalSize(UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);
    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
}

void Window::clear() {
    renderer.SetDrawColor(UIColors::BLACK);
    renderer.Clear();
}

void Window::present() { renderer.Present(); }

SDL2pp::Renderer& Window::getRenderer() { return renderer; }

void Window::setFullScreen(bool state) {
    if (state)
        SDL_SetWindowFullscreen(this->window.Get(), SDL_WINDOW_FULLSCREEN_DESKTOP);
    else
        SDL_SetWindowFullscreen(this->window.Get(), 0);

    this->is_full_screen = state;
}

bool Window::toogleFullScreen() {
    if (is_full_screen)
        SDL_SetWindowFullscreen(this->window.Get(), 0);
    else
        SDL_SetWindowFullscreen(this->window.Get(), SDL_WINDOW_FULLSCREEN_DESKTOP);

    this->is_full_screen = !this->is_full_screen;
    return this->is_full_screen;
}

bool Window::isFullScreen() const { return this->is_full_screen; }
