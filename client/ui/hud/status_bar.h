#ifndef STATUS_BAR_H
#define STATUS_BAR_H

#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/image.h"
#include "../components/ui_component.h"

class StatusBar: public UIComponent {
private:
    Image image_frame;
    TextureID frame_texture;

    std::uint8_t max_value;
    std::uint8_t current_value;

    static SDL2pp::Rect fillArea(TextureID frame_texture);

public:
    StatusBar(int x, int y, int width, int height, TextureID frame_texture, std::uint8_t max_value,
              TextureManager& textures);

    void setValue(std::uint8_t new_value);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;
};


#endif
