#include "server_protocol.h"

#include <utility>

ServerProtocol::ServerProtocol(Socket skt): Protocol(std::move(skt)) {}

void ServerProtocol::send_res(const Response& res) {
    std::visit(
            [this](auto&& dto) {
                using T = std::decay_t<decltype(dto)>;
                if constexpr (std::is_same_v<T, MoveResponse>) {
                    send_move(dto);
                } else if constexpr (std::is_same_v<T, JoinResponse>) {
                    send_join(dto);
                } else if constexpr (std::is_same_v<T, CreateResponse>) {
                    send_create(dto);
                } else {
                    throw std::invalid_argument("Could not send");
                }
            },
            res);
}

Request ServerProtocol::recv_req() {

    switch (receive_opcode()) {
        case Opcode::CREATE:
            return recv_create();
        case Opcode::MOVE:
            return recv_move();
        case Opcode::JOIN:
            return recv_join();
        default:
            throw std::invalid_argument("Invalid Command");
    }
}


void ServerProtocol::send_move(const MoveResponse& res) {
    send_opcode(Opcode::MOVE);
    send_uint8(res.x);
    send_uint8(res.y);
}

void ServerProtocol::send_create(const CreateResponse& res) {
    send_opcode(Opcode::CREATE);
    send_uint8(res.status);
}

void ServerProtocol::send_join(const JoinResponse& res) {
    send_opcode(Opcode::JOIN);
    send_uint8(res.status);
}

Request ServerProtocol::recv_create() {
    const auto party_name_len = receive_uint16();
    const auto party_name = receive_string(party_name_len);
    const auto player_name_len = receive_uint16();
    const auto player_name = receive_string(player_name_len);

    return CreateRequest(party_name, player_name);
}

Request ServerProtocol::recv_move() {
    const auto party_id = receive_uint16();
    const auto player_id = receive_uint8();
    const auto offset_x = receive_uint8();
    const auto offset_y = receive_uint8();

    return MoveRequest(party_id, player_id, offset_x, offset_y);
}

Request ServerProtocol::recv_join() {
    const auto party_id = receive_uint16();
    const auto player_id = receive_uint8();
    const auto player_name_len = receive_uint16();

    const auto player_name = receive_string(player_name_len);
    return JoinRequest(party_id, player_id, player_name);
}
