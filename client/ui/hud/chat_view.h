#ifndef CHAT_VIEW_H
#define CHAT_VIEW_H

#include <functional>
#include <string>

#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../components/multiline_label.h"
#include "../components/ui_component.h"
#include "../i_focusable.h"

class ChatView: public UIComponent, public IFocusable {
private:
    LinearLayout chat_components_container;
    MultilineLabel* chat_history_label_p;
    Panel* history_panel_p;
    InputBox* chat_ib_p;

    std::function<bool(const std::string&)> on_send;
    std::function<void()> close_chat;

    void submit(const std::string& text);

public:
    ChatView(int x, int y, TextureManager& textures, TextManager& texts,
             std::function<bool(const std::string&)> on_send, std::function<void()> close_chat);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    void setHistoryText(std::string text);
};

#endif
