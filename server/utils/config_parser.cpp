#include "config_parser.h"

#include <algorithm>
#include <set>
#include <utility>

#include "../../common/item_type.h"
#include "../../common/types_temp.h"

/* TODO: ParseException */

ConfigParser::ConfigParser(const std::string& path): TOMLParser(path) {}

DayVelocity ConfigParser::parseDayVelocity(const std::string& s) const {
    const std::unordered_map<std::string, DayVelocity> names = {
            {"slow", DayVelocity::slow},
            {"medium", DayVelocity::medium},
            {"fast", DayVelocity::fast},
    };

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("day_velocity inválido en config.toml: " + s);
    }
    return it->second;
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

std::array<item_t, 9> ConfigParser::parseInitialKit() const {
    std::array<item_t, 9> res{};
    size_t index = 0;

    for (const auto& name: parseStringArray("global_config.initial_kit")) {
        if (index >= res.size())
            throw std::runtime_error("initial_kit tiene más de 9 ítems");

        auto quality = tbl["global_config"]["initial_kit_states"][name].value<int>();
        if (!quality || *quality < 0 || *quality > static_cast<int>(ItemQuality::PERFECT))
            throw std::runtime_error("Calidad faltante o fuera de rango para '" + name +
                                     "' en initial_kit_states");

        auto category = tbl["global_config"]["initial_kit_categories"][name].value<std::string>();
        if (!category)
            throw std::runtime_error("Categoría faltante para '" + name +
                                     "' en initial_kit_categories");

        item_t item{};
        item.type = parseType(name);
        item.category = parseCategory(*category);
        item.quality = static_cast<ItemQuality>(*quality);
        item.quantity = 1;
        item.buy_price = std::nullopt;
        item.sell_price = std::nullopt;
        res[index++] = item;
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

    std::string name = require<std::string>(base + ".name");
    auto commands = parseStringArray(base + ".commands");

    std::vector<item_t> items;
    const auto products = parseStringArray(base + ".products");

    items.reserve(products.size());
    std::transform(
            products.begin(), products.end(), std::back_inserter(items),
            [&](const std::string& product) { return parseItem(base + ".catalog." + product); });

    return NPCConfig{std::move(name), std::set<std::string>(commands.begin(), commands.end()),
                     std::move(items)};
}

ItemType ConfigParser::parseType(const std::string& name) const {
    const std::unordered_map<std::string, ItemType> types = {
            // animals
            {"cow", ItemType::COW},
            {"chicken", ItemType::CHICKEN},
            // tools
            {"pickaxe", ItemType::PICKAXE},
            {"shovel", ItemType::SHOVEL},
            {"sword", ItemType::SWORD},
            {"watering pot", ItemType::WATERING_CAN},
            // ores
            {"coal", ItemType::COAL},
            {"lapis lazuli", ItemType::LAPIS_LAZULI},
            {"silver", ItemType::SILVER},
            {"gold", ItemType::GOLD},
            // seeds
            {"strawberry seeds", ItemType::STRAWBERRY_SEEDS},
            {"spring onion seeds", ItemType::SPRING_ONION_SEEDS},
            {"potato seeds", ItemType::POTATO_SEEDS},
            {"pumpkin seeds", ItemType::PUMPKIN_SEEDS},
            // products
            {"strawberry", ItemType::STRAWBERRY},
            {"spring onion", ItemType::SPRING_ONION},
            {"potato", ItemType::POTATO},
            {"pumpkin", ItemType::PUMPKIN},
            {"milk", ItemType::MILK},
            {"egg", ItemType::EGG},
            // structures
            {"chest", ItemType::CHEST},
            {"bed", ItemType::BED},
            {"table", ItemType::TABLE},
            {"chair", ItemType::CHAIR},
    };

    auto it = types.find(name);
    if (it == types.end())
        throw std::runtime_error("ItemType desconocido: '" + name + "'");
    return it->second;
}

item_t ConfigParser::parseItem(const std::string& path) const {
    item_t item{};
    item.category = parseCategory(require<std::string>(path + ".category"));
    item.type = parseType(require<std::string>(path + ".type"));
    item.quality = ItemQuality::BASE;  // los ítems de NPC no tienen calidad propia
    item.quantity = std::nullopt;      // ilimitados
    item.buy_price = require<uint16_t>(path + ".buy_price");
    item.sell_price = require<uint16_t>(path + ".sell_price");

    if (*item.buy_price != 0 && *item.sell_price != 0 && *item.buy_price >= *item.sell_price) {
        throw std::runtime_error("buy_price debe ser < sell_price en '" + path + "'");
    }
    return item;
}

NPCType ConfigParser::parseNPCType(const std::string& s) const {
    const std::unordered_map<std::string, NPCType> names = {{"marnie", NPCType::Marnie},
                                                            {"pierre", NPCType::Pierre},
                                                            {"clint", NPCType::Clint},
                                                            {"robin", NPCType::Robin}};

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("NPC inválido en config.toml: " + s);
    }
    return it->second;
}

ItemCategory ConfigParser::parseCategory(const std::string& s) const {
    const std::unordered_map<std::string, ItemCategory> names = {
            {"Animal", ItemCategory::Animal},   {"Seed", ItemCategory::Seed},
            {"Crop", ItemCategory::Crop},       {"AnimalProducts", ItemCategory::AnimalProducts},
            {"Mineral", ItemCategory::Mineral}, {"Decoration", ItemCategory::Decoration},
            {"Tool", ItemCategory::Tool}};

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("categoría inválida en config.toml: " + s);
    }
    return it->second;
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
    EnemiesConfig cfg;

    for (const auto& name: parseStringArray("global_config.enemies.enemies")) {
        EnemyType enemy = parseEnemy(name);
        cfg.enemies.push_back(enemy);
        cfg.enemies_hp[enemy] =
                requireInRange<float>("global_config.enemies.enemies_hp." + name, 0.0f, 700.0f);
        cfg.enemies_dmg[enemy] =
                requireInRange<float>("global_config.enemies.enemies_damage." + name, 0.0f, 150.0f);
    }
    return cfg;
}

EnemyType ConfigParser::parseEnemy(const std::string& s) const {
    const std::unordered_map<std::string, EnemyType> names = {{"skeleton", EnemyType::skeleton},
                                                              {"orc", EnemyType::orc},
                                                              {"vampire", EnemyType::vampire},
                                                              {"skull", EnemyType::skull}};

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("enemigo inválido en config.toml: " + s);
    }
    return it->second;
}
