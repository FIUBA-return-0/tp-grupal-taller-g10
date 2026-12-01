#ifndef SETTINGS_MENU_CONTROLLER_H
#define SETTINGS_MENU_CONTROLLER_H

#include "../focus_manager.h"
#include "../overlays/settings_menu.h"

class SettingsMenuController {
private:
    SettingsMenu& view;
    FocusManager& focus_manager;

    IFocusable* next_f;
    IEventHandler* next_eh;

    UIComponent* prev;

public:
    SettingsMenuController(SettingsMenu& view, FocusManager& focus_manager, IFocusable* next_f,
                           IEventHandler* next_eh, UIComponent* prev);

    void closeOverlay();
    void openOverlay();
};

#endif
