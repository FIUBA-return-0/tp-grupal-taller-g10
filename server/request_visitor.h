#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H
#include <memory>

#include "common/queues_types.h"
#include "entities/types_temp.h"

class MoveRequest;
class JoinRequest;
class CreateRequest;

class RequestVisitor {
public:
    virtual std::shared_ptr<RecvQueue> visit(const CreateRequest& request) = 0;
    virtual std::shared_ptr<RecvQueue> visit(const JoinRequest& request) = 0;
    virtual position_t visit(const MoveRequest& request) = 0;
    virtual ~RequestVisitor() = default;
};

#endif
