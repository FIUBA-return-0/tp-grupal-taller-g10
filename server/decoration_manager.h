#ifndef DECORATION_MANAGER_H
#define DECORATION_MANAGER_H

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "common/types_temp.h"

class Chest;
class Decoratable;
class Farm;
class House;
class IdGenerator;
class Player;

class DecorationManager {
public:
    DecorationManager(Farm& farm, std::unordered_map<std::string, House>& houses,
                      IdGenerator& global_ids);

    [[nodiscard]] bool canDecorate(const std::string& map_name) const;
    [[nodiscard]] bool hasDecorationAt(const std::string& map_name, const position_t& pos) const;
    [[nodiscard]] bool hasTypeAt(const std::string& map_name, const position_t& pos,
                                 ItemType type) const;
    [[nodiscard]] bool isNextToOwnBed(const Player& player) const;

    void placeDecoration(Player& player, const position_t& pos,
                         const std::vector<position_t>& occupied_positions);
    void removeDecoration(Player& player, const position_t& pos);

    Chest& openChest(const Player& player, const position_t& pos);
    Chest& getOpenChest(const Player& player);
    void closeChest(const std::string& username);

private:
    Chest& getChest(const Player& player, const position_t& pos);
    Decoratable* decoratableIn(const std::string& map_name);
    [[nodiscard]] const Decoratable* decoratableIn(const std::string& map_name) const;
    Decoratable& requireDecoratable(const std::string& map_name);

    Farm& farm;
    std::unordered_map<std::string, House>& houses;
    IdGenerator& global_ids;
    std::unordered_map<std::string, std::pair<std::string, position_t>> open_chests;
};

#endif
