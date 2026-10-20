#ifndef COMMAND_DTO_H
#define COMMAND_DTO_H

#include <cstdint>
#include <string>

enum class CommandType : uint8_t { MOVE = 0, CREATE = 1, JOIN = 2 };

class CommandDTO {
public:
    virtual ~CommandDTO() = default;
    virtual CommandType get_type() const = 0;
};

struct MoveDTO: public CommandDTO {
    uint16_t party_id{0};
    uint8_t player_id{0};
    int8_t offset_x{0};
    int8_t offset_y{0};

    CommandType get_type() const override { return CommandType::MOVE; }
};

struct CreateDTO: public CommandDTO {
    std::string party_name{};
    std::string player_name{};

    CommandType get_type() const override { return CommandType::CREATE; }
};

struct JoinDTO: public CommandDTO {
    uint16_t party_id{0};
    uint8_t player_id{0};
    std::string player_name{};

    CommandType get_type() const override { return CommandType::JOIN; }
};

#endif
