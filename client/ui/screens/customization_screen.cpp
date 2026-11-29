#include "customization_screen.h"

#include <utility>
#include <variant>
#include <vector>

#include "../../resources/fonts/text_style.h"
#include "../components/button.h"
#include "../components/image.h"
#include "../components/panel.h"
#include "../constants.h"
#include "common/requests/available_map_request.h"
#include "common/requests/create_request.h"
#include "common/requests/customize_character_request.h"
#include "common/responses/available_maps_response.h"
#include "common/responses/party_response.h"
#include "common/responses/status_response.h"

namespace {
constexpr int BACK_BUTTON_WIDTH = 198;
constexpr int BACK_BUTTON_HEIGHT = 81;
constexpr int BACK_BUTTON_MARGIN = 20;

constexpr int BACK_BUTTON_X = UIConstants::SCREEN_WIDTH - BACK_BUTTON_WIDTH - BACK_BUTTON_MARGIN;
constexpr int BACK_BUTTON_Y = UIConstants::SCREEN_HEIGHT - BACK_BUTTON_HEIGHT - BACK_BUTTON_MARGIN;

constexpr int MAP_SELECTOR_X = 1000;
constexpr int MAP_SELECTOR_Y = 440;
constexpr int MAP_SELECTOR_WIDTH = 590;
constexpr int MAP_SELECTOR_HEIGHT = 300;
constexpr int MAP_TITLE_GAP = 12;
}  // namespace

CustomizationScreen::CustomizationScreen(Context& ctx, bool is_creating_game):
        Screen(ctx), is_creating_game(is_creating_game) {
    auto panel =
            std::make_unique<Panel>(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT);

    // Fondos.
    panel->addComponent(std::make_unique<Image>(0, 0, UIConstants::SCREEN_WIDTH,
                                                UIConstants::SCREEN_HEIGHT,
                                                TextureID::CLOUD_SCREEN_BACKGROUND, ctx.textures));

    panel->addComponent(std::make_unique<Image>(
            240, 40, 1440, 1000, TextureID::CUSTOMIZATION_SCREEN_BACKGROUND, ctx.textures));

    panel->addComponent(std::make_unique<Image>(
            499, 131, 252, 378, TextureID::PLAYER_CUSTOMIZATION_BACKGROUND, ctx.textures));

    // Direccion de la vista previa
    panel->addComponent(std::make_unique<Button>(
            428, 288, 64, 64, ctx.textures, TextureID::BUTTON_LEFT,
            [this]() { changeDirection(-1); }, ctx.sounds));

    panel->addComponent(std::make_unique<Button>(
            758, 288, 64, 64, ctx.textures, TextureID::BUTTON_RIGHT,
            [this]() { changeDirection(1); }, ctx.sounds));

    // Personalizacion del personaje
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

    // Nombre de la granja y mapas -> solamente al crear partida
    if (is_creating_game) {
        const TextStyle title_style{FontID::BODY, SDL2pp::Color(80, 40, 10, 255)};

        auto farm_name =
                std::make_unique<FormField>(1000, 140, 590, 160, "Farm name", ctx.textures,
                                            ctx.texts, nullptr, GapMode::FIXED, 15, title_style);

        farm_name_field = farm_name.get();
        panel->addComponent(std::move(farm_name));

        auto map_title = std::make_unique<Label>(0, 0, "Select map", title_style, ctx.texts);
        map_title->setPosition(MAP_SELECTOR_X + (MAP_SELECTOR_WIDTH - map_title->getWidth()) / 2,
                               MAP_SELECTOR_Y - MAP_TITLE_GAP - map_title->getHeight());
        panel->addComponent(std::move(map_title));

        auto selector = std::make_unique<MapSelector>(
                MAP_SELECTOR_X, MAP_SELECTOR_Y, MAP_SELECTOR_WIDTH, MAP_SELECTOR_HEIGHT,
                std::vector<MapOption>{}, ctx.textures, ctx.texts, ctx.sounds);

        map_selector = selector.get();
        panel->addComponent(std::move(selector));
    }

    // Mensajes de error
    const TextStyle error_style{FontID::BODY, SDL2pp::Color(180, 40, 30, 255)};

    auto error = std::make_unique<Label>(1000, 790, "", error_style, ctx.texts);

    error_label = error.get();
    panel->addComponent(std::move(error));
    // cancel button
    panel->addComponent(std::make_unique<Button>(
            BACK_BUTTON_X, BACK_BUTTON_Y, BACK_BUTTON_WIDTH, BACK_BUTTON_HEIGHT, ctx.textures,
            TextureID::BUTTON_BACK, [this]() { returnToMainMenu(); }, ctx.sounds));

    // confirm button
    panel->addComponent(std::make_unique<Button>(
            1314, 860, 96, 96, ctx.textures, TextureID::BUTTON_OK,
            [this]() { acceptCustomization(); }, ctx.sounds));

    addPanel(std::move(panel));

    // Pedimos los mapas cuando todos los componentes ya existen.
    if (is_creating_game) {
        requestAvailableMaps();
    }
}

std::unique_ptr<LinearLayout> CustomizationScreen::makeSelector(int y, const std::string& title,
                                                                int total, Label*& counter,
                                                                std::function<void()> on_previous,
                                                                std::function<void()> on_next,
                                                                bool can_be_none) {
    auto row = std::make_unique<LinearLayout>(340, y, 570, 90, Axis::ROW, GapMode::FIXED, 25);

    row->addComponent(std::make_unique<Button>(0, 0, 64, 64, ctx.textures, TextureID::BUTTON_LEFT,
                                               std::move(on_previous), ctx.sounds));

    auto description =
            std::make_unique<LinearLayout>(0, 0, 352, 90, Axis::COLUMN, GapMode::FIXED, 5);

    const TextStyle style{FontID::BODY, SDL2pp::Color(80, 40, 10, 255)};

    description->addComponent(std::make_unique<Label>(0, 0, title, style, ctx.texts));

    auto label = std::make_unique<Label>(
            0, 0, can_be_none ? "None" : "1 / " + std::to_string(total), style, ctx.texts);

    counter = label.get();
    description->addComponent(std::move(label));
    row->addComponent(std::move(description));

    row->addComponent(std::make_unique<Button>(0, 0, 64, 64, ctx.textures, TextureID::BUTTON_RIGHT,
                                               std::move(on_next), ctx.sounds));

    return row;
}

void CustomizationScreen::changeOption(int& selected, int total, Label* counter, int step,
                                       bool can_be_none) {
    const int first = can_be_none ? NONE : 0;

    selected += step;

    if (selected >= total) {
        selected = first;
    } else if (selected < first) {
        selected = total - 1;
    }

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

void CustomizationScreen::requestAvailableMaps() {
    try {
        waiting_maps_response = ctx.send(std::make_shared<AvailableMapRequest>(ctx.my_username));

        if (!waiting_maps_response) {
            error_label->setText("Could not request maps.");
        }
    } catch (const ClosedQueue&) {
        waiting_maps_response = false;
        error_label->setText("Connection closed.");
    }
}

void CustomizationScreen::handleResponse(const IResponse& response) {
    if (const auto* maps_response = dynamic_cast<const AvailableMapResponse*>(&response)) {
        if (!is_creating_game || !waiting_maps_response)
            return;

        waiting_maps_response = false;

        std::vector<MapOption> options;
        options.reserve(maps_response->available_maps.size());

        for (const auto& name: maps_response->available_maps) {
            // cppcheck-suppress useStlAlgorithm
            options.push_back(MapOption{name, name});
        }

        map_selector->setMaps(std::move(options));

        error_label->setText(maps_response->available_maps.empty() ? "No maps available." : "");

        return;
    }

    if (!waiting_response)
        return;

    if (const auto* status = dynamic_cast<const StatusResponse*>(&response)) {
        const Opcode expected_opcode =
                is_creating_game ? Opcode::CREATE : Opcode::CUSTOMIZE_CHARACTER;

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
        ctx.party_code = party->getPartyCode();
        ctx.my_appearance = party->getAppearance();

        waiting_response = false;
        entry_accepted = false;

        ctx.navigate(ScreenId::GAME_SCREEN);
    }
}

void CustomizationScreen::acceptCustomization() {
    if (waiting_response)
        return;

    std::string farm_name;
    std::string map_id;

    if (is_creating_game) {
        farm_name = farm_name_field->getText();

        if (farm_name.empty()) {
            error_label->setText("Enter a farm name.");
            return;
        }

        if (waiting_maps_response) {
            error_label->setText("Loading maps...");
            return;
        }

        const MapOption* selected_map = map_selector->getSelectedMap();

        if (!selected_map) {
            error_label->setText("Select a map.");
            return;
        }

        map_id = selected_map->id;
    }

    error_label->setText("");

    CharacterAppearance appearance{};
    appearance.shirt = static_cast<uint8_t>(selected_shirt);
    appearance.pants = static_cast<uint8_t>(selected_pants);

    if (selected_hair != NONE) {
        appearance.hair = static_cast<uint8_t>(selected_hair);
    }

    if (selected_extra != NONE) {
        appearance.extra = static_cast<uint8_t>(selected_extra);
    }

    std::shared_ptr<IParseable> request;

    if (is_creating_game) {
        request = std::make_shared<CreateRequest>(farm_name, ctx.my_username, appearance, map_id);
    } else {
        request = std::make_shared<CustomizeCharacterRequest>(appearance);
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
