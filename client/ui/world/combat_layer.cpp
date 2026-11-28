#include "combat_layer.h"

CombatLayer::CombatLayer(GameState& game_state, TextureManager& textures, WorldSounds& sounds,
                         Camera& camera):
        game_state(game_state), textures(textures), sounds(sounds), camera(camera) {}

void CombatLayer::syncWithServerSnapshot(PlayerView* own_player) {
    syncEnemyViews();
    syncProjectileViews();
    syncOwnPlayer(own_player);
}

void CombatLayer::syncEnemyViews() {
    const auto& enemies = game_state.getEnemyModels();

    for (const auto& [id, enemy]: enemies) {
        std::unique_ptr<EnemyView>& view = enemy_views[id];
        if (!view)
            view = std::make_unique<EnemyView>(textures, sounds, enemy, camera);

        view->syncWith(enemy, camera);
    }

    std::erase_if(enemy_views, [&](const auto& entry) { return !enemies.contains(entry.first); });
}

void CombatLayer::syncProjectileViews() {
    const auto& projectiles = game_state.getProjectiles();

    for (const auto& [id, projectile]: projectiles) {
        std::unique_ptr<ProjectileView>& view = projectile_views[id];
        if (!view)
            view = std::make_unique<ProjectileView>(textures, projectile, camera);

        view->syncWith(projectile, camera);
    }

    std::erase_if(projectile_views,
                  [&](const auto& entry) { return !projectiles.contains(entry.first); });
}

void CombatLayer::syncOwnPlayer(PlayerView* own_player) {
    if (own_player != nullptr)
        own_player->syncOwnStatus(game_state.getOwnPlayerModel());
}

void CombatLayer::advanceAnimations(float delta_time) {
    for (auto& [id, view]: enemy_views) view->update(delta_time);
    for (auto& [id, view]: projectile_views) view->update(delta_time);
}

void CombatLayer::projectOntoScreen() {
    for (auto& [id, view]: enemy_views) view->projectOntoScreen(camera);
    for (auto& [id, view]: projectile_views) view->projectOntoScreen(camera);
}

void CombatLayer::drawEnemies(SDL2pp::Renderer& renderer) {
    for (auto& [id, view]: enemy_views) view->draw(renderer);
}

void CombatLayer::drawProjectiles(SDL2pp::Renderer& renderer) {
    for (auto& [id, view]: projectile_views) view->draw(renderer);
}
