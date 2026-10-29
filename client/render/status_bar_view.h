#ifndef STATUS_BAR_VIEW_H
#define STATUS_BAR_VIEW_H

#include <SDL2pp/SDL2pp.hh>

class StatusBarView {
private:
    // TODO ver las constantes...
    static constexpr int BAR_WIDHT = 24;
    static constexpr int BAR_HEIGHT = 110;
    static constexpr int BORDER_THICKNESS = 3;

    int x, y;
    int max_value;

    SDL2pp::Color fill_color;
    SDL2pp::Color background_color;

public:
    StatusBarView(int x, int y, int max_value, const SDL2pp::Color& fill_color,
                  const SDL2pp::Color& background);

    void render(SDL2pp::Renderer& renderer, int current_value);
};


#endif
