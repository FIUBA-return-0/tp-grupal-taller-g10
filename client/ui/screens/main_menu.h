#ifndef SCREENS_MAIN_MENU_H
#define SCREENS_MAIN_MENU_H

#include <memory>
#include <utility>
#include <vector>

#include "../components/button.h"
#include "../components/panel.h"

#include "i_screen.h"

class MainMenu: public IScreen {
private:
    std::vector<std::unique_ptr<Panel>> panels;

public:
    MainMenu();

    void addPanel(std::unique_ptr<Panel> panel) override;
    void draw(SDL2pp::Renderer& renderer) override;
    void handleEvent(const SDL_Event& event) override;
};

#endif
