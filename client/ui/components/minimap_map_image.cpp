#include "minimap_map_image.h"

namespace MinimapMapImageConstants {
constexpr int TILE_SIZE_PX = 16;
constexpr int NAME_TAG_PADDING = 5;
constexpr int NAME_TAG_GAP = 6;
constexpr uint8_t NAME_TAG_ALPHA = 140;
}  // namespace MinimapMapImageConstants

MinimapMapImage::MinimapMapImage(int x, int y, int w, int h, SDL2pp::Texture& texture,
                                 TextManager& text_manager, std::string map_name,
                                 const std::vector<MinimapPlayerModel>& player_models, float scale):
        Image(x, y, w, h, texture),
        text_manager(text_manager),
        map_name(map_name),
        player_models(player_models),
        scale(scale) {}

void MinimapMapImage::draw(SDL2pp::Renderer& renderer) {
    Image::draw(renderer);

    for (const auto& p: player_models) {
        if (p.map != map_name)
            continue;

        int px = getX() + p.position.x * MinimapMapImageConstants::TILE_SIZE_PX * scale;
        int py = getY() + p.position.y * MinimapMapImageConstants::TILE_SIZE_PX * scale;

        renderer.SetDrawColor(63, 15, 8, 255);
        renderer.FillRect(px - 5, py - 5, px + 5, py + 5);

        SDL2pp::Texture& text = text_manager.getText(renderer, FontID::SLOT,
                                                     SDL2pp::Color(255, 255, 255, 255), p.username);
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
                      SDL2pp::Rect(box_x + MinimapMapImageConstants::NAME_TAG_PADDING, box_y,
                                   text_w, text_h));
    }
}
