#include "clock_view.h"

#include <algorithm>
#include <format>

#include "../../resources/graphics/texture_id.h"

namespace ClockLayout {
constexpr int S = ClockView::SCALE;

const SDL2pp::Rect DAY_AREA{27 * S, 5 * S, 39 * S, 9 * S};
const SDL2pp::Rect TIME_AREA{27 * S, 28 * S, 39 * S, 8 * S};

constexpr int GOLD_SLOTS = 8;
constexpr int GOLD_X = 17 * S;
constexpr int GOLD_Y = 48 * S;
constexpr int GOLD_STEP = 6 * S;
constexpr int GOLD_DIGIT_TOP = 1 * S;

constexpr int CLOCK_CENTER_X = 20 * S;
constexpr int CLOCK_CENTER_Y = 20 * S;

constexpr int HAND_W = 7 * S;
constexpr int HAND_H = 19 * S;
constexpr int HAND_CENTER_X = (7 * S) / 2;
constexpr int HAND_CENTER_Y = (31 * S) / 2;

constexpr double START_ANGLE = 180.0;
constexpr double HAND_ROTATION = 180.0;

const SDL2pp::Color TEXT_COLOR{91, 43, 42, 255};
constexpr int SPACE_WIDTH = 8;
}  // namespace ClockLayout

ClockView::ClockView(int x, int y, TextureManager& textures, TextManager& texts):
        UIComponent(x, y, WIDTH, HEIGHT),
        frame(x, y, WIDTH, HEIGHT, TextureID::CLOCK, textures),
        textures(textures),
        texts(texts) {}

void ClockView::setTime(const daytime_t& time) {
    day_text = std::format("Day {}", time.day);
    time_text = std::format("{:02}:{:02}", time.hour, time.minute);
}

void ClockView::setDayProgress(float progress) { day_progress = std::clamp(progress, 0.0F, 1.0F); }

void ClockView::setGold(uint16_t gold) { gold_text = std::to_string(gold); }

void ClockView::setPosition(int x, int y) {
    UIComponent::setPosition(x, y);
    frame.setPosition(x, y);
}

void ClockView::draw(SDL2pp::Renderer& renderer) {
    frame.draw(renderer);

    drawCenteredText(renderer, day_text, ClockLayout::DAY_AREA, ClockLayout::TEXT_COLOR);
    drawCenteredText(renderer, time_text, ClockLayout::TIME_AREA, ClockLayout::TEXT_COLOR);
    drawGold(renderer);
    drawHand(renderer);
}

void ClockView::drawHand(SDL2pp::Renderer& renderer) {
    const double angle = ClockLayout::START_ANGLE + ClockLayout::HAND_ROTATION * day_progress;

    const SDL2pp::Rect destination(x + ClockLayout::CLOCK_CENTER_X - ClockLayout::HAND_CENTER_X,
                                   y + ClockLayout::CLOCK_CENTER_Y - ClockLayout::HAND_CENTER_Y,
                                   ClockLayout::HAND_W, ClockLayout::HAND_H);

    //! alrededor del punto de donde gira la aguja
    const SDL2pp::Point pivot(ClockLayout::HAND_CENTER_X, ClockLayout::HAND_CENTER_Y);

    renderer.Copy(textures.get(TextureID::CLOCK_HAND).getTexture(), SDL2pp::NullOpt, destination,
                  angle, pivot);
}

//! se dibuja por caracter para reutilizar las texturas de los digitos y no cargar la cache
void ClockView::drawCenteredText(SDL2pp::Renderer& renderer, const std::string& text,
                                 const SDL2pp::Rect& area, const SDL2pp::Color& color) {

    //! primero calculamos el ancho total del texto en pixeles
    int text_width = 0;

    for (const char character: text) {
        if (character == ' ')
            text_width += ClockLayout::SPACE_WIDTH;  //! pixeles que ocupa un espacio
        else
            text_width += texts.getTextSize(FontID::HUD, std::string{character}).width;
    }

    //! calculamos donde comienza el texto
    int text_x = x + area.x + (area.w - text_width) / 2;

    //! dibujamos cada caracter
    for (const char character: text) {
        if (character == ' ') {
            text_x += ClockLayout::SPACE_WIDTH;
            continue;
        }

        SDL2pp::Texture& texture =
                texts.getText(renderer, FontID::HUD, color, std::string{character});

        const int text_y = y + area.y + (area.h - texture.GetHeight()) / 2;
        const SDL2pp::Rect destination(text_x, text_y, texture.GetWidth(), texture.GetHeight());

        renderer.Copy(texture, SDL2pp::NullOpt, destination);

        text_x += texture.GetWidth();
    }
}

void ClockView::drawGold(SDL2pp::Renderer& renderer) {
    Sprite& digits = textures.get(TextureID::GOLD_DIGITS);
    const int frame_w = digits.getFrameW();
    const int frame_h = digits.getFrameH();

    const int digit_count = static_cast<int>(gold_text.size());
    const int first_cell = ClockLayout::GOLD_SLOTS - digit_count;

    for (int i = 0; i < digit_count; ++i) {
        const int digit = gold_text[i] - '0';
        const int cell_x = x + ClockLayout::GOLD_X + (first_cell + i) * ClockLayout::GOLD_STEP;

        SDL2pp::Rect from_png(digit * frame_w, 0, frame_w, frame_h);
        SDL2pp::Rect on_screen(cell_x, y + ClockLayout::GOLD_Y + ClockLayout::GOLD_DIGIT_TOP,
                               frame_w * ClockLayout::S, frame_h * ClockLayout::S);
        renderer.Copy(digits.getTexture(), from_png, on_screen);
    }
}
