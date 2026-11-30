#include "day_manager.h"

#include <algorithm>
#include <ranges>

#include "common/opcodes.h"

#include "constants.h"
#include "game_state.h"

DayManager::DayManager(GameState& game_state, const uint8_t game_speed):
        game_state(game_state), time(game_speed) {}

DayChanges DayManager::update() {
    if (time.updateTick()) {
        return startNewDay();
    }
    if (allPlayersSleeping()) {
        return skipToNextDay();
    }
    return {};
}

DayChanges DayManager::skipToNextDay() {
    time.nextDay();
    return startNewDay();
}

DayChanges DayManager::startNewDay() {
    ++current_day;

    for (auto& [username, player]: game_state.players) {
        player.recoverForNewDay();
        wakeUp(player);
        game_state.public_player_info[username] = player.position;
    }
    for (auto& [username, saved]: game_state.saved_players) {
        saved.hp = game_state.config.player_config.default_hp;
        saved.energy = game_state.config.player_config.default_energy;
        wakeUp(username, saved);
    }

    market_bonus_active = market_bonus_pending;
    market_bonus_pending = false;

    DayChanges changes = game_state.farm.updateDay();
    for (const auto& [pos, item]: changes.drops) {
        game_state.farm.dropItem(pos, dropped_item_t{game_state.global_ids.next(), item});
    }
    changes.new_day = true;
    return changes;
}

bool DayManager::allPlayersSleeping() const {
    return !game_state.players.empty() &&
           std::ranges::all_of(game_state.players | std::views::values, [](const Player& p) {
               return p.isSleeping() || p.getState() == PlayerState::FAINTED;
           });
}

// si tiene cama (en la granja o en una casa) aparece al lado; si no, y estaba fuera de la granja
// (desmayado en la mazmorra, por ejemplo), vuelve al spawn de la granja; si ya estaba en la granja
// sin cama, se queda donde esta
std::optional<std::pair<std::string, position_t>> DayManager::wakeUpSpot(
        const std::string& username, const std::string& map_name) const {
    if (const auto bed = game_state.farm.spotNextToBedOf(username))
        return std::pair{std::string(FARM_MAP_NAME), *bed};
    for (const auto& [name, house]: game_state.houses) {
        if (const auto spot = house.spotNextToBedOf(username))
            return std::pair{name, *spot};
    }
    if (map_name != FARM_MAP_NAME)
        return std::pair{std::string(FARM_MAP_NAME), game_state.farm_spawn};
    return std::nullopt;
}

void DayManager::wakeUp(Player& player) const {
    if (const auto spot = wakeUpSpot(player.getUsername(), player.getMap()->getName()))
        player.changeMap(&game_state.getMapByName(spot->first), spot->second);
}

void DayManager::wakeUp(const std::string& username, PlayerData& saved) const {
    if (const auto spot = wakeUpSpot(username, saved.map_name)) {
        saved.map_name = spot->first;
        saved.position = spot->second;
    }
}

std::shared_ptr<StatusResponse> DayManager::goToBed(const std::string& username) const {
    auto& player = game_state.getPlayer(username);
    if (player.getState() != PlayerState::ALIVE) {
        return std::make_shared<StatusResponse>(Opcode::GO_TO_BED, 1, "Cannot go to bed right now");
    }
    if (!game_state.isNextToOwnBed(username)) {
        return std::make_shared<StatusResponse>(Opcode::GO_TO_BED, 1,
                                                "You can only sleep in your own bed");
    }
    player.setState(PlayerState::IN_BED);
    return std::make_shared<StatusResponse>(Opcode::GO_TO_BED, 0, "");
}

std::shared_ptr<StatusResponse> DayManager::leaveBed(const std::string& username) const {
    auto& player = game_state.getPlayer(username);
    if (!player.isInBed()) {
        return std::make_shared<StatusResponse>(Opcode::LEAVE_BED, 1, "You are not in bed");
    }
    player.setState(PlayerState::ALIVE);
    return std::make_shared<StatusResponse>(Opcode::LEAVE_BED, 0, "");
}

std::shared_ptr<StatusResponse> DayManager::sleep(const std::string& username) const {
    auto& player = game_state.getPlayer(username);
    if (!player.isInBed()) {
        return std::make_shared<StatusResponse>(Opcode::SLEEP, 1, "Can only sleep in bed");
    }
    player.setState(PlayerState::ASLEEP);
    return std::make_shared<StatusResponse>(Opcode::SLEEP, 0, "");
}

void DayManager::grantMarketBonus() { market_bonus_pending = true; }

uint8_t DayManager::buyPercent() const {
    return market_bonus_active ? MARKET_BONUS_BUY_PERCENT : BASE_PRICE_PERCENT;
}

uint8_t DayManager::sellPercent() const {
    return market_bonus_active ? MARKET_BONUS_SELL_PERCENT : BASE_PRICE_PERCENT;
}

daytime_t DayManager::currentTime() const { return time.getCurrentTime(); }

DayPhase DayManager::dayPhase() const { return time.getDayPhase(); }

void DayManager::save(PartyData& data) const {
    data.day = current_day;
    data.market_bonus_pending = market_bonus_pending;
    data.market_bonus_active = market_bonus_active;
}

void DayManager::restore(const PartyData& data) {
    current_day = data.day;
    time.restoreDay(data.day);
    market_bonus_pending = data.market_bonus_pending;
    market_bonus_active = data.market_bonus_active;
}
