#include "config_parser.h"

#include <set>
#include <utility>

#include "../common/item_type.h"
#include "../common/types_temp.h"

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

Enemy ConfigParser::parseEnemy(const std::string& s) const {
    static const std::unordered_map<std::string, Enemy> names = {
            {"skeleton", Enemy::skeleton},
            {"orc", Enemy::orc},
            {"vampire", Enemy::vampire},
            {"skull", Enemy::skull},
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
            {"table", ItemType::TABLE},
            {"chair", ItemType::CHAIR},
    };
    return parseEnum(s, names, "ItemType");
}

GameConfig ConfigParser::parseGameConfig() const {
    GameConfig cfg;
    cfg.day_velocity = parseDayVelocity(require<std::string>("global_config.day_velocity"));
    cfg.player_config = parsePlayerConfig();
    cfg.enemies_config = parseEnemiesConfig();
    cfg.npcs = parseNPCs();
    cfg.initial_kit = parseInitialKit();
    return cfg;
}

PlayerConfig ConfigParser::parsePlayerConfig() const {
    PlayerConfig cfg;
    cfg.default_energy =
            requireInRange<float>("global_config.player.default_energy", 0.0f, 1000.0f);
    cfg.default_hp = requireInRange<float>("global_config.player.default_hp", 0.0f, 1000.0f);
    cfg.default_weapon_dmg =
            requireInRange<float>("global_config.player.weapon_damage", 0.0f, 200.0f);
    return cfg;
}

EnemiesConfig ConfigParser::parseEnemiesConfig() const {
    const std::string base = "global_config.enemies.";
    EnemiesConfig cfg;

    for (const auto& name: parseStringArray(base + "enemies")) {
        const Enemy enemy = parseEnemy(name);
        cfg.enemies.push_back(enemy);
        cfg.enemies_hp[enemy] = requireInRange<float>(base + "enemies_hp." + name, 0.0f, 700.0f);
        cfg.enemies_dmg[enemy] =
                requireInRange<float>(base + "enemies_damage." + name, 0.0f, 150.0f);
    }
    return cfg;
}

item_t ConfigParser::parseKitItem(const std::string& name) const {
    const int quality = requireKey<int>("global_config.initial_kit_states", name);
    if (quality < 0 || quality > static_cast<int>(ItemQuality::PERFECT)) {
        throw std::runtime_error("Calidad fuera de rango para '" + name +
                                 "' en initial_kit_states");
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

std::array<item_t, 9> ConfigParser::parseInitialKit() const {
    const auto names = parseStringArray("global_config.initial_kit");
    if (names.size() > 9) {
        throw std::runtime_error("initial_kit tiene más de 9 ítems");
    }

    std::array<item_t, 9> res{};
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

    return NPCConfig{require<std::string>(base + ".name"),
                     std::set<std::string>(commands.begin(), commands.end()), std::move(items)};
}

item_t ConfigParser::parseItem(const std::string& path) const {
    item_t item{};
    item.category = parseCategory(require<std::string>(path + ".category"));
    item.type = parseType(require<std::string>(path + ".type"));
    item.quality = ItemQuality::BASE;
    item.quantity = std::nullopt;
    item.buy_price = require<uint16_t>(path + ".buy_price");
    item.sell_price = require<uint16_t>(path + ".sell_price");

    if (*item.buy_price != 0 && *item.sell_price != 0 && *item.buy_price >= *item.sell_price) {
        throw std::runtime_error("buy_price debe ser < sell_price en '" + path + "'");
    }
    return item;
}
