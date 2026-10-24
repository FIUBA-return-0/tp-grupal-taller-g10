#ifndef CLIENT_INPUT_MANAGER_H
#define CLIENT_INPUT_MANAGER_H

#include <memory>

#include <SDL.h>

#include "../ui/screens/i_screen.h"

class InputManager {
private:
    const uint8_t* keyboard_state;
    bool should_keep_running;

public:
    InputManager();

    void updateStates(IScreen& actual_screen);
    bool isPressed(SDL_Scancode key) const;
    bool shouldKeepRunning() const;
};

#endif
