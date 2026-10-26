#include "move_message.h"

#include <string>
#include <utility>
#include <vector>

#include "common/opcodes.h"
#include "common/utils/buffer_constructor.h"

MoveMessage::MoveMessage(std::string username, const int16_t x, const int16_t y):
        username(std::move(username)) {
    this->x = x;
    this->y = y;
}

std::vector<char> MoveMessage::parse() {
    auto buff = BufferConstructor(7);
    buff.write_byte(Opcode::MOVE);
    buff.write_int16(username.size());
    buff.write_string(username);
    buff.write_int16(x);
    buff.write_int16(y);

    return buff.get_buffer();
}
