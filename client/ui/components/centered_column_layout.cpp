#include "centered_column_layout.h"

CenteredColumnLayout::CenteredColumnLayout(int x, int y, int width, int height):
        Panel(x, y, width, height) {}

void CenteredColumnLayout::updateLayout() {
    if (children.empty())
        return;

    int total_height = std::accumulate(
            children.begin(), children.end(), 0,
            [](int total, const auto& component) { return total + component->getHeight(); });

    int free_space = height - total_height;
    int gap = 0;

    if (free_space > 0) {
        gap = (free_space / (static_cast<int>(children.size()) + 1));
    }

    int current_y = y + gap;

    for (auto& component: children) {
        int current_x = x + (width - component->getWidth()) / 2;

        component->setPosition(current_x, current_y);

        current_y += component->getHeight() + gap;

        if (Panel* subpanel = dynamic_cast<Panel*>(component.get())) {
            subpanel->updateLayout();
        }
    }
}
