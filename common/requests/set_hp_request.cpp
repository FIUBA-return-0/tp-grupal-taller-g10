#include "set_hp_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

SetHPRequest::SetHPRequest(const std::string& username, int16_t additional_hp):
        username(username), additional_hp(additional_hp) {}

void SetHPRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> SetHPRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::SET_HP);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(additional_hp);
    return buff.getBuffer();
}

std::shared_ptr<SetHPRequest> SetHPRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto additional_hp = protocol.readInt16();
    return std::make_shared<SetHPRequest>(username, additional_hp);
}
