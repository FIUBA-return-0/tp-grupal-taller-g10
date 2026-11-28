#include "kick_response.h"

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

std::vector<char> KickResponse::parse() {
    auto buff = BufferConstructor(1);

    buff.writeByte(KICK);

    return buff.getBuffer();
}
