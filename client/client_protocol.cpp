#include "client_protocol.h"

#include <utility>
#include <variant>
#include <vector>

#include "../common/utils/command_parser.h"

ClientProtocol::ClientProtocol(Socket skt): Protocol(std::move(skt)) {}

void ClientProtocol::send_req(const CommandDTO& msg) {
    std::vector<char> data;
    if (std::holds_alternative<MoveDTO>(msg)) {
        const auto& move = std::get<MoveDTO>(msg);
        data = CommandParser::parse_move(0, move.party_id, move.player_id, move.offset_x,
                                         move.offset_y);
    } else if (std::holds_alternative<CreateDTO>(msg)) {
        const auto& create = std::get<CreateDTO>(msg);
        data = CommandParser::parse_create(1, create.party_name, create.player_name);
    } else if (std::holds_alternative<JoinDTO>(msg)) {
        const auto& join = std::get<JoinDTO>(msg);
        data = CommandParser::parse_join(2, join.party_id, join.player_id, join.player_name);
    }
    send_bytes(data);
}

uint8_t ClientProtocol::recv_res() { return read_byte(); }
