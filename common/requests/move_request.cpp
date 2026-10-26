#include "move_request.h"

#include <memory>
#include <utility>
#include <vector>

#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

#include "request_visitor.h"

MoveRequest::MoveRequest(std::string username, int16_t offset_x, int16_t offset_y):
        MoveMessage(std::move(username), offset_x, offset_y) {}


int16_t MoveRequest::offset_x() const { return x; }

int16_t MoveRequest::offset_y() const { return y; }

std::shared_ptr<MoveRequest> MoveRequest::from_protocol(Protocol& proto) {
    auto username = proto.read_string();
    auto offset_x = proto.read_int16();
    auto offset_y = proto.read_int16();

    return std::make_shared<MoveRequest>(std::move(username), offset_x, offset_y);
}
void MoveRequest::visit(IRequestVisitor& visitor) const { visitor.accept(*this); }
