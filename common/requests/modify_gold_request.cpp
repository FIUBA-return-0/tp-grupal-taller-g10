#include "modify_gold_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

ModifyGoldRequest::ModifyGoldRequest(int16_t additional_gold): additional_gold(additional_gold) {}

void ModifyGoldRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }

std::vector<char> ModifyGoldRequest::parse() {
    auto buff = BufferConstructor(2);
    buff.writeByte(Opcode::MODIFY_GOLD);
    return buff.getBuffer();
}

std::shared_ptr<ModifyGoldRequest> ModifyGoldRequest::fromProtocol(Protocol& protocol) {
    auto additional_gold = protocol.readInt16();
    return std::make_shared<ModifyGoldRequest>();
}
