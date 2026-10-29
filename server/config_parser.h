#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include <toml++/toml.hpp>

#include "../common/configuration_structs.h"
#include "entities/npc_utils/npc_attributes.h"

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
    template <typename T>
    T requireInRange(const std::string& path, T min_excl, T max_excl) const {
        const T value = require<T>(path);
        if (value <= min_excl || value >= max_excl) {
            throw std::runtime_error("'" + path + "' fuera de rango en config.toml");
        }
        return value;
    }
    DayVelocity parseDayVelocity(const std::string& s) const;
    PlayerConfig parsePlayerConfig() const;
    EnemiesConfig parseEnemiesConfig() const;
    Enemy parseEnemy(const std::string& s) const;
    std::vector<std::string> parseStringArray(const std::string& path) const;
    std::optional<int> optionalInt(const std::string& path) const;
    std::map<NPCType, NPCConfig> parseNPCs() const;
    NPCConfig parseNPC(const std::string& id) const;
    ItemConfig parseItem(const std::string& path) const;
    NPCType parseNPCType(const std::string& s) const;
    Category parseCategory(const std::string& s) const;
};

#endif
