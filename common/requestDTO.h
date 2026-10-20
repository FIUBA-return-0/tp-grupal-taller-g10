#ifndef REQUEST_DTO_H
#define REQUEST_DTO_H

#include <cstdint>
#include <string>
#include <variant>

struct CreateCmd {
    std::string party_name;
    std::string player_name;
};

struct JoinCmd {
    uint16_t party_id;
    uint8_t player_id;
    std::string player_name;
};

struct MoveCmd {
    uint16_t party_id;
    uint8_t player_id;

    // todo tipo direccion/coordenada algo asi para definir direcciones
    int8_t offset_x;
    int8_t offset_y;
};

using ClientRequest = std::variant<CreateCmd, JoinCmd, MoveCmd>;

#endif
