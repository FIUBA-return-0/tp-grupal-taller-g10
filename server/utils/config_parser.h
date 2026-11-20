#ifndef CONFIG_PARSER_H
#define CONFIG_PARSER_H

#include <array>
#include <map>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include <toml++/toml.hpp>

#include "../../common/configuration_structs.h"
#include "../../common/types_temp.h"
#include "common/npc_type.h"

#include "toml_parser.h"

class ConfigParser: public TOMLParser {
public:
    explicit ConfigParser(const std::string& path);

    GameConfig parseGameConfig() const;

private:
    DayVelocity parseDayVelocity(const std::string& s) const;
    std::array<item_t, 9> parseInitialKit() const;
    item_t parseKitItem(const std::string& name) const;
    PlayerConfig parsePlayerConfig() const;
    EnemiesConfig parseEnemiesConfig() const;
    EnemyType parseEnemy(const std::string& s) const;
    std::map<NPCType, NPCConfig> parseNPCs() const;
    NPCConfig parseNPC(const std::string& id) const;
    item_t parseItem(const std::string& path) const;
    NPCType parseNPCType(const std::string& s) const;
    ItemType parseType(const std::string& name) const;
    ItemCategory parseCategory(const std::string& s) const;
    std::array<float, 5> parseQualityMultipliers() const;
    std::map<ItemType, CropConfig> parseCrops() const;
    CropConfig parseCrop(const std::string& id) const;
    item_t parseCropProduct(const std::string& path, ItemCategory category) const;
    std::map<ItemType, AnimalConfig> parseAnimals() const;
    AnimalConfig parseAnimal(const std::string& id) const;
    item_t parseAnimalProduct(const std::string& path, ItemCategory category) const;
    std::map<ItemType, MineralConfig> parseMinerals() const;
    MineralConfig parseMineral(const std::string& id) const;
    item_t parseMineralProduct(const std::string& path) const;
    std::map<ItemType, DecorationConfig> parseDecorations() const;
};

#endif
