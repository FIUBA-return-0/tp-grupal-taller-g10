#ifndef CUSTOMIZATION_SCREEN_H
#define CUSTOMIZATION_SCREEN_H

#include <functional>
#include <memory>
#include <string>

#include "../../../common/character_appearance.h"
#include "../../resources/graphics/texture_id.h"
#include "../components/form_field.h"
#include "../components/label.h"
#include "../components/linear_layout.h"
#include "../components/map_selector.h"

#include "screen.h"

class CustomizationScreen: public Screen, public IResponseHandler {
private:
    static constexpr int HAIR_COUNT = CharacterAppearance::HAIR_COUNT;
    static constexpr int SHIRT_COUNT = CharacterAppearance::SHIRT_COUNT;
    static constexpr int PANTS_COUNT = CharacterAppearance::PANTS_COUNT;
    static constexpr int EXTRA_COUNT = CharacterAppearance::EXTRA_COUNT;
    static constexpr int DIRECTION_COUNT = 4;
    static constexpr int NONE = -1;

    // orden de las direcciones en el spritesheet son arriba, izquierda, derecha, abajo
    static constexpr int FACING_DOWN = 3;

    const bool is_creating_game;

    bool waiting_response = false;
    bool waiting_maps_response = false;
    bool entry_accepted = false;

    int selected_hair = NONE;
    int selected_extra = NONE;
    int selected_shirt = 0;
    int selected_pants = 0;
    int selected_direction = FACING_DOWN;

    Label* hair_counter = nullptr;
    Label* shirt_counter = nullptr;
    Label* pants_counter = nullptr;
    Label* extra_counter = nullptr;

    FormField* farm_name_field = nullptr;
    MapSelector* map_selector = nullptr;
    Label* error_label = nullptr;

    std::unique_ptr<LinearLayout> makeSelector(int y, const std::string& title, int total,
                                               Label*& counter, std::function<void()> on_previous,
                                               std::function<void()> on_next,
                                               bool can_be_none = false);

    void changeOption(int& selected, int total, Label* counter, int step, bool can_be_none = false);

    void changeDirection(int step);

    void drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, int variant);

    void requestAvailableMaps();
    void acceptCustomization();
    void returnToMainMenu();

public:
    explicit CustomizationScreen(Context& ctx, bool is_creating_game);

    void draw(SDL2pp::Renderer& renderer) override;
    void handleResponse(const IResponse& response) override;
    IResponseHandler* asResponseHandler() override;
};

#endif
