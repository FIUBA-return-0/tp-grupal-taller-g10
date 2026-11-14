
#include "milk_cow_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

MilkCowRequest::MilkCowRequest(position_t pos, const std::string& username):
        pos(pos), username(username) {}

std::vector<char> MilkCowRequest::parse() {
    auto buff = BufferConstructor(7 + username.size());

    buff.writeByte(Opcode::MILK_COW);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(pos.x);
    buff.writeInt16(pos.y);

    return buff.getBuffer();
}

std::shared_ptr<MilkCowRequest> MilkCowRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    position_t pos = position_t{x, y};

    return std::make_shared<MilkCowRequest>(pos, username);
}

void MilkCowRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
