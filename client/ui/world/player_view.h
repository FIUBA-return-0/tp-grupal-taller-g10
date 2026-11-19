#ifndef PLAYER_VIEW_H
#define PLAYER_VIEW_H

#include <cstdint>
#include <optional>
#include <string>

#include <SDL.h>
#include <SDL2pp/SDL2pp.hh>

#include "../../../common/character_appearance.h"
#include "../../../common/item_type.h"
#include "../../audio/sound_manager.h"
#include "../../core/positions.h"
#include "../../render/animation.h"
#include "../../render/item_map.h"
#include "../../render/texture_id.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "camera.h"
#include "tool_view.h"

class PlayerView: public UIComponent, public IUpdatable {
private:
    static constexpr float C_TO_T_SPEED = 15;  // que tan rapido current se acerca a target

    static constexpr float WALK_FRAME_TIME = 0.1f;
    static constexpr float ACTION_FRAME_TIME = 0.12f;

    static constexpr int FRAMES_PER_DIRECTION = 4;
    static constexpr int COLUMNS_PER_ACTION = 16;  // 4 direcciones * 4 frames

    TextureManager& texture_manager;
    SoundManager& sound_manager;
    ToolView tool_view;

    std::string username;
    CharacterAppearance appearance;

    WorldAssetPosition target_pos;   // donde el servidor dice que esta el jugador
    WorldAssetPosition current_pos;  // donde se dibuja, en cada frame current se acerca a target

    Facing facing = Facing::DOWN;
    PlayerAction current_action = PlayerAction::WALK;  // walk = ninguna accion especial
    uint8_t current_frame = 0;
    float animation_timer = 0.0f;
    bool is_moving = false;

    std::optional<ItemType> equipped_tool;

    void updatePosition(float delta_time, float dx, float dy);

    // Direccion
    static Facing directionFrom(float dx, float dy);
    void updateFacing(float dx, float dy);

    // Animacion
    void resetAnimation();
    int elapsedFrames(float delta_time, float frame_time);
    void updateWalkAnimation(float delta_time, float dx, float dy);
    void advanceWalkFrame(float delta_time);

    // Acciones
    void startAction(PlayerAction action);
    void updateActionAnimation(float delta_time);
    void finishAction();

    // Dibujo
    void drawLayer(SDL2pp::Renderer& renderer, TextureID texture_id, uint8_t variant);
    std::optional<ItemType> currentTool() const;
    void drawTool(SDL2pp::Renderer& renderer);

public:
    PlayerView(TextureManager& textures, SoundManager& sounds, const ItemMap& item_map,
               WorldAssetPosition pos, int width, int height, std::string username,
               CharacterAppearance appearance);

    void setTarget(WorldAssetPosition pos);
    void setScreenPosition(const Camera& camera);
    void setAppearance(const CharacterAppearance& appearance);
    void setEquippedTool(std::optional<ItemType> tool);

    // Gira al personaje hacia un tile desde donde esta parado
    void faceTowards(int dx, int dy);

    // Acciones
    void mine();
    void water();
    void shovel();
    void attack();
    void takeDamage();
    void faint();
    void getUp();

    WorldAssetPosition getCurrentPos() const;

    const std::string& getUsername() const;

    void update(float delta_time) override;
    void draw(SDL2pp::Renderer& renderer) override;
};

#endif
