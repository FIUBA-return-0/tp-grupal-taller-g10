#ifndef PLAYER_STATUS_RESPONSE_H
#define PLAYER_STATUS_RESPONSE_H

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../../server/entities/player.h"
#include "../opcodes.h"
#include "client/network/response_visitor.h"
#include "common/inventory_rules.h"
#include "common/protocol.h"
#include "common/utils/buffer_constructor.h"

#include "response.h"

class PlayerStatusResponse: public IResponse, public IParseable {
public:
    std::string username;
    uint16_t hp;
    uint16_t max_hp;
    uint16_t energy;
    uint16_t max_energy;
    std::array<item_t, INVENTORY_SLOTS> hotbar;
    uint8_t selected_slot;
    uint16_t current_gold;
    PlayerState state;

    PlayerStatusResponse(const std::string& username, uint16_t hp, uint16_t max_hp, uint16_t energy,
                         uint16_t max_energy, const std::array<item_t, INVENTORY_SLOTS>& hotbar,
                         uint8_t slot, uint16_t current_gold, PlayerState state);

    static std::shared_ptr<PlayerStatusResponse> fromProtocol(Protocol& protocol);

    std::vector<char> parse() override;

    void accept(ResponseVisitor& visitor) const override;
};

#endif
