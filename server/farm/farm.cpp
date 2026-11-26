#include "farm.h"

#include <algorithm>
#include <array>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <utility>

#include "../../common/furniture.h"
#include "../entities/animals/chicken.h"
#include "../entities/animals/cow.h"
#include "../utils/state_utils.h"

namespace {
// el loop corre a 60 ticks por segundo: cada animal espera entre 1 y 3 segundos entre pasos
constexpr uint16_t ANIMAL_MIN_MOVE_TICKS = 60;
constexpr uint16_t ANIMAL_MAX_MOVE_TICKS = 180;
constexpr std::array<position_t, 4> ANIMAL_STEPS{{{1, 0}, {-1, 0}, {0, 1}, {0, -1}}};
}  // namespace

Farm::Farm(const std::map<ItemType, AnimalConfig>& configs, const map_t& map_ref,
           const editor::Catalog& catalog):
        animal_configs(configs), rng(std::random_device{}()), map(map_ref, catalog) {}

Map* Farm::getMap() { return &map; }

const Map* Farm::getMap() const { return &map; }

const map_t& Farm::getMapInfo() const { return map.getMapInfo(); }

FarmAnimalCounts Farm::getAnimalCounts() const { return {cows_amount, chickens_amount}; }

void Farm::fertilize(const position_t& pos) {
    if (animals.contains(pos)) {
        throw std::invalid_argument("Animal occupies this position");
    }
    map.fertilize(pos);
}

void Farm::plant(const position_t& pos, Crop crop) {
    if (crops.contains(pos) || animals.contains(pos)) {
        throw std::invalid_argument("position already occupied");
    }
    if (!map.can_plant(pos)) {
        throw std::invalid_argument("can't plant here");
    }
    auto [it, inserted] = crops.emplace(pos, std::move(crop));
    (void)inserted;
    try {
        map.plant(pos);
    } catch (...) {
        crops.erase(it);
        throw;
    }
}

void Farm::water(const position_t& pos) {
    auto it = crops.find(pos);
    if (it == crops.end()) {
        throw std::invalid_argument("nothing to water here");
    }
    it->second.water();
    map.water(pos);
}

Harvest Farm::harvestAt(const position_t& pos) const {
    const auto it = crops.find(pos);
    if (it == crops.end()) {
        throw std::invalid_argument("no crop at that position");
    }
    if (!it->second.isReady()) {
        throw std::invalid_argument("crop is not ready to harvest");
    }
    return it->second.harvest();
}

void Farm::finishHarvest(const position_t& pos) {
    map.harvest(pos);
    crops.erase(pos);
}

DayChanges Farm::updateDay() {
    DayChanges changes;
    for (auto& [pos, crop]: crops) {
        if (crop.getAttributes().times_watered > 0) {
            map.dry(pos);
            changes.dried.push_back(pos);
        }
        crop.update();
        const ItemType seed = crop.getAttributes().type;
        if (crop.justBecameReady()) {
            changes.grown.push_back({pos, seed, 2});
        } else if (crop.isHalfGrown()) {
            changes.grown.push_back({pos, seed, 1});
        }
    }
    for (auto& [pos, animal]: animals) {
        animal->update();
        if (auto product = animal->dailyProduct()) {
            changes.drops.emplace_back(pos, *product);
        }
    }
    return changes;
}

bool Farm::isFreeForAnimal(const position_t& pos) const {
    return map.can_move(pos) && !map.hasTeleportAt(pos) && !crops.contains(pos) &&
           !animals.contains(pos);
}

uint16_t Farm::randomMoveCooldown() {
    std::uniform_int_distribution<uint16_t> dist(ANIMAL_MIN_MOVE_TICKS, ANIMAL_MAX_MOVE_TICKS);
    return dist(rng);
}

void Farm::moveAnimal(const position_t& from, const position_t& to) {
    auto animal_node = animals.extract(from);
    animal_node.key() = to;
    animals.insert(std::move(animal_node));

    auto id_node = animal_ids.extract(from);
    id_node.key() = to;
    animal_ids.insert(std::move(id_node));
}

void Farm::updateAnimals() {
    std::vector<position_t> to_move;
    for (auto& [pos, animal]: animals) {
        if (animal->tickMovement()) {
            animal->setMoveCooldown(randomMoveCooldown());
            to_move.push_back(pos);
        }
    }
    for (const auto& from: to_move) {
        std::vector<position_t> options;
        for (const auto& step: ANIMAL_STEPS) {
            const position_t to = from + step;
            if (isFreeForAnimal(to))
                options.push_back(to);
        }
        if (options.empty())
            continue;
        std::uniform_int_distribution<size_t> pick(0, options.size() - 1);
        moveAnimal(from, options[pick(rng)]);
    }
}

uint8_t& Farm::animalCount(ItemType type) {
    if (type == ItemType::COW)
        return cows_amount;
    if (type == ItemType::CHICKEN)
        return chickens_amount;
    throw std::invalid_argument("Invalid animal type");
}

std::shared_ptr<Animal> Farm::createAnimal(ItemType type) const {
    const AnimalConfig& attrs = animal_configs.at(type);
    if (type == ItemType::COW)
        return std::make_shared<Cow>(attrs);
    if (type == ItemType::CHICKEN)
        return std::make_shared<Chicken>(attrs);
    throw std::invalid_argument("Invalid animal type");
}

void Farm::addAnimals(ItemType type, uint8_t amount) {
    auto& count = animalCount(type);
    const auto& attrs = animal_configs.at(type);
    if (amount == 0 || static_cast<unsigned>(count) + amount > attrs.max_per_farm) {
        throw std::invalid_argument("Animal capacity exceeded");
    }

    std::vector<position_t> candidates;
    std::ranges::copy_if(map.getFreePositions(), std::back_inserter(candidates),
                         [this](const position_t& pos) { return isFreeForAnimal(pos); });
    if (candidates.size() < amount) {
        throw std::invalid_argument("Not enough valid animal positions");
    }
    std::vector<position_t> chosen;
    std::ranges::sample(candidates, std::back_inserter(chosen), amount, rng);

    for (const auto& pos: chosen) {
        auto animal = createAnimal(type);
        animal->setMoveCooldown(randomMoveCooldown());
        animals.emplace(pos, std::move(animal));
        animal_ids.emplace(pos, next_animal_id++);
    }
    count = static_cast<uint8_t>(count + amount);
}

void Farm::removeAnimals(ItemType type, uint8_t amount) {
    auto& count = animalCount(type);
    if (amount == 0 || count < amount) {
        throw std::invalid_argument("Not enough animals");
    }
    std::vector<position_t> chosen;
    for (const auto& [pos, animal]: animals) {
        if (animal->getType() == type) {
            chosen.push_back(pos);
            if (chosen.size() == amount)
                break;
        }
    }
    if (chosen.size() != amount) {
        throw std::runtime_error("Inconsistent animal count");
    }
    for (const auto& pos: chosen) {
        animals.erase(pos);
        animal_ids.erase(pos);
    }
    count = static_cast<uint8_t>(count - amount);
}

std::shared_ptr<Animal> Farm::getAnimal(const position_t& pos) const {
    auto it = animals.find(pos);
    if (it == animals.end()) {
        throw std::invalid_argument("No animal at this position");
    }
    return it->second;
}

item_t Farm::getMilk(const position_t& position) const {
    auto cow = std::dynamic_pointer_cast<Cow>(getAnimal(position));
    if (!cow) {
        throw std::invalid_argument("There is no cow at this position");
    }
    const auto milk = cow->availableMilk();
    if (!milk) {
        throw std::invalid_argument("Cow has no milk available");
    }
    return *milk;
}

void Farm::collectMilk(const position_t& position) {
    auto cow = std::dynamic_pointer_cast<Cow>(getAnimal(position));
    cow->collectMilk();
}

std::vector<animal_t> Farm::getAnimalsInfo() const {
    std::vector<animal_t> result;
    result.reserve(animals.size());
    for (const auto& [pos, animal]: animals) {
        const AnimalType type =
                animal->getType() == ItemType::COW ? AnimalType::cow : AnimalType::chicken;

        const bool ready = animal->getType() == ItemType::COW && animal->productReady();
        result.push_back({type, pos, animal_ids.at(pos), ready});
    }

    return result;
}

bool Farm::hasCrop(const position_t& pos) const { return crops.contains(pos); }
bool Farm::hasAnimal(const position_t& pos) const { return animals.contains(pos); }

bool Farm::hasMilkableCow(const position_t& pos) const {
    const auto it = animals.find(pos);
    if (it == animals.end()) {
        return false;
    }
    const auto cow = std::dynamic_pointer_cast<Cow>(it->second);
    return cow && cow->availableMilk().has_value();
}

FarmData Farm::data() const {
    FarmData result;
    result.crops.reserve(crops.size());
    for (const auto& [pos, crop]: crops) {
        result.crops.push_back(crop.data(pos));
    }
    result.animals.reserve(animals.size());
    for (const auto& [pos, animal]: animals) {
        result.animals.push_back({animal->getType(), pos, animal->getDaysSinceProduced(),
                                  animal->productReady(), animal_ids.at(pos)});
    }
    result.fertilized = map.fertilizedTiles();
    result.decorations = decorations.data();
    return result;
}

void Farm::restore(const FarmData& saved, const GameConfig& config, IdGenerator& ids) {
    map.restoreFertilized(saved.fertilized);
    for (const auto& crop_data: saved.crops) {
        Crop crop(crop_data.seed, config.crops, config.quality_multipliers);
        crop.restoreState(crop_data.days_planted, crop_data.times_watered, crop_data.care_factor,
                          crop_data.time_factor, crop_data.luck_factor);
        restoreCrop(crop_data.pos, std::move(crop));
    }
    for (const auto& animal_data: saved.animals) {
        restoreAnimal(animal_data);
    }
    decorations.restore(map, Furniture::all(), saved.decorations, ids);
}

void Farm::restoreCrop(const position_t& pos, Crop crop) {
    if (crops.contains(pos) || animals.contains(pos)) {
        throw std::runtime_error("Crop position already occupied");
    }

    if (!map.can_plant(pos)) {
        map.fertilize(pos);
    }

    map.plant(pos);
    crops.emplace(pos, std::move(crop));
}

void Farm::restoreAnimal(const AnimalData& data) {
    auto animal = createAnimal(data.type);
    animal->restoreState(data.days_since_produced, data.product_ready);

    auto [it, inserted] = animals.emplace(data.pos, std::move(animal));

    if (!inserted) {
        throw std::runtime_error("Animal position already occupied");
    }

    it->second->setMoveCooldown(randomMoveCooldown());
    animal_ids.emplace(data.pos, data.id);
    ++animalCount(data.type);

    next_animal_id = std::max(next_animal_id, static_cast<animal_id>(data.id + 1));
}

std::vector<CropGrowth> Farm::getCropsInfo() const {
    std::vector<CropGrowth> result;
    result.reserve(crops.size());
    for (const auto& [pos, crop]: crops) {
        const auto& attrs = crop.getAttributes();
        uint8_t stage = 0;
        if (crop.isReady()) {
            stage = 2;
        } else if (attrs.days_planted >= attrs.days_to_harvest / 2) {
            stage = 1;
        }
        result.push_back({pos, attrs.type, stage});
    }
    return result;
}

void Farm::getState(FullState& full_state) const {
    full_state.animals = getAnimalsInfo();
    map.getState(full_state);
    decorations.getState(full_state);
}

position_t Farm::move(Player& player, int16_t x, int16_t y) {
    return map.move_player(player, x, y);
}
bool Farm::can_fertilize(position_t pos) const { return map.can_fertilize(pos); }
bool Farm::can_plant(position_t pos) const { return map.can_plant(pos); }
void Farm::dropItem(position_t position, dropped_item_t item) { map.dropItem(position, item); }

void Farm::placeDecoration(const DecorationConfig& config, const position_t& pos, const uint32_t id,
                           std::vector<position_t> occupied, const std::string& owner) {
    std::ranges::copy(crops | std::views::keys, std::back_inserter(occupied));
    std::ranges::copy(animals | std::views::keys, std::back_inserter(occupied));
    decorations.place(map, config, pos, id, occupied, owner);
}

void Farm::ensureRemovable(const position_t& pos, const std::string& username) const {
    decorations.ensureRemovable(pos, username);
}

bool Farm::isNextToBedOf(const std::string& username, const position_t& pos) const {
    return decorations.isNextToBedOf(username, pos);
}

ItemType Farm::removeDecoration(const position_t& pos) { return decorations.remove(map, pos); }

bool Farm::hasDecoration(const position_t& pos) const { return decorations.hasAt(pos); }

ItemType Farm::decorationAt(const position_t& pos) const { return decorations.typeAt(pos); }

bool Farm::hasChest(const position_t& pos) const { return decorations.hasChestAt(pos); }

Chest& Farm::chestAt(const position_t& pos) { return decorations.chestAt(pos); }

std::vector<std::pair<position_t, TileId>> Farm::soilState() const { return map.soilState(); }

std::optional<position_t> Farm::spotNextToBedOf(const std::string& username) const {
    return decorations.spotNextToBedOf(username, map);
}
