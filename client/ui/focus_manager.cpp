#include "focus_manager.h"

FocusManager::FocusManager(IFocusable* default_f, IEventHandler* default_eh,
                           std::function<void()> on_leave_default):
        default_f(default_f), default_eh(default_eh), on_leave_default(on_leave_default) {}

void FocusManager::transitionFocus(IFocusable* next_f, IEventHandler* next_eh) {
    if (current_focused == next_f)
        return;
    if (current_focused)
        current_focused->looseFocus();

    if (next_f != default_f) {
        this->on_leave_default();
    }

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

void FocusManager::transitionToDefault() { this->transitionFocus(default_f, default_eh); }

bool FocusManager::isDefaultFocus() const { return current_focused == default_f; }
