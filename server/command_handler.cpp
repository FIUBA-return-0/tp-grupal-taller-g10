#include "command_handler.h"

#include <string>

#include "common/responseDTO.h"

#include "party.h"

Response CommandHandler::handle_move(const MoveRequest& req, Party& party) {
    auto [x, y] = party.move(req);
    return MoveResponse(x, y);
}


//! necedito complitar esto, no me da la cabea
Response CommandHandler::handle_command(const Request& req, Party& party) {
    return std::visit(
            [&party](const auto& dto) -> Response {
                using T = std::decay_t<decltype(dto)>;

                if constexpr (std::is_same_v<T, MoveRequest>) {
                    return handle_move(dto, party);
                } else {
                    throw std::invalid_argument("invalid arguments");
                }
            },
            req);
}
