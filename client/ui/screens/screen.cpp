#include "screen.h"

bool Screen::handleEvent(const SDL_Event& event) {
    for (auto& panel: panels) {
        if (panel->handleEvent(event))
            return true;
    }
    return false;
}

void Screen::draw(SDL2pp::Renderer& renderer) {
    for (auto& panel: panels) {
        panel->draw(renderer);
    }
}

void Screen::addPanel(std::unique_ptr<Panel> panel) { this->panels.push_back(std::move(panel)); }
