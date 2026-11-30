#include "world_builder.h"

#include <algorithm>
#include <random>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

#include "common/paths.h"
#include "common/types_temp.h"
#include "dungeon/dungeon.h"
#include "entities/player.h"

#include "constants.h"
#include "house.h"
#include "json_parser.h"

namespace {

constexpr position_t CARDINAL_OFFSETS[] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
constexpr int NPC_FOOTPRINT_CELLS = 1;
constexpr std::size_t FIRST_DUNGEON_FLOOR = 1;
constexpr char CABIN_TEMPLATE_PATH[] = "./house_interior.json";
constexpr char CABIN_TEMPLATE_NAME[] = "interior_map";
constexpr char HOUSE_MAP_PREFIX[] = "house";
constexpr char LOCAL_MAP_PATH_PREFIX[] = "./";
constexpr char MAP_FILE_EXTENSION[] = ".json";
constexpr char NO_FREE_NPC_CELL[] = "No free cell for the NPC in ";
constexpr char NO_WALKABLE_ARRIVAL[] = "No walkable arrival next to portal in ";
constexpr char MISSING_BUILDING_EXIT[] = "Missing exit in ";
constexpr char MISSING_PORTAL_ARRIVAL[] = "Missing arrival marker for portal from ";
constexpr char PORTAL_DESTINATION_SEPARATOR[] = " to ";
constexpr char DUPLICATE_HOUSE[] = "Duplicate house in ";
constexpr char HOUSE_NAME_SEPARATOR[] = ": ";
constexpr char MAP_NOT_FOUND[] = "Map not found: ";
constexpr char NO_PLAYER_SPAWN[] = "No player spawn was found";
constexpr char UNKNOWN_MAP[] = "Unknown map: ";

std::string dungeonMapName(std::size_t floor) { return DUNGEON_MAP_PREFIX + std::to_string(floor); }

const std::unordered_map<ObjectRole, NPCType> NPC_FOR_HOUSE{
        {ObjectRole::MARNIE, NPCType::Marnie},
        {ObjectRole::PIERRE, NPCType::Pierre},
        {ObjectRole::CLINT, NPCType::Clint},
        {ObjectRole::ROBIN, NPCType::Robin},
};

}  // namespace

WorldBuilder::WorldBuilder(std::unordered_map<std::string, House>& houses,
                           std::unordered_map<std::string, npc_t>& npcs_by_map,
                           const std::vector<map_t>& maps, const editor::Catalog& catalog):
        houses(houses), npcs_by_map(npcs_by_map), maps(maps), catalog(catalog) {}

void WorldBuilder::placeNPC(NPCType type, Map& interior) const {
    // no lo pongo sobre la puerta ni al lado, asi no tapa la llegada del jugador
    const auto near_teleport = [&](const position_t& pos) {
        return interior.hasTeleportAt(pos) ||
               std::ranges::any_of(CARDINAL_OFFSETS, [&](const position_t& offset) {
                   return interior.hasTeleportAt(pos + offset);
               });
    };

    const auto& info = interior.getMapInfo();
    std::vector<position_t> candidates;
    for (int y = 0; y < info.height; ++y) {
        for (int x = 0; x < info.width; ++x) {
            const position_t pos{x, y};
            if (interior.can_move(pos) && !near_teleport(pos)) {
                candidates.push_back(pos);
            }
        }
    }
    if (candidates.empty()) {
        throw std::invalid_argument(NO_FREE_NPC_CELL + interior.getName());
    }

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<size_t> pick(0, candidates.size() - 1);
    const position_t spot = candidates[pick(rng)];
    // se bloquea la celda para que los jugadores no lo atraviesen
    interior.block(spot, NPC_FOOTPRINT_CELLS, NPC_FOOTPRINT_CELLS);
    npcs_by_map.insert_or_assign(interior.getName(), npc_t{type, spot});
}

/*
 * busca un objeto de un rol especifico en el mapa. Actualmente se utiliza solo para portales
 */
std::optional<position_t> WorldBuilder::findPortalMarker(const Map& map,
                                                         const editor::Catalog& catalog,
                                                         ObjectRole role) {
    const auto& objects = map.getMapInfo().objects;
    const auto marker = std::ranges::find_if(objects, [&](const auto& object) {
        return catalog.getObject(object.definition_id).role == role;
    });
    if (marker == objects.end()) {
        return std::nullopt;
    }
    return position_t{marker->x, marker->y};
}


/*
 * busca una landing position para un teleport visitando las celdas contiguas.
 */
position_t WorldBuilder::findPortalArrival(const Map& map, const position_t marker) {
    for (const auto offset: CARDINAL_OFFSETS) {
        const auto arrival = marker + offset;
        if (map.can_move(arrival)) {
            return arrival;
        }
    }
    throw std::invalid_argument(NO_WALKABLE_ARRIVAL + map.getName());
}

/*
 * vincula una estructura. Toma un exterior y donde se entra y lo relaciona con un interior y
 * donde se sale. (exterior,pos_entrada) <-> (interior,pos_salida)
 */
void WorldBuilder::linkBuildingPortals(Map& exterior, position_t door, Map& interior,
                                       ObjectRole exit_role, const editor::Catalog& catalog) {
    const auto exit = findPortalMarker(interior, catalog, exit_role);
    if (!exit) {
        throw std::invalid_argument(MISSING_BUILDING_EXIT + interior.getName());
    }
    const auto inside_arrival = findPortalArrival(interior, *exit);
    const auto outside_arrival = findPortalArrival(exterior, door);
    exterior.addTeleport(door, {interior.getName(), inside_arrival});
    interior.addTeleport(*exit, {exterior.getName(), outside_arrival});
}


void WorldBuilder::linkPortal(Map& source, ObjectRole source_role, const Map& destination,
                              ObjectRole destination_role, const editor::Catalog& catalog) {
    const auto source_marker = findPortalMarker(source, catalog, source_role);
    if (!source_marker) {
        return;
    }
    const auto destination_marker = findPortalMarker(destination, catalog, destination_role);
    if (!destination_marker) {
        throw std::invalid_argument(MISSING_PORTAL_ARRIVAL + source.getName() +
                                    PORTAL_DESTINATION_SEPARATOR + destination.getName());
    }

    source.addTeleport(
            *source_marker,
            Teleport{destination.getName(), findPortalArrival(destination, *destination_marker)});
}

/*
 * dada una casa y el mapa de su interior,crea la casa con su nombre y lo relaciona con un exterior
 * y un objeto de salida (farm para casas de jugadores y town para casa de npcs)
 */
void WorldBuilder::linkHouse(Map& exterior, const position_t door, const map_t& interior_map,
                             const ObjectRole exit_role, bool decoratable) const {

    const auto& name = interior_map.name;
    auto [house, inserted] = houses.try_emplace(name, interior_map, catalog, decoratable);
    if (!inserted) {
        throw std::invalid_argument(DUPLICATE_HOUSE + exterior.getName() + HOUSE_NAME_SEPARATOR +
                                    name);
    }

    linkBuildingPortals(exterior, door, *house->second.getMap(), exit_role, catalog);
}

void WorldBuilder::initializeHouses(Map& farm_map, Map& town_map, Map& community_center_map) const {
    const JsonParser parser(catalog);
    const auto cabin_template =
            parser.parseMapFile(paths::data(CABIN_TEMPLATE_PATH), CABIN_TEMPLATE_NAME);

    // casas
    int house_counter = 0;
    for (const auto& object: farm_map.getMapInfo().objects) {
        const auto& definition = catalog.getObject(object.definition_id);
        if (definition.role == ObjectRole::CABIN && definition.door_offset) {
            const auto& offset = *definition.door_offset;
            auto cabin_map = cabin_template;
            cabin_map.name = HOUSE_MAP_PREFIX + std::to_string(++house_counter);
            linkHouse(farm_map, {object.x + offset.x, object.y + offset.y}, cabin_map,
                      ObjectRole::TO_FARM, true);
        }
    }
    // npcs
    for (const auto& object: town_map.getMapInfo().objects) {
        const auto& definition = catalog.getObject(object.definition_id);
        const auto role = definition.role;
        if (definition.door_offset && (role == ObjectRole::MARNIE || role == ObjectRole::CLINT ||
                                       role == ObjectRole::PIERRE || role == ObjectRole::ROBIN)) {

            const auto& offset = *definition.door_offset;
            const auto interior = parser.parseMapFile(
                    paths::data(LOCAL_MAP_PATH_PREFIX + definition.id + MAP_FILE_EXTENSION),
                    definition.id);

            linkHouse(town_map, {object.x + offset.x, object.y + offset.y}, interior,
                      ObjectRole::TO_TOWN, false);
            placeNPC(NPC_FOR_HOUSE.at(role), *houses.at(interior.name).getMap());
        } else if (role == ObjectRole::COMMUNITY_CENTER && definition.door_offset) {
            const auto& offset = *definition.door_offset;
            linkBuildingPortals(town_map, {object.x + offset.x, object.y + offset.y},
                                community_center_map, ObjectRole::TO_TOWN, catalog);
        }
    }
}

map_t WorldBuilder::findMap(const std::string& target, const std::vector<map_t>& maps) {
    const auto it =
            std::ranges::find_if(maps, [&target](const auto& m) { return target == m.name; });

    if (it == maps.end())
        throw std::invalid_argument(MAP_NOT_FOUND + target);

    return *it;
}

std::vector<map_t> WorldBuilder::findDungeonMaps(const std::vector<map_t>& maps) {
    std::vector<map_t> dungeon_maps;
    dungeon_maps.reserve(Dungeon::LEVEL_COUNT);

    for (std::size_t floor = FIRST_DUNGEON_FLOOR; floor <= Dungeon::LEVEL_COUNT; ++floor) {
        dungeon_maps.push_back(findMap(dungeonMapName(floor), maps));
    }

    return dungeon_maps;
}

void WorldBuilder::initializeBundleRooms(Map& com_center,
                                         std::unordered_map<std::string, Map>& bundle_rooms) const {
    for (const auto& [name, rol]: role_names) {
        auto current_room = Map(findMap(name, maps), catalog);
        WorldBuilder::linkPortal(com_center, rol, current_room, ObjectRole::TO_COMMUNITY_CENTER,
                                 catalog);
        WorldBuilder::linkPortal(current_room, ObjectRole::TO_COMMUNITY_CENTER, com_center, rol,
                                 catalog);
        bundle_rooms.insert({name, std::move(current_room)});
    }
}

position_t WorldBuilder::findFarmSpawn(const Map& farm_map) const {
    const auto marker = WorldBuilder::findPortalMarker(farm_map, catalog, ObjectRole::PLAYER_SPAWN);
    if (!marker) {
        throw std::runtime_error(NO_PLAYER_SPAWN);
    }
    if (farm_map.can_move(*marker)) {
        return *marker;
    }
    return WorldBuilder::findPortalArrival(farm_map, *marker);
}

std::unordered_map<std::string, std::pair<std::string, position_t>>
        WorldBuilder::buildOverworldAnchors(const Map& farm_map, const Map& town_map,
                                            const std::vector<const Map*>& active_maps) {
    std::unordered_map<std::string, const Map*> maps_by_name;
    for (const Map* map: active_maps) {
        maps_by_name.try_emplace(map->getName(), map);
    }

    std::unordered_map<std::string, std::pair<std::string, position_t>> overworld_anchors;
    // recorrido en anchura desde farm y town: lo que se alcanza directo desde una puerta de ellos
    // queda anclado a esa puerta, y lo que esta mas adentro (habitaciones del community center,
    // pisos de la mina) hereda el ancla del lugar por el que se llega
    std::vector<std::string> pending;
    for (const auto* outside: {&farm_map, &town_map}) {
        for (const auto& [door, teleport]: outside->getTeleports()) {
            const auto& inside = teleport.destination_map;
            if (inside == FARM_MAP_NAME || inside == TOWN_MAP_NAME) {
                continue;
            }
            if (overworld_anchors.try_emplace(inside, outside->getName(), door).second) {
                pending.push_back(inside);
            }
        }
    }
    for (size_t i = 0; i < pending.size(); ++i) {
        const auto& name = pending[i];
        const auto map = maps_by_name.find(name);
        if (map == maps_by_name.end()) {
            throw std::invalid_argument(UNKNOWN_MAP + name);
        }
        const auto anchor = overworld_anchors.at(name);
        for (const auto& teleport: map->second->getTeleports() | std::views::values) {
            const auto& next = teleport.destination_map;
            if (next == FARM_MAP_NAME || next == TOWN_MAP_NAME) {
                continue;
            }
            if (overworld_anchors.try_emplace(next, anchor).second) {
                pending.push_back(next);
            }
        }
    }
    return overworld_anchors;
}
void WorldBuilder::linkOverworldPortals(Map& farm_map, Map& town_map, Dungeon& dungeon) const {
    Map& first_floor = dungeon.getLevelFromName(dungeonMapName(FIRST_DUNGEON_FLOOR)).map;
    linkPortal(farm_map, ObjectRole::TO_TOWN, town_map, ObjectRole::TO_FARM, catalog);
    linkPortal(town_map, ObjectRole::TO_FARM, farm_map, ObjectRole::TO_TOWN, catalog);
    linkPortal(farm_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);
    linkPortal(town_map, ObjectRole::DUNGEON_ENTRANCE, first_floor, ObjectRole::LEVEL_ENTRANCE,
               catalog);
    linkPortal(first_floor, ObjectRole::LEVEL_ENTRANCE, farm_map, ObjectRole::DUNGEON_ENTRANCE,
               catalog);

    for (size_t floor = FIRST_DUNGEON_FLOOR; floor <= Dungeon::LEVEL_COUNT; ++floor) {
        Map& current = dungeon.getLevelFromName(dungeonMapName(floor)).map;
        WorldBuilder::linkPortal(current, ObjectRole::TO_FARM, farm_map,
                                 ObjectRole::DUNGEON_ENTRANCE, catalog);
        if (floor < Dungeon::LEVEL_COUNT) {
            Map& next = dungeon.getLevelFromName(dungeonMapName(floor + 1)).map;
            WorldBuilder::linkPortal(current, ObjectRole::LEVEL_DESCENT, next,
                                     ObjectRole::LEVEL_ENTRANCE, catalog);
            WorldBuilder::linkPortal(next, ObjectRole::LEVEL_ENTRANCE, current,
                                     ObjectRole::LEVEL_DESCENT, catalog);
        }
    }
}
