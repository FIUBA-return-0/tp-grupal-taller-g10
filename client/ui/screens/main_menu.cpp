#include "main_menu.h"

void temp() { std::cout << "boton" << std::endl; }
MainMenu::MainMenu() {
    auto panel = std::make_unique<Panel>();

    this->addPanel(std::move(panel));
}
