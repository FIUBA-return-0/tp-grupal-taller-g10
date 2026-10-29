#ifndef PLAYER_DTO_H
#define PLAYER_DTO_H

#include <cstdint>
#include <string>

struct PlayerDTO {
    std::string username;
    uint16_t x{0}, y{0};
    int16_t hp{0}, energy{0};
};

#endif
