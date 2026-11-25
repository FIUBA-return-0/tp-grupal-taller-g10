#include "gift_answer_request.h"

#include <utility>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"
#include "server/visitors/request_visitor.h"

// formato: opcode | len u16 | username | accepted u8
GiftAnswerRequest::GiftAnswerRequest(std::string username, const bool accepted):
        username(std::move(username)), accepted(accepted) {}

void GiftAnswerRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> GiftAnswerRequest::parse() {
    auto buff = BufferConstructor(4 + username.size());
    buff.writeByte(Opcode::GIFT_ANSWER);
    buff.writeInt16(static_cast<int16_t>(username.size()));
    buff.writeString(username);
    buff.writeByte(accepted ? 1 : 0);
    return buff.getBuffer();
}

std::shared_ptr<GiftAnswerRequest> GiftAnswerRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const bool accepted = protocol.readByte() != 0;
    return std::make_shared<GiftAnswerRequest>(std::move(username), accepted);
}
