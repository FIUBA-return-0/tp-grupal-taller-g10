#include "config_parser.h"

#include <unordered_map>

/* TODO: ParseException */

ConfigParser::ConfigParser(const std::string& path): tbl(toml::parse_file(path)) {}

GameConfig ConfigParser::parseGameConfig() const {
    GameConfig cfg;
    cfg.day_velocity = parseDayVelocity(require<std::string>("global_config.day_velocity"));
    cfg.player_config = parsePlayerConfig();
    cfg.enemies_config = parseEnemiesConfig();
    return cfg;
}

DayVelocity ConfigParser::parseDayVelocity(const std::string& s) const {
    const std::unordered_map<std::string, DayVelocity> names = {
            {"low", DayVelocity::slow},
            {"medium", DayVelocity::medium},
            {"fast", DayVelocity::fast},
    };

    auto it = names.find(s);
    if (it == names.end()) {
        throw std::runtime_error("day_velocity inválido en config.toml: " + s);
    }
    return it->second;
}

PlayerConfig ConfigParser::parsePlayerConfig() const {
    PlayerConfig cfg;
    cfg.default_energy = require<float>("global_config.player.default_energy");
    cfg.default_hp = require<float>("global_config.player.default_hp");
    cfg.default_weapon_dmg = require<float>("global_config.player.default_weapon_dmg");
    return cfg;
}

EnemiesConfig ConfigParser::parseEnemiesConfig() const {
    EnemiesConfig cfg;

    const auto* names = tbl.at_path("global_config.enemies.enemies").as_array();
    if (!names) {
        throw std::runtime_error(
                "Falta 'global_config.enemies.enemies' o no es un array en config.toml");
    }

    for (const auto& node: *names) {
        auto name = node.value<std::string>();
        if (!name) {
            throw std::runtime_error("'global_config.enemies.enemies' debe contener solo strings");
        }

        Enemy enemy = parseEnemy(*name);
        cfg.enemies.push_back(enemy);
        cfg.enemies_hp[enemy] = require<float>("global_config.enemies.hp." + *name);
        cfg.enemies_dmg[enemy] = require<float>("global_config.enemies.damage." + *name);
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
