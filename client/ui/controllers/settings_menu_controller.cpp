#include "settings_menu_controller.h"

SettingsMenuController::SettingsMenuController(SettingsMenu& view, FocusManager& focus_manager,
                                               IFocusable* next_f, IEventHandler* next_eh,
                                               UIComponent* prev):
        view(view), focus_manager(focus_manager), next_f(next_f), next_eh(next_eh), prev(prev) {}

void SettingsMenuController::closeOverlay() {
    this->focus_manager.transitionFocus(next_f, next_eh);
    this->view.setVisible(false);
    if (this->prev)
        this->prev->setVisible(true);
}

void SettingsMenuController::openOverlay() {
    this->focus_manager.transitionFocus(&view, &view);
    this->view.setVisible(true);

    if (this->prev)
        this->prev->setVisible(false);
}
