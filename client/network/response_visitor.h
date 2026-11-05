#ifndef RESPONSE_VISITOR_H
#define RESPONSE_VISITOR_H
#include "common/responses/open_chat_response.h"

class MoveResponse;
class StatusResponse;
class PlayerStatusResponse;
class GameStateResponse;
class NPCResponse;

class ResponseVisitor {
public:
    virtual void visit(const MoveResponse& response) = 0;
    virtual void visit(const StatusResponse& response) = 0;
    virtual void visit(const PlayerStatusResponse& response) = 0;
    virtual void visit(const GameStateResponse& response) = 0;
    virtual void visit(const NPCResponse& response) = 0;
    virtual void visit(const OpenChatResponse& response) = 0;

    virtual ~ResponseVisitor() = default;
};

#endif
