#include "settings_menu.h"

namespace SettingsMenuConstants {
constexpr int WIDTH = UIConstants::SCREEN_WIDTH;
constexpr int HEIGHT = UIConstants::SCREEN_HEIGHT;

constexpr int CONTAINER_WIDTH = 900;
constexpr int CONTAINER_HEIGHT = 600;

constexpr int BUTTONS_WIDTH = 50;
constexpr int BUTTONS_HEIGHT = 50;

constexpr int INNER_GAP = 10;
constexpr int INNER_ROW_GAP = 10;
}  // namespace SettingsMenuConstants

SettingsMenu::SettingsMenu(int x, int y, TextureManager& textures, SoundManager& sounds,
                           TextManager& texts, std::function<void()> close_menu,
                           std::function<uint8_t()> music_step_down,
                           std::function<uint8_t()> music_step_up,
                           std::function<uint8_t()> effects_step_down,
                           std::function<uint8_t()> effects_step_up,
                           std::function<SettedVolumes()> get_setted_volumes):
        UIComponent(x, y, SettingsMenuConstants::WIDTH, SettingsMenuConstants::HEIGHT),
        close_menu(std::move(close_menu)),
        music_step_down(std::move(music_step_down)),
        music_step_up(std::move(music_step_up)),
        effects_step_down(std::move(effects_step_down)),
        effects_step_up(std::move(effects_step_up)),
        get_setted_volumes(std::move(get_setted_volumes)) {
    this->setVisible(false);

    this->main_panel = std::make_unique<Panel>(0, 0, SettingsMenuConstants::WIDTH,
                                               SettingsMenuConstants::HEIGHT);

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
    const TextStyle title_text_style = {FontID::TITLE, SDL2pp::Color(0, 0, 0, 255)};
    components_container->addComponent(
            std::make_unique<Label>(0, 0, "SETTINGS", title_text_style, texts));

    // vertical gap
    components_container->addComponent(std::make_unique<Panel>(0, 0, 0, 30));

    // effects row
    const TextStyle inner_text_style = {FontID::BODY, SDL2pp::Color(0, 0, 0, 255)};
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

    center_components_container->addComponent(std::move(components_container));
    this->main_panel->addComponent(std::move(center_components_container));

    this->reconcileLabels();
}

void SettingsMenu::draw(SDL2pp::Renderer& renderer) {
    if (this->isVisible()) {
        renderer.SetDrawColor(26, 13, 5, 153);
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

void SettingsMenu::reconcileLabels() {
    const auto& volumes = this->get_setted_volumes();

    this->updateLabel(volumes.music_volume, this->music_label_p);
    this->updateLabel(volumes.max_sound_effects_volume, this->effects_label_p);
}
