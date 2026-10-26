#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H


class MoveRequest;
struct JoinRequest;
struct CreateRequest;


class IRequestVisitor {
public:
    virtual ~IRequestVisitor() = default;
    virtual void accept(const CreateRequest& request) = 0;
    virtual void accept(const JoinRequest& request) = 0;
    virtual void accept(const MoveRequest& request) = 0;
};

#endif
