#include "event_pumper.h"

// comentario: usamos SDL2 pq SDL2pp no tiene wrappers para eventos ni estado del teclado

EventPumper::EventPumper():
        keyboard_state(SDL_GetKeyboardState(nullptr)), should_keep_running(true) {}

void EventPumper::pumpEvents(Screen& actual_screen) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        actual_screen.handleEvent(event);

        if (event.type == SDL_QUIT) {
            should_keep_running = false;
        }
    }
}

bool EventPumper::isPressed(SDL_Scancode key) const { return keyboard_state[key] != 0; }

bool EventPumper::shouldKeepRunning() const { return should_keep_running; }
