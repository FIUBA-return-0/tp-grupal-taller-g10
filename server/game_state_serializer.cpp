#include "game_state_serializer.h"

#include <algorithm>
#include <iostream>
#include <iterator>
#include <ranges>
#include <stdexcept>

#include "common/furniture.h"
#include "server/messages.h"

#include "game_state.h"

PartyData GameStateSerializer::save(const GameState& game_state) {
    PartyData result{};
    game_state.day_manager.save(result);
    result.players = playersData(game_state);
    result.farm = game_state.farm.data();
    result.drops = dropsData(game_state);
    result.houses = housesData(game_state);
    result.bundles = game_state.community_center.data();
    return result;
}

void GameStateSerializer::restore(GameState& game_state, const PartyData& data) {
    game_state.day_manager.restore(data);

    game_state.saved_players.clear();
    for (const auto& player: data.players) {
        game_state.saved_players.insert_or_assign(player.name, player);
    }
    game_state.farm.restore(data.farm, game_state.config, game_state.global_ids);
    restoreHouses(game_state, data.houses);
    restoreDrops(game_state, data.drops);
    game_state.community_center.restore(data.bundles);
}

std::vector<DropData> GameStateSerializer::dropsData(const GameState& game_state) {
    std::vector<DropData> result;
    for (const Map* current_map: game_state.allMaps()) {
        for (const auto& [pos, items]: current_map->getDroppedItems()) {
            std::ranges::transform(items, std::back_inserter(result), [&](const dropped_item_t& d) {
                return DropData{current_map->getName(), pos, d.item};
            });
        }
    }
    return result;
}

void GameStateSerializer::restoreDrops(GameState& game_state, const std::vector<DropData>& drops) {
    for (const auto& drop: drops) {
        try {
            game_state.getMapByName(drop.map).dropItem(drop.pos,
                                                       {game_state.global_ids.next(), drop.item});
        } catch (const std::invalid_argument&) {
            std::cerr << DROP_DISCARDED_PREFIX << drop.map << DROP_MAP_NOT_FOUND << std::endl;
        }
    }
}

std::vector<PlayerData> GameStateSerializer::playersData(const GameState& game_state) {
    std::vector<PlayerData> result;
    for (const auto& [username, saved]: game_state.saved_players) {
        if (!game_state.players.contains(username)) {
            result.push_back(saved);
        }
    }
    std::ranges::transform(game_state.players | std::views::values, std::back_inserter(result),
                           [](const Player& player) { return player.data(); });
    return result;
}

std::vector<HouseData> GameStateSerializer::housesData(const GameState& game_state) {
    std::vector<HouseData> result;
    for (const auto& house: game_state.houses | std::views::values) {
        if (house.isDecoratable()) {
            result.push_back(house.data());
        }
    }
    return result;
}

void GameStateSerializer::restoreHouses(GameState& game_state,
                                        const std::vector<HouseData>& saved) {
    for (const auto& house_data: saved) {
        if (auto it = game_state.houses.find(house_data.map);
            it != game_state.houses.end() && it->second.isDecoratable()) {
            it->second.restore(Furniture::all(), house_data, game_state.global_ids);
        }
    }
}
