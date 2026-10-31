#include "panel.h"

Panel::Panel(int x, int y, int width, int height): UIComponent(x, y, width, height) {}

void Panel::updateLayout() {}

void Panel::addComponent(std::unique_ptr<UIComponent> component) {
    children.push_back(std::move(component));
    updateLayout();
}

void Panel::draw(SDL2pp::Renderer& renderer) {
    for (auto& child: children) {
        child->draw(renderer);
    }
}

bool Panel::handleEvent(const SDL_Event& event) {
    for (auto& child: children) {
        if (child->handleEvent(event))
            return true;
    }
    return false;
}
