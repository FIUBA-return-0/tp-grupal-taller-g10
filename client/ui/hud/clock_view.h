#ifndef HUD_CLOCK_VIEW_H
#define HUD_CLOCK_VIEW_H

#include <cstdint>
#include <string>

#include "../../../common/types_temp.h"
#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../components/image.h"
#include "../components/ui_component.h"

class ClockView: public UIComponent {
private:
    Image frame;
    TextureManager& textures;
    TextManager& texts;

    float day_progress = 0.0F;

    std::string day_text;
    std::string time_text;
    std::string gold_text;

    void drawHand(SDL2pp::Renderer& renderer);
    void drawCenteredText(SDL2pp::Renderer& renderer, const std::string& text,
                          const SDL2pp::Rect& area, const SDL2pp::Color& color);

    void drawGold(SDL2pp::Renderer& renderer);

public:
    ClockView(int x, int y, TextureManager& textures, TextManager& texts);

    static constexpr int SCALE = 4;
    static constexpr int WIDTH = 72 * SCALE;
    static constexpr int HEIGHT = 59 * SCALE;

    void setDayProgress(float progress);
    void setTime(const daytime_t& time);
    void setGold(uint16_t gold);

    void setPosition(int x, int y) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
