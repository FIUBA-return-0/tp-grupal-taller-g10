#include "fertilize_earth_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

FertilizeEarthRequest::FertilizeEarthRequest(int16_t x, int16_t y, const std::string& username):
        x(x), y(y), username(username) {}

std::vector<char> FertilizeEarthRequest::parse() {
    auto buff = BufferConstructor(7 + username.size());
    buff.writeByte(Opcode::FERTILIZE_EARTH);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(x);
    buff.writeInt16(y);

    return buff.getBuffer();
}

std::shared_ptr<FertilizeEarthRequest> FertilizeEarthRequest::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    return std::make_shared<FertilizeEarthRequest>(x, y, username);
}

void FertilizeEarthRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
