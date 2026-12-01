#ifndef COMBAT_LAYER_H
#define COMBAT_LAYER_H

#include <cstdint>
#include <memory>
#include <unordered_map>

#include "../../../resources/graphics/texture_manager.h"
#include "../../../state/game_state.h"
#include "../camera.h"
#include "../entities/enemy_view.h"
#include "../entities/player_view.h"
#include "../entities/projectile_view.h"
#include "../world_sounds.h"

class CombatLayer {
private:
    GameState& game_state;
    TextureManager& textures;
    WorldSounds& sounds;
    Camera& camera;

    std::unordered_map<uint32_t, std::unique_ptr<EnemyView>> enemy_views;
    std::unordered_map<uint32_t, std::unique_ptr<ProjectileView>> projectile_views;

    void syncEnemyViews();
    void syncProjectileViews();

    // le pasan a cada view los eventos de combate que detecto el GameState
    void dispatchEnemyEvents();
    void dispatchOwnPlayerEvents(PlayerView* own_player);

public:
    CombatLayer(GameState& game_state, TextureManager& textures, WorldSounds& sounds,
                Camera& camera);

    void syncWithServerSnapshot(PlayerView* own_player);
    void advanceAnimations(float delta_time);
    void projectOntoScreen();

    void drawEnemies(SDL2pp::Renderer& renderer);
    void drawProjectiles(SDL2pp::Renderer& renderer);
};

#endif
