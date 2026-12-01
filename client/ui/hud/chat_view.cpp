#include "chat_view.h"

#include <utility>

namespace ChatViewStyle {
constexpr std::size_t MAX_MESSAGE_LENGTH = 150;

const SDL2pp::Color INPUT_TEXT_COLOR(255, 255, 255, 255);
const SDL2pp::Color PUBLIC_COLOR(240, 240, 240, 255);
const SDL2pp::Color PRIVATE_COLOR(110, 190, 255, 255);
const SDL2pp::Color SYSTEM_COLOR(255, 188, 33, 255);
const SDL2pp::Color NAME_COLOR(50, 100, 220, 255);
}  // namespace ChatViewStyle

ChatView::ChatView(int x, int y, TextureManager& textures, TextManager& texts,
                   std::function<bool(const std::string&)> on_send,
                   std::function<void()> close_chat):
        UIComponent(x, y, WIDTH, HEIGHT),
        history_background(x, y, WIDTH, HISTORY_HEIGHT, TextureID::CHAT_BACKGROUND, textures),
        chat_log(x, y, WIDTH, HISTORY_HEIGHT, FontID::CHAT, ChatViewStyle::NAME_COLOR, texts),
        input(x, y + HISTORY_HEIGHT + GAP, WIDTH, INPUT_HEIGHT, ChatViewStyle::MAX_MESSAGE_LENGTH,
              textures, TextureID::CHAT_IB_BACKGROUND, texts,
              TextStyle{FontID::CHAT, ChatViewStyle::INPUT_TEXT_COLOR},
              [this](const std::string& text) { submit(text); }),
        on_send(std::move(on_send)),
        close_chat(std::move(close_chat)) {}

void ChatView::setPosition(int new_x, int new_y) {
    UIComponent::setPosition(new_x, new_y);
    history_background.setPosition(new_x, new_y);
    chat_log.setPosition(new_x, new_y);
    input.setPosition(new_x, new_y + HISTORY_HEIGHT + GAP);
}

void ChatView::draw(SDL2pp::Renderer& renderer) {
    history_background.draw(renderer);
    chat_log.draw(renderer);
    input.draw(renderer);
}

void ChatView::submit(const std::string& text) {
    if (!this->on_send(text))
        return;

    this->input.clear();
    this->input.setFocus(true);
}

bool ChatView::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN && (event.key.keysym.sym == SDLK_ESCAPE)) {
        this->input.clear();
        this->close_chat();
        return true;
    }

    if (event.type == SDL_MOUSEWHEEL) {
        if (event.wheel.y != 0)
            this->chat_log.scroll(event.wheel.y > 0 ? 1 : -1);
        return true;
    }

    return this->input.handleEvent(event);
}

void ChatView::getFocus() { this->input.setFocus(true); }

void ChatView::looseFocus() {
    this->input.setFocus(false);
    this->setVisible(false);
}

SDL2pp::Color ChatView::getColorKind(ChatMessageKind kind) {
    switch (kind) {
        case ChatMessageKind::PRIVATE:
            return ChatViewStyle::PRIVATE_COLOR;
        case ChatMessageKind::SYSTEM:
            return ChatViewStyle::SYSTEM_COLOR;
        case ChatMessageKind::PUBLIC:
        default:
            return ChatViewStyle::PUBLIC_COLOR;
    }
}

void ChatView::setMessages(const std::vector<ChatEntry>& messages) {
    std::vector<ChatLine> lines;
    lines.reserve(messages.size());
    for (const ChatEntry& message: messages) {
        // cppcheck-suppress useStlAlgorithm
        lines.push_back(ChatLine{message.sender, message.text, getColorKind(message.kind)});
    }
    this->chat_log.setLines(lines);
}
