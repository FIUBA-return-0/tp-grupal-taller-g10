#ifndef WORLD_VIEW_H
#define WORLD_VIEW_H

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>

#include "../../../common/character_appearance.h"
#include "../../../server/entities/npc_utils/npc_attributes.h"  // TODO SACAR ESTO
#include "../../core/game_state.h"
#include "../../render/npcs_map.h"
#include "../../render/texture_manager.h"
#include "../components/ui_component.h"
#include "../i_updatable.h"
#include "../world/enemy_view.h"
#include "../world/npc_view.h"
#include "../world/player_view.h"

#include "camera.h"
#include "map_view.h"
#include "patch.h"
#include "patch_layer.h"

class WorldView: public UIComponent, public IUpdatable {
private:
    // TODO needed?
    const std::string& my_username;
    CharacterAppearance my_appearance;
    GameState& game_state;
    TextureManager& textures;
    std::function<void(NPCType)> on_npc_interact;

    Camera camera;
    MapView map_view;
    PatchLayer patch_layer;

    std::unordered_map<std::string, std::unique_ptr<PlayerView>> player_views;
    std::unordered_map<NPCType, std::unique_ptr<NPCView>> npcs_views;
    std::unordered_map<EnemyType, std::unique_ptr<EnemyView>> enemies_views;

    NPCsMap npcs_map;

    void updatePlayerViewData();
    void updateNPCsViewData();
    void updateEnemiesViewData();

public:
    WorldView(const std::string& my_username, CharacterAppearance appearance, GameState& game_state,
              TextureManager& texture_manager, std::function<void(NPCType)> on_npc_interact);

    void draw(SDL2pp::Renderer& renderer) override;
    void update(float delta_time) override;
    bool handleEvent(const SDL_Event& event) override;

    void patch(Patch patch);
};

#endif
