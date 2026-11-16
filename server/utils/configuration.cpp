#include "configuration.h"

Configuration* Configuration::instance = nullptr;
std::mutex Configuration::lock;

Configuration::Configuration(): config_file("config.toml"), parser(config_file) {}


Configuration* Configuration::getInstance() {
    std::lock_guard<std::mutex> mutex(lock);
    if (instance == nullptr) {
        instance = new Configuration();
    }
    return instance;
}

GameConfig Configuration::getGameConfig() { return parser.parseGameConfig(); }
