#ifndef REQUEST_DTO_H
#define REQUEST_DTO_H

#include <cstdint>
#include <string>
#include <variant>

struct CreateRequest {
    std::string party_name{0};
    std::string player_name{0};
};

struct JoinRequest {
    uint16_t party_id{0};
    uint8_t player_id{0};
    std::string player_name{0};
};

struct MoveRequest {
    uint16_t party_id{0};
    uint8_t player_id{0};

    // todo tipo direccion/coordenada algo asi para definir direcciones
    int8_t offset_x{0};
    int8_t offset_y{0};
};

using Request = std::variant<CreateRequest, JoinRequest, MoveRequest>;

#endif
