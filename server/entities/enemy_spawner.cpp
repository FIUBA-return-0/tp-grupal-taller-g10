#include "enemy_spawner.h"

#include <algorithm>
#include <tuple>

#include <enemy_factory.h>

int EnemySpawner::randomBetween(int min, int max) {
    return std::uniform_int_distribution<int>(min, max)(random);
}

// todo esto despues puede ser un set con la implementacion de hash de gero
void EnemySpawner::removeDuplicatePositions(std::vector<position_t>& positions) {
    std::sort(positions.begin(), positions.end(),
              [](const auto& a, const auto& b) { return std::tie(a.x, a.y) < std::tie(b.x, b.y); });
    positions.erase(std::unique(positions.begin(), positions.end()), positions.end());
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnSkeleton(
        const GameConfig& config, const std::vector<position_t>& positions) {
    if (positions.empty())
        return {};

    return {EnemyFactory::createSkeleton(config, positions[0])};
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnOrc(
        const GameConfig& config, const std::vector<position_t>& positions) {

    const auto amount = static_cast<std::size_t>(randomBetween(3, 6));

    if (positions.size() < amount)
        return {};

    std::vector<std::shared_ptr<Enemy>> res;
    res.reserve(amount);

    for (std::size_t i = 0; i < amount; ++i)
        res.push_back(EnemyFactory::createOrc(config, positions[i]));

    return res;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnVampires(
        const GameConfig& config, const std::vector<position_t>& positions) {
    if (positions.size() < 2)
        return {};

    auto pair = EnemyFactory::createVampirePair(config, positions[0]);
    // ubico la pareja en la egunda posicion libre`
    pair.at(1)->setPosition(positions[1]);
    return pair;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnSkull(
        const GameConfig& config, const std::vector<position_t>& positions,
        const std::vector<std::shared_ptr<Enemy>>& enemies) {

    const bool already_exists = std::any_of(enemies.begin(), enemies.end(), [](const auto& enemy) {
        return enemy->getType() == EnemyType::skull;
    });

    if (already_exists || positions.empty())
        return {};

    const auto flame = randomBetween(0, 1) == 0 ? FlameType::BLUE : FlameType::GREEN;
    return {EnemyFactory::createSkull(config, positions[0], flame)};
}

EnemySpawner::EnemySpawner(std::uint32_t seed): random(seed) {}


std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawn(
        const GameConfig& config, std::vector<position_t> free_positions,
        const std::vector<std::shared_ptr<Enemy>>& enemies, std::size_t max_enemies,
        size_t level_index) {

    removeDuplicatePositions(free_positions);
    std::shuffle(free_positions.begin(), free_positions.end(), random);

    // cuantos enemigos puedo generar
    const auto available_slots = max_enemies - enemies.size();
    if (free_positions.size() > available_slots)
        free_positions.resize(available_slots);
    if (free_positions.empty())  // no hay espacio, no genero enemigos
        return {};

    const auto rand_index =
            std::uniform_int_distribution<std::size_t>(0, enemy_types.size() - 1)(random);
    switch (enemy_types[rand_index]) {
        case EnemyType::skeleton:
            return spawnSkeleton(config, free_positions);
        case EnemyType::orc:
            return spawnOrc(config, free_positions);
        case EnemyType::vampire:
            return spawnVampires(config, free_positions);
        case EnemyType::skull:
            return spawnSkull(config, free_positions, enemies);
        default:
            throw std::invalid_argument("unknown enemy type");
    }
}
