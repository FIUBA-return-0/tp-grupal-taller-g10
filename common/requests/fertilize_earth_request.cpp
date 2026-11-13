#include "fertilize_earth_request.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

FertilizeEarthRequest::FertilizeEarthRequest(int16_t x, int16_t y): x(x), y(y) {}

std::vector<char> FertilizeEarthRequest::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::FERTILIZE_EARTH);
    buff.writeInt16(x);
    buff.writeInt16(y);

    return buff.getBuffer();
}

std::shared_ptr<FertilizeEarthRequest> FertilizeEarthRequest::fromProtocol(Protocol& protocol) {
    auto x = protocol.readInt16();
    auto y = protocol.readInt16();
    return std::make_shared<FertilizeEarthRequest>(x, y);
}

void FertilizeEarthRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
