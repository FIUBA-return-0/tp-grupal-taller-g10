#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <stdexcept>
#include <string>

#include <toml++/toml.hpp>

#include "../common/configuration_structs.h"

class ConfigParser {
public:
    explicit ConfigParser(const std::string& path);

    GameConfig parseGameConfig() const;

private:
    toml::table tbl;

    template <typename T>
    T require(const std::string& path) const {
        auto value = tbl.at_path(path).template value<T>();
        if (!value) {
            throw std::runtime_error("Falta '" + path +
                                     "' o tiene un tipo inválido en config.toml");
        }
        return *value;
    }

    DayVelocity parseDayVelocity(const std::string& s) const;
    PlayerConfig parsePlayerConfig() const;
    EnemiesConfig parseEnemiesConfig() const;
    Enemy parseEnemy(const std::string& s) const;
};

#endif
