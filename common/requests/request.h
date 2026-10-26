#ifndef REQUEST_H
#define REQUEST_H
#include "request_visitor.h"

class IRequest {
public:
    virtual ~IRequest() = default;
    virtual void accept(IRequestVisitor& visitor) const = 0;
};

#endif
