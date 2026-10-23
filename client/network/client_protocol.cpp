#include "client_protocol.h"

#include <stdexcept>
#include <string>
#include <utility>
#include <variant>

ClientProtocol::ClientProtocol(Socket&& socket): Protocol(std::move(socket)) {}


void ClientProtocol::send_msg(const Request& request) {
    std::visit(
            [this](const auto& cmd) {
                using T = std::decay_t<decltype(cmd)>;

                if constexpr (std::is_same_v<T, CreateRequest>) {
                    send_create_game(cmd);
                } else if constexpr (std::is_same_v<T, JoinRequest>) {
                    send_join_game(cmd);
                } else if constexpr (std::is_same_v<T, MoveRequest>) {
                    send_move(cmd);
                } else {
                    throw std::invalid_argument("Invalid Command");
                }
            },
            request);
}


Response ClientProtocol::recv_msg() {
    const Opcode opcode = recv_opcode();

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

// CREATE: <opcode> <username_len> <username> <party_name_len> <party_name>
void ClientProtocol::send_create_game(const CreateRequest& request) {
    send_opcode(Opcode::CREATE);

    send_uint16(static_cast<uint16_t>(request.username.size()));
    send_string(request.username);

    send_uint16(static_cast<uint16_t>(request.party_name.size()));
    send_string(request.party_name);
}


// JOIN: <opcode> <username_len> <username> <party_name_len> <party_name>
void ClientProtocol::send_join_game(const JoinRequest& request) {
    send_opcode(Opcode::JOIN);

    send_uint16(request.username.size());
    send_string(request.username);

    send_uint16(static_cast<uint16_t>(request.party_name.size()));
    send_string(request.party_name);
}


// MOVE: <opcode> <username_len> <username > <offset_x> <offset_y>
void ClientProtocol::send_move(const MoveRequest& request) {
    send_opcode(Opcode::MOVE);

    send_uint16(request.username.size());
    send_string(request.username);
    send_uint8(request.offset_x);
    send_uint8(request.offset_y);
}


// responses del servidor al cliente

Response ClientProtocol::receive_create_game() {
    uint8_t status = recv_uint8();

    return CreateResponse{status};
}


Response ClientProtocol::receive_join_game() {
    uint8_t status = recv_uint8();
    return JoinResponse{status};
}


Response ClientProtocol::receive_move() {
    uint16_t user_len = recv_uint16();
    std::string username = recv_string(user_len);
    uint8_t x = recv_uint8();
    uint8_t y = recv_uint8();
    return MoveResponse{username, static_cast<int8_t>(x), static_cast<int8_t>(y)};
}
