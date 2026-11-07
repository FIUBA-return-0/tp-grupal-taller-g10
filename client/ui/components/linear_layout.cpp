#include "linear_layout.h"

#include <algorithm>
#include <numeric>

LinearLayout::LinearLayout(int x, int y, int width, int height, Axis axis, GapMode gap_mode,
                           int fixed_gap, Alignment main_alignment, Alignment cross_alignment):
        Panel(x, y, width, height),
        axis(axis),
        gap_mode(gap_mode),
        fixed_gap(fixed_gap),
        main_alignment(main_alignment),
        cross_alignment(cross_alignment) {}

int LinearLayout::alignmentOffset(int free_space, Alignment alignment) {
    switch (alignment) {
        case Alignment::START:
            return 0;
        case Alignment::CENTER:
            return free_space / 2;
        case Alignment::END:
            return free_space;
    }
    return 0;
}

void LinearLayout::updateLayout() {
    // no tenemos ningun componente dentro del panel por reorganizar
    if (children.empty())
        return;


    const bool horizontal = axis == Axis::ROW;
    const int count_children = static_cast<int>(children.size());

    const int main_start = horizontal ? x : y;   // donde empieza el container en el eje principal
    const int cross_start = horizontal ? y : x;  // donde empieza en el eje perpendicular

    const int main_length = horizontal ? width : height;   // cuanto mide el container eje principal
    const int cross_length = horizontal ? height : width;  // cuando mide en el eje perpendicular

    const int total_size = std::accumulate(
            children.begin(), children.end(), 0, [horizontal](int total, const auto& component) {
                return total + (horizontal ? component->getWidth() : component->getHeight());
            });

    int gap;
    int offset;

    if (gap_mode == GapMode::EVENLY) {
        const int free_space = main_length - total_size;
        gap = std::max(0, free_space) / (count_children + 1);
        offset = gap;
    } else {
        gap = fixed_gap;
        const int group_size = total_size + (count_children - 1) * gap;
        offset = alignmentOffset(main_length - group_size, main_alignment);
    }

    int current = main_start + offset;

    for (auto& component: children) {
        const int main_size = horizontal ? component->getWidth() : component->getHeight();
        const int cross_size = horizontal ? component->getHeight() : component->getWidth();

        // calcular la posicion transversal
        const int cross_position =
                cross_start + alignmentOffset(cross_length - cross_size, cross_alignment);

        if (horizontal) {
            component->setPosition(current, cross_position);
        } else {
            component->setPosition(cross_position, current);
        }

        // avanza hasta el sig hijjo sumando el tamanio del mismo + el gap
        current += main_size + gap;

        if (Panel* subpanel = dynamic_cast<Panel*>(component.get())) {
            subpanel->updateLayout();
        }
    }
}
