#include "event_pumper.h"

// comentario: usamos SDL2 pq SDL2pp no tiene wrappers para eventos ni estado del teclado

EventPumper::EventPumper(): keyboard_state(SDL_GetKeyboardState(nullptr)) {}

void EventPumper::pumpEvents(Context& ctx, Screen& actual_screen) {
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        actual_screen.handleEvent(event);

        if (event.type == SDL_QUIT) {
            ctx.should_keep_running = false;
        }
    }
}

bool EventPumper::isPressed(SDL_Scancode key) const { return keyboard_state[key] != 0; }
