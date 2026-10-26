#ifndef REQUEST_H
#define REQUEST_H
#include "../../server/request_visitor.h"

class IRequest {
public:
    virtual ~IRequest() = default;
    virtual void accept(RequestVisitor& visitor) const = 0;
};

#endif
