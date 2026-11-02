#include "centered_layout.h"

CenteredLayout::CenteredLayout(int x, int y, int width, int height): Panel(x, y, width, height) {}

void CenteredLayout::updateLayout() {
    if (children.empty())
        return;

    int total_width = std::accumulate(
            children.begin(), children.end(), 0,
            [](int total, const auto& component) { return total + component->getWidth(); });

    int free_space = width - total_width;
    int gap = 0;

    if (free_space > 0) {
        gap = (free_space / (static_cast<int>(children.size()) + 1));
    }

    int current_x = x + gap;

    for (auto& component: children) {
        int current_y = y + (height - component->getHeight()) / 2;

        component->setPosition(current_x, current_y);

        current_x += component->getWidth() + gap;

        if (Panel* subpanel = dynamic_cast<Panel*>(component.get())) {
            subpanel->updateLayout();
        }
    }
}
