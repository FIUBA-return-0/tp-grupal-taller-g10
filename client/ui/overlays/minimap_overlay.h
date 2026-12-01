#ifndef MINIMAP_OVERLAY_H
#define MINIMAP_OVERLAY_H

#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../../render/rendered_map.h"
#include "../../resources/audio/sound_manager.h"
#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../../state/models/player_model.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/linear_layout.h"
#include "../components/minimap_map_image.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../interfaces/i_focusable.h"

class MinimapOverlay: public UIComponent, public IFocusable {
private:
    std::unique_ptr<Panel> main_panel;
    std::unordered_map<std::string, RenderedMap>& maps;
    TextManager& texts;

    std::function<void()> close_overlay;

    bool created = false;

public:
    MinimapOverlay(int x, int y, TextureManager& textures, TextManager& texts, SoundManager& sounds,
                   std::unordered_map<std::string, RenderedMap>& maps,
                   std::function<void()> close_overlay);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    bool tryCreateMinimap(const std::vector<MinimapPlayerModel>& player_models);
    // this->game_state.getMinimapPlayers()
    bool trySetVisible();
};

#endif
