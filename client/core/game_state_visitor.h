#ifndef GAME_STATE_VISITOR_H
#define GAME_STATE_VISITOR_H

#include <string>

#include "../../common/responses/game_state_response.h"
#include "../../common/responses/move_response.h"
#include "../../common/responses/npc_response.h"
#include "../../common/responses/player_status_response.h"
#include "../../common/responses/status_response.h"
#include "../core/game_state.h"
#include "../network/response_visitor.h"

class GameStateVisitor: public ResponseVisitor {
private:
    GameState& game_state;

    void updatePlayerPosition(const std::string& username, int16_t x, int16_t y);

public:
    explicit GameStateVisitor(GameState& game_state);

    void visit(const PlayerStatusResponse& response) override;
    void visit(const MoveResponse& response) override;
    void visit(const StatusResponse& response) override;
    void visit(const GameStateResponse& response) override;
    void visit(const NPCResponse& response) override;
    void visit(const OpenChatResponse& response) override;
};

#endif
