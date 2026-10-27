#ifndef EVENT_PUMP_H
#define EVENT_PUMP_H

#include <memory>

#include <SDL.h>

#include "../ui/screens/screen.h"

class EventPumper {
private:
    const uint8_t* keyboard_state;
    bool should_keep_running;

public:
    EventPumper();

    void pumpEvents(Screen& actual_screen);
    bool isPressed(SDL_Scancode key) const;
    bool shouldKeepRunning() const;
};

#endif
