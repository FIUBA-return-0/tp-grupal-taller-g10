#ifndef CLIENT_WINDOW_H
#define CLIENT_WINDOW_H

#include <cstdint>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

class Window {
private:
    SDL2pp::Window window;
    SDL2pp::Renderer renderer;
    bool is_full_screen;

public:
    Window(const std::string& title, int width, int height);

    void present();
    void clear();
    void setFullScreen(bool state);
    void toogleFullScreen();
    bool isFullScreen() const;

    SDL2pp::Renderer& getRenderer();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;
};

#endif
