#include "move_response.h"

MoveResponse::MoveResponse(std::string username, const int16_t pos_x, const int16_t pos_y):
        MoveMessage(std::move(username), pos_x, pos_y, Opcode::MOVE) {}

std::shared_ptr<MoveResponse> MoveResponse::fromProtocol(Protocol& protocol) {

    auto username = protocol.readString();
    const int16_t pos_x = protocol.readInt16();
    const int16_t pos_y = protocol.readInt16();
    return std::make_shared<MoveResponse>(std::move(username), pos_x, pos_y);
}

int16_t MoveResponse::posX() const { return x; }

int16_t MoveResponse::posY() const { return y; }

std::string MoveResponse::getUsername() const { return username; }

void MoveResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
