#ifndef PLAYER_STATUS_RESPONSE_H
#define PLAYER_STATUS_RESPONSE_H

#include <memory>
#include <string>
#include <vector>

#include "../../server/entities/player.h"
#include "common/protocol.h"

class PlayerStatusResponse: public IParseable {
public:
    std::string username;
    uint16_t energy;
    uint16_t hp;
    std::array<item_t, 9> hotbar;
    uint8_t selected_slot;

    PlayerStatusResponse(const std::string& username, uint8_t hp, uint8_t energy,
                         const std::array<item_t, 9>& hotbar, uint8_t slot);

    static std::shared_ptr<PlayerStatusResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;
};

#endif
