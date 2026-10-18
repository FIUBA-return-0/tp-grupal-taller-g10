#ifndef CLIENT_INPUT_MANAGER_H
#define CLIENT_INPUT_MANAGER_H

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

class InputManager {
private:
    const bool* keyboard_state;
    bool should_keep_running;

public:
    InputManager();

    void updateStates();
    bool isPressed(SDL_Scancode key);
    bool shouldKeepRunning();
};

#endif  //  CLIENT_INPUT_MANAGER_H
