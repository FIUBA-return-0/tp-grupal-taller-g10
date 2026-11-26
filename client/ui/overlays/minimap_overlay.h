#ifndef MINIMAP_OVERLAY
#define MINIMAP_OVERLAY

#include <algorithm>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include "../../audio/sound_manager.h"
#include "../../render/rendered_map.h"
#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/linear_layout.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../i_focusable.h"

class MinimapOverlay: public UIComponent, public IFocusable {
private:
    std::unique_ptr<Panel> main_panel;
    std::unordered_map<std::string, RenderedMap>& maps;

    bool created = false;

public:
    MinimapOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                   std::unordered_map<std::string, RenderedMap>& maps);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    bool tryCreateMinimap();
    bool trySetVisible();
};

#endif
