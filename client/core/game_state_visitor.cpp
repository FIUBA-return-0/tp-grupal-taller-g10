#include "game_state_visitor.h"

GameStateVisitor::GameStateVisitor(GameState& game_state): game_state(game_state) {}

void GameStateVisitor::visit(const PlayerStatusResponse& response) {
    // TODO agregar lo del inventario/hotbar
    game_state.updateStatus(response.username, response.hp, response.energy);
}

void GameStateVisitor::visit(const MoveResponse& response) {
    game_state.updatePlayer({response.getUsername(), static_cast<uint16_t>(response.posX()),
                             static_cast<uint16_t>(response.posY())});
}

#include <iostream>
void GameStateVisitor::visit(const GameStateResponse& response) {
    game_state.updateTime(response.time);

    for (const auto& [username, position]: response.players) {
        game_state.updatePlayer(
                {username, static_cast<uint16_t>(position.x), static_cast<uint16_t>(position.y)});
    }

    std::cout << response.enemies[0]->pos.x << ", " << response.enemies[0]->pos.y << std::endl;
    for (const auto& enemy: response.enemies) {
        game_state.updateAddEmemy(enemy->type, {static_cast<uint16_t>(enemy->pos.x),
                                                static_cast<uint16_t>(enemy->pos.y)});
    }
}

void GameStateVisitor::visit(const StatusResponse&) {
    // TODO como manejar el estado de la op
}

void GameStateVisitor::visit(const NPCResponse& res) {
    // TODO server no tiene positions
    // game_state.updateNPC(res.getType(), res.getPosition());

    game_state.updateNPC(res.getType(), {(rand() % 10), (rand() % 10)});
}
