#ifndef RESPONSE_DTO_H
#define RESPONSE_DTO_H

#include <cstdint>
#include <variant>

struct CreateResponse {
    uint8_t status;
    uint16_t party_id;
};

struct JoinResponse {
    uint8_t status;
};

struct MoveResponse {
    int8_t x;
    int8_t y;
};

using ServerResponse = std::variant<CreateResponse, JoinResponse, MoveResponse>;

#endif
