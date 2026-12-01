#include "configuration.h"

#include "common/paths.h"
#include "server/constants.h"

Configuration::Configuration():
        config_file(paths::config(CONFIG_FILE)),
        parser(config_file),
        game_config(parser.parseGameConfig()) {}

Configuration* Configuration::getInstance() {
    static Configuration instance;
    return &instance;
}

const GameConfig& Configuration::getGameConfig() const { return game_config; }
