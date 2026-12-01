#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <optional>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../../common/action_type.h"
#include "../../../../common/character_appearance.h"
#include "../../../../common/item_type.h"
#include "../../../../common/types_temp.h"
#include "../../../render/sprite_maps/item_map.h"
#include "../../../resources/fonts/text_manager.h"
#include "../../../resources/graphics/texture_id.h"
#include "../../../resources/graphics/texture_manager.h"
#include "../world_sounds.h"

#include "entity_view.h"
#include "tool_view.h"

class PlayerView: public EntityView {
private:
    static constexpr float WALK_FRAME_TIME = 0.1f;
    static constexpr float ACTION_FRAME_TIME = 0.12f;

    static constexpr int FRAMES_PER_DIRECTION = 4;
    static constexpr int COLUMNS_PER_ACTION = 16;  // 4 direcciones * 4 frames

    static constexpr int NAME_TAG_PADDING = 6;
    static constexpr int NAME_TAG_GAP = 4;
    static constexpr uint8_t NAME_TAG_ALPHA = 140;  // transparencia

    TextureManager& texture_manager;
    TextManager& text_manager;
    WorldSounds& sounds;
    ToolView tool_view;

    std::string username;
    CharacterAppearance appearance;

    Facing facing = Facing::DOWN;
    PlayerAction current_action = PlayerAction::WALK;  // walk = ninguna accion especial

    std::optional<ItemType> equipped_tool;

    void updateFacing(float dx, float dy);
    void faceTowards(int dx, int dy);

    void animate(float delta_time, WorldAssetPosition offset) override;
    void updateWalkAnimation(float delta_time, WorldAssetPosition offset);
    static constexpr uint8_t LEFT_STEP_FRAME = 1;
    static constexpr uint8_t RIGHT_STEP_FRAME = 3;
    static bool isFootstepFrame(uint8_t frame);
    void updateActionAnimation(float delta_time);

    void startAction(PlayerAction action);
    void finishAction();

    // Dibujo
    void drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, uint8_t variant);
    void drawTool(SDL2pp::Renderer& renderer);

    std::optional<ItemType> currentTool() const;

public:
    PlayerView(TextureManager& textures, TextManager& texts, WorldSounds& sounds,
               const ItemMap& item_map, WorldAssetPosition pos, int width, int height,
               std::string username, CharacterAppearance appearance);

    void setAppearance(const CharacterAppearance& appearance);
    void setEquippedTool(std::optional<ItemType> tool);

    // anima una accion que el servidor dice que hizo este jugador sobre un tile a (dx, dy)
    void playServerAction(ActionType action, int dx, int dy);

    void playHurt();
    void faint();
    void getUp();

    const std::string& getUsername() const;

    void draw(SDL2pp::Renderer& renderer) override;

    void drawNameTag(SDL2pp::Renderer& renderer);
};

#endif
