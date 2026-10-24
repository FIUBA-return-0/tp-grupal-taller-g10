#include "main_menu.h"

void temp() { std::cout << "boton" << std::endl; }
MainMenu::MainMenu() {
    panels.push_back(std::make_unique<Panel>());

    Button multiplayer_button(0, 0, 100, 50, temp);
    this->panels.at(0).get()->addComponent(std::make_unique<Button>(multiplayer_button));
}


void MainMenu::draw(SDL2pp::Renderer& renderer) { this->panels[0].get()->draw(renderer); }

void MainMenu::handleEvent(const SDL_Event& event) {
    for (auto& panel: panels) {
        panel->handleEvent(event);
    }
}

void MainMenu::addPanel(std::unique_ptr<Panel> panel) { this->panels.push_back(std::move(panel)); }
