#include "ask_farm_code_screen.h"

namespace AskCodeLayout {
constexpr int FORM_GAP = 30;
constexpr int BACK_BUTTON_MARGIN = 10;  // arriba a la izquierda
}  // namespace AskCodeLayout

AskFarmCodeScreen::AskFarmCodeScreen(Context& ctx): Screen(ctx) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(
            std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT,
                                    TextureID::CONNECTION_SCREEN_BACKGROUND, ctx.textures));

    auto centered_form = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                        UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
                                                        GapMode::FIXED, AskCodeLayout::FORM_GAP);

    auto code = std::make_unique<FormField>(
            0, 0, FormField::DEFAULT_WIDTH, FormField::DEFAULT_HEIGHT, "Enter party code",
            ctx.textures, ctx.texts, [this](const std::string&) { tryJoin(); });
    code->setFocus(true);
    this->code_field_p = code.get();
    centered_form->addComponent(std::move(code));

    const auto& connect_sprite = ctx.textures.get(TextureID::BUTTON_CONNECT);
    centered_form->addComponent(std::make_unique<Button>(
            0, 0, connect_sprite.getFrameW(), connect_sprite.getFrameH(), ctx.textures,
            TextureID::BUTTON_CONNECT, [this]() { tryJoin(); }, ctx.sounds));

    const TextStyle style = {FontID::BODY, UIColors::BLACK};

    auto centered_info_label = std::make_unique<LinearLayout>(0, 0, UIConstants::SCREEN_WIDTH,
                                                              UIConstants::SCREEN_HEIGHT,
                                                              Axis::COLUMN, GapMode::EVENLY);
    auto info_label = std::make_unique<Label>(0, 0, "", style, ctx.texts);
    this->info_label_p = info_label.get();
    this->info_label_p->setVisible(false);

    centered_info_label->addComponent(std::move(info_label));

    this->label_layout_p = centered_info_label.get();

    panel->addComponent(std::move(centered_info_label));

    this->form_p = centered_form.get();
    panel->addComponent(std::move(centered_form));

    const auto& back_sprite = ctx.textures.get(TextureID::BUTTON_BACK);
    auto back_button = std::make_unique<Button>(
            UIConstants::SCREEN_WIDTH - back_sprite.getFrameW() - AskCodeLayout::BACK_BUTTON_MARGIN,
            UIConstants::SCREEN_HEIGHT - back_sprite.getFrameH() -
                    AskCodeLayout::BACK_BUTTON_MARGIN,
            back_sprite.getFrameW(), back_sprite.getFrameH(), ctx.textures, TextureID::BUTTON_BACK,
            [this] { returnBack(); }, ctx.sounds);
    this->back_button_p = back_button.get();
    panel->addComponent(std::move(back_button));

    this->addPanel(std::move(panel));
}

void AskFarmCodeScreen::returnBack() { ctx.navigate(ScreenId::MAIN_MENU); }

void AskFarmCodeScreen::tryJoin() {
    this->form_p->setVisible(false);
    this->back_button_p->setVisible(false);
    this->info_label_p->setText("Connecting...");
    this->label_layout_p->updateLayout();
    this->info_label_p->setVisible(true);

    this->ctx.send(std::make_shared<JoinRequest>(ctx.my_username, this->code_field_p->getText()));
}

IResponseHandler* AskFarmCodeScreen::asResponseHandler() { return this; }

void AskFarmCodeScreen::handleResponse(const IResponse& response) {
    if (const auto* status = dynamic_cast<const StatusResponse*>(&response)) {
        if (status->getStatus() == (uint8_t)JoinStatus::NOT_FOUND) {
            this->info_label_p->setText("Party not found");
            this->label_layout_p->updateLayout();
            this->back_button_p->setVisible(true);
        } else if (status->getStatus() == (uint8_t)JoinStatus::ALREADY_JOINED) {
            this->ctx.navigate(ScreenId::GAME_SCREEN);
        } else if (status->getStatus() == (uint8_t)JoinStatus::NOT_JOINED) {
            this->ctx.navigate(ScreenId::JOIN_CUSTOMIZATION_SCREEN);
        } else if (status->getStatus() == (uint8_t)JoinStatus::FULL) {
            this->ctx.navigate(ScreenId::PARTY_FULL);
        }
    }
}

bool AskFarmCodeScreen::handleEvent(const SDL_Event& event) {
    if (event.key.type == SDL_KEYDOWN &&
        (event.key.keysym.scancode == SDL_SCANCODE_KP_ENTER ||
         event.key.keysym.scancode == SDL_SCANCODE_RETURN) &&
        event.key.repeat == false) {
        this->tryJoin();
        return true;
    }

    if (Screen::handleEvent(event))
        return true;

    return false;
}
