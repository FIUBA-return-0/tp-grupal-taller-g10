#ifndef GAME_STATE_VISITOR_H
#define GAME_STATE_VISITOR_H

#include <cstdint>
#include <string>

#include "../../common/npc_type.h"
#include "../../common/responses/action_response.h"
#include "../../common/responses/crop_change_response.h"
#include "../../common/responses/empty_crop_response.h"
#include "../../common/responses/game_state_response.h"
#include "../../common/responses/get_map_response.h"
#include "../../common/responses/move_response.h"
#include "../../common/responses/new_tile_response.h"
#include "../../common/responses/npc_response.h"
#include "../../common/responses/party_response.h"
#include "../../common/responses/player_status_response.h"
#include "../../common/responses/status_response.h"
#include "../core/game_state.h"
#include "../network/response_visitor.h"

class GameStateVisitor: public ResponseVisitor {
private:
    GameState& game_state;

public:
    explicit GameStateVisitor(GameState& game_state);

    using ResponseVisitor::visit;
    void visit(const PlayerStatusResponse& response) override;
    void visit(const MoveResponse& response) override;
    void visit(const StatusResponse& response) override;
    void visit(const GameStateResponse& response) override;
    void visit(const NPCResponse& response) override;
    void visit(const NewTileResponse&) override;
    void visit(const CropChangeResponse&) override;
    void visit(const EmptyCropResponse&) override;
    void visit(const ActionResponse&) override;
    void visit(const PartyResponse&) override;
    void visit(const GetMapResponse&) override;
};

#endif
