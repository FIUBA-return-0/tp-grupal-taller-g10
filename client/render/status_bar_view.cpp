#include "status_bar_view.h"

StatusBarView::StatusBarView(int x, int y, int max_value, const SDL2pp::Color& fill_color,
                             const SDL2pp::Color& background):
        x(x), y(y), max_value(max_value), fill_color(fill_color), background_color(background) {}


void StatusBarView::render(SDL2pp::Renderer& renderer, int current_value) {
    if (current_value < 0) {
        current_value = 0;
    }
    if (current_value > max_value) {
        current_value = max_value;
    }

    const int content_x = x + BORDER_THICKNESS;
    const int content_y = y + BORDER_THICKNESS;

    const int content_width = BAR_WIDHT - (2 * BORDER_THICKNESS);
    const int content_height = BAR_HEIGHT - (2 * BORDER_THICKNESS);

    const int filled_height = (current_value * content_height) / max_value;
    const int empty_height = content_height - filled_height;

    //! dibuja el marco
    renderer.SetDrawColor(63, 15, 8, 255);
    renderer.FillRect(SDL2pp::Rect(x, y, BAR_WIDHT, BAR_HEIGHT));

    //! dibuja el interior
    renderer.SetDrawColor(background_color.r, background_color.g, background_color.b,
                          background_color.a);
    renderer.FillRect(SDL2pp::Rect(content_x, content_y, content_width, content_height));

    //! dibuja la vida/stamina restante
    renderer.SetDrawColor(fill_color.r, fill_color.g, fill_color.b, fill_color.a);
    renderer.FillRect(
            SDL2pp::Rect(content_x, content_y + empty_height, content_width, filled_height));
}
