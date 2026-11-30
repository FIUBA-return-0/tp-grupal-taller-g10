#ifndef PASS_DAY_OVERLAY
#define PASS_DAY_OVERLAY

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

class PassDayOverlay: public UIComponent, public IFocusable {
private:
    std::unique_ptr<LinearLayout> components_container;
    std::function<void()> send_ok;
    std::function<void()> send_cancel;
    bool can_cancel = false;

    Label* info_label_p = nullptr;
    Button* ok_button_p = nullptr;

    void setOkedSleepText();

public:
    PassDayOverlay(int x, int y, TextureManager& textures, SoundManager& sounds, TextManager& texts,
                   std::function<void()> send_ok, std::function<void()> send_cancel);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    void disableButton();

    void setFaintedText();
    void setSleepText();
};

#endif
