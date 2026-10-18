#ifndef CLIENT_APPLICATION_H
#define CLIENT_APPLICATION_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "input_manager.h"
#include "window.h"

class Application {
private:
    InputManager input_manager;
    Window window;
    bool should_keep_running;

public:
    Application();

    void run();
};

#endif
