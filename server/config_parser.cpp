#include "config_parser.h"

#include <stdexcept>
#include <unordered_map>

ConfigParser::ConfigParser(const std::string& path): tbl(toml::parse_file(path)) {}

// cppcheck-suppress-begin uninitvar
// cppcheck-suppress-begin uninitStructMember


GameConfig ConfigParser::parseGameConfig() const {
    GameConfig cfg;
    cfg.day_velocity = parseDayVelocity(requireString("global_config", "day_velocity"));
    return cfg;
}

std::string ConfigParser::requireString(const std::string& section, const std::string& key) const {
    auto value = tbl[section][key].value<std::string>();
    if (!value) {
        throw std::runtime_error("Falta '" + section + "." + key +
                                 "' o no es un string en config.toml");
    }
    return *value;
}

DayVelocity ConfigParser::parseDayVelocity(const std::string& s) const {
    static const std::unordered_map<std::string, DayVelocity> names = {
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

// cppcheck-suppress-end uninitvar
// cppcheck-suppress-end uninitStructMember
