#include "connection_screen.h"

namespace ConnectionLayout {
constexpr int LOGO_WIDTH = 750;
constexpr int LOGO_HEIGHT = 250;
constexpr int ERROR_BOTTOM_MARGIN = 12;
const SDL2pp::Color ERROR_COLOR(200, 25, 25, 255);

constexpr int CLOSE_BUTTON_SIZE = 50;
constexpr int CLOSE_BUTTON_MARGIN = 10;
}  // namespace ConnectionLayout

ConnectionScreen::ConnectionScreen(Context& ctx): Screen(ctx), key_binder(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));

    panel->addComponent(std::make_unique<Button>(
            UIConstants::SCREEN_WIDTH - ConnectionLayout::CLOSE_BUTTON_SIZE -
                    ConnectionLayout::CLOSE_BUTTON_MARGIN,
            ConnectionLayout::CLOSE_BUTTON_MARGIN, ConnectionLayout::CLOSE_BUTTON_SIZE,
            ConnectionLayout::CLOSE_BUTTON_SIZE, ctx.textures, TextureID::BUTTON_CANCEL,
            [this] { this->ctx.should_keep_running = false; }, ctx.sounds));

    auto centered_form = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                        UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
                                                        GapMode::EVENLY);

    centered_form->addComponent(std::make_unique<Image>(0, 0, ConnectionLayout::LOGO_WIDTH,
                                                        ConnectionLayout::LOGO_HEIGHT,
                                                        TextureID::LOGO_BIG, ctx.textures));

    auto username =
            std::make_unique<FormField>(0, 0, FormField::DEFAULT_WIDTH, FormField::DEFAULT_HEIGHT,
                                        "Username", ctx.textures, ctx.texts);
    username_field = username.get();
    centered_form->addComponent(std::move(username));

    auto hostname =
            std::make_unique<FormField>(0, 0, FormField::DEFAULT_WIDTH, FormField::DEFAULT_HEIGHT,
                                        "Domain / IP", ctx.textures, ctx.texts);
    hostname_field = hostname.get();
    centered_form->addComponent(std::move(hostname));

    auto port =
            std::make_unique<FormField>(0, 0, FormField::DEFAULT_WIDTH, FormField::DEFAULT_HEIGHT,
                                        "Port", ctx.textures, ctx.texts);
    port_field = port.get();
    centered_form->addComponent(std::move(port));

    const auto& connect_sprite = ctx.textures.get(TextureID::BUTTON_CONNECT);
    auto connect_button = std::make_unique<Button>(
            0, 0, connect_sprite.getFrameW(), connect_sprite.getFrameH(), ctx.textures,
            TextureID::BUTTON_CONNECT, [this]() { this->try_connect(); }, ctx.sounds);
    this->connect_button_p = connect_button.get();
    centered_form->addComponent(std::move(connect_button));

    panel->addComponent(std::move(centered_form));

    this->tab_queue = std::make_unique<std::queue<FormField*>>();

    this->username_field->setFocus(true);

    this->tab_queue->push(username_field);
    this->tab_queue->push(hostname_field);
    this->tab_queue->push(port_field);

    const TextStyle style = {FontID::BODY, ConnectionLayout::ERROR_COLOR};
    auto error_label =
            std::make_unique<Label>(0, 0, "You must complete all fields", style, ctx.texts);
    error_label->setVisible(false);
    error_label->setPosition(UIConstants::SCREEN_WIDTH / 2 - error_label->getWidth() / 2,
                             UIConstants::SCREEN_HEIGHT - error_label->getHeight() -
                                     ConnectionLayout::ERROR_BOTTOM_MARGIN);
    this->error_label_p = error_label.get();
    panel->addComponent(std::move(error_label));

    this->addPanel(std::move(panel));

    key_binder.registerCommand(SDL_SCANCODE_TAB, KeyAction::DOWN,
                               std::make_unique<CallbackCommand>([this] { this->next_tab(); }));

    key_binder.registerCommand(SDL_SCANCODE_KP_ENTER, KeyAction::DOWN,
                               std::make_unique<CallbackCommand>([this] { this->try_connect(); }));
    key_binder.registerCommand(SDL_SCANCODE_RETURN, KeyAction::DOWN,
                               std::make_unique<CallbackCommand>([this] { this->try_connect(); }));

    this->port_field->addText(UIConstants::default_port);
}

void ConnectionScreen::next_tab() {
    if (!this->tab_queue || this->tab_queue->empty())
        return;

    this->tab_queue->front()->setFocus(false);
    auto temp = this->tab_queue->front();
    this->tab_queue->pop();
    this->tab_queue->push(temp);
    this->tab_queue->front()->setFocus(true);
}

bool ConnectionScreen::handleEvent(const SDL_Event& event) {
    if (this->key_binder.handleEvent(event))
        return true;

    if (Screen::handleEvent(event))
        return true;

    return false;
}

void ConnectionScreen::try_connect() {
    if (username_field->getText() == "" || hostname_field->getText() == "" ||
        port_field->getText() == "") {
        if (this->error_label_p)
            this->error_label_p->setVisible(true);
        return;
    }

    if (this->error_label_p)
        this->error_label_p->setVisible(false);
    if (this->connect_button_p)
        this->connect_button_p->setEnabled(false);
    this->ctx.connect(username_field->getText(), hostname_field->getText(), port_field->getText());
}
