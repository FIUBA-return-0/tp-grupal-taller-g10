#ifndef CLIENT_WINDOW_H
#define CLIENT_WINDOW_H

#include <cinttypes>
#include <string>

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

class Window {
private:
    SDL_Window* window;
    SDL_Renderer* renderer;
    std::string title;
    uint16_t width;
    uint16_t height;

public:
    Window(const std::string& title, uint16_t width, uint16_t height);

    void init();
    void present();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};

#endif  //  CLIENT_WINDOW_H
