#ifndef HUD_STATUS_BAR_VIEW_H
#define HUD_STATUS_BAR_VIEW_H

#include <cstdint>

#include "../../render/texture_manager.h"
#include "../components/image.h"
#include "../components/ui_component.h"

enum class StatusBarType { HEALTH, ENERGY };

class StatusBar: public UIComponent {
private:
    Image image_frame;
    SDL2pp::Color fill_color;
    SDL2pp::Rect fill_area;

    std::uint8_t max_value;
    std::uint8_t current_value;

public:
    StatusBar(int x, int y, int width, int height, StatusBarType type, std::uint8_t max_value,
              TextureManager& textures);

    void setValue(std::uint8_t new_value);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;
};


#endif
