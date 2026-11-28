#include "movement_system.h"

#include <cstdlib>
#include <exception>
#include <utility>

#include "common/requests/move_request.h"

#include "game_state.h"

MovementSystem::MovementSystem(GameState& game_state): game_state(game_state) {}

std::optional<MapChange> MovementSystem::setDirection(const std::string& username,
                                                      const position_t& direction,
                                                      const int64_t now) {
    if (std::abs(direction.x) > 1 || std::abs(direction.y) > 1) {
        return std::nullopt;
    }
    auto& movement = movements[username];
    movement.direction = direction;
    return step(username, movement, now);
}

std::vector<MapChange> MovementSystem::update(const int64_t now) {
    std::vector<MapChange> changes;
    for (auto& [username, movement]: movements) {
        if (auto change = step(username, movement, now)) {
            changes.push_back(std::move(*change));
        }
    }
    return changes;
}

void MovementSystem::remove(const std::string& username) { movements.erase(username); }

std::optional<MapChange> MovementSystem::step(const std::string& username, Movement& movement,
                                              const int64_t now) {
    if (movement.direction == position_t{0, 0}) {
        return std::nullopt;
    }
    const auto& player = game_state.getPlayer(username);
    if (player.getState() != PlayerState::ALIVE) {
        movement.direction = {0, 0};
        return std::nullopt;
    }
    if (now < movement.next_step_at) {
        return std::nullopt;
    }

    movement.next_step_at = now + STEP_INTERVAL_US;
    const Map* previous_map = player.getMap();
    try {
        game_state.move(MoveRequest(username, movement.direction.x, movement.direction.y));
    } catch (const std::exception&) {
        movement.direction = {0, 0};
    }
    // movio y quedo desmayado, por ejemplo: deja de caminar
    if (player.getState() != PlayerState::ALIVE) {
        movement.direction = {0, 0};
    }
    // cppcheck-suppress knownConditionTrueFalse
    if (player.getMap() != previous_map) {
        return MapChange{username, previous_map->getName()};
    }
    return std::nullopt;
}
