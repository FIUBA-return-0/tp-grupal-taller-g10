#include "game_state_response.h"

GameStateResponse::GameStateResponse(const FullState& full_state):
        visible_players(full_state.visible_players),
        players(full_state.players),
        time(full_state.time_of_day),
        enemies(full_state.enemies),
        animals(full_state.animals),
        farm_animals(full_state.farm_animals),
        drops(full_state.drops),
        projectiles(full_state.projectiles),
        decorations(full_state.decorations),
        minerals(full_state.minerals),
        npcs(full_state.npcs),
        dayphase(full_state.dayphase),
        map_name(full_state.map_name) {}

std::shared_ptr<GameStateResponse> GameStateResponse::fromProtocol(Protocol& protocol) {
    FullState full_state;
    full_state.time_of_day.day = protocol.readInt16();
    full_state.time_of_day.hour = protocol.readByte();
    full_state.time_of_day.minute = protocol.readByte();


    const uint16_t visible_player_count = protocol.readInt16();

    for (int i = 0; i < visible_player_count; i++) {
        auto username = protocol.readString();
        const auto x = protocol.readInt16();
        const auto y = protocol.readInt16();
        const auto state = protocol.readByte();

        full_state.visible_players[username] = {position_t{x, y}, static_cast<PlayerState>(state)};
    }

    const uint16_t player_count = protocol.readInt16();

    for (int i = 0; i < player_count; ++i) {
        auto username = protocol.readString();
        auto map = protocol.readString();
        const auto x = protocol.readInt16();
        const auto y = protocol.readInt16();

        full_state.players.emplace_back(username, map, position_t{x, y});
    }

    const uint16_t enemy_count = protocol.readInt16();

    for (int i = 0; i < enemy_count; i++) {
        auto id = protocol.readUInt32();
        auto type = static_cast<EnemyType>(protocol.readByte());
        uint16_t hp = protocol.readInt16();
        uint16_t max_hp = protocol.readInt16();
        auto x = protocol.readInt16();
        auto y = protocol.readInt16();
        auto pos = position_t{x, y};
        auto last_action = static_cast<EnemyActionType>(protocol.readByte());
        auto enemy = enemy_t{id, type, hp, max_hp, pos, last_action};
        full_state.enemies.push_back(std::make_shared<enemy_t>(enemy));
    }

    const uint16_t amount = protocol.readInt16();

    full_state.animals.reserve(amount);

    for (uint16_t i = 0; i < amount; ++i) {
        const uint16_t id = protocol.readInt16();
        const auto type = static_cast<AnimalType>(protocol.readByte());
        const int16_t x = protocol.readInt16();
        const int16_t y = protocol.readInt16();
        const bool ready = protocol.readByte() != 0;

        full_state.animals.push_back({type, {x, y}, id, ready});
    }

    const uint16_t drop_count = protocol.readInt16();
    full_state.drops.reserve(drop_count);
    //[ id, position, category, type, quantity, quality, sell_price, buy_price]
    for (uint16_t i = 0; i < drop_count; ++i) {
        const auto id = protocol.readUInt32();
        position_t drop_pos{};
        item_t item{};
        drop_pos.x = protocol.readInt16();
        drop_pos.y = protocol.readInt16();
        item.category = static_cast<ItemCategory>(protocol.readByte());
        item.type = static_cast<ItemType>(protocol.readByte());
        const uint8_t aux_quantity = protocol.readByte();
        item.quantity = aux_quantity == 0 ? std::nullopt : std::optional{aux_quantity};

        item.quality = static_cast<ItemQuality>(protocol.readByte());
        const uint16_t aux_sell_price = protocol.readInt16();
        item.sell_price = aux_sell_price == 0 ? std::nullopt : std::optional{aux_sell_price};

        const uint16_t aux_buy_price = protocol.readInt16();
        item.buy_price = aux_buy_price == 0 ? std::nullopt : std::optional{aux_buy_price};

        full_state.drops.emplace_back(drop_pos, dropped_item_t{id, item});
    }

    const uint16_t projectile_count = protocol.readInt16();
    full_state.projectiles.reserve(projectile_count);

    for (uint16_t i = 0; i < projectile_count; ++i) {
        const auto id = protocol.readUInt32();
        const auto flame = static_cast<FlameType>(protocol.readByte());
        const int16_t x = protocol.readInt16();
        const int16_t y = protocol.readInt16();
        full_state.projectiles.push_back({id, flame, {x, y}});
    }

    const uint16_t decoration_count = protocol.readInt16();
    full_state.decorations.reserve(decoration_count);

    for (uint16_t i = 0; i < decoration_count; ++i) {
        const auto id = protocol.readUInt32();
        const auto type = static_cast<ItemType>(protocol.readByte());
        const int16_t x = protocol.readInt16();
        const int16_t y = protocol.readInt16();
        const uint8_t width = protocol.readByte();
        const uint8_t height = protocol.readByte();
        full_state.decorations.push_back({id, type, {x, y}, width, height});
    }

    const uint16_t mineral_count = protocol.readInt16();
    full_state.minerals.reserve(mineral_count);

    for (uint16_t i = 0; i < mineral_count; ++i) {
        const auto type = static_cast<ItemType>(protocol.readByte());
        const int16_t x = protocol.readInt16();
        const int16_t y = protocol.readInt16();
        full_state.minerals.push_back({{x, y}, type});
    }

    const uint8_t npc_count = protocol.readByte();
    full_state.npcs.reserve(npc_count);

    for (uint8_t i = 0; i < npc_count; ++i) {
        const auto type = static_cast<NPCType>(protocol.readByte());
        const int16_t x = protocol.readInt16();
        const int16_t y = protocol.readInt16();
        full_state.npcs.push_back({type, {x, y}});
    }

    full_state.dayphase = static_cast<DayPhase>(protocol.readByte());

    full_state.map_name = protocol.readString();
    full_state.farm_animals.cows = protocol.readByte();
    full_state.farm_animals.chickens = protocol.readByte();
    return std::make_shared<GameStateResponse>(full_state);
}

std::vector<char> GameStateResponse::parse() {
    const size_t tam = 3 + visible_players.size() * 21;  // => 9*3 de la hotbar + 3 de vida y nombre
    auto buff = BufferConstructor(tam);

    buff.writeByte(static_cast<uint8_t>(Opcode::GAME_STATE));
    // campo del tiempo
    buff.writeInt16(time.day);
    buff.writeByte(time.hour);
    buff.writeByte(time.minute);

    buff.writeInt16(visible_players.size());

    for (const auto& player: visible_players) {
        auto& username = player.first;
        auto& [pos, state] = player.second;

        buff.writeInt16(username.size());
        buff.writeString(username);
        buff.writeInt16(pos.x);
        buff.writeInt16(pos.y);
        buff.writeByte(static_cast<uint8_t>(state));
    }

    buff.writeInt16(players.size());

    for (const auto& [username, map, position]: players) {
        buff.writeInt16(username.size());
        buff.writeString(username);
        buff.writeInt16(map.size());
        buff.writeString(map);
        buff.writeInt16(position.x);
        buff.writeInt16(position.y);
    }

    buff.writeInt16(enemies.size());

    for (const auto& enemy: enemies) {
        buff.writeUInt32(enemy->id);
        buff.writeByte(static_cast<uint8_t>(enemy->type));
        buff.writeInt16(enemy->hp);
        buff.writeInt16(enemy->max_hp);
        buff.writeInt16(enemy->pos.x);
        buff.writeInt16(enemy->pos.y);
        buff.writeByte(static_cast<uint8_t>(enemy->last_action));
    }

    buff.writeInt16(static_cast<uint16_t>(animals.size()));

    for (const auto& animal: animals) {
        buff.writeInt16(animal.id);
        buff.writeByte(static_cast<uint8_t>(animal.type));
        buff.writeInt16(animal.pos.x);
        buff.writeInt16(animal.pos.y);
        buff.writeByte(animal.ready ? 1 : 0);
    }

    buff.writeInt16(static_cast<uint16_t>(drops.size()));

    for (const auto& [position, drop]: drops) {
        buff.writeUInt32(drop.id);
        buff.writeInt16(position.x);
        buff.writeInt16(position.y);
        buff.writeByte(static_cast<uint8_t>(drop.item.category));
        buff.writeByte(static_cast<uint8_t>(drop.item.type));
        buff.writeByte(drop.item.quantity.value_or(0));
        buff.writeByte(static_cast<uint8_t>(drop.item.quality));
        buff.writeInt16(drop.item.sell_price.value_or(0));
        buff.writeInt16(drop.item.buy_price.value_or(0));
    }

    buff.writeInt16(static_cast<uint16_t>(projectiles.size()));

    for (const auto& projectile: projectiles) {
        buff.writeUInt32(projectile.id);
        buff.writeByte(static_cast<uint8_t>(projectile.flame));
        buff.writeInt16(projectile.pos.x);
        buff.writeInt16(projectile.pos.y);
    }

    buff.writeInt16(static_cast<uint16_t>(decorations.size()));

    for (const auto& deco: decorations) {
        buff.writeUInt32(deco.id);
        buff.writeByte(static_cast<uint8_t>(deco.type));
        buff.writeInt16(deco.pos.x);
        buff.writeInt16(deco.pos.y);
        buff.writeByte(deco.width);
        buff.writeByte(deco.height);
    }

    buff.writeInt16(static_cast<uint16_t>(minerals.size()));

    for (const auto& mineral: minerals) {
        buff.writeByte(static_cast<uint8_t>(mineral.type));
        buff.writeInt16(mineral.pos.x);
        buff.writeInt16(mineral.pos.y);
    }

    buff.writeByte(static_cast<uint8_t>(npcs.size()));

    for (const auto& npc: npcs) {
        buff.writeByte(static_cast<uint8_t>(npc.type));
        buff.writeInt16(npc.pos.x);
        buff.writeInt16(npc.pos.y);
    }


    buff.writeByte(static_cast<uint8_t>(dayphase));
    buff.writeInt16(static_cast<uint16_t>(map_name.size()));
    buff.writeString(map_name);
    buff.writeByte(farm_animals.cows);
    buff.writeByte(farm_animals.chickens);

    return buff.getBuffer();
}


void GameStateResponse::accept(ResponseVisitor& visitor) const { visitor.visit(*this); }
