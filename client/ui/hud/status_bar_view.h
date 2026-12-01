#ifndef HUD_STATUS_BAR_VIEW_H
#define HUD_STATUS_BAR_VIEW_H

#include <cstdint>

#include "../../resources/graphics/texture_manager.h"
#include "../components/image.h"
#include "../components/ui_component.h"

enum class StatusBarType { HEALTH, ENERGY };

class StatusBar: public UIComponent {
private:
    Image image_frame;
    SDL2pp::Color fill_color;
    SDL2pp::Rect fill_area;

    float fill_ratio = 0.0f;

public:
    StatusBar(int x, int y, int width, int height, StatusBarType type, TextureManager& textures);

    void setValue(std::uint16_t current, std::uint16_t maximum);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;
};


#endif
