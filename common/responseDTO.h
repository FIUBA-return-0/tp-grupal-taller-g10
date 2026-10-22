#ifndef RESPONSE_DTO_H
#define RESPONSE_DTO_H

#include <string>
#include <variant>

struct CreateResponse {
    uint8_t status{0};
};

struct JoinResponse {
    uint8_t status{0};
};

struct MoveResponse {
    std::string username;
    int8_t x{0};
    int8_t y{0};
};

using Response = std::variant<CreateResponse, JoinResponse, MoveResponse>;

#endif
