#ifndef CHAT_VIEW_H
#define CHAT_VIEW_H

#include <functional>
#include <string>
#include <vector>

#include "../../resources/fonts/text_manager.h"
#include "../../resources/graphics/texture_manager.h"
#include "../components/image.h"
#include "../components/input_box.h"
#include "../components/ui_component.h"
#include "../interfaces/i_focusable.h"

#include "chat_log.h"

enum class ChatMessageKind { PUBLIC, PRIVATE, SYSTEM };

struct ChatEntry {
    std::string sender;
    std::string text;
    ChatMessageKind kind;
};

class ChatView: public UIComponent, public IFocusable {
public:
    static constexpr int WIDTH = 580;
    static constexpr int HISTORY_HEIGHT = 400;
    static constexpr int INPUT_HEIGHT = 60;
    static constexpr int GAP = 8;
    static constexpr int HEIGHT = HISTORY_HEIGHT + GAP + INPUT_HEIGHT;

private:
    Image history_background;
    ChatLog chat_log;
    InputBox input;

    std::function<bool(const std::string&)> on_send;
    std::function<void()> close_chat;

    void submit(const std::string& text);

    static SDL2pp::Color getColorKind(ChatMessageKind kind);

public:
    ChatView(int x, int y, TextureManager& textures, TextManager& texts,
             std::function<bool(const std::string&)> on_send, std::function<void()> close_chat);

    void setPosition(int x, int y) override;

    void draw(SDL2pp::Renderer& renderer) override;

    bool handleEvent(const SDL_Event& event) override;

    void getFocus() override;
    void looseFocus() override;

    void setMessages(const std::vector<ChatEntry>& messages);
};

#endif
