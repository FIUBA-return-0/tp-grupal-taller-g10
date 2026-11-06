#include "move_message.h"

#include <string>
#include <utility>
#include <vector>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

MoveMessage::MoveMessage(std::string username, const int16_t x, const int16_t y, int opcode):
        username(std::move(username)) {
    this->x = x;
    this->y = y;
    this->op = static_cast<Opcode>(opcode);
}

std::vector<char> MoveMessage::parse() {
    auto buff = BufferConstructor(7);
    buff.writeByte(Opcode::MOVE);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(x);
    buff.writeInt16(y);

    return buff.getBuffer();
}

const std::string& MoveMessage::getUsername() const { return username; }
