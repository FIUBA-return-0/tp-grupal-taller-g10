#include "configuration.h"

#include "common/paths.h"

Configuration::Configuration():
        config_file(paths::config("config.toml")),
        parser(config_file),
        game_config(parser.parseGameConfig()) {}

Configuration* Configuration::getInstance() {
    static Configuration instance;
    return &instance;
}

const GameConfig& Configuration::getGameConfig() const { return game_config; }
