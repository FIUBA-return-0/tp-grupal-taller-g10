#include "kick_response.h"

#include "client/network/response_visitor.h"
#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

std::vector<char> KickResponse::parse() {
    auto buff = BufferConstructor(1);
    buff.writeByte(Opcode::KICK);
    return buff.getBuffer();
}

void KickResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
