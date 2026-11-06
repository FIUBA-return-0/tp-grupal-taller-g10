#include "centered_gapped_column_layout.h"

CenteredGappedColumnLayout::CenteredGappedColumnLayout(int x, int y, int width, int height,
                                                       int gap):
        Panel(x, y, width, height), gap(gap) {}

void CenteredGappedColumnLayout::updateLayout() {
    if (children.empty())
        return;

    int total_height = std::accumulate(
            children.begin(), children.end(), 0,
            [](int total, const auto& component) { return total + component->getHeight(); });

    total_height += (children.size() - 1) * gap;

    int current_y = y + (height - total_height) / 2;

    for (auto& component: children) {
        int current_x = x + (width - component->getWidth()) / 2;

        component->setPosition(current_x, current_y);

        current_y += component->getHeight() + gap;

        if (Panel* subpanel = dynamic_cast<Panel*>(component.get())) {
            subpanel->updateLayout();
        }
    }
}
