#ifndef PAUSE_MENU_H
#define PAUSE_MENU_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../resources/audio/sound_manager.h"
#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../components/button.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../interfaces/i_focusable.h"

class PauseMenu: public UIComponent, public IFocusable {
private:
    std::unique_ptr<LinearLayout> components_container;
    Label* code_label_p = nullptr;

    std::function<void()> close_menu;
    std::function<void()> open_settings;
    std::function<void()> exit_game;

    std::unique_ptr<LinearLayout> createButtons(TextureManager& textures, SoundManager& sounds);

public:
    PauseMenu(int x, int y, TextureManager& textures, SoundManager& sounds, TextManager& texts,
              std::function<void()> close_menu, std::function<void()> open_settings,
              std::function<void()> exit_game);

    void setPartyCode(const std::string& code);

    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
    void getFocus() override;
    void looseFocus() override;
};

#endif
