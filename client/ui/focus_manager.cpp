#include "focus_manager.h"

void FocusManager::transitionFocus(IFocusable* next_f, IEventHandler* next_eh) {
    if (current_focused == next_f)
        return;
    if (current_focused)
        current_focused->looseFocus();

    this->current_focused = next_f;
    this->current_EH = next_eh;
    if (this->current_focused && this->current_EH) {
        current_focused->getFocus();
    }
}

bool FocusManager::handleEvent(const SDL_Event& event) {
    if (this->current_EH) {
        return this->current_EH->handleEvent(event);
    }
    return false;
}
