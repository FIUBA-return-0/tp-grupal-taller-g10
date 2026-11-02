#ifndef NPC_RESPONSE_H
#define NPC_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "../../common/protocol.h"
#include "../parseable.h"
#include "common/types_temp.h"

class NPCResponse: public IParseable {
public:
    explicit NPCResponse(std::string name, position_t position);
    static std::shared_ptr<NPCResponse> fromProtocol(Protocol& protocol);
    std::vector<char> parse() override;
    const std::string& getName() const;
    position_t getPosition();

private:
    std::string name;
    position_t position;
};

#endif
