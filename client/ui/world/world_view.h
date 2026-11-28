#ifndef WORLD_VIEW_H
#define WORLD_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "../../../common/action_type.h"
#include "../../../common/character_appearance.h"
#include "../../../common/parseable.h"
#include "../../../common/requests/use_request.h"
#include "../../../common/utils/response_parser.h"
#include "../../audio/sound_manager.h"
#include "../../core/game_state.h"
#include "../../core/models/patch_model.h"
#include "../../core/positions.h"
#include "../../render/item_map.h"
#include "../../render/npcs_map.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"

#include "animal_view.h"
#include "camera.h"
#include "combat_layer.h"
#include "crops_layer.h"
#include "day_cycle_layer.h"
#include "drops_layer.h"
#include "map_view.h"
#include "minerals_layer.h"
#include "npc_view.h"
#include "objects_layer.h"
#include "patch_layer.h"
#include "player_view.h"
#include "world_sounds.h"

class WorldView: public UIComponent, public IUpdatable {
private:
    static constexpr int PLAYER_WIDTH = 64;
    static constexpr int PLAYER_HEIGHT = 128;
    static constexpr float TOOL_COOLDOWN = 0.5f;

    // TODO needed?
    const std::string& my_username;
    GameState& game_state;
    TextureManager& textures;
    TextManager& texts;
    SoundManager& sounds;
    [[maybe_unused]] const editor::Catalog& catalog;
    const ItemMap& item_map;
    std::function<void(NPCType)> on_npc_interact;
    std::function<bool(std::shared_ptr<IParseable>)> send_map_interact;

    Camera camera;
    float tool_cooldown = 0.0f;

    WorldSounds world_sounds;

    std::unordered_map<std::string, std::unique_ptr<PlayerView>> player_views;
    std::unordered_map<NPCType, std::unique_ptr<NPCView>> npc_views;
    std::unordered_map<uint32_t, std::unique_ptr<AnimalView>> animal_views;

    CombatLayer combat_layer;

    MapView map_view;

    PatchLayer patch_layer;
    CropsLayer crops_layer;
    ObjectsLayer objects_layer;
    MineralsLayer minerals_layer;
    DropsLayer drops_layer;
    DayCycleLayer day_cycle_layer;

    NPCsMap npcs_map;

    void reconcilePlayerViews();
    void playPlayerActions();
    void updatePlayerViewsScreenPosition();
    void reconcileNPCViews();
    void reconcileAnimalViews();
    void updateAnimalViewsScreenPosition();
    bool handleUseEvent(const SDL_Event& event);
    void reconcileDayCyclePhase();

public:
    WorldView(const std::string& my_username, CharacterAppearance appearance, GameState& game_state,
              TextureManager& texture_manager, TextManager& text_manager,
              SoundManager& sound_manager, const editor::Catalog& catalog, const ItemMap& item_map,
              std::function<void(NPCType)> on_npc_interact,
              std::function<bool(std::shared_ptr<IParseable>)> send_map_interact,
              std::function<void()> on_map_change, std::function<void()> on_town_and_farm_rendered);

    void draw(SDL2pp::Renderer& renderer) override;
    void update(float delta_time) override;
    bool handleEvent(const SDL_Event& event) override;

    std::unordered_map<std::string, RenderedMap>& getMaps();
};

#endif
