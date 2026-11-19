#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../audio/sound_manager.h"
#include "../../render/texture_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/linear_layout.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../i_focusable.h"

class PauseMenu: public UIComponent, public IFocusable {
private:
    std::unique_ptr<LinearLayout> components_container;
    std::function<void()> close_menu;
    std::function<void()> exit_game;

public:
    PauseMenu(int x, int y, TextureManager& textures, SoundManager& sounds,
              std::function<void()> close_menu, std::function<void()> exit_game);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;
};

#endif
