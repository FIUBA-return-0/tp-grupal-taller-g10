#include "config_parser.h"

#include <algorithm>
#include <limits>
#include <set>
#include <utility>

#include "../../common/item_type.h"
#include "../../common/types_temp.h"
#include "server/messages.h"

namespace {
constexpr int MAX_UINT8 = std::numeric_limits<uint8_t>::max();
constexpr int MAX_PLAYER_STAT = std::numeric_limits<int16_t>::max();
constexpr int MAX_WEAPON_DAMAGE = 200;
constexpr int MAX_GOLD_DROP = 50;
constexpr int MAX_FLAME_TICKS_PER_STEP = 1000;
constexpr int MAX_FLAME_RANGE = 100;
constexpr int MAX_ENEMY_HP = 700;
constexpr int MAX_ENEMY_DAMAGE = 150;
constexpr int MAX_WATERINGS_PER_DAY = 100;
constexpr int MAX_DAYS = 100;
constexpr int MAX_ANIMALS_PER_FARM = 100;
}  // namespace

ConfigParser::ConfigParser(const std::string& path): TOMLParser(path) {}

// TODO: Eliminar los que llaman parseEnum

DayVelocity ConfigParser::parseDayVelocity(const std::string& s) const {
    static const std::unordered_map<std::string, DayVelocity> names = {
            {"slow", DayVelocity::slow},
            {"medium", DayVelocity::medium},
            {"fast", DayVelocity::fast},
    };
    return parseEnum(s, names, "day_velocity");
}

EnemyType ConfigParser::parseEnemy(const std::string& s) const {
    static const std::unordered_map<std::string, EnemyType> names = {
            {"skeleton", EnemyType::skeleton},
            {"orc", EnemyType::orc},
            {"vampire", EnemyType::vampire},
            {"skull", EnemyType::skull},
    };
    return parseEnum(s, names, "enemigo");
}

NPCType ConfigParser::parseNPCType(const std::string& s) const {
    static const std::unordered_map<std::string, NPCType> names = {
            {"marnie", NPCType::Marnie},
            {"pierre", NPCType::Pierre},
            {"clint", NPCType::Clint},
            {"robin", NPCType::Robin},
    };
    return parseEnum(s, names, "NPC");
}

ItemCategory ConfigParser::parseCategory(const std::string& s) const {
    static const std::unordered_map<std::string, ItemCategory> names = {
            {"Animal", ItemCategory::Animal},   {"Seed", ItemCategory::Seed},
            {"Crop", ItemCategory::Crop},       {"AnimalProducts", ItemCategory::AnimalProducts},
            {"Mineral", ItemCategory::Mineral}, {"Decoration", ItemCategory::Decoration},
            {"Tool", ItemCategory::Tool},
    };
    return parseEnum(s, names, "categoría");
}

ItemType ConfigParser::parseType(const std::string& s) const {
    static const std::unordered_map<std::string, ItemType> names = {
            {"cow", ItemType::COW},
            {"chicken", ItemType::CHICKEN},
            {"pickaxe", ItemType::PICKAXE},
            {"shovel", ItemType::SHOVEL},
            {"sword", ItemType::SWORD},
            {"watering pot", ItemType::WATERING_CAN},
            {"coal", ItemType::COAL},
            {"lapis lazuli", ItemType::LAPIS_LAZULI},
            {"silver", ItemType::SILVER},
            {"gold", ItemType::GOLD},
            {"strawberry seeds", ItemType::STRAWBERRY_SEEDS},
            {"spring onion seeds", ItemType::SPRING_ONION_SEEDS},
            {"potato seeds", ItemType::POTATO_SEEDS},
            {"pumpkin seeds", ItemType::PUMPKIN_SEEDS},
            {"strawberry", ItemType::STRAWBERRY},
            {"spring onion", ItemType::SPRING_ONION},
            {"potato", ItemType::POTATO},
            {"pumpkin", ItemType::PUMPKIN},
            {"milk", ItemType::MILK},
            {"egg", ItemType::EGG},
            {"chest", ItemType::CHEST},
            {"bed", ItemType::BED},
            {"chair", ItemType::CHAIR},
            {"table", ItemType::TABLE},
            {"rug", ItemType::RUG},
            {"plant", ItemType::PLANT},
            {"tv", ItemType::TV},
            {"bookshelf", ItemType::BOOKSHELF},
            {"pool table", ItemType::POOL_TABLE},
            {"statue", ItemType::STATUE},
            {"teddy bear", ItemType::TEDDY_BEAR},
            {"telescope", ItemType::TELESCOPE},
    };
    return parseEnum(s, names, "ItemType");
}

GameConfig ConfigParser::parseGameConfig() const {
    GameConfig cfg;
    cfg.day_velocity = parseDayVelocity(require<std::string>("global_config.day_velocity"));
    cfg.max_players = requireInRange<uint8_t>("party_config.max_players", 0, MAX_UINT8);
    cfg.player_config = parsePlayerConfig();
    cfg.enemies_config = parseEnemiesConfig();
    cfg.npcs = parseNPCs();
    cfg.initial_kit = parseInitialKit();
    cfg.quality_multipliers = parseQualityMultipliers();
    cfg.crops = parseCrops();
    cfg.animals = parseAnimals();
    cfg.minerals = parseMinerals();
    return cfg;
}

PlayerConfig ConfigParser::parsePlayerConfig() const {
    PlayerConfig cfg;
    cfg.default_energy =
            requireInRange<uint16_t>("global_config.player.default_energy", 1, MAX_PLAYER_STAT);
    cfg.default_hp =
            requireInRange<uint16_t>("global_config.player.default_hp", 1, MAX_PLAYER_STAT);
    cfg.default_weapon_dmg =
            requireInRange<uint16_t>("global_config.player.weapon_damage", 0, MAX_WEAPON_DAMAGE);
    cfg.damage_energy_cost =
            requireInRange<uint8_t>("global_config.player.damage_energy_cost", 0, MAX_UINT8);
    cfg.fertilize_energy_cost =
            requireInRange<uint8_t>("global_config.player.fertilize_energy_cost", 0, MAX_UINT8);
    cfg.plant_energy_cost =
            requireInRange<uint8_t>("global_config.player.plant_energy_cost", 0, MAX_UINT8);
    cfg.water_energy_cost =
            requireInRange<uint8_t>("global_config.player.water_energy_cost", 0, MAX_UINT8);
    cfg.harvest_energy_cost =
            requireInRange<uint8_t>("global_config.player.harvest_energy_cost", 0, MAX_UINT8);
    cfg.mine_energy_cost =
            requireInRange<uint8_t>("global_config.player.mine_energy_cost", 0, MAX_UINT8);
    return cfg;
}

EnemiesConfig ConfigParser::parseEnemiesConfig() const {
    const std::string base = "global_config.enemies.";
    static const std::unordered_map<std::string, CombatType> combat_types = {
            {"melee", CombatType::MELEE},
            {"ranged", CombatType::RANGED},
    };
    constexpr int range_limit = std::numeric_limits<int>::max();
    constexpr int tick_limit = std::numeric_limits<uint16_t>::max() + 1;
    EnemiesConfig cfg;
    cfg.spawn_interval_ticks = require<uint32_t>(base + "spawn_interval_ticks");
    const auto revive_path = base + "skeleton_revive_ticks";
    cfg.skeleton_revive_ticks =
            optionalValue<uint16_t>(revive_path).value_or(cfg.skeleton_revive_ticks);
    if (cfg.skeleton_revive_ticks == 0) {
        throw std::runtime_error("'" + revive_path + MUST_BE_POSITIVE_IN_CONFIG);
    }
    cfg.vampire_revive_radius = optionalValue<uint16_t>(base + "vampire_revive_radius")
                                        .value_or(cfg.vampire_revive_radius);
    cfg.max_enemies_per_level = require<uint32_t>(base + "max_enemies_per_level");
    cfg.gold_drop_max = requireInRange<uint8_t>(base + "gold_drop_max", 1, MAX_GOLD_DROP);
    cfg.skull_flame_ticks_per_step = requireInRange<uint16_t>(base + "skull_flame_ticks_per_step",
                                                              1, MAX_FLAME_TICKS_PER_STEP);
    cfg.skull_flame_range = requireInRange<uint8_t>(base + "skull_flame_range", 1, MAX_FLAME_RANGE);
    if (cfg.spawn_interval_ticks == 0 || cfg.max_enemies_per_level == 0) {
        throw std::runtime_error(SPAWN_SETTINGS_MUST_BE_POSITIVE);
    }

    for (const auto& name: parseStringArray(base + "enemies")) {
        const EnemyType enemy = parseEnemy(name);
        cfg.enemies.push_back(enemy);
        cfg.enemies_hp[enemy] =
                requireInRange<uint16_t>(base + "enemies_hp." + name, 0, MAX_ENEMY_HP);
        cfg.enemies_dmg[enemy] =
                requireInRange<uint16_t>(base + "enemies_damage." + name, 0, MAX_ENEMY_DAMAGE);

        const std::string behavior_path = base + "behavior." + name + ".";
        const auto combat = parseEnum(require<std::string>(behavior_path + "combat"), combat_types,
                                      behavior_path + "combat");
        const int detection =
                requireInRange<int>(behavior_path + "detection_range", -1, range_limit);
        const int attack = requireInRange<int>(behavior_path + "attack_range", -1, range_limit);
        if (attack > detection) {
            throw std::runtime_error("'" + behavior_path + ATTACK_RANGE_EXCEEDS_DETECTION);
        }
        const auto move_ticks = static_cast<uint16_t>(
                requireInRange<int>(behavior_path + "ticks_per_move", 0, tick_limit));
        const auto attack_ticks = static_cast<uint16_t>(
                requireInRange<int>(behavior_path + "ticks_per_attack", 0, tick_limit));
        cfg.behavior.emplace(enemy,
                             EnemyBehavior{combat, detection, attack, move_ticks, attack_ticks});
    }
    return cfg;
}

item_t ConfigParser::parseKitItem(const std::string& name) const {
    const int quality = requireKey<int>("global_config.initial_kit_states", name);
    if (quality < 0 || quality > static_cast<int>(ItemQuality::PERFECT)) {
        throw std::runtime_error(QUALITY_OUT_OF_RANGE + name + IN_INITIAL_KIT_STATES);
    }

    item_t item{};
    item.type = parseType(name);
    item.category =
            parseCategory(requireKey<std::string>("global_config.initial_kit_categories", name));
    item.quality = static_cast<ItemQuality>(quality);
    item.quantity = 1;
    item.buy_price = std::nullopt;
    item.sell_price = std::nullopt;
    return item;
}

std::array<item_t, INVENTORY_SLOTS> ConfigParser::parseInitialKit() const {
    const auto names = parseStringArray("global_config.initial_kit");
    if (names.size() > INVENTORY_SLOTS) {
        throw std::runtime_error(INITIAL_KIT_TOO_BIG);
    }

    std::array<item_t, INVENTORY_SLOTS> res{};
    for (size_t i = 0; i < names.size(); ++i) {
        res[i] = parseKitItem(names[i]);
    }
    return res;
}

std::map<NPCType, NPCConfig> ConfigParser::parseNPCs() const {
    std::map<NPCType, NPCConfig> result;
    for (const auto& id: parseStringArray("global_config.npcs.npcs")) {
        result.emplace(parseNPCType(id), parseNPC(id));
    }
    return result;
}

NPCConfig ConfigParser::parseNPC(const std::string& id) const {
    const std::string base = "global_config.npcs." + id;
    const auto commands = parseStringArray(base + ".commands");
    const auto products = parseStringArray(base + ".products");

    std::vector<item_t> items;
    items.reserve(products.size());
    std::transform(
            products.begin(), products.end(), std::back_inserter(items),
            [&](const std::string& product) { return parseItem(base + ".catalog." + product); });

    NPCConfig cfg{require<std::string>(base + ".name"),
                  std::set<std::string>(commands.begin(), commands.end()), std::move(items)};
    cfg.daily_items = optionalInt(base + ".daily_items").value_or(0);
    return cfg;
}

item_t ConfigParser::parseItem(const std::string& path) const {
    const ItemCategory category = parseCategory(require<std::string>(path + ".category"));
    if (category == ItemCategory::Seed || category == ItemCategory::Crop) {
        return parseCropProduct(path, category);
    }
    if (category == ItemCategory::Animal || category == ItemCategory::AnimalProducts) {
        return parseAnimalProduct(path, category);
    }

    if (category == ItemCategory::Mineral) {
        return parseMineralProduct(path);
    }

    item_t item{};
    item.category = category;
    item.type = parseType(require<std::string>(path + ".type"));
    item.quality = ItemQuality::BASE;
    item.quantity = std::nullopt;
    item.buy_price = require<uint16_t>(path + ".buy_price");
    item.sell_price = require<uint16_t>(path + ".sell_price");


    if (*item.buy_price != 0 && *item.sell_price != 0 && *item.buy_price >= *item.sell_price) {
        throw std::runtime_error(BUY_PRICE_NOT_BELOW_SELL + path + "'");
    }
    return item;
}

std::array<float, QUALITY_LEVELS> ConfigParser::parseQualityMultipliers() const {
    const std::string base = "global_config.quality_multipliers.";
    return {require<float>(base + "base"), require<float>(base + "good"),
            require<float>(base + "excellent"), require<float>(base + "incredible"),
            require<float>(base + "perfect")};
}

std::map<ItemType, CropConfig> ConfigParser::parseCrops() const {
    std::map<ItemType, CropConfig> result;
    for (const auto& id: parseStringArray("global_config.crops.crops")) {
        const CropConfig crop = parseCrop(id);
        result.emplace(crop.seed_type, crop);
    }
    return result;
}

CropConfig ConfigParser::parseCrop(const std::string& id) const {
    const std::string base = "global_config.crops." + id;

    CropConfig crop;
    crop.crop_type = parseType(require<std::string>(base + ".type"));
    crop.seed_type = parseType(require<std::string>(base + ".seed_type"));
    crop.seed_price = require<uint16_t>(base + ".seed_price");
    crop.base_price = require<uint16_t>(base + ".base_price");
    crop.waterings_per_day =
            requireInRange<uint8_t>(base + ".waterings_per_day", 0, MAX_WATERINGS_PER_DAY);
    crop.days_to_harvest = requireInRange<uint8_t>(base + ".days_to_harvest", 0, MAX_DAYS);
    crop.care_rate = require<float>(base + ".care_rate");
    crop.time_rate = require<float>(base + ".time_rate");
    crop.extra_units_per_day = require<float>(base + ".extra_units_per_day");
    return crop;
}

item_t ConfigParser::parseCropProduct(const std::string& path, ItemCategory category) const {
    const CropConfig crop = parseCrop(require<std::string>(path + ".crop"));

    item_t item{};
    item.category = category;
    item.quality = ItemQuality::BASE;
    item.quantity = std::nullopt;
    if (category == ItemCategory::Seed) {
        item.type = crop.seed_type;
        item.buy_price = 0;
        item.sell_price = crop.seed_price;
    } else {
        item.type = crop.crop_type;
        item.buy_price = crop.base_price;
        item.sell_price = 0;
    }
    return item;
}

std::map<ItemType, AnimalConfig> ConfigParser::parseAnimals() const {
    std::map<ItemType, AnimalConfig> result;
    for (const auto& id: parseStringArray("global_config.animals.animals")) {
        const AnimalConfig animal = parseAnimal(id);
        result.emplace(animal.animal_type, animal);
    }
    return result;
}

AnimalConfig ConfigParser::parseAnimal(const std::string& id) const {
    const std::string base = "global_config.animals." + id;

    AnimalConfig animal;
    animal.animal_type = parseType(require<std::string>(base + ".type"));
    animal.product_type = parseType(require<std::string>(base + ".product"));
    animal.price = require<uint16_t>(base + ".price");
    animal.product_price = require<uint16_t>(base + ".product_price");
    animal.days_per_product = requireInRange<uint8_t>(base + ".days_per_product", 0, MAX_DAYS);
    animal.max_per_farm = requireInRange<uint8_t>(base + ".max_per_farm", 0, MAX_ANIMALS_PER_FARM);
    animal.buyback_price = require<uint16_t>(base + ".buyback_price");
    return animal;
}

item_t ConfigParser::parseAnimalProduct(const std::string& path, ItemCategory category) const {
    const AnimalConfig animal = parseAnimal(require<std::string>(path + ".animal"));

    item_t item{};
    item.category = category;
    item.quality = ItemQuality::BASE;
    item.quantity = std::nullopt;
    if (category == ItemCategory::Animal) {
        item.type = animal.animal_type;
        item.buy_price = animal.buyback_price;
        item.sell_price = animal.price;  // el jugador paga esto
    } else {
        item.type = animal.product_type;
        item.buy_price = animal.product_price;  // el NPC paga esto
        item.sell_price = 0;
    }
    return item;
}

std::map<ItemType, MineralConfig> ConfigParser::parseMinerals() const {
    std::map<ItemType, MineralConfig> result;
    for (const auto& id: parseStringArray("global_config.minerals.minerals")) {
        const MineralConfig mineral = parseMineral(id);
        result.emplace(mineral.mineral_type, mineral);
    }
    return result;
}

MineralConfig ConfigParser::parseMineral(const std::string& id) const {
    const std::string base = "global_config.minerals." + id;

    MineralConfig mineral{};

    mineral.mineral_type = parseType(require<std::string>(base + ".type"));
    mineral.price = require<uint16_t>(base + ".price");

    mineral.spawn_weight = require<uint16_t>(base + ".spawn_weight");
    mineral.hits_to_break = requireInRange<uint8_t>(base + ".hits_to_break", 1, MAX_UINT8);

    mineral.break_chance = optionalInt(base + ".break_chance").value_or(0);
    mineral.orc_horde_chance = optionalInt(base + ".orc_horde_chance").value_or(0);
    mineral.min_room = optionalInt(base + ".min_room").value_or(1);

    return mineral;
}

item_t ConfigParser::parseMineralProduct(const std::string& path) const {
    const MineralConfig mineral = parseMineral(require<std::string>(path + ".mineral"));

    item_t item{};
    item.category = ItemCategory::Mineral;
    item.type = mineral.mineral_type;
    item.quality = ItemQuality::BASE;
    item.quantity = std::nullopt;
    item.buy_price = mineral.price;
    item.sell_price = 0;
    return item;
}
