#ifndef CHAT_VIEW_H
#define CHAT_VIEW_H

#include <cstdint>
#include <memory>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "../../../common/requests/send_message_request.h"
#include "../../render/text_manager.h"
#include "../../render/texture_manager.h"
#include "../components/centered_gapped_column_layout.h"
#include "../components/centered_layout.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/label.h"
#include "../components/multiline_label.h"
#include "../components/ui_component.h"
#include "../i_focusable.h"

class ChatView: public UIComponent, public IFocusable {
private:
    CenteredGappedColumnLayout chat_components_container;
    MultilineLabel* chat_history_label_p;
    Panel* history_panel_p;
    InputBox* chat_ib_p;
    std::string history = "";

    std::function<bool(std::shared_ptr<SendMessageRequest>)> send_message;
    std::function<void()> close_chat;
    const std::string& username;

    void clearIBAndSend();
    std::string parseHistory(const std::vector<std::tuple<std::string, std::string>>& hist);

public:
    ChatView(int x, int y, TextureManager& textures, TextManager& texts,
             std::function<bool(std::shared_ptr<SendMessageRequest>)> send_message,
             const std::string& username, std::function<void()> close_chat);

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    void setHistory(const std::vector<std::tuple<std::string, std::string>>& hist);
    void addNewMessage(const std::string& sender, const std::string& msg);
};

#endif
