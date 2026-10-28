#ifndef LOBBY_STATE_H
#define LOBBY_STATE_H
#include <memory>

#include "server/lobby_visitor.h"

#include "state.h"

class LobbyState: public State {
    LobbyVisitor visitor;
    explicit LobbyState(GameMonitor& game_monitor);
    void handleRequest(std::shared_ptr<IRequest> req) override;
};

#endif
