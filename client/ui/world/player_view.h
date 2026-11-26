#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <optional>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../common/action_type.h"
#include "../../../common/character_appearance.h"
#include "../../../common/item_type.h"
#include "../../../common/types_temp.h"
#include "../../audio/sound_manager.h"
#include "../../core/models/player_model.h"
#include "../../core/positions.h"
#include "../../render/animation.h"
#include "../../render/item_map.h"
#include "../../render/text_manager.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "interpolated_position.h"
#include "tool_view.h"

class PlayerView: public UIComponent, public IUpdatable {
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
    SoundManager& sound_manager;
    ToolView tool_view;

    std::string username;
    CharacterAppearance appearance;

    InterpolatedPosition position;

    Facing facing = Facing::DOWN;
    PlayerAction current_action = PlayerAction::WALK;  // walk = ninguna accion especial
    uint8_t current_frame = 0;
    float animation_timer = 0.0f;
    bool is_moving = false;

    std::optional<ItemType> equipped_tool;

    uint16_t last_health = 0;
    PlayerState last_state = PlayerState::ALIVE;

    static Facing directionFrom(float dx, float dy);
    void updateFacing(float dx, float dy);

    void resetAnimation();
    int elapsedFrames(float delta_time, float frame_time);
    void updateWalkAnimation(float delta_time, WorldAssetPosition offset);
    void advanceWalkFrame(float delta_time);

    void startAction(PlayerAction action);
    void updateActionAnimation(float delta_time);
    void finishAction();
    void faceTowards(int dx, int dy);
    void getUp();

    // Dibujo
    void drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, uint8_t variant);
    std::optional<ItemType> currentTool() const;
    void drawTool(SDL2pp::Renderer& renderer);

public:
    PlayerView(TextureManager& textures, TextManager& texts, SoundManager& sounds,
               const ItemMap& item_map, WorldAssetPosition pos, int width, int height,
               std::string username, CharacterAppearance appearance);

    void setTarget(WorldAssetPosition pos);
    void setScreenPosition(const Camera& camera);
    void setAppearance(const CharacterAppearance& appearance);
    void setEquippedTool(std::optional<ItemType> tool);

    // anima una accion que el servidor dice que hizo este jugador sobre un tile a (dx, dy)
    void playServerAction(ActionType action, int dx, int dy);

    void syncOwnStatus(const OwnPlayerModel& status);

    WorldAssetPosition getCurrentPos() const;

    const std::string& getUsername() const;

    void update(float delta_time) override;

    void drawNameTag(SDL2pp::Renderer& renderer);

    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
