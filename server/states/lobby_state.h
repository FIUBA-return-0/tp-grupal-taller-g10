#ifndef LOBBY_STATE_H
#define LOBBY_STATE_H
#include <memory>

#include "../visitors/lobby_visitor.h"

#include "state.h"

class LobbyState: public State {
private:
    GameMonitor& game_monitor;
    std::shared_ptr<SenderQueue> sender_queue;
    LobbyVisitor visitor;

public:
    LobbyState(const LobbyState&) = delete;
    LobbyState& operator=(const LobbyState&) = delete;
    explicit LobbyState(GameMonitor& monitor, std::shared_ptr<SenderQueue> sender_queue);
    std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req) override;
};

#endif
