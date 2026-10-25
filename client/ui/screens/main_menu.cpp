#include "main_menu.h"

void temp() { std::cout << "boton" << std::endl; }
MainMenu::MainMenu() {
    auto panel = std::make_unique<Panel>();

    Button multiplayer_button(0, 0, 100, 50, temp);
    panel->addComponent(std::make_unique<Button>(multiplayer_button));

    this->addPanel(std::move(panel));
}
