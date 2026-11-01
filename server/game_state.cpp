#include "game_state.h"

#include "common/utils/buffer_constructor.h"

std::vector<char> GameState::parse() {
    const size_t tam = 3 + players.size() * 21;  // => 9*3 de la hotbar + 3 de vida y nombre
    auto buff = BufferConstructor(tam);
    auto [day, hour, minute] = time.getCurrentTime();

    // campo del tiempo
    buff.writeInt16(day);
    buff.writeByte(hour);
    buff.writeByte(minute);

    buff.writeInt16(players.size());

    for (const auto& player: players) {
        buff.writeVector(player.parse(true));
    }

    return buff.getBuffer();
}
