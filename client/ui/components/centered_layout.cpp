#include "centered_layout.h"

CenteredLayout::CenteredLayout(int x, int y, int width, int height):
        UIComponent(x, y, width, height) {}

void CenteredLayout::addComponent(std::unique_ptr<UIComponent> component) {
    this->components.push_back(std::move(component));
    this->updateLayout();
}

void CenteredLayout::updateLayout() {
    if (this->components.empty())
        return;

    int total_components_width =
            std::accumulate(this->components.begin(), this->components.end(), 0,
                            [](int acc, const auto& comp) { return acc + comp->getWidth(); });

    int free_space = this->width - total_components_width;

    int gap = 0;
    if (free_space > 0) {
        gap = (free_space / ((int)this->components.size() + 1));
    }

    int current_x = this->x + gap;

    for (auto& comp: this->components) {
        int current_y = this->y + (this->height - comp->getHeight()) / 2;

        comp->setPosition(current_x, current_y);

        current_x += comp->getWidth() + gap;
    }
}

void CenteredLayout::draw(SDL2pp::Renderer& renderer) {
    for (auto& component: components) {
        component->draw(renderer);
    }
}

bool CenteredLayout::handleEvent(const SDL_Event& event) {
    for (auto& component: components) {
        if (component->handleEvent(event))
            return true;
    }
    return false;
}
