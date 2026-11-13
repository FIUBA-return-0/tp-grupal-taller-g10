#include "status_response.h"

StatusResponse::StatusResponse(const Opcode op, const uint8_t status, const std::string& message):
        op(op), status(status), message(message) {}

std::vector<char> StatusResponse::parse() {
    // no se si vale la pena llamar al buffer constructor por un solo byte ....
    auto buff = BufferConstructor(2);
    buff.writeByte(op);
    buff.writeByte(status);
    buff.writeInt16(message.size());
    buff.writeString(message);
    return buff.getBuffer();
}

uint8_t StatusResponse::getStatus() const { return status; }

Opcode StatusResponse::getOpcode() const { return op; }

const std::string& StatusResponse::getMessage() const { return message; }

std::shared_ptr<StatusResponse> StatusResponse::fromProtocol(Protocol& protocol, const Opcode op) {
    const auto status = static_cast<uint8_t>(protocol.readByte());
    const auto message = protocol.readString();
    return std::make_shared<StatusResponse>(op, status, message);
}

void StatusResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
