#ifndef PLAYER_H
#define PLAYER_H

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "../../common/types_temp.h"

class Player {
public:
    Player();
    uint8_t getHP() const;
    uint8_t getEnergy() const;
    const std::array<item_t, 9>& getHotbar() const;
    position_t position;
    std::vector<char> parse(bool for_public) const;
    uint8_t selected_slot = 0;

private:
    // cppcheck-suppress unusedPrivateFunction
    uint8_t getSelectedSlot() const;
    // cppcheck-suppress unusedPrivateFunction
    void selectSlot(uint8_t slot);
    uint8_t current_hp;
    std::string username;
    std::array<item_t, 9> hotbar;
    uint8_t current_energy;
};

#endif
