#include "chat_view.h"

namespace {
constexpr int WIDTH = 1500;
constexpr int HISTORY_HEIGHT = 659;
constexpr int IB_HEIGHT = 92;
constexpr int GAP = 10;
constexpr int HEIGHT = HISTORY_HEIGHT + IB_HEIGHT + GAP;
constexpr int TOP_PADDING = 10;
}  // namespace

ChatView::ChatView(int x, int y, TextureManager& textures, TextManager& texts,
                   std::function<bool(std::shared_ptr<SendMessageRequest>)> send_message,
                   const std::string& username):
        UIComponent(x, y, WIDTH, HEIGHT),
        chat_components_container(x, y, WIDTH, HEIGHT, 10),
        send_message(send_message),
        username(username) {
    auto history_background_image = std::make_unique<Image>(0, 0, WIDTH, HISTORY_HEIGHT,
                                                            TextureID::CHAT_BACKGROUND, textures);

    auto chat_text_style = TextStyle{FontID::BODY, SDL2pp::Color(50, 255, 50, 255)};

    auto chat_history_label = std::make_unique<Label>(0, 0, "Loading...", chat_text_style, texts);

    this->chat_history_label_p = chat_history_label.get();

    auto auto_center_label_layout = std::make_unique<CenteredLayout>(0, 0, WIDTH, HISTORY_HEIGHT);

    auto_center_label_layout->addComponent(std::move(chat_history_label));

    auto history_panel = std::make_unique<Panel>(0, 0, WIDTH, HISTORY_HEIGHT);
    history_panel->addComponent(std::move(history_background_image));
    history_panel->addComponent(std::move(auto_center_label_layout));

    auto chat_ib = std::make_unique<InputBox>(0, 0, WIDTH, IB_HEIGHT, 20, textures,
                                              TextureID::CHAT_IB_BACKGROUND, texts, chat_text_style,
                                              nullptr);

    this->chat_ib_p = chat_ib.get();

    this->chat_components_container.addComponent(std::move(history_panel));
    this->chat_components_container.addComponent(std::move(chat_ib));
    this->chat_components_container.updateLayout();
}

void ChatView::draw(SDL2pp::Renderer& renderer) { this->chat_components_container.draw(renderer); }

void ChatView::clearIBAndSend() {
    // TODO: ver receiver
    send_message(
            std::make_shared<SendMessageRequest>(this->username, this->chat_ib_p->getText(), ""));
    this->chat_ib_p->clear();
    this->chat_ib_p->setFocus(true);
}

bool ChatView::handleEvent(const SDL_Event& event) {
    if (event.type == SDL_KEYDOWN &&
        (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_KP_ENTER)) {
        this->clearIBAndSend();
        return true;
    }

    if (this->chat_components_container.handleEvent(event))
        return true;
    return false;
}

void ChatView::getFocus() {}
void ChatView::looseFocus() {}
