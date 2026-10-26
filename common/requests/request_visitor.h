#ifndef REQUEST_VISITOR_H
#define REQUEST_VISITOR_H


class MoveRequest;
class JoinRequest;
class CreateRequest;


class IRequestVisitor {
public:
    virtual ~IRequestVisitor() = default;
    virtual void visit(const CreateRequest& request) = 0;
    virtual void visit(const JoinRequest& request) = 0;
    virtual void visit(const MoveRequest& request) = 0;
};

#endif
