#ifndef EVENT_PUMP_H
#define EVENT_PUMP_H

#include <memory>

#include <SDL.h>

#include "../app/context.h"
#include "../ui/screens/screen.h"

#include "key_binder.h"

class EventPumper {
private:
    const uint8_t* keyboard_state;

public:
    EventPumper(const EventPumper&) = delete;
    EventPumper& operator=(const EventPumper&) = delete;

    EventPumper();

    void pumpEvents(Context& ctx, Screen& actual_screen, KeyBinder& global_keybindings);
    bool isPressed(SDL_Scancode key) const;
};

#endif
