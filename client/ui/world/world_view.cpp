#include "world_view.h"

#include <algorithm>
#include <utility>

namespace DayStart {
// si el dia recien arranca (menos del 0.5%), el cielo arranca de noche y se aclara de a poco
constexpr float THRESHOLD = 0.005f;
}  // namespace DayStart

WorldView::WorldView(const std::string& my_username, CharacterAppearance my_appearance,
                     GameState& game_state, TextureManager& texture_manager,
                     TextManager& text_manager, SoundManager& sound_manager,
                     const editor::Catalog& catalog, const ItemMap& item_map,
                     std::function<void(NPCType)> on_npc_interact,
                     std::function<void(std::shared_ptr<IParseable>)> send_map_interact,
                     std::function<void()> on_map_change,
                     std::function<void()> on_town_and_farm_rendered, bool& nametag_setting):
        UIComponent(0, 0, UIConstants::SCREEN_WIDTH, UIConstants::SCREEN_HEIGHT),
        my_username(my_username),
        game_state(game_state),
        textures(texture_manager),
        texts(text_manager),
        sounds(sound_manager),
        item_map(item_map),
        on_npc_interact(std::move(on_npc_interact)),
        send_map_interact(std::move(send_map_interact)),
        world_sounds(sound_manager, game_state),
        combat_layer(game_state, texture_manager, world_sounds, camera),
        map_view(
                game_state, camera, texture_manager,
                [this, on_map_change] {
                    this->snapEntitiesToTarget();
                    this->world_sounds.playMapMusic();
                    on_map_change();
                },
                on_town_and_farm_rendered),
        patch_layer(texture_manager, camera, this->game_state.getMapPatches(), catalog),
        crops_layer(texture_manager, camera, game_state.getCrops()),
        objects_layer(texture_manager, camera, game_state.getObjects()),
        minerals_layer(texture_manager, camera, game_state.getMinerals()),
        drops_layer(game_state, texture_manager, camera, this->item_map, world_sounds),
        nametag_setting(nametag_setting) {
    this->game_state.setPlayerAppearance(my_username, my_appearance);
}

void WorldView::draw(SDL2pp::Renderer& renderer) {
    this->map_view.drawGround(renderer);

    if (this->game_state.getCurrentMapName() == "farm") {
        this->patch_layer.draw(renderer);
        this->crops_layer.draw(renderer);
    }

    this->minerals_layer.draw(renderer);
    this->drops_layer.draw(renderer);

    combat_layer.drawEnemies(renderer);

    for (auto& [type, view]: animal_views) {
        view->draw(renderer);
    }
    for (auto& [type, view]: npc_views) {
        view->draw(renderer);
    }

    this->objects_layer.draw(renderer);

    const auto own_player = player_views.find(this->my_username);
    for (auto& [id, view]: player_views) {
        if (own_player != player_views.end() && id == own_player->first)
            continue;
        view->draw(renderer);

        if (this->nametag_setting)
            view->drawNameTag(renderer);
    }

    if (own_player != player_views.end()) {
        own_player->second->draw(renderer);
        if (this->nametag_setting)
            own_player->second->drawNameTag(renderer);
    }

    this->map_view.drawPermanentObjects(renderer);

    this->day_cycle_layer.draw(renderer);

    combat_layer.drawProjectiles(renderer);
}

void WorldView::update(float delta_time) {
    if (this->tool_cooldown > 0.0f)
        this->tool_cooldown = std::max(0.0f, this->tool_cooldown - delta_time);

    this->reconcilePlayerViews();
    this->playPlayerActions();
    this->reconcileNPCViews();
    this->reconcileAnimalViews();
    this->reconcileDayCyclePhase();

    auto own_player_it = player_views.find(my_username);
    PlayerView* own_player =
            own_player_it == player_views.end() ? nullptr : own_player_it->second.get();
    this->combat_layer.syncWithServerSnapshot(own_player);

    for (auto& [id, view]: player_views) view->update(delta_time);
    for (auto& [id, view]: animal_views) view->update(delta_time);
    this->combat_layer.advanceAnimations(delta_time);
    this->crops_layer.update(delta_time);
    this->drops_layer.update(delta_time);
    this->day_cycle_layer.update(delta_time);

    auto it = this->player_views.find(this->my_username);
    if (it != this->player_views.end()) {
        this->camera.follow(it->second->getCurrentPos());
        this->world_sounds.setListener(
                it->second->getCurrentPos());  // el oyente es el jugador propio
    }

    this->updatePlayerViewsScreenPosition();
    this->updateAnimalViewsScreenPosition();
    this->combat_layer.projectOntoScreen();

    this->world_sounds.keepMusicPlaying();
}

void WorldView::reconcilePlayerViews() {
    auto& models = this->game_state.getPlayersModels();

    for (const auto& [username, model]: models) {
        auto world_asset_pos = camera.fromWorldtoWorldAssetSpritePossition(model.position);

        const CharacterAppearance appearance = game_state.getPlayerAppearance(username);

        if (!player_views.contains(username)) {
            player_views.emplace(
                    username, std::make_unique<PlayerView>(textures, texts, world_sounds, item_map,
                                                           world_asset_pos, PLAYER_WIDTH,
                                                           PLAYER_HEIGHT, username, appearance));
        }

        PlayerView& view = *player_views.at(username);
        view.setTarget(world_asset_pos);
        view.setAppearance(appearance);

        if (username == this->my_username)
            view.setEquippedTool(this->game_state.getEquippedTool());

        if (model.state == PlayerState::FAINTED) {
            view.faint();
        } else {
            view.getUp();
        }
    }
    std::vector<std::string> to_remove;

    for (const auto& [username, view]: this->player_views) {
        if (!models.contains(username))
            to_remove.push_back(username);
    }

    for (const auto& username: to_remove) {
        player_views.erase(username);
    }
}

void WorldView::updatePlayerViewsScreenPosition() {
    for (auto& [username, view]: player_views) {
        view->projectOntoScreen(camera);
    }
}

void WorldView::playPlayerActions() {
    const auto& models = this->game_state.getPlayersModels();

    for (const auto& event: this->game_state.consumePlayerActions()) {
        auto view_it = this->player_views.find(event.username);
        auto model_it = models.find(event.username);

        if (view_it == this->player_views.end() || model_it == models.end())
            continue;

        const WorldPosition& from = model_it->second.position;
        view_it->second->playServerAction(
                event.action, static_cast<int>(event.target.x) - static_cast<int>(from.x),
                static_cast<int>(event.target.y) - static_cast<int>(from.y));
    }
}

void WorldView::reconcileDayCyclePhase() {
    const auto phase = game_state.getDayPhase();

    if (!phase_initialized) {
        day_cycle_layer.snapTo(phase);
        phase_initialized = true;
        return;
    }

    day_cycle_layer.setPhase(phase);

    if (game_state.getDayProgress() < DayStart::THRESHOLD) {
        day_cycle_layer.snapTo(DayPhase::NIGHT);
    }
}

bool WorldView::handleUseEvent(const SDL_Event& event) {
    if (event.type != SDL_MOUSEBUTTONDOWN)
        return false;

    ClickButton click_button;
    if (event.button.button == SDL_BUTTON_LEFT)
        click_button = ClickButton::LEFT;
    else if (event.button.button == SDL_BUTTON_RIGHT)
        click_button = ClickButton::RIGHT;
    else
        return false;

    if (this->tool_cooldown > 0.0f)
        return true;

    WorldPosition pos = this->camera.fromScreenToWorldPosition(
            {static_cast<int16_t>(event.button.x), static_cast<int16_t>(event.button.y)});

    this->send_map_interact(std::make_shared<UseRequest>(
            this->my_username, position_t{static_cast<int>(pos.x), static_cast<int>(pos.y)},
            click_button));
    this->tool_cooldown = TOOL_COOLDOWN;

    return true;
}

bool WorldView::handleEvent(const SDL_Event& event) {
    for (auto& [type, view]: npc_views) {
        if (view->handleEvent(event))
            return true;
    }

    if (this->handleUseEvent(event))
        return true;

    return false;
}

void WorldView::reconcileNPCViews() {
    auto& models = this->game_state.getNPCModels();

    for (const auto& [type, model]: models) {
        auto it = npc_views.find(type);

        if (it == npc_views.end()) {
            npc_views.emplace(
                    type, std::make_unique<NPCView>(textures, sounds, npcs_map.getSprite(type), 0,
                                                    0, type, on_npc_interact));
        }

        auto screen_pos = camera.fromWorldtoScreenPossition(model.position);
        npc_views.at(type)->setPosition(screen_pos.x, screen_pos.y);
    }

    std::vector<NPCType> to_remove;

    for (const auto& [type, view]: this->npc_views) {
        if (!models.contains(type))
            to_remove.push_back(type);
    }

    for (const auto& type: to_remove) {
        this->npc_views.erase(type);
    }
}

void WorldView::reconcileAnimalViews() {
    auto& models = this->game_state.getAnimalModels();

    for (const auto& [id, model]: models) {
        auto world_asset_pos = camera.fromWorldtoWorldAssetSpritePossition(model.position);

        auto it = this->animal_views.find(id);
        if (it == this->animal_views.end()) {
            const auto& texture_id =
                    model.type == AnimalType::cow ? TextureID::COW_VIEW : TextureID::CHICKEN_VIEW;

            const Sprite& sprite = textures.get(texture_id);
            const int width = sprite.getFrameW() * camera.getZoom();
            const int height = sprite.getFrameH() * camera.getZoom();

            this->animal_views.try_emplace(
                    id, std::make_unique<AnimalView>(this->textures, this->world_sounds, texture_id,
                                                     model.type, world_asset_pos, width, height));
        }

        this->animal_views.at(id)->setTarget(world_asset_pos);
        this->animal_views.at(id)->setReady(model.type == AnimalType::cow && model.ready);
    }

    std::vector<uint32_t> to_remove;

    for (const auto& [id, view]: this->animal_views) {
        if (!models.contains(id))
            to_remove.push_back(id);
    }

    for (const auto& id: to_remove) {
        this->animal_views.erase(id);
    }
}

void WorldView::updateAnimalViewsScreenPosition() {
    for (auto& [id, view]: animal_views) {
        view->projectOntoScreen(camera);
    }
}

std::unordered_map<std::string, RenderedMap>& WorldView::getMaps() {
    return this->map_view.getMaps();
}

void WorldView::snapEntitiesToTarget() {
    for (auto& [username, view]: player_views) view->snapToTarget();
    for (auto& [id, view]: animal_views) view->snapToTarget();
}
