#include "move_request.h"

#include <memory>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"
MoveRequest::MoveRequest(std::string& username, const int16_t offset_x, const int16_t offset_y) {
    this->opcode = 3;  // O el numero que corresponda a MOVE en tu enum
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

std::shared_ptr<MoveRequest> MoveRequest::from_protocol(Protocol& proto) {
    auto username = proto.recv_string();
    auto offset_x = proto.recv_int16();
    auto offset_y = proto.recv_int16();

    return std::make_shared<MoveRequest>(username, offset_x, offset_y);
}
