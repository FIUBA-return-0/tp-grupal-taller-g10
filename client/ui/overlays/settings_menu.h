#ifndef SETTINGS_MENU_H
#define SETTINGS_MENU_H

#include <functional>
#include <memory>
#include <string>
#include <utility>

#include "../../resources/audio/sound_manager.h"
#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../interfaces/i_focusable.h"

class SettingsMenu: public UIComponent, public IFocusable {
private:
    std::unique_ptr<Panel> main_panel;

    std::function<void()> close_menu;

    std::function<uint8_t()> music_step_down;
    std::function<uint8_t()> music_step_up;

    std::function<uint8_t()> effects_step_down;
    std::function<uint8_t()> effects_step_up;

    std::function<SettedVolumes()> get_setted_volumes;

    Label* effects_label_p = nullptr;
    Label* music_label_p = nullptr;

    void updateLabel(uint8_t new_volume_percentage, Label* label_p);
    void reconcileLabels();

public:
    SettingsMenu(int x, int y, TextureManager& textures, SoundManager& sounds, TextManager& texts,
                 std::function<void()> close_menu, std::function<uint8_t()> music_step_down,
                 std::function<uint8_t()> music_step_up, std::function<uint8_t()> effects_step_down,
                 std::function<uint8_t()> effects_step_up,
                 std::function<SettedVolumes()> get_setted_volumes);

    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event& event) override;
    void getFocus() override;
    void looseFocus() override;
};

#endif
