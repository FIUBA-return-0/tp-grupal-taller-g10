#include "server_protocol.h"

#include <utility>

ServerProtocol::ServerProtocol(Socket skt): Protocol(std::move(skt)) {}

void ServerProtocol::send_res(const ServerResponse& res) {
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
