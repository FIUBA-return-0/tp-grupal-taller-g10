#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <SDL2pp/SDL2pp.hh>

#include "input_manager.h"
#include "window.h"

class Application {
private:
    SDL2pp::SDL sdl;
    Window window;
    InputManager input_manager;

public:
    Application();

    void run();
};

#endif
