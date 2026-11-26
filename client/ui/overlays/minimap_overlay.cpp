#include "minimap_overlay.h"

namespace MinimapConstants {
constexpr float MAX_W = 1280;
constexpr float MAX_H = 720;
constexpr float GAP = 30;
constexpr int PADDING_X = 60;
constexpr int PADDING_Y = 60;
}  // namespace MinimapConstants

MinimapOverlay::MinimapOverlay(int x, int y, TextureManager&, SoundManager&,
                               std::unordered_map<std::string, RenderedMap>& maps):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT), maps(maps) {
    this->setVisible(false);

    this->main_panel = std::make_unique<Panel>(0, 0, this->width, this->height);
}

bool MinimapOverlay::tryCreateMinimap() {
    auto it = this->maps.find("farm");
    if (it == this->maps.end())
        return false;

    auto& farm_map = it->second.ground;

    it = this->maps.find("town");
    if (it == this->maps.end())
        return false;

    auto& town_map = it->second.ground;

    float scale = std::min(
            MinimapConstants::MAX_W /
                    float(town_map.GetWidth() + MinimapConstants::GAP + farm_map.GetWidth()),
            MinimapConstants::MAX_H / float(std::max(town_map.GetHeight(), farm_map.GetHeight())));

    int panel_width = town_map.GetWidth() * scale + farm_map.GetWidth() * scale +
                      MinimapConstants::GAP + MinimapConstants::PADDING_X * 2;

    int panel_height = town_map.GetHeight() * scale + farm_map.GetHeight() * scale +
                       MinimapConstants::GAP + MinimapConstants::PADDING_Y * 2;

    auto content_container = std::make_unique<LinearLayout>(0, 0, this->width, this->height,
                                                            Axis::ROW, GapMode::EVENLY);

    auto image_container = std::make_unique<LinearLayout>(0, 0, panel_width, panel_height,
                                                          Axis::ROW, GapMode::FIXED, 30);

    image_container->addComponent(std::make_unique<Image>(0, 0, farm_map.GetWidth() * scale,
                                                          farm_map.GetHeight() * scale, farm_map));

    image_container->addComponent(std::make_unique<Image>(0, 0, town_map.GetWidth() * scale,
                                                          town_map.GetHeight() * scale, town_map));

    content_container->addComponent(std::move(image_container));

    this->main_panel->addComponent(std::move(content_container));

    this->created = true;
    return true;
}

void MinimapOverlay::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(26, 13, 5, 200);
        renderer.FillRect(SDL2pp::Rect(0, 0, this->width, this->height));
        this->main_panel->draw(renderer);
    }
}

bool MinimapOverlay::handleEvent(const SDL_Event& event) {
    return this->main_panel->handleEvent(event);
}

void MinimapOverlay::getFocus() {}
void MinimapOverlay::looseFocus() {}

bool MinimapOverlay::trySetVisible() {
    if (!this->created)
        return false;

    this->setVisible(true);
    return true;
}
