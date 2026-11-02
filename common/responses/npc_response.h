#ifndef NPC_RESPONSE_H
#define NPC_RESPONSE_H

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../../common/protocol.h"
#include "../opcodes.h"
#include "../parseable.h"
#include "client/network/response_visitor.h"
#include "common/types_temp.h"
#include "common/utils/buffer_constructor.h"

#include "response.h"

class NPCResponse: public IResponse, public IParseable {
private:
    std::string name;
    position_t position;

public:
    explicit NPCResponse(std::string name, position_t position);

    static std::shared_ptr<NPCResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;

    const std::string& getName() const;

    position_t getPosition();

    void accept(ResponseVisitor& visitor) const override;
};

#endif
