#ifndef REQUEST_H
#define REQUEST_H

class RequestVisitor;

class IRequest {
public:
    virtual ~IRequest() = default;
    virtual void accept(RequestVisitor& visitor) const = 0;
};

#endif
