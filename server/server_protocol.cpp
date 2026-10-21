#include "server_protocol.h"

#include <string>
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
    const auto username_len = receive_uint16();
    const auto username = receive_string(username_len);
    const auto party_name_len = receive_uint16();
    const auto party_name = receive_string(party_name_len);

    return CreateRequest(party_name, username);
}

Request ServerProtocol::recv_move() {

    const uint16_t username_len = receive_uint16();
    const std::string username = receive_string(username_len);
    const auto offset_x = receive_uint8();
    const auto offset_y = receive_uint8();

    return MoveRequest(username, offset_x, offset_y);
}

Request ServerProtocol::recv_join() {
    const auto username_len = receive_uint16();
    std::string username = receive_string(username_len);
    const auto party_name_len = receive_uint16();
    std::string party_name = receive_string(party_name_len);


    return JoinRequest(std::move(party_name), std::move(username));
}
