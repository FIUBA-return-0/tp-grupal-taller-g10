#ifndef STATE_H
#define STATE_H
#include <memory>

#include "common/requests/request.h"

class ClientHandler;

class State {
public:
    virtual ~State() = default;
    virtual std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req) = 0;
};

#endif
