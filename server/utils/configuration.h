#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <string>

#include <toml++/toml.hpp>

#include "../../common/configuration_structs.h"

#include "config_parser.h"

class Configuration {
public:
    static Configuration* getInstance();
    [[nodiscard]] const GameConfig& getGameConfig() const;

    Configuration(const Configuration&) = delete;
    Configuration& operator=(const Configuration&) = delete;

private:
    Configuration();
    std::string config_file;
    ConfigParser parser;
    const GameConfig game_config;
};

#endif
