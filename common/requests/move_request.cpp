#include "move_request.h"

#include <utility>
#include <vector>

#include "common/utils/buffer_constructor.h"

MoveRequest::MoveRequest(const std::string& username, int16_t offset_x, int16_t offset_y) {
    this->opcode = 3;  // O el número que corresponda a MOVE en tu enum
    this->username = std::move(username);
    this->offset_x = offset_x;
    this->offset_y = offset_y;
}

std::vector<char> MoveRequest::parse() {
    auto buff = BufferConstructor(7);
    buff.write_byte(opcode);
    buff.write_uint16(username.size());
    buff.write_string(username);
    buff.write_uint16(offset_x);
    buff.write_uint16(offset_y);
    return buff.get_buffer();
}
