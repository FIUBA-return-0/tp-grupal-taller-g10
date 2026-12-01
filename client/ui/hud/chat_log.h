#ifndef CHAT_LOG_H
#define CHAT_LOG_H

#include <memory>
#include <string>
#include <vector>

#include <SDL2pp/SDL2pp.hh>

#include "../../resources/fonts/text_manager.h"
#include "../../resources/fonts/text_style.h"
#include "../components/ui_component.h"

struct ChatLine {
    std::string sender;
    std::string text;
    SDL2pp::Color color;
};

class ChatLog: public UIComponent {
private:
    struct RenderedMessage {
        SDL2pp::Texture name;
        SDL2pp::Texture text;
    };

    TextManager& texts;
    FontID font;
    SDL2pp::Color name_color;

    std::vector<ChatLine> messages;
    std::vector<RenderedMessage> rendered;

    int scroll_offset = 0;

    void renderMessages(SDL2pp::Renderer& renderer);

public:
    static constexpr int PADDING = 14;

    ChatLog(int x, int y, int width, int height, FontID font, const SDL2pp::Color& name_color,
            TextManager& texts);

    void setLines(const std::vector<ChatLine>& messages);

    void scroll(int delta);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
