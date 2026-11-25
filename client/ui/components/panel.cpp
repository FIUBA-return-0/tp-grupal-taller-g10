#include "panel.h"

Panel::Panel(int x, int y, int width, int height): UIComponent(x, y, width, height) {}

void Panel::updateLayout() {}

void Panel::addComponent(std::unique_ptr<UIComponent> component) {
    children.push_back(std::move(component));
    updateLayout();
}

void Panel::clearComponents() { this->children.clear(); }

void Panel::setPosition(int new_x, int new_y) {
    const int dx = new_x - x;
    const int dy = new_y - y;

    UIComponent::setPosition(new_x, new_y);

    for (auto& child: children) {
        child->setPosition(child->getX() + dx, child->getY() + dy);

        if (Panel* subpanel = dynamic_cast<Panel*>(child.get())) {
            subpanel->updateLayout();
        }
    }
}

void Panel::draw(SDL2pp::Renderer& renderer) {
    for (auto& child: children) {
        if (child->isVisible())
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
