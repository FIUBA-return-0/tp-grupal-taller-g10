#include "customization_screen.h"

#include <utility>

#include "../../../common/requests/create_request.h"
#include "../../../common/requests/join_request.h"
#include "../../render/text_style.h"
#include "../../ui/constants.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/panel.h"
#include "common/responses/party_response.h"
#include "common/responses/status_response.h"

namespace {
constexpr int BACK_BUTTON_WIDTH = 198;
constexpr int BACK_BUTTON_HEIGHT = 81;
constexpr int BACK_BUTTON_MARGIN = 20;
constexpr int BACK_BUTTON_X = UIConstants::SCREEN_WIDTH - BACK_BUTTON_WIDTH - BACK_BUTTON_MARGIN;
constexpr int BACK_BUTTON_Y = UIConstants::SCREEN_HEIGHT - BACK_BUTTON_HEIGHT - BACK_BUTTON_MARGIN;
}  // namespace

CustomizationScreen::CustomizationScreen(Context& ctx, bool is_creating_game):
        Screen(ctx), is_creating_game(is_creating_game) {

    //! fondo
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::CLOUD_SCREEN_BACKGROUND, ctx.textures));

    panel->addComponent(std::make_unique<Image>(
            240, 40, 1440, 1000, TextureID::CUSTOMIZATION_SCREEN_BACKGROUND, ctx.textures));

    panel->addComponent(std::make_unique<Image>(
            499, 131, 252, 378, TextureID::PLAYER_CUSTOMIZATION_BACKGROUND, ctx.textures));

    //! boton izq/der para cambiar la dir de la preview del personaje
    panel->addComponent(std::make_unique<Button>(428, 288, 64, 64, ctx.textures,
                                                 TextureID::BUTTON_LEFT,
                                                 [this]() { changeDirection(-1); }));

    panel->addComponent(std::make_unique<Button>(758, 288, 64, 64, ctx.textures,
                                                 TextureID::BUTTON_RIGHT,
                                                 [this]() { changeDirection(1); }));

    //! selectores para cambiar la skin
    panel->addComponent(makeSelector(
            560, "Hair", HAIR_COUNT, hair_counter,
            [this]() { changeOption(selected_hair, HAIR_COUNT, hair_counter, -1, true); },
            [this]() { changeOption(selected_hair, HAIR_COUNT, hair_counter, 1, true); }, true));

    panel->addComponent(makeSelector(
            660, "Shirt", SHIRT_COUNT, shirt_counter,
            [this]() { changeOption(selected_shirt, SHIRT_COUNT, shirt_counter, -1); },
            [this]() { changeOption(selected_shirt, SHIRT_COUNT, shirt_counter, 1); }));

    panel->addComponent(makeSelector(
            760, "Pants", PANTS_COUNT, pants_counter,
            [this]() { changeOption(selected_pants, PANTS_COUNT, pants_counter, -1); },
            [this]() { changeOption(selected_pants, PANTS_COUNT, pants_counter, 1); }));

    panel->addComponent(makeSelector(
            860, "Extra", EXTRA_COUNT, extra_counter,
            [this]() { changeOption(selected_extra, EXTRA_COUNT, extra_counter, -1, true); },
            [this]() { changeOption(selected_extra, EXTRA_COUNT, extra_counter, 1, true); }, true));

    //! form fields para completar nombre del jugador y la granja
    auto character_name = std::make_unique<FormField>(1000, 140, 590, 160, "Name", ctx.textures,
                                                      ctx.texts, GapMode::FIXED, 15);

    character_name_field = character_name.get();
    panel->addComponent(std::move(character_name));

    auto farm_name = std::make_unique<FormField>(1000, 320, 590, 160,
                                                 is_creating_game ? "Farm name" : "Farm code",
                                                 ctx.textures, ctx.texts, GapMode::FIXED, 15);

    farm_name_field = farm_name.get();
    panel->addComponent(std::move(farm_name));

    const TextStyle error_style{FontID::BODY, SDL2pp::Color(180, 40, 30, 255)};
    auto error = std::make_unique<Label>(1000, 520, "", error_style, ctx.texts);
    error_label = error.get();
    panel->addComponent(std::move(error));

    panel->addComponent(std::make_unique<Button>(
            BACK_BUTTON_X, BACK_BUTTON_Y, BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT, ctx.textures,
            TextureID::BUTTON_BACK, [this] { returnToMainMenu(); }));

    //! boton para aceptar la customization
    panel->addComponent(std::make_unique<Button>(1314, 860, 96, 96, ctx.textures,
                                                 TextureID::BUTTON_OK,
                                                 [this]() { acceptCustomization(); }));

    addPanel(std::move(panel));
}

std::unique_ptr<LinearLayout> CustomizationScreen::makeSelector(int y, const std::string& title,
                                                                int total, Label*& counter,
                                                                std::function<void()> on_previous,
                                                                std::function<void()> on_next,
                                                                bool can_be_none) {

    auto row = std::make_unique<LinearLayout>(340, y, 570, 90, Axis::ROW, GapMode::FIXED, 25);

    //! boton izq
    row->addComponent(std::make_unique<Button>(0, 0, 64, 64, ctx.textures, TextureID::BUTTON_LEFT,
                                               std::move(on_previous)));

    //! descripcion de que opcion esta seleccionada
    auto description =
            std::make_unique<LinearLayout>(0, 0, 352, 90, Axis::COLUMN, GapMode::FIXED, 5);

    const TextStyle style{FontID::BODY, SDL2pp::Color(80, 40, 10, 255)};

    description->addComponent(std::make_unique<Label>(0, 0, title, style, ctx.texts));

    auto label = std::make_unique<Label>(
            0, 0, can_be_none ? "None" : "1 / " + std::to_string(total), style, ctx.texts);

    counter = label.get();  // obtengo el puntero para luego poder modificar el label

    description->addComponent(std::move(label));
    row->addComponent(std::move(description));

    //! boton der
    row->addComponent(std::make_unique<Button>(0, 0, 64, 64, ctx.textures, TextureID::BUTTON_RIGHT,
                                               std::move(on_next)));

    return row;
}

void CustomizationScreen::changeOption(int& selected, int total, Label* counter, int step,
                                       bool can_be_none) {
    const int first = can_be_none ? NONE : 0;

    selected += step;

    if (selected >= total)
        selected = first;
    else if (selected < first)
        selected = total - 1;

    const int center_x = counter->getX() + counter->getWidth() / 2;
    counter->setText(selected == NONE ?
                             "None" :
                             std::to_string(selected + 1) + " / " + std::to_string(total));

    counter->setPosition(center_x - counter->getWidth() / 2, counter->getY());
}

void CustomizationScreen::changeDirection(int step) {
    selected_direction = (selected_direction + step + DIRECTION_COUNT) % DIRECTION_COUNT;
}

void CustomizationScreen::drawBody(SDL2pp::Renderer& renderer) {
    auto& sprite = ctx.textures.get(TextureID::PLAYER_ACTIONS);
    const int column = selected_direction * FRAMES_PER_DIRECTION;
    SDL2pp::Rect source(column * sprite.getFrameW(), 0, sprite.getFrameW(), sprite.getFrameH());
    SDL2pp::Rect destination(552, 180, 144, 288);

    renderer.Copy(sprite.getTexture(), source, destination);
}

void CustomizationScreen::drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, int variant) {
    if (variant == NONE)
        return;

    auto& sprite = ctx.textures.get(texture_id);

    // uso el primer frame del bloque de la direccion elegida.
    const int column = selected_direction * sprite.getFrameCount();

    SDL2pp::Rect source(column * sprite.getFrameW(), variant * sprite.getFrameH(),
                        sprite.getFrameW(), sprite.getFrameH());

    SDL2pp::Rect destination(552, 180, 144, 288);

    renderer.Copy(sprite.getTexture(), source, destination);
}

void CustomizationScreen::draw(SDL2pp::Renderer& renderer) {
    Screen::draw(renderer);

    drawBody(renderer);
    drawLayer(renderer, TextureID::PANTS, selected_pants);
    drawLayer(renderer, TextureID::SHIRTS, selected_shirt);
    drawLayer(renderer, TextureID::HAIRS, selected_hair);
    drawLayer(renderer, TextureID::EXTRAS, selected_extra);
}

IResponseHandler* CustomizationScreen::asResponseHandler() { return this; }

void CustomizationScreen::handleResponse(const IResponse& response) {
    if (!waiting_response)
        return;

    if (const auto* status = dynamic_cast<const StatusResponse*>(&response)) {
        const Opcode expected_opcode = is_creating_game ? Opcode::CREATE : Opcode::JOIN;

        if (status->getOpcode() != expected_opcode)
            return;

        if (status->getStatus() != 0) {
            waiting_response = false;
            entry_accepted = false;
            error_label->setText(std::string(status->getMessage()));
            return;
        }

        entry_accepted = true;
        error_label->setText("");
        return;
    }

    if (const auto* party = dynamic_cast<const PartyResponse*>(&response)) {
        if (!entry_accepted)
            return;

        ctx.my_username = party->getUsername();
        ctx.party_name = party->getPartyName();
        ctx.my_appearance = party->getAppearance();

        waiting_response = false;
        entry_accepted = false;
        ctx.navigate(ScreenId::GAME_SCREEN);
    }
}


void CustomizationScreen::acceptCustomization() {
    if (waiting_response)
        return;

    const std::string& character_name = character_name_field->getText();
    const std::string& farm_name = farm_name_field->getText();

    if (character_name.empty()) {
        error_label->setText("Enter your name.");
        return;
    }

    if (farm_name.empty()) {
        error_label->setText(is_creating_game ? "Enter a farm name." : "Enter a farm code.");
        return;
    }

    error_label->setText("");
    CharacterAppearance appearance;
    appearance.shirt = static_cast<uint8_t>(selected_shirt);
    appearance.pants = static_cast<uint8_t>(selected_pants);

    if (selected_hair != NONE)
        appearance.hair = static_cast<uint8_t>(selected_hair);
    if (selected_extra != NONE)
        appearance.extra = static_cast<uint8_t>(selected_extra);

    std::shared_ptr<IParseable> request;
    if (is_creating_game) {
        request = std::make_shared<CreateRequest>(farm_name, character_name, appearance);
    } else {
        request = std::make_shared<JoinRequest>(farm_name, character_name, appearance);
    }

    try {
        if (!ctx.send(std::move(request))) {
            error_label->setText("Could not send. Try again.");
            return;
        }
    } catch (const ClosedQueue&) {
        error_label->setText("Connection closed.");
        return;
    }
    entry_accepted = false;
    waiting_response = true;
}

void CustomizationScreen::returnToMainMenu() {
    if (waiting_response)
        return;

    ctx.navigate(ScreenId::MAIN_MENU);
}
