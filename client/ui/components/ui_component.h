#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include <functional>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../input/i_event_handler.h"

class UIComponent: public IEventHandler {
public:
    virtual void draw(SDL2pp::Renderer& renderer) = 0;

    bool handleEvent(const SDL_Event&) override { return false; }
};

#endif
