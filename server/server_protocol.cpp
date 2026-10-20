#include "server_protocol.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "../common/command_dto.h"

ServerProtocol::ServerProtocol(Socket skt): Protocol(std::move(skt)) {}

std::shared_ptr<CommandDTO> ServerProtocol::recv_req() {
    uint8_t opcode = read_byte();
    switch (opcode) {
        case 0: {
            uint16_t party_id = read_uint16();
            uint8_t player_id = read_byte();
            int8_t offset_x = static_cast<int8_t>(read_byte());
            int8_t offset_y = static_cast<int8_t>(read_byte());
            auto move = std::make_shared<MoveDTO>();
            move->party_id = party_id;
            move->player_id = player_id;
            move->offset_x = offset_x;
            move->offset_y = offset_y;
            return move;
        }
        case 1: {
            uint16_t player_name_size = read_uint16();
            auto aux_player_name = read_variable_len(player_name_size);
            std::string player_name(aux_player_name.begin(), aux_player_name.end());
            uint16_t party_name_size = read_uint16();
            auto aux_party_name = read_variable_len(party_name_size);
            std::string party_name(aux_party_name.begin(), aux_party_name.end());
            auto create = std::make_shared<CreateDTO>();
            create->party_name = std::move(party_name);
            create->player_name = std::move(player_name);
            return create;
        }
        case 2: {
            uint16_t party_id = read_uint16();
            uint8_t player_id = read_byte();
            uint16_t player_name_size = read_uint16();
            auto aux_player_name = read_variable_len(player_name_size);
            std::string player_name(aux_player_name.begin(), aux_player_name.end());
            auto join = std::make_shared<JoinDTO>();
            join->party_id = party_id;
            join->player_id = player_id;
            join->player_name = std::move(player_name);
            return join;
        }
        default:
            throw std::runtime_error("Opcode desconocido");
    }
}

void ServerProtocol::send_res(uint8_t msg) { send_byte(msg); }
