#include "player_status_response.h"

#include <utility>

#include "../opcodes.h"
#include "common/utils/buffer_constructor.h"

PlayerStatusResponse::PlayerStatusResponse(const std::string&& username, uint16_t hp,
                                           uint16_t energy):
        username(std::move(username)), hp(hp), energy(energy) {}

std::shared_ptr<PlayerStatusResponse> PlayerStatusResponse::fromProtocol(Protocol& protocol) {
    auto username = protocol.readString();
    const uint16_t hp = protocol.readInt16();
    const uint16_t energy = protocol.readInt16();
    return std::make_shared<PlayerStatusResponse>(std::move(username), hp, energy);
}

std::vector<char> PlayerStatusResponse::parse() {
    auto buff = BufferConstructor(5);
    buff.writeByte(Opcode::PLAYER_STATUS);
    buff.writeInt16(username.size());
    buff.writeString(username);
    buff.writeInt16(hp);
    buff.writeInt16(energy);
    return buff.getBuffer();
}

int16_t PlayerStatusResponse::getEnergy() const { return energy; }

int16_t PlayerStatusResponse::getHP() const { return hp; }

const std::string& PlayerStatusResponse::getUsername() const { return username; }
