#include "game_state_message.h"

GameStateMessage::GameStateMessage(
        const std::unordered_map<std::string, std::pair<u_int16_t, u_int16_t>>& player_positions,
        u_int16_t own_health, u_int16_t own_energy,
        const std::vector<std::pair<u_int8_t, ItemType>>& hotbar,
        const std::vector<std::pair<u_int8_t, ItemType>>& inventory):
        player_positions(player_positions),
        own_health(own_health),
        own_energy(own_energy),
        hotbar(hotbar),
        inventory(inventory) {}

std::vector<char> GameStateMessage::parse() {
    size_t tam = 1 + 1 + 1;  // opcode + health + energy
    tam += (positions.size() * 2 * 2) + 2;
    tam += (hotbar.size() * 1 * 2) + 2;
    tam += (inventory.size() * 1 * 2) + 2;

    for (const auto& pair: player_positions) {
        tam += 2;  // username size
        tam += pair.first.size();
    }

    auto buff = BufferConstructor(tam);
    buff.writeByte(Opcode::GAME_STATE);

    buff.writeByte(own_health);
    buff.writeByte(own_energy);

    buff.writeInt16(player_positions.size());
    for (const auto& pair: player_positions) {
        buff.writeInt16(pair.first.size());
        buff.writeString(pair.first);

        buff.writeInt16(pair.second.first);
        buff.writeInt16(pair.second.second);
    }

    buff.writeInt16(hotbar.size());
    for (const auto& pair: positions) {
        buff.writeByte(pair.first);
        buff.writeByte(pair.second);
    }

    buff.writeInt16(inventory.size());
    for (const auto& pair: positions) {
        buff.writeByte(pair.first);
        buff.writeByte(pair.second);
    }

    return buff.getBuffer();
}
