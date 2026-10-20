#include "client_protocol.h"

#include <stdexcept>
#include <utility>
#include <variant>

ClientProtocol::ClientProtocol(Socket&& socket): Protocol(std::move(socket)) {}


void ClientProtocol::send_request(const ClientRequest& request) {
    std::visit(
            [this](const auto& cmd) {
                using T = std::decay_t<decltype(cmd)>;

                if constexpr (std::is_same_v<T, CreateCmd>) {
                    send_create_game(cmd);
                } else if constexpr (std::is_same_v<T, JoinCmd>) {
                    send_join_game(cmd);
                } else if constexpr (std::is_same_v<T, MoveCmd>) {
                    send_move(cmd);
                } else {
                    throw std::invalid_argument("Invalid Command");
                }
            },
            request);
}


ServerResponse ClientProtocol::receive_response() {
    const Opcode opcode = receive_opcode();

    switch (opcode) {
        case Opcode::CREATE:
            return receive_create_game();
        case Opcode::JOIN:
            return receive_join_game();
        case Opcode::MOVE:
            return receive_move();
        default:
            throw std::invalid_argument("Error");
    }
}


// requests del cliente al servidor

// CREATE: <opcode> <party_name_len> <party_name> <player_name_len> <player_name>
void ClientProtocol::send_create_game(const CreateCmd& request) {
    send_opcode(Opcode::CREATE);

    send_uint16(static_cast<uint16_t>(request.party_name.size()));
    send_string(request.party_name);

    send_uint16(static_cast<uint16_t>(request.player_name.size()));
    send_string(request.player_name);
}


// JOIN: <opcode> <party_id> <player_id> <player_name_len> <player_name>
void ClientProtocol::send_join_game(const JoinCmd& request) {
    send_opcode(Opcode::JOIN);

    send_uint16(request.party_id);
    send_uint8(request.player_id);

    send_uint16(static_cast<uint16_t>(request.player_name.size()));
    send_string(request.player_name);
}


// MOVE: <opcode> <party_id> <player_id> <offset_x> <offset_y>
void ClientProtocol::send_move(const MoveCmd& request) {
    send_opcode(Opcode::MOVE);

    send_uint16(request.party_id);
    send_uint8(request.player_id);
    send_uint8(request.offset_x);
    send_uint8(request.offset_y);
}


// responses del servidor al cliente

ServerResponse ClientProtocol::receive_create_game() {
    uint8_t status = receive_uint8();
    uint16_t party_id = receive_uint16();
    return CreateResponse{status, party_id};
}


ServerResponse ClientProtocol::receive_join_game() {
    uint8_t status = receive_uint8();
    return JoinResponse{status};
}


ServerResponse ClientProtocol::receive_move() {
    uint8_t x = receive_uint8();
    uint8_t y = receive_uint8();
    return MoveResponse{static_cast<int8_t>(x), static_cast<int8_t>(y)};
}
