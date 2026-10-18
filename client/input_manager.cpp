#include "input_manager.h"

InputManager::InputManager() {
    keyboard_state = nullptr;
    should_keep_running = true;
}

void InputManager::updateStates() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            should_keep_running = false;
        }

        this->keyboard_state = SDL_GetKeyboardState(NULL);
    }
}

bool InputManager::isPressed(SDL_Scancode key) {
    if (keyboard_state == nullptr)
        return false;
    return keyboard_state[key] != 0;
}

bool InputManager::shouldKeepRunning() { return should_keep_running; }
