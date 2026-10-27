#ifndef I_EVENT_HANDLER_H
#define I_EVENT_HANDLER_H

#include <SDL.h>

class IEventHandler {
public:
    virtual bool handleEvent(const SDL_Event& event) = 0;
    virtual ~IEventHandler() = default;
};

#endif
