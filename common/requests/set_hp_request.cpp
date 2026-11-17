#include "set_hp_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

SetHPRequest::SetHPRequest(const std::string& username, int16_t new_hp):
        username(username), new_hp(new_hp) {}

void SetHPRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> SetHPRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::SET_HP);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(new_hp);
    return buff.getBuffer();
}

std::shared_ptr<SetHPRequest> SetHPRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto new_hp = protocol.readInt16();
    return std::make_shared<SetHPRequest>(username, new_hp);
}
