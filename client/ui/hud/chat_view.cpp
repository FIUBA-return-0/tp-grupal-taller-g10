#include "chat_view.h"

#include <memory>
#include <utility>

namespace {
constexpr int WIDTH = 1500;
constexpr int HISTORY_HEIGHT = 659;
constexpr int IB_HEIGHT = 92;
constexpr int GAP = 10;
constexpr int HISTORY_LABEL_PAD = 20;
constexpr int HEIGHT = HISTORY_HEIGHT + IB_HEIGHT + GAP;
}  // namespace

ChatView::ChatView(int x, int y, TextureManager& textures, TextManager& texts,
                   std::function<bool(const std::string&)> on_send,
                   std::function<void()> close_chat):
        UIComponent(x, y, WIDTH, HEIGHT),
        chat_components_container(x, y, WIDTH, HEIGHT, Axis::COLUMN, GapMode::FIXED, GAP),
        on_send(std::move(on_send)),
        close_chat(std::move(close_chat)) {

    auto history_background_image = std::make_unique<Image>(0, 0, WIDTH, HISTORY_HEIGHT,
                                                            TextureID::CHAT_BACKGROUND, textures);

    auto chat_text_style = TextStyle{FontID::BODY, SDL2pp::Color(50, 255, 50, 255)};

    auto chat_history_label = std::make_unique<MultilineLabel>(0, 0, "Loading...\n Hola loco",
                                                               chat_text_style, texts);

    this->chat_history_label_p = chat_history_label.get();

    auto auto_center_label_layout =
            std::make_unique<LinearLayout>(0, 0, WIDTH, HISTORY_HEIGHT, Axis::ROW, GapMode::EVENLY);

    auto_center_label_layout->addComponent(std::move(chat_history_label));

    auto history_panel = std::make_unique<Panel>(0, 0, WIDTH, HISTORY_HEIGHT);
    history_panel->addComponent(std::move(history_background_image));
    history_panel->addComponent(std::move(auto_center_label_layout));

    this->history_panel_p = history_panel.get();

    auto chat_ib = std::make_unique<InputBox>(0, 0, WIDTH, IB_HEIGHT, 20, textures,
                                              TextureID::CHAT_IB_BACKGROUND, texts, chat_text_style,
                                              [this](const std::string& text) { submit(text); });

    this->chat_ib_p = chat_ib.get();

    this->chat_components_container.addComponent(std::move(history_panel));
    this->chat_components_container.addComponent(std::move(chat_ib));
    this->chat_components_container.updateLayout();
}

void ChatView::draw(SDL2pp::Renderer& renderer) { this->chat_components_container.draw(renderer); }

void ChatView::submit(const std::string& text) {
    const std::string to_send = text;

    if (!this->on_send(to_send))
        return;

    this->chat_ib_p->clear();
    this->chat_ib_p->setFocus(true);
}

bool ChatView::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN && (event.key.keysym.sym == SDLK_ESCAPE)) {
        this->chat_ib_p->clear();
        this->close_chat();
        return true;
    }

    if (this->chat_components_container.handleEvent(event))
        return true;
    return false;
}

void ChatView::getFocus() { this->chat_ib_p->setFocus(true); }
void ChatView::looseFocus() { this->chat_ib_p->setFocus(false); }

void ChatView::setHistoryText(std::string text) {
    this->chat_history_label_p->setText(std::move(text));

    this->chat_history_label_p->setPosition(history_panel_p->getX() + HISTORY_LABEL_PAD,
                                            history_panel_p->getY() + HISTORY_HEIGHT -
                                                    chat_history_label_p->getHeight() -
                                                    HISTORY_LABEL_PAD);
}
