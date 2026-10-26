#ifndef LOBBY_VISITOR_H
#define LOBBY_VISITOR_H

#include <memory>

#include "common/queues_types.h"
#include "common/requests/join_request.h">
// #include "game_monitor.h"
#include "request_visitor.h"


class GameMonitor;
class LobbyVisitor: public RequestVisitor {
private:
    GameMonitor& game_monitor;

public:
    explicit LobbyVisitor(GameMonitor& game_monitor);
    std::shared_ptr<RecvQueue> visit(const CreateRequest& request) override;
    std::shared_ptr<RecvQueue> visit(const JoinRequest& request) override;
    position_t visit(const MoveRequest& request) override;
};

#endif
