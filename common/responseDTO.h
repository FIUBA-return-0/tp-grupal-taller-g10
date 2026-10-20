#ifndef RESPONSE_DTO_H
#define RESPONSE_DTO_H

#include <cstdint>
#include <variant>

struct CreateResponse {
    uint8_t status{0};
    uint16_t party_id{0};
};

struct JoinResponse {
    uint8_t status{0};
};

struct MoveResponse {
    int8_t x{0};
    int8_t y{0};
};

using ServerResponse = std::variant<CreateResponse, JoinResponse, MoveResponse>;

#endif
