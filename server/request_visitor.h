#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H
#include "game_monitor.h"


class MoveRequest;
class JoinRequest;
class CreateRequest;


class RequestVisitor {
private:
    GameMonitor& game_monitor;
    Party& party;

public:
    RequestVisitor(GameMonitor& game_monitor, Party& party);
    virtual void visit(const CreateRequest& request);
    virtual void visit(const JoinRequest& request);
    virtual void visit(const MoveRequest& request);
    virtual ~RequestVisitor() = default;
};

#endif
