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
#include "common/inventory_rules.h"
#include "common/npc_type.h"

#include "toml_parser.h"

class ConfigParser: public TOMLParser {
public:
    explicit ConfigParser(const std::string& path);

    GameConfig parseGameConfig() const;

private:
    static DayVelocity parseDayVelocity(const std::string& s);
    std::array<item_t, INVENTORY_SLOTS> parseInitialKit() const;
    item_t parseKitItem(const std::string& name) const;
    PlayerConfig parsePlayerConfig() const;
    EnemiesConfig parseEnemiesConfig() const;
    static EnemyType parseEnemy(const std::string& s);
    std::map<NPCType, NPCConfig> parseNPCs() const;
    NPCConfig parseNPC(const std::string& id) const;
    item_t parseItem(const std::string& path) const;
    static NPCType parseNPCType(const std::string& s);
    static ItemType parseType(const std::string& name);
    static ItemCategory parseCategory(const std::string& s);
    std::array<float, QUALITY_LEVELS> parseQualityMultipliers() const;
    std::map<ItemType, CropConfig> parseCrops() const;
    CropConfig parseCrop(const std::string& id) const;
    item_t parseCropProduct(const std::string& path, ItemCategory category) const;
    std::map<ItemType, AnimalConfig> parseAnimals() const;
    AnimalConfig parseAnimal(const std::string& id) const;
    item_t parseAnimalProduct(const std::string& path, ItemCategory category) const;
    std::map<ItemType, MineralConfig> parseMinerals() const;
    MineralConfig parseMineral(const std::string& id) const;
    item_t parseMineralProduct(const std::string& path) const;
};

#endif
