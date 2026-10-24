#include "panel.h"


void Panel::addComponent(std::unique_ptr<UIComponent> component) {
    children.push_back(std::move(component));
}


void Panel::draw(SDL2pp::Renderer& renderer) {
    for (auto& child: children) {
        child->draw(renderer);
    }
}


void Panel::handleEvent(const SDL_Event& event) {
    for (auto& child: children) {
        child->handleEvent(event);
    }
}
