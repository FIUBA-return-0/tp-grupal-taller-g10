#ifndef CLIENT_INPUT_MANAGER_H
#define CLIENT_INPUT_MANAGER_H

#include <SDL.h>


class InputManager {
private:
    const uint8_t* keyboard_state;
    bool should_keep_running;

public:
    InputManager();

    void updateStates();
    bool isPressed(SDL_Scancode key) const;
    bool shouldKeepRunning() const;
};

#endif
