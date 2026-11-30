#ifndef STATE_H
#define STATE_H
#include <memory>

#include "common/requests/request.h"

class ClientHandler;

class State {
public:
    State() = default;
    State(const State&) = delete;
    State& operator=(const State&) = delete;
    virtual ~State() = default;
    virtual std::unique_ptr<State> handleRequest(std::shared_ptr<IRequest> req) = 0;
};

#endif
