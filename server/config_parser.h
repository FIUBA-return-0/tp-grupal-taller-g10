#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <string>

#include <toml++/toml.hpp>

#include "../common/configuration_structs.h"

class ConfigParser {
public:
    explicit ConfigParser(const std::string& path);

    GameConfig parseGameConfig() const;

private:
    toml::table tbl;

    std::string requireString(const std::string& section, const std::string& key) const;

    DayVelocity parseDayVelocity(const std::string& s) const;
};

#endif
