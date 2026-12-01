#include "chat_log.h"

#include <algorithm>
#include <utility>

ChatLog::ChatLog(int x, int y, int width, int height, FontID font, const SDL2pp::Color& name_color,
                 TextManager& texts):
        UIComponent(x, y, width, height), texts(texts), font(font), name_color(name_color) {}

void ChatLog::setLines(const std::vector<ChatLine>& new_messages) {
    this->messages = new_messages;
    this->rendered.clear();
    this->scroll_offset = 0;
}

void ChatLog::scroll(int delta) {
    const int max_offset = std::max(0, static_cast<int>(messages.size()) - 1);
    scroll_offset = std::clamp(scroll_offset + delta, 0, max_offset);
}

void ChatLog::renderMessages(SDL2pp::Renderer& renderer) {
    const int max_width = width - 2 * PADDING;

    for (const ChatLine& message: messages) {
        SDL2pp::Surface name_surface = texts.renderLine(font, name_color, message.sender + ": ");
        SDL2pp::Texture name(renderer, name_surface);

        const int text_width = std::max(1, max_width - name.GetWidth());
        SDL2pp::Surface text_surface =
                texts.renderWrapped(font, message.color, message.text, text_width);
        SDL2pp::Texture text(renderer, text_surface);

        rendered.push_back(RenderedMessage{std::move(name), std::move(text)});
    }
}

void ChatLog::draw(SDL2pp::Renderer& renderer) {
    if (!visible)
        return;

    if (rendered.empty())
        renderMessages(renderer);

    int bottom = y + height - PADDING;
    const int top = y + PADDING;

    for (int i = static_cast<int>(rendered.size()) - 1 - scroll_offset; i >= 0; i--) {
        RenderedMessage& message = rendered[i];
        const int message_height = message.text.GetHeight();

        if (bottom - message_height < top)
            break;

        bottom -= message_height;

        const int name_x = x + PADDING;
        const int text_x = name_x + message.name.GetWidth();

        renderer.Copy(
                message.name, SDL2pp::NullOpt,
                SDL2pp::Rect(name_x, bottom, message.name.GetWidth(), message.name.GetHeight()));
        renderer.Copy(
                message.text, SDL2pp::NullOpt,
                SDL2pp::Rect(text_x, bottom, message.text.GetWidth(), message.text.GetHeight()));
    }
}
