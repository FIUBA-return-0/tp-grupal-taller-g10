#include "settings_menu.h"

#include "../constants.h"

namespace SettingsMenuConstants {
constexpr int WIDTH = UIConstants::SCREEN_WIDTH;
constexpr int HEIGHT = UIConstants::SCREEN_HEIGHT;

constexpr int CONTAINER_WIDTH = 900;
constexpr int CONTAINER_HEIGHT = 700;
constexpr int TITLE_GAP = 50;             // espacio entre el titulo y las opciones
constexpr int CLOSE_BUTTON_SIZE = 50;
constexpr int CLOSE_BUTTON_MARGIN = 150;  // el boton de cerrar va arriba a la derecha del cartel

constexpr int BUTTONS_WIDTH = 50;
constexpr int BUTTONS_HEIGHT = 50;

constexpr int INNER_GAP = 30;
constexpr int INNER_ROW_GAP = 10;
}  // namespace SettingsMenuConstants

SettingsMenu::SettingsMenu(
        int x, int y, TextureManager& textures, SoundManager& sounds, TextManager& texts,
        std::function<void()> close_menu, std::function<uint8_t()> music_step_down,
        std::function<uint8_t()> music_step_up, std::function<uint8_t()> effects_step_down,
        std::function<uint8_t()> effects_step_up, std::function<bool()> toogle_fullscreen,
        std::function<bool()> toogle_nametag, std::function<SettedVolumes()> get_setted_volumes,
        std::function<bool()> get_fullscreen, std::function<bool()> get_nametags):
        UIComponent(x, y, SettingsMenuConstants::WIDTH, SettingsMenuConstants::HEIGHT),
        close_menu(std::move(close_menu)),
        music_step_down(std::move(music_step_down)),
        music_step_up(std::move(music_step_up)),
        effects_step_down(std::move(effects_step_down)),
        effects_step_up(std::move(effects_step_up)),
        toogle_fullscreen(std::move(toogle_fullscreen)),
        toogle_nametag(std::move(toogle_nametag)),
        get_setted_volumes(std::move(get_setted_volumes)),
        get_fullscreen(std::move(get_fullscreen)),
        get_nametags(std::move(get_nametags)) {
    this->setVisible(false);

    this->main_panel = std::make_unique<Panel>(0, 0, SettingsMenuConstants::WIDTH,
                                               SettingsMenuConstants::HEIGHT);

    auto close_button_container_panel = std::make_unique<LinearLayout>(
            0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT, Axis::COLUMN,
            GapMode::EVENLY);

    auto auto_center_close_button_panel = std::make_unique<LinearLayout>(
            0, 0,
            SettingsMenuConstants::CONTAINER_WIDTH + SettingsMenuConstants::CLOSE_BUTTON_MARGIN,
            SettingsMenuConstants::CONTAINER_HEIGHT + SettingsMenuConstants::CLOSE_BUTTON_MARGIN,
            Axis::COLUMN, GapMode::FIXED, 0, Alignment::START, Alignment::END);

    auto_center_close_button_panel->addComponent(std::make_unique<Button>(
            0, 0, SettingsMenuConstants::CLOSE_BUTTON_SIZE,
            SettingsMenuConstants::CLOSE_BUTTON_SIZE, textures, TextureID::BUTTON_CANCEL,
            [this] { this->close_menu(); }, sounds));
    close_button_container_panel->addComponent(std::move(auto_center_close_button_panel));
    main_panel->addComponent(std::move(close_button_container_panel));

    // background
    auto center_background = std::make_unique<LinearLayout>(0, 0, SettingsMenuConstants::WIDTH,
                                                            SettingsMenuConstants::HEIGHT,
                                                            Axis::COLUMN, GapMode::EVENLY);

    center_background->addComponent(std::move(std::make_unique<Image>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::CONTAINER_HEIGHT,
            TextureID::CUSTOMIZATION_SCREEN_BACKGROUND, textures)));

    this->main_panel->addComponent(std::move(center_background));

    // containers
    auto center_components_container = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::WIDTH, SettingsMenuConstants::HEIGHT, Axis::COLUMN,
            GapMode::EVENLY);

    auto components_container = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::CONTAINER_HEIGHT,
            Axis::COLUMN, GapMode::FIXED, 0);

    // title
    const TextStyle title_text_style = {FontID::TITLE, UIColors::BLACK};
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "SETTINGS", title_text_style, texts));

    // vertical gap
    components_container->addComponent(
            std::make_unique<Panel>(0, 0, 0, SettingsMenuConstants::TITLE_GAP));

    // effects row
    const TextStyle inner_text_style = {FontID::BODY, UIColors::BLACK};
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "Sound effects volume", inner_text_style, texts));

    auto effects_row = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            Axis::ROW, GapMode::FIXED, SettingsMenuConstants::INNER_ROW_GAP);

    effects_row->addComponent(std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::BUTTON_LEFT,
            [this] { this->updateLabel(this->effects_step_down(), this->effects_label_p); },
            sounds));

    auto effects_label = std::make_unique<Label>(0, 0, "000", inner_text_style, texts);
    this->effects_label_p = effects_label.get();
    effects_row->addComponent(std::move(effects_label));

    effects_row->addComponent(std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::BUTTON_RIGHT,
            [this] { this->updateLabel(this->effects_step_up(), this->effects_label_p); }, sounds));

    components_container->addComponent(std::move(effects_row));

    // music row
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "Music volume", inner_text_style, texts));

    auto music_row = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            Axis::ROW, GapMode::FIXED, SettingsMenuConstants::INNER_ROW_GAP);

    music_row->addComponent(std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::BUTTON_LEFT,
            [this] { this->updateLabel(this->music_step_down(), this->music_label_p); }, sounds));

    auto music_label = std::make_unique<Label>(0, 0, "000", inner_text_style, texts);
    this->music_label_p = music_label.get();
    music_row->addComponent(std::move(music_label));

    music_row->addComponent(std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::BUTTON_RIGHT,
            [this] { this->updateLabel(this->music_step_up(), this->music_label_p); }, sounds));

    components_container->addComponent(std::move(music_row));

    this->reconcileLabels();

    // fullscreen row
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "Windowed Fullscreen", inner_text_style, texts));

    auto fullscreen_row = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            Axis::ROW, GapMode::FIXED, SettingsMenuConstants::INNER_ROW_GAP);

    auto fullscreen_button = std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::TICK_BOX_UI_TRUE,
            [this] { this->updateButton(this->toogle_fullscreen(), this->fullscreen_button_p); },
            sounds);
    this->fullscreen_button_p = fullscreen_button.get();

    fullscreen_row->addComponent(std::move(fullscreen_button));

    components_container->addComponent(std::move(fullscreen_row));

    // nametag row
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "Show nametags", inner_text_style, texts));

    auto nametag_row = std::make_unique<LinearLayout>(
            0, 0, SettingsMenuConstants::CONTAINER_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            Axis::ROW, GapMode::FIXED, SettingsMenuConstants::INNER_ROW_GAP);

    auto nametag_button = std::make_unique<Button>(
            0, 0, SettingsMenuConstants::BUTTONS_WIDTH, SettingsMenuConstants::BUTTONS_HEIGHT,
            textures, TextureID::TICK_BOX_UI_TRUE,
            [this] { this->updateButton(this->toogle_nametag(), this->nametag_button_p); }, sounds);
    this->nametag_button_p = nametag_button.get();

    nametag_row->addComponent(std::move(nametag_button));

    components_container->addComponent(std::move(nametag_row));

    center_components_container->addComponent(std::move(components_container));
    this->main_panel->addComponent(std::move(center_components_container));

    reconcileButtons();
}

void SettingsMenu::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(UIColors::MENU_BACKDROP);
        renderer.FillRect(
                SDL2pp::Rect(0, 0, SettingsMenuConstants::WIDTH, SettingsMenuConstants::HEIGHT));
        this->main_panel->draw(renderer);
    }
}

bool SettingsMenu::handleEvent(const SDL_Event& event) {
    if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE && event.key.type == SDL_KEYDOWN &&
        event.key.repeat == false) {
        this->close_menu();
        return true;
    }

    if (this->main_panel->handleEvent(event))
        return true;

    return false;
}

void SettingsMenu::getFocus() {}
void SettingsMenu::looseFocus() {}

void SettingsMenu::updateLabel(uint8_t new_volume_percentage, Label* label_p) {
    if (label_p)
        label_p->setText(std::to_string(new_volume_percentage));
}

void SettingsMenu::updateButton(bool state, Button* button_p) {
    if (!button_p)
        return;

    const auto& texture = state ? TextureID::TICK_BOX_UI_TRUE : TextureID::TICK_BOX_UI_FALSE;
    button_p->setTexture(texture);
}

void SettingsMenu::reconcileLabels() {
    const auto& volumes = this->get_setted_volumes();

    this->updateLabel(volumes.music_volume, this->music_label_p);
    this->updateLabel(volumes.max_sound_effects_volume, this->effects_label_p);
}

void SettingsMenu::reconcileButtons() {
    this->updateButton(get_fullscreen(), fullscreen_button_p);
    this->updateButton(get_nametags(), nametag_button_p);
}
