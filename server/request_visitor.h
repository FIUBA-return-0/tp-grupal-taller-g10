#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H
#include <memory>

#include "../common/types_temp.h"
#include "common/queues_types.h"

class MoveRequest;
class JoinRequest;
class CreateRequest;

class RequestVisitor {
public:
    virtual void visit(const CreateRequest& request) = 0;
    virtual void visit(const JoinRequest& request) = 0;
    virtual void visit(const MoveRequest& request) = 0;
    virtual ~RequestVisitor() = default;
};

#endif
