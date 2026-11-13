#include "world_view.h"

#include <utility>

namespace {
constexpr int PLAYER_WIDTH = 64;
constexpr int PLAYER_HEIGHT = 128;
}  // namespace

WorldView::WorldView(const std::string& my_username, CharacterAppearance my_appearance,
                     GameState& game_state, TextureManager& texture_manager,
                     std::function<void(NPCType)> on_npc_interact):
        UIComponent(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        my_username(my_username),
        my_appearance(my_appearance),
        game_state(game_state),
        textures(texture_manager),
        on_npc_interact(std::move(on_npc_interact)),
        map_view(texture_manager, camera),
        patch_layer(texture_manager, camera) {}

void WorldView::draw(SDL2pp::Renderer& renderer) {
    this->map_view.draw(renderer);
    this->patch_layer.draw(renderer);

    for (auto& [type, view]: enemies_views) {
        view->draw(renderer);
    }
    for (auto& [type, view]: npcs_views) {
        view->draw(renderer);
    }
    for (auto& [id, view]: player_views) {
        view->draw(renderer);
    }
}

void WorldView::update(float delta_time) {
    this->updatePlayerViewData();
    this->updateNPCsViewData();
    this->updateEnemiesViewData();

    for (auto& [id, view]: player_views) view->update(delta_time);
    for (auto& [id, view]: enemies_views) view->update(delta_time);

    auto it = this->player_views.find(this->my_username);
    if (it != this->player_views.end())
        this->camera.follow(it->second->getCurrentPos());

    for (auto& [id, view]: player_views) {
        auto screen_pos = camera.fromWorldAssetToScreenPosition(view->getCurrentPos());
        view->setPosition(screen_pos.x, screen_pos.y);
    }

    for (auto& [id, view]: enemies_views) {
        auto screen_pos = camera.fromWorldAssetToScreenPosition(view->getCurrentPos());
        view->setPosition(screen_pos.x, screen_pos.y);
    }
}

void WorldView::updatePlayerViewData() {
    for (const auto& [id, dto]: game_state.getPlayers()) {
        auto world_asset_pos = camera.fromWorldtoWorldAssetSpritePossition({dto.x, dto.y});

        if (!player_views.contains(id)) {
            const CharacterAppearance appearance =
                    id == my_username ? my_appearance : CharacterAppearance{};

            player_views.emplace(
                    id, std::make_unique<PlayerView>(textures, world_asset_pos, PLAYER_WIDTH,
                                                     PLAYER_HEIGHT, id, appearance));
        }

        player_views.at(id)->setTarget(world_asset_pos);
    }
}

void WorldView::updateEnemiesViewData() {
    for (const auto& [type, pos]: game_state.getEnemies()) {
        auto world_asset_pos = this->camera.fromWorldtoWorldAssetSpritePossition(pos);
        if (!enemies_views.contains(type))
            enemies_views.emplace(type, std::make_unique<EnemyView>(this->textures, world_asset_pos,
                                                                    PLAYER_WIDTH, PLAYER_HEIGHT));

        enemies_views.at(type)->setTarget(world_asset_pos);
    }
}

bool WorldView::handleEvent(const SDL_Event& event) {
    for (auto& [type, view]: npcs_views) {
        if (view->handleEvent(event))
            return true;
    }
    return false;
}

void WorldView::updateNPCsViewData() {
    for (const auto& [type, position]: game_state.getNPCs()) {
        auto it = npcs_views.find(type);

        if (it == npcs_views.end()) {
            auto texture = this->npcs_map.get(type);
            if (!texture.has_value())
                continue;

            npcs_views.emplace(type,
                               std::make_unique<NPCView>(textures, texture.value(), position.x,
                                                         position.y, type, on_npc_interact));
        }

        auto screen_pos = camera.fromWorldtoScreenPossition(
                {static_cast<uint16_t>(position.x), static_cast<uint16_t>(position.y)});

        npcs_views.at(type)->setPosition(screen_pos.x, screen_pos.y);
    }
}

void WorldView::patch(Patch patch) { this->patch_layer.patch(patch); }
