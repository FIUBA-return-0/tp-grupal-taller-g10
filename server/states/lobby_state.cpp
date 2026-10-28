#include "lobby_state.h"

#include <memory>

LobbyState::LobbyState(GameMonitor& game_monitor): visitor(LobbyVisitor(game_monitor)) {}

void LobbyState::handleRequest(std::shared_ptr<IRequest> req) { req->accept(visitor); }
