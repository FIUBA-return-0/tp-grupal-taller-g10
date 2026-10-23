#ifndef JOIN_REQUEST_H
#define JOIN_REQUEST_H

#include <cstdint>
#include <string>
#include <vector>

#include "common/parseable.h"

class JoinRequest: public IParseable {
public:
    uint8_t opcode;
    std::string party_name;
    std::string username;

    JoinRequest(const std::string& party_name, const std::string& username);
    std::vector<char> parse() override;
};

#endif
