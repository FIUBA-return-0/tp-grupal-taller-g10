#ifndef WORLD_BUILDER_H
#define WORLD_BUILDER_H
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "dungeon/dungeon.h"

#include "map.h"


class House;

class GameState;

class WorldBuilder {

    std::unordered_map<std::string, House>& houses;
    std::unordered_map<std::string, npc_t>& npcs_by_map;
    const std::vector<map_t>& maps;
    const editor::Catalog& catalog;

    void placeNPC(NPCType type, Map& interior) const;
    static void linkBuildingPortals(Map& exterior, position_t door, Map& interior,
                                    ObjectRole exit_role, const editor::Catalog& catalog);
    void linkHouse(Map& exterior, position_t door, const map_t& interior_map, ObjectRole exit_role,
                   bool decoratable) const;

public:
    WorldBuilder(const WorldBuilder&) = delete;
    WorldBuilder& operator=(const WorldBuilder&) = delete;
    static std::optional<position_t> findPortalMarker(const Map& map,
                                                      const editor::Catalog& catalog,
                                                      ObjectRole role);
    static position_t findPortalArrival(const Map& map, position_t marker);
    static void linkPortal(Map& source, ObjectRole source_role, const Map& destination,
                           ObjectRole destination_role, const editor::Catalog& catalog);

    WorldBuilder(std::unordered_map<std::string, House>& houses,
                 std::unordered_map<std::string, npc_t>& npcs_by_map,
                 const std::vector<map_t>& maps, const editor::Catalog& catalog);
    void initializeHouses(Map& farm_map, Map& town_map, Map& community_center_map) const;
    static map_t findMap(const std::string& target, const std::vector<map_t>& maps);
    static std::vector<map_t> findDungeonMaps(const std::vector<map_t>& maps);
    void initializeBundleRooms(Map& com_center,
                               std::unordered_map<std::string, Map>& bundle_rooms) const;
    [[nodiscard]] position_t findFarmSpawn(const Map& farm_map) const;
    [[nodiscard]] static std::unordered_map<std::string, std::pair<std::string, position_t>>
            buildOverworldAnchors(const Map& farm_map, const Map& town_map,
                                  const std::vector<const Map*>& active_maps);
    void linkOverworldPortals(Map& farm_map, Map& town_map, Dungeon& dungeon) const;
};

#endif
