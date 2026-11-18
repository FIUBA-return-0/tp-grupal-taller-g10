#include "modify_gold_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

ModifyGoldRequest::ModifyGoldRequest(const std::string& username, int16_t additional_gold):
        username(username), additional_gold(additional_gold) {}

void ModifyGoldRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> ModifyGoldRequest::parse() {
    auto buff = BufferConstructor(3);
    buff.writeByte(Opcode::MODIFY_GOLD);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(additional_gold);
    return buff.getBuffer();
}

std::shared_ptr<ModifyGoldRequest> ModifyGoldRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto additional_gold = protocol.readInt16();
    return std::make_shared<ModifyGoldRequest>(username, additional_gold);
}
