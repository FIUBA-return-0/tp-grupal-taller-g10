#include "game_state_response.h"

GameStateResponse::GameStateResponse(
        const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>& player_positions,
        u_int16_t own_health, u_int16_t own_energy,
        const std::vector<std::pair<u_int8_t, ItemType>>& hotbar,
        const std::vector<std::pair<u_int8_t, ItemType>>& inventory):
        GameStateMessage(player_positions, own_health, own_energy, hotbar, inventory) {}

std::shared_ptr<GameStateResponse> fromProtocol(Protocol& protocol) {
    auto own_health = protocol.readByte();
    auto own_energy = protocol.readByte();

    auto player_positions_len = protocol.readInt16();
    std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>> player_positions;

    for (int i = 0; i < player_positions_len; i++) {
        auto username = protocol.readString();
        auto pos_x = protocol.readInt16();
        auto pos_y = protocol.readInt16();

        player_positions[username] = {x, y};
    }

    auto hotbar_len = protocol.readInt16();
    std::vector<std::pair<u_int8_t, ItemType>> hotbar;
    for (int i = 0; i < hotbar_len; i++) {
        auto quantity = protocol.readByte();
        auto item_type = protocol.readByte();

        hotbar.push_back({quantity, item_type});
    }

    auto inventory_len = protocol.readInt16();
    std::vector<std::pair<u_int8_t, ItemType>> inventory;
    for (int i = 0; i < inventory_len; i++) {
        auto quantity = protocol.readByte();
        auto item_type = protocol.readByte();

        inventory.push_back({quantity, item_type});
    }

    return std::make_shared<GameStateResponse>(std::move(player_positions), own_health, own_energy,
                                               std::move(hotbar), std::move(inventory));
}

const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>&
        GameStateResponse::getPlayerPositions() const {
    return this->player_positions;
}
u_int16_t GameStateResponse::getOwnHealth() const { return this->own_health; }
u_int16_t GameStateResponse::getOwnEnergy() const { return this->own_energy; }
const std::vector<std::pair<u_int8_t, ItemType>>& GameStateResponse::getHotbar const {
    return this->hotbar;
}
const std::vector<std::pair<u_int8_t, ItemType>>& GameStateResponse::getInventory const {
    return this->inventory;
}
