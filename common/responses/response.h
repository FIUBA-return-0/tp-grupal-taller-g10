#ifndef RESPONSE_H
#define RESPONSE_H

class ResponseVisitor;

class IResponse {
public:
    virtual ~IResponse() = default;
    virtual void accept(ResponseVisitor& visitor) const = 0;
};

#endif
