#ifndef BUNDLE_VIEW_H
#define BUNDLE_VIEW_H

#include <cstdint>
#include <functional>
#include <memory>
#include <utility>

#include "../../resources/audio/sound_manager.h"
#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/linear_layout.h"
#include "../components/panel.h"
#include "../components/ui_component.h"
#include "../constants.h"
#include "../interfaces/i_focusable.h"

namespace BundleViewConstants {
constexpr uint16_t WIDTH = 900;
constexpr uint16_t HEIGHT = 600;
constexpr uint16_t PADDING_X = 175;
constexpr uint16_t PADDING_Y = 175;
const TextStyle COMPLETED_STYLE = {FontID::BODY, SDL2pp::Color(50, 200, 50, 255)};
const TextStyle NOT_READY_STYLE = {FontID::BODY, SDL2pp::Color(50, 0, 0, 255)};
}  // namespace BundleViewConstants

class BundleView: public UIComponent, public IFocusable {
private:
    std::unique_ptr<Panel> main_panel;
    std::function<void()> on_close;

protected:
    Panel* auto_center_content_panel_p;

    BundleView(TextureManager& texture_manager, SoundManager& sound_manager,
               std::function<void()> on_close);

public:
    void getFocus() override {}
    void looseFocus() override {}

    void draw(SDL2pp::Renderer& renderer) override;
    bool handleEvent(const SDL_Event&) override;
};

#endif
