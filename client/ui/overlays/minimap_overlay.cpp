#include "minimap_overlay.h"

#include "../constants.h"

namespace MinimapConstants {
constexpr float MAX_W = 1280;
constexpr float MAX_H = 720;
constexpr float GAP = 30;
constexpr int PADDING_X = 80;
constexpr int PADDING_Y = 80;
constexpr int CLOSE_BUTTON_SIZE = 50;
}  // namespace MinimapConstants

MinimapOverlay::MinimapOverlay(int x, int y, TextureManager& textures, TextManager& texts,
                               SoundManager& sounds,
                               std::unordered_map<std::string, RenderedMap>& maps,
                               std::function<void()> close_overlay):
        UIComponent(x, y, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        maps(maps),
        texts(texts),
        close_overlay(close_overlay) {
    this->setVisible(false);

    this->main_panel = std::make_unique<Panel>(0, 0, this->width, this->height);

    auto center_image_panel = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                             UIConstants::SCREEN_HEIGHT,
                                                             Axis::COLUMN, GapMode::EVENLY);

    center_image_panel->addComponent(
            std::make_unique<Image>(0, 0, MinimapConstants::MAX_W + MinimapConstants::PADDING_X * 2,
                                    MinimapConstants::MAX_H + MinimapConstants::PADDING_X * 2,
                                    TextureID::MINIMAP_BACKGROUND, textures));

    main_panel->addComponent(std::move(center_image_panel));

    auto close_button_container_panel = std::make_unique<LinearLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
            GapMode::EVENLY);

    auto auto_center_close_button_panel = std::make_unique<LinearLayout>(
            0, 0,
            MinimapConstants::MAX_W + MinimapConstants::PADDING_X * 2 +
                    MinimapConstants::CLOSE_BUTTON_SIZE,
            MinimapConstants::MAX_H + MinimapConstants::PADDING_X * 2 +
                    MinimapConstants::CLOSE_BUTTON_SIZE,
            Axis::COLUMN, GapMode::FIXED, 0, Alignment::START, Alignment::END);

    auto_center_close_button_panel->addComponent(std::make_unique<Button>(
            0, 0, MinimapConstants::CLOSE_BUTTON_SIZE, MinimapConstants::CLOSE_BUTTON_SIZE,
            textures, TextureID::BUTTON_CANCEL, [this] { this->close_overlay(); }, sounds));
    close_button_container_panel->addComponent(std::move(auto_center_close_button_panel));
    main_panel->addComponent(std::move(close_button_container_panel));
}

bool MinimapOverlay::tryCreateMinimap(const std::vector<MinimapPlayerModel>& player_models) {
    auto it = this->maps.find("farm");
    if (it == this->maps.end())
        return false;

    auto& farm_map = it->second.ground;
    auto& places_of_interest_farm = it->second.places_of_interest;

    it = this->maps.find("town");
    if (it == this->maps.end())
        return false;

    auto& town_map = it->second.ground;
    auto& places_of_interest_town = it->second.places_of_interest;

    float scale = std::min(
            MinimapConstants::MAX_W /
                    float(town_map.GetWidth() + MinimapConstants::GAP +
                          MinimapConstants::PADDING_X * 2 + MinimapConstants::CLOSE_BUTTON_SIZE +
                          farm_map.GetWidth()),
            MinimapConstants::MAX_H / float(std::max(town_map.GetHeight(), farm_map.GetHeight())));

    int panel_width = town_map.GetWidth() * scale + farm_map.GetWidth() * scale +
                      MinimapConstants::GAP + MinimapConstants::PADDING_X * 2;

    int panel_height = town_map.GetHeight() * scale + farm_map.GetHeight() * scale +
                       MinimapConstants::GAP + MinimapConstants::PADDING_Y * 2;

    auto content_container = std::make_unique<LinearLayout>(0, 0, this->width, this->height,
                                                            Axis::ROW, GapMode::EVENLY);

    auto image_container = std::make_unique<LinearLayout>(
            0, 0, panel_width, panel_height, Axis::ROW, GapMode::FIXED, MinimapConstants::GAP);

    image_container->addComponent(std::make_unique<MinimapMapImage>(
            0, 0, farm_map.GetWidth() * scale, farm_map.GetHeight() * scale, farm_map, texts,
            "farm", player_models, places_of_interest_farm, scale));

    image_container->addComponent(std::make_unique<MinimapMapImage>(
            0, 0, town_map.GetWidth() * scale, town_map.GetHeight() * scale, town_map, texts,
            "town", player_models, places_of_interest_town, scale));

    content_container->addComponent(std::move(image_container));

    this->main_panel->addComponent(std::move(content_container));

    this->created = true;
    return true;
}

void MinimapOverlay::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(UIColors::MENU_BACKDROP_DARK);
        renderer.FillRect(SDL2pp::Rect(0, 0, this->width, this->height));
        this->main_panel->draw(renderer);
    }
}

void MinimapOverlay::getFocus() {}
void MinimapOverlay::looseFocus() {}

bool MinimapOverlay::trySetVisible() {
    if (!this->created)
        return false;

    this->setVisible(true);
    return true;
}

bool MinimapOverlay::handleEvent(const SDL_Event& event) {
    if ((event.key.keysym.scancode == SDL_SCANCODE_ESCAPE ||
         event.key.keysym.scancode == SDL_SCANCODE_M) &&
        event.key.type == SDL_KEYDOWN && event.key.repeat == false) {
        this->close_overlay();
        return true;
    }

    if (this->main_panel->handleEvent(event))
        return true;

    return false;
}
