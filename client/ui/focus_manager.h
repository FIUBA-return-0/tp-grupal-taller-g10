#ifndef FOCUS_MANAGER_H
#define FOCUS_MANAGER_H

#include "../input/i_event_handler.h"

#include "i_focusable.h"

class FocusManager: public IEventHandler {
    IFocusable* current_focused = nullptr;
    IEventHandler* current_EH = nullptr;

public:
    void transitionFocus(IFocusable* next_f, IEventHandler* next_eh);
    bool handleEvent(const SDL_Event& event) override;
};

#endif
