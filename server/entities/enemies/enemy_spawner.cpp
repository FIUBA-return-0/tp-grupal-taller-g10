#include "enemy_spawner.h"

#include <algorithm>
#include <stdexcept>
#include <unordered_set>

#include "../../utils/enemy_factory.h"
#include "server/dungeon/dungeon.h"
#include "server/messages.h"

namespace {
constexpr int MIN_ORCS_PER_GROUP = 3;
constexpr int MAX_ORCS_PER_GROUP = 6;
constexpr std::size_t VAMPIRES_PER_PAIR = 2;
constexpr std::size_t FIRST_LEVEL = 1;
}  // namespace

int EnemySpawner::randomBetween(int min, int max) {
    return std::uniform_int_distribution<int>(min, max)(random);
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnSkeleton(
        const GameConfig& config, const std::vector<position_t>& positions, uint32_t id) {
    if (positions.empty())
        return {};

    return {EnemyFactory::createSkeleton(config, positions[0], id)};
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnOrc(const GameConfig& config,
                                                           const std::vector<position_t>& positions,
                                                           IdGenerator& global_ids) {
    const auto group_id = global_ids.next();
    const auto amount =
            static_cast<std::size_t>(randomBetween(MIN_ORCS_PER_GROUP, MAX_ORCS_PER_GROUP));

    if (positions.size() < amount)
        return {};

    std::vector<std::shared_ptr<Enemy>> res;
    res.reserve(amount);

    for (std::size_t i = 0; i < amount; ++i)
        res.push_back(EnemyFactory::createOrc(config, positions[i], global_ids.next(), group_id));

    return res;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnVampires(
        const GameConfig& config, const std::vector<position_t>& positions,
        IdGenerator& global_ids) {
    if (positions.size() < VAMPIRES_PER_PAIR)
        return {};

    auto pair = EnemyFactory::createVampirePair(config, positions[0], global_ids);
    // ubico la pareja en la egunda posicion libre
    pair.at(1)->setPosition(positions[1]);
    return pair;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnSkull(
        const GameConfig& config, const std::vector<position_t>& positions,
        const std::vector<std::shared_ptr<Enemy>>& enemies, uint32_t id) {

    const bool already_exists = std::any_of(enemies.begin(), enemies.end(), [](const auto& enemy) {
        return enemy->getType() == EnemyType::skull;
    });

    if (already_exists || positions.empty())
        return {};

    const auto flame = randomBetween(0, 1) == 0 ? FlameType::BLUE : FlameType::GREEN;
    return {EnemyFactory::createSkull(config, positions[0], flame, id)};
}

EnemySpawner::EnemySpawner(std::uint32_t seed): random(seed) {}


std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawn(
        const GameConfig& config, std::vector<position_t> free_positions,
        const std::vector<std::shared_ptr<Enemy>>& enemies, size_t max_enemies, size_t level_index,
        IdGenerator& global_ids) {

    if (level_index > Dungeon::LEVEL_COUNT || level_index < FIRST_LEVEL)
        throw std::out_of_range(INVALID_LEVEL_INDEX);

    const auto& enemy_types = config.enemies_config.enemies;
    if (enemy_types.empty() || enemies.size() >= max_enemies || free_positions.empty())
        return {};

    const std::unordered_set<position_t> unique_positions(free_positions.begin(),
                                                          free_positions.end());
    free_positions.assign(unique_positions.begin(), unique_positions.end());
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
            return spawnSkeleton(config, free_positions, global_ids.next());
        case EnemyType::orc:
            return spawnOrc(config, free_positions, global_ids);
        case EnemyType::vampire:
            return spawnVampires(config, free_positions, global_ids);
        case EnemyType::skull:
            if (level_index != Dungeon::LEVEL_COUNT)
                return {};
            return spawnSkull(config, free_positions, enemies, global_ids.next());
        default:
            throw std::invalid_argument(UNKNOWN_ENEMY_TYPE);
    }
}
