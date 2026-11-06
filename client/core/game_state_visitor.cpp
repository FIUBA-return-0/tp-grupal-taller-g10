#include "game_state_visitor.h"

GameStateVisitor::GameStateVisitor(GameState& game_state): game_state(game_state) {}

void GameStateVisitor::visit(const PlayerStatusResponse& response) {
    // TODO agregar lo del inventario/hotbar
    game_state.updateStatus(response.username, response.hp, response.energy);
}

void GameStateVisitor::visit(const MoveResponse& response) {
    updatePlayerPosition(response.getUsername(), response.posX(), response.posY());
}

void GameStateVisitor::visit(const GameStateResponse& response) {
    game_state.updateTime(response.time);

    for (const auto& [username, position]: response.players) {
        updatePlayerPosition(username, position.x, position.y);
    }
}

void GameStateVisitor::visit(const StatusResponse&) {
    // TODO como manejar el estado de la op
}

#include <iostream>
void GameStateVisitor::visit(const NPCResponse&) {
    std::cout << "llego npc" << std::endl;
    // TODO server no tiene positions
    // game_state.updateNPC(res.getType(), res.getPosition());

    // TODO TEMP reemplazado por camera
    // constexpr int CELL_SIZE = 95;
    // game_state.updateNPC(res.getType(),
    //                     {(rand() % 10) * CELL_SIZE + 487, ((rand() % 10) + 1) * CELL_SIZE});
}

void GameStateVisitor::updatePlayerPosition(const std::string& username, int16_t x, int16_t y) {
    // TODO TEMP reemplazado por camera
    constexpr int CELL_SIZE = 95;

    const PlayerDTO dto{
            username,
            static_cast<uint16_t>((x)*CELL_SIZE + 487),
            static_cast<uint16_t>((y + 1) * CELL_SIZE),
    };

    game_state.updatePlayer(dto);
}
