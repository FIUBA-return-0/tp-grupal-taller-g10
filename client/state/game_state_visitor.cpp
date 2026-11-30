#include "game_state_visitor.h"

GameStateVisitor::GameStateVisitor(GameState& game_state): game_state(game_state) {}

void GameStateVisitor::visit(const PlayerStatusResponse& response) {
    game_state.updateOwnPlayerStatus(response.hp, response.max_hp, response.energy,
                                     response.max_energy, response.current_gold, response.state);
    game_state.updateHotbar(response.hotbar, response.selected_slot);
}

void GameStateVisitor::visit(const MoveResponse& response) {
    game_state.updateOnePlayer(response.getUsername(), {response.posX(), response.posY()});
}

void GameStateVisitor::visit(const GameStateResponse& response) {
    game_state.updateTime(response.time);
    game_state.reconcilePlayersModels(response.visible_players);
    game_state.reconcileEnemyModels(response.enemies);
    game_state.reconcileAnimalModels(response.animals);
    game_state.updateFarmAnimals(response.farm_animals);
    game_state.reconcileDrops(response.drops, response.map_name);
    game_state.reconcileProjectiles(response.projectiles);
    game_state.updateMinerals(response.minerals);
    game_state.reconcileNPCModels(response.npcs);
    game_state.setDayPhase(response.dayphase);
    game_state.reconcileCurrentMap(response.map_name);
    game_state.reconcilePlacedObjects(response.decorations);
    game_state.reconcileMinimapPlayers(response.players);
}

void GameStateVisitor::visit(const StatusResponse&) {
    // TODO como manejar el estado de la op
}

void GameStateVisitor::visit(const NewTileResponse& response) {
    this->game_state.patchTile(response.pos, response.tile);
}

void GameStateVisitor::visit(const CropChangeResponse& res) {
    this->game_state.putUpdateCrop(res.pos, res.seed, res.state);
}

void GameStateVisitor::visit(const FarmUpdateResponse& res) {
    for (const auto& [pos, tile]: res.tiles) {
        this->game_state.patchTile(pos, tile);
    }
    for (const auto& [pos, seed, stage]: res.crops) {
        this->game_state.putUpdateCrop(pos, seed, stage);
    }
}

void GameStateVisitor::visit(const EmptyCropResponse& res) {
    this->game_state.removeCrop(res.pos);
    this->game_state.patchTile(res.pos, res.tile);
}

void GameStateVisitor::visit(const ActionResponse& res) {
    this->game_state.pushPlayerAction(res.username, res.action, res.pos);
}

void GameStateVisitor::visit(const PartyResponse& res) {
    this->game_state.setPlayerAppearance(res.getUsername(), res.getAppearance());
}

void GameStateVisitor::visit(const GetMapResponse& res) { this->game_state.addMap(res.map); }
