#include "game_state_response.h"

GameStateResponse::GameStateResponse(const std::unordered_map<std::string, position_t>& players,
                                     const daytime_t daytime):
        players(players), time(daytime) {}

std::shared_ptr<GameStateResponse> GameStateResponse::fromProtocol(Protocol& protocol) {
    daytime_t time{};
    time.day = protocol.readInt16();
    time.hour = protocol.readByte();
    time.minute = protocol.readByte();

    const uint16_t player_count = protocol.readInt16();

    std::unordered_map<std::string, position_t> player_positions;

    for (int i = 0; i < player_count; i++) {
        auto username = protocol.readString();
        const auto x = protocol.readInt16();
        const auto y = protocol.readInt16();

        player_positions[username] = position_t{x, y};
    }


    return std::make_shared<GameStateResponse>(std::move(player_positions), time);
}

std::vector<char> GameStateResponse::parse() {
    const size_t tam = 3 + players.size() * 21;  // => 9*3 de la hotbar + 3 de vida y nombre
    auto buff = BufferConstructor(tam);

    buff.writeByte(static_cast<uint8_t>(Opcode::GAME_STATE));
    // campo del tiempo
    buff.writeInt16(time.day);
    buff.writeByte(time.hour);
    buff.writeByte(time.minute);

    buff.writeInt16(players.size());

    for (const auto& player: players) {
        buff.writeInt16(player.first.size());
        buff.writeString(player.first);
        buff.writeInt16(player.second.x);
        buff.writeInt16(player.second.y);
    }

    return buff.getBuffer();
}

void GameStateResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
