#ifndef COMMAND_DTO_H
#define COMMAND_DTO_H

#include <cstdint>
#include <string>
#include <variant>

struct MoveDTO {
    uint16_t party_id{0};
    uint8_t player_id{0};
    int8_t offset_x{0};
    int8_t offset_y{0};
};

struct CreateDTO {
    std::string party_name{};
    std::string player_name{};
};

struct JoinDTO {
    uint16_t party_id{0};
    uint8_t player_id{0};
    std::string player_name{};
};

using CommandDTO = std::variant<MoveDTO, CreateDTO, JoinDTO>;

#endif
