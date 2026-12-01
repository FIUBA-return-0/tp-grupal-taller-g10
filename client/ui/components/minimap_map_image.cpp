#include "minimap_map_image.h"

#include "../constants.h"

namespace MinimapMapImageConstants {
constexpr int TILE_SIZE_PX = 16;
constexpr int NAME_TAG_PADDING = 5;
constexpr int NAME_TAG_GAP = 6;
constexpr uint8_t NAME_TAG_ALPHA = 140;
constexpr int POINT_HALF_SIZE = 5;  // el punto es un cuadrado de 10x10

// jugadores: punto negro y nombre blanco; lugares: punto azul y nombre dorado
const SDL2pp::Color PLAYER_POINT(0, 0, 0, 255);
const SDL2pp::Color PLAYER_LABEL(255, 255, 255, 255);
const SDL2pp::Color PLACE_POINT(50, 50, 255, 255);
const SDL2pp::Color PLACE_LABEL(239, 191, 4, 255);
}  // namespace MinimapMapImageConstants

MinimapMapImage::MinimapMapImage(int x, int y, int w, int h, SDL2pp::Texture& texture,
                                 TextManager& text_manager, std::string map_name,
                                 const std::vector<MinimapPlayerModel>& player_models,
                                 std::vector<PlaceOfInterestModel>& places_of_interest,
                                 float scale):
        Image(x, y, w, h, texture),
        text_manager(text_manager),
        map_name(map_name),
        player_models(player_models),
        places_of_interest(places_of_interest),
        scale(scale) {}

void MinimapMapImage::draw(SDL2pp::Renderer& renderer) {
    Image::draw(renderer);

    for (const auto& p: player_models) {
        if (p.map != map_name)
            continue;

        this->renderPoint(renderer, p.username, p.position, MinimapMapImageConstants::PLAYER_POINT,
                          MinimapMapImageConstants::PLAYER_LABEL);
    }

    for (const auto& p: this->places_of_interest) {
        this->renderPoint(renderer, p.label, p.pos, MinimapMapImageConstants::PLACE_POINT,
                          MinimapMapImageConstants::PLACE_LABEL);
    }
}


void MinimapMapImage::renderPoint(SDL2pp::Renderer& renderer, const std::string& label,
                                  WorldPosition pos, SDL2pp::Color point_color,
                                  SDL2pp::Color label_color) {
    int px = getX() + pos.x * MinimapMapImageConstants::TILE_SIZE_PX * scale;
    int py = getY() + pos.y * MinimapMapImageConstants::TILE_SIZE_PX * scale;

    renderer.SetDrawColor(point_color);
    constexpr int half = MinimapMapImageConstants::POINT_HALF_SIZE;
    renderer.FillRect(px - half, py - half, px + half, py + half);

    SDL2pp::Texture& text = text_manager.getText(renderer, FontID::SLOT, label_color, label);
    const int text_w = text.GetWidth();
    const int text_h = text.GetHeight();

    const int box_w = text_w + 2 * MinimapMapImageConstants::NAME_TAG_PADDING;
    const int box_h = text_h;
    const int box_x = px - box_w / 2;
    const int box_y = py - box_h - MinimapMapImageConstants::NAME_TAG_GAP;

    renderer.SetDrawBlendMode(SDL_BLENDMODE_BLEND);
    renderer.SetDrawColor(0, 0, 0, MinimapMapImageConstants::NAME_TAG_ALPHA);
    renderer.FillRect(SDL2pp::Rect(box_x, box_y, box_w, box_h));

    renderer.Copy(text, SDL2pp::NullOpt,
                  SDL2pp::Rect(box_x + MinimapMapImageConstants::NAME_TAG_PADDING, box_y, text_w,
                               text_h));
}
