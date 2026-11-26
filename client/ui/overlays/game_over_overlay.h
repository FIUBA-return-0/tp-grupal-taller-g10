#ifndef GAME_OVER_OVERLAY
#define GAME_OVER_OVERLAY

#include <functional>
#include <memory>
#include <utility>

#include "../../audio/sound_manager.h"
#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/linear_layout.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../i_focusable.h"

class GameOverOverlay: public UIComponent, public IFocusable {
private:
    SoundManager& sounds;

    std::unique_ptr<Panel> main_panel;

    std::function<void()> on_keep_playing;
    std::function<void()> on_return_to_main_menu;

public:
    GameOverOverlay(int x, int y, TextureManager& textures, SoundManager& sounds,
                    std::function<void()> on_keep_playing,
                    std::function<void()> on_return_to_main_menu);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;
};

#endif
