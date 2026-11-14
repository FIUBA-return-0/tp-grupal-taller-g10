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
#include "common/npc_type.h"
#include "common/types_temp.h"
#include "common/utils/buffer_constructor.h"

#include "response.h"

class NPCResponse: public IResponse, public IParseable {
private:
    NPCType type;
    position_t position;

public:
    explicit NPCResponse(NPCType type, position_t position);

    static std::shared_ptr<NPCResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;

    NPCType getType() const;

    position_t getPosition() const;

    void accept(ResponseVisitor& visitor) const override;
};

#endif
