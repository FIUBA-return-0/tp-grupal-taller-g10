#ifndef PLAYER_DTO_H
#define PLAYER_DTO_H

#include <cstdint>
#include <string>

struct PlayerDTO {
    std::string username{0};
    uint16_t x{0}, y{0};
};

#endif
