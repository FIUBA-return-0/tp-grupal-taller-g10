#ifndef FOCUS_MANAGER_H
#define FOCUS_MANAGER_H

#include <functional>

#include "../input/i_event_handler.h"
#include "interfaces/i_focusable.h"

class FocusManager: public IEventHandler {
    IFocusable* current_focused = nullptr;
    IEventHandler* current_EH = nullptr;

    IFocusable* default_f = nullptr;
    IEventHandler* default_eh = nullptr;

    std::function<void()> on_leave_default;

public:
    FocusManager(const FocusManager&) = delete;
    FocusManager& operator=(const FocusManager&) = delete;

    FocusManager(IFocusable* default_f, IEventHandler* default_eh,
                 std::function<void()> on_leave_default);

    bool handleEvent(const SDL_Event& event) override;

    void transitionFocus(IFocusable* next_f, IEventHandler* next_eh);
    void transitionToDefault();

    bool isDefaultFocus() const;
};

#endif
