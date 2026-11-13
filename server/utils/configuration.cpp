#include "configuration.h"

Configuration* Configuration::instance = nullptr;
std::mutex Configuration::lock;

Configuration::Configuration():
        config_file("config.toml"), parser(config_file), game_config(parser.parseGameConfig()) {}


Configuration* Configuration::getInstance() {
    std::lock_guard<std::mutex> mutex(lock);
    if (instance == nullptr) {
        instance = new Configuration();
    }
    return instance;
}

const GameConfig& Configuration::getGameConfig() const { return game_config; }
