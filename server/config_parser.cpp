#include "config_parser.h"

#include <algorithm>
#include <unordered_set>
#include <utility>

#include "../common/types_temp.h"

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
    static const std::unordered_map<std::string, ItemType> KIT_NAME_TO_TYPE = {
            {"pickaxe", ItemType::PICKAXE}, {"watering pot", ItemType::WATERING_CAN},
            {"shovel", ItemType::SHOVEL},   {"sword", ItemType::SWORD},
            {"bed", ItemType::BED},
    };

    std::array<item_t, 9> res{};  // inicializado en cero
    size_t index = 0;

    for (const auto& name: parseStringArray("global_config.initial_kit")) {
        if (index >= res.size())
            throw std::runtime_error("initial_kit tiene más de 9 ítems");

        auto typeIt = KIT_NAME_TO_TYPE.find(name);
        if (typeIt == KIT_NAME_TO_TYPE.end())
            throw std::runtime_error("Item desconocido en initial_kit: '" + name + "'");

        auto quality = tbl["global_config"]["initial_kit_states"][name].value<int>();
        if (!quality || *quality < 0 || *quality > static_cast<int>(ItemQuality::PERFECT))
            throw std::runtime_error("Calidad faltante o fuera de rango para '" + name +
                                     "' en initial_kit_states");

        item_t item{};
        item.type = typeIt->second;
        item.quality = static_cast<ItemQuality>(*quality);
        item.quantity = 1;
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

    std::vector<ItemConfig> items;
    const auto products = parseStringArray(base + ".products");

    items.reserve(products.size());
    std::transform(
            products.begin(), products.end(), std::back_inserter(items),
            [&](const std::string& product) { return parseItem(base + ".catalog." + product); });

    return NPCConfig{std::move(name),
                     std::unordered_set<std::string>(commands.begin(), commands.end()),
                     std::move(items)};
}

ItemConfig ConfigParser::parseItem(const std::string& path) const {
    ItemConfig item;
    item.category = parseCategory(require<std::string>(path + ".category"));
    item.name = require<std::string>(path + ".name");
    item.buy_price = optionalInt(path + ".buy_price");
    item.sell_price = optionalInt(path + ".sell_price");

    if (item.buy_price && item.sell_price && *item.sell_price >= *item.buy_price) {
        throw std::runtime_error("sell_price debe ser < buy_price en '" + path + "'");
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

Category ConfigParser::parseCategory(const std::string& s) const {
    const std::unordered_map<std::string, Category> names = {
            {"Animal", Category::Animal},   {"Seed", Category::Seed},
            {"Crop", Category::Crop},       {"AnimalProducts", Category::AnimalProducts},
            {"Mineral", Category::Mineral}, {"Decoration", Category::Decoration}};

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
        Enemy enemy = parseEnemy(name);
        cfg.enemies.push_back(enemy);
        cfg.enemies_hp[enemy] =
                requireInRange<float>("global_config.enemies.enemies_hp." + name, 0.0f, 700.0f);
        cfg.enemies_dmg[enemy] =
                requireInRange<float>("global_config.enemies.enemies_damage." + name, 0.0f, 150.0f);
    }
    return cfg;
}

Enemy ConfigParser::parseEnemy(const std::string& s) const {
    const std::unordered_map<std::string, Enemy> names = {{"skeleton", Enemy::skeleton},
                                                          {"orc", Enemy::orc},
                                                          {"vampire", Enemy::vampire},
                                                          {"skull", Enemy::skull}};

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("enemigo inválido en config.toml: " + s);
    }
    return it->second;
}
