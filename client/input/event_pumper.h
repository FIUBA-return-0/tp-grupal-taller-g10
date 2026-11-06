#ifndef EVENT_PUMP_H
#define EVENT_PUMP_H

#include <memory>

#include <SDL.h>

#include "../core/context.h"
#include "../input/key_binder.h"
#include "../ui/screens/screen.h"

class EventPumper {
private:
    const uint8_t* keyboard_state;

public:
    EventPumper();

    void pumpEvents(Context& ctx, Screen& actual_screen, KeyBinder& global_keybindings);
    bool isPressed(SDL_Scancode key) const;
};

#endif
