#include "status_response.h"

StatusResponse::StatusResponse(const Opcode op, const uint8_t status): op(op), status(status) {}

std::vector<char> StatusResponse::parse() {
    // no se si vale la pena llamar al buffer constructor por un solo byte ....
    auto buff = BufferConstructor(2);
    buff.writeByte(op);
    buff.writeByte(status);
    return buff.getBuffer();
}

uint8_t StatusResponse::getStatus() const { return status; }

std::shared_ptr<StatusResponse> StatusResponse::fromProtocol(Protocol& protocol, const Opcode op) {
    const auto status = static_cast<uint8_t>(protocol.readByte());
    return std::make_shared<StatusResponse>(op, status);
}

void StatusResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
