#include "client_protocol.h"

#include <utility>
#include <vector>

#include "../common/utils/command_parser.h"

ClientProtocol::ClientProtocol(Socket skt): Protocol(std::move(skt)) {}

void ClientProtocol::send_req(const CommandDTO& msg) {
    std::vector<char> data;
    switch (msg.get_type()) {
        case CommandType::MOVE: {
            const auto& move = static_cast<const MoveDTO&>(msg);
            data = CommandParser::parse_move(0, move.party_id, move.player_id, move.offset_x,
                                             move.offset_y);
            break;
        }
        case CommandType::CREATE: {
            const auto& create = static_cast<const CreateDTO&>(msg);
            data = CommandParser::parse_create(1, create.party_name, create.player_name);
            break;
        }
        case CommandType::JOIN: {
            const auto& join = static_cast<const JoinDTO&>(msg);
            data = CommandParser::parse_join(2, join.party_id, join.player_id, join.player_name);
            break;
        }
    }
    send_bytes(data);
}

uint8_t ClientProtocol::recv_res() { return read_byte(); }
