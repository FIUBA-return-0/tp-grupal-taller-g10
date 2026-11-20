#ifndef CHEST_CLOSE_REQUEST_H
#define CHEST_CLOSE_REQUEST_H

#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"

#include "request.h"

// el jugador cerro la vista del cofre que tenia abierto
class ChestCloseRequest: public IRequest, public IParseable {
public:
    std::string username;

    explicit ChestCloseRequest(std::string username);

    void accept(RequestVisitor& visitor) const override;
    std::vector<char> parse() override;
    static std::shared_ptr<ChestCloseRequest> fromProtocol(Protocol& protocol);
};

#endif
