#ifndef UI_COMPONENT_H
#define UI_COMPONENT_H

#include "../../input/i_event_handler.h"
#include "../../ui/i_renderable.h"

class UIComponent: public IEventHandler, public IRenderable {
public:
    bool handleEvent(const SDL_Event&) override { return false; }
};

#endif
