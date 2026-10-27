#include "window.h"

// comentario: SDL_RENDERER_ACCELERATED es para que el renderer use la GPU

Window::Window(const std::string& title, int width, int height):
        window(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height,
               SDL_WINDOW_RESIZABLE),
        renderer(window, -1, SDL_RENDERER_ACCELERATED) {
    renderer.SetLogicalSize(800, 600);
}


void Window::clear() {
    renderer.SetDrawColor(0, 0, 0, 255);
    renderer.Clear();
}

void Window::present() { renderer.Present(); }

// todo: pasarle el renderer a las texturas...
SDL2pp::Renderer& Window::getRenderer() { return renderer; }
