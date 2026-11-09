#include "move_request.h"

#include <memory>
#include <utility>
#include <vector>

#include "../../server/visitors/request_visitor.h"
#include "../opcodes.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

MoveRequest::MoveRequest(std::string username, int16_t offset_x, int16_t offset_y):
        MoveMessage(std::move(username), offset_x, offset_y, Opcode::MOVE) {}


int16_t MoveRequest::offsetX() const { return x; }

int16_t MoveRequest::offsetY() const { return y; }

std::shared_ptr<MoveRequest> MoveRequest::fromProtocol(Protocol& proto) {
    auto username = proto.readString();
    auto offset_x = proto.readInt16();
    auto offset_y = proto.readInt16();

    return std::make_shared<MoveRequest>(std::move(username), offset_x, offset_y);
}
void MoveRequest::accept(RequestVisitor& visitor) const { visitor.visit(*this); }
