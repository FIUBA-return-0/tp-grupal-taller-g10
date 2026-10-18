#include "window.h"

Window::Window(const std::string& title, uint16_t width, uint16_t height):
        title(title), width(width), height(height), window(nullptr), renderer(nullptr) {}

void Window::init() {
    this->window = SDL_CreateWindow(title.c_str(), width, height, 0);
    this->renderer = SDL_CreateRenderer(window, title.c_str());
}

void Window::present() { SDL_RenderPresent(renderer); }
