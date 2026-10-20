#include "server_protocol.h"

#include <stdexcept>
#include <string>
#include <utility>

#include "../common/command_dto.h"

ServerProtocol::ServerProtocol(Socket skt): Protocol(std::move(skt)) {}

CommandDTO ServerProtocol::recv_req() {
    uint8_t opcode = read_byte();
    switch (opcode) {
        case 0: {
            uint16_t party_id = read_uint16();
            uint8_t player_id = read_byte();
            int8_t offset_x = static_cast<int8_t>(read_byte());
            int8_t offset_y = static_cast<int8_t>(read_byte());
            return MoveDTO{party_id, player_id, offset_x, offset_y};
        }
        case 1: {
            uint16_t player_name_size = read_uint16();
            auto aux_player_name = read_variable_len(player_name_size);
            std::string player_name(aux_player_name.begin(), aux_player_name.end());
            uint16_t party_name_size = read_uint16();
            auto aux_party_name = read_variable_len(party_name_size);
            std::string party_name(aux_party_name.begin(), aux_party_name.end());
            return CreateDTO{std::move(party_name), std::move(player_name)};
        }
        case 2: {
            uint16_t party_id = read_uint16();
            uint8_t player_id = read_byte();
            uint16_t player_name_size = read_uint16();
            auto aux_player_name = read_variable_len(player_name_size);
            std::string player_name(aux_player_name.begin(), aux_player_name.end());
            return JoinDTO{party_id, player_id, std::move(player_name)};
        }
        default:
            throw std::runtime_error("Opcode desconocido");
    }
}

void ServerProtocol::send_res(uint8_t msg) { send_byte(msg); }
