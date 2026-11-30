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
    [[nodiscard]] std::array<item_t, INVENTORY_SLOTS> parseInitialKit() const;
    [[nodiscard]] item_t parseKitItem(const std::string& name) const;
    [[nodiscard]] PlayerConfig parsePlayerConfig() const;
    [[nodiscard]] EnemiesConfig parseEnemiesConfig() const;
    static EnemyType parseEnemy(const std::string& s);
    [[nodiscard]] std::map<NPCType, NPCConfig> parseNPCs() const;
    [[nodiscard]] NPCConfig parseNPC(const std::string& id) const;
    [[nodiscard]] item_t parseItem(const std::string& path) const;
    static NPCType parseNPCType(const std::string& s);
    static ItemType parseType(const std::string& name);
    static ItemCategory parseCategory(const std::string& s);
    [[nodiscard]] std::array<float, 5> parseQualityMultipliers() const;
    [[nodiscard]] std::map<ItemType, CropConfig> parseCrops() const;
    [[nodiscard]] CropConfig parseCrop(const std::string& id) const;
    [[nodiscard]] item_t parseCropProduct(const std::string& path, ItemCategory category) const;
    [[nodiscard]] std::map<ItemType, AnimalConfig> parseAnimals() const;
    [[nodiscard]] AnimalConfig parseAnimal(const std::string& id) const;
    [[nodiscard]] item_t parseAnimalProduct(const std::string& path, ItemCategory category) const;
    [[nodiscard]] std::map<ItemType, MineralConfig> parseMinerals() const;
    [[nodiscard]] MineralConfig parseMineral(const std::string& id) const;
    [[nodiscard]] item_t parseMineralProduct(const std::string& path) const;
};

#endif
