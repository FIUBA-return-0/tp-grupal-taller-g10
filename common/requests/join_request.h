#ifndef JOIN_REQUEST_H
#define JOIN_REQUEST_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "common/parseable.h"
#include "common/protocol.h"
class JoinRequest: public IParseable {
public:
    uint8_t opcode;
    std::string party_name;
    std::string username;

    JoinRequest(std::string& party_name, std::string& username);
    std::vector<char> parse() override;
    static std::shared_ptr<JoinRequest> from_protocol(Protocol& protocol);
};

#endif
