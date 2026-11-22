#ifndef FOCUS_MANAGER_H
#define FOCUS_MANAGER_H

#include "../input/i_event_handler.h"

#include "i_focusable.h"

class FocusManager: public IEventHandler {
    IFocusable* current_focused = nullptr;
    IEventHandler* current_EH = nullptr;

    IFocusable* default_f = nullptr;
    IEventHandler* default_eh = nullptr;

public:
    FocusManager(IFocusable* default_f, IEventHandler* default_eh);

    bool handleEvent(const SDL_Event& event) override;

    void transitionFocus(IFocusable* next_f, IEventHandler* next_eh);
    void transitionToDefault();
};

#endif
