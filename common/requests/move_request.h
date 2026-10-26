#ifndef MOVE_REQUEST_H
#define MOVE_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/messages/move_message.h"
#include "common/protocol.h"

#include "request.h"
class MoveRequest: public IRequest, public MoveMessage {
public:
    int16_t offset_x() const;
    int16_t offset_y() const;
    MoveRequest(std::string username, int16_t offset_x, int16_t offset_y);


    void visit(IRequestVisitor& visitor) const override;
    static std::shared_ptr<MoveRequest> from_protocol(Protocol& proto);
};

#endif
