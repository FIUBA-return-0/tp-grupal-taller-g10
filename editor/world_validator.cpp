#include "world_validator.h"

#include <algorithm>
#include <stdexcept>

using namespace editor;  // NOLINT(build/namespaces)

void WorldValidator::validate(const std::vector<Scenario>& scenarios, const Catalog& catalog) {
    int dungeon_counter = 0;
    for (const auto& scenario: scenarios) {
        if (scenario.getName() == "farm")
            validateFarm(catalog, scenario);
        if (scenario.getName().starts_with("dungeon")) {
            validateDungeon(catalog, scenario);
            dungeon_counter++;
        }
        if (scenario.getName() == "town")
            validateTown(catalog, scenario);
        if (scenario.getName().ends_with("bundle"))
            validateBundleRoom(catalog, scenario);
        if (scenario.getName() == "community_center")
            validateCommunityCenter(catalog, scenario);
    }
    if (dungeon_counter != 10)
        throw std::runtime_error("Dungeon: dungeon must have exactly 10 levels");
}

void WorldValidator::validateTown(const Catalog& catalog, const Scenario& town) {
    if (!lookForObjectInMap(catalog, town, ObjectRole::MARNIE))
        throw std::runtime_error("Town: missing Marnie's shop");
    if (!lookForObjectInMap(catalog, town, ObjectRole::CLINT))
        throw std::runtime_error("Town: missing Clint's shop");
    if (!lookForObjectInMap(catalog, town, ObjectRole::PIERRE))
        throw std::runtime_error("Town: missing Pierre's shop");
    if (!lookForObjectInMap(catalog, town, ObjectRole::ROBIN))
        throw std::runtime_error("Town: missing Robin's shop");
    if (!lookForObjectInMap(catalog, town, ObjectRole::COMMUNITY_CENTER))
        throw std::runtime_error("Town: missing community center");
    if (!lookForObjectInMap(catalog, town, ObjectRole::TO_FARM))
        throw std::runtime_error("Town: missing to_farm teleport");
}

void WorldValidator::validateFarm(const Catalog& catalog, const Scenario& farm) {
    if (!lookForObjectInMap(catalog, farm, ObjectRole::TO_TOWN))
        throw std::runtime_error("Farm: missing to_town teleport");
    if (!lookForObjectInMap(catalog, farm, ObjectRole::DUNGEON_ENTRANCE))
        throw std::runtime_error("Farm: missing dungeon_entrance teleport");
    if (!lookForObjectInMap(catalog, farm, ObjectRole::CABIN))
        throw std::runtime_error("Farm: missing at least one cabin");
    if (!lookForObjectInMap(catalog, farm, ObjectRole::PLAYER_SPAWN))
        throw std::runtime_error("Farm: missing player spawn");
}

void WorldValidator::validateDungeon(const Catalog& catalog, const Scenario& dungeon) {
    const auto level = dungeon.getName().substr(7);
    if (!lookForObjectInMap(catalog, dungeon, ObjectRole::LEVEL_ENTRANCE))
        throw std::runtime_error("Dungeon at level " + level + ": missing level_entrance teleport");

    if (level != "10" && !lookForObjectInMap(catalog, dungeon, ObjectRole::LEVEL_DESCENT))
        throw std::runtime_error("Dungeon at level " + level + ": missing level_descent teleport");

    if (!lookForObjectInMap(catalog, dungeon, ObjectRole::TO_FARM))
        throw std::runtime_error("Dungeon at level " + level + ": missing to_farm teleport");
}

// TOdo: meter en un diccionario para que no quede tan horrible
void WorldValidator::validateCommunityCenter(const Catalog& catalog, const Scenario& center) {
    if (!lookForObjectInMap(catalog, center, ObjectRole::ANIMALS_BUNDLE))
        throw std::runtime_error("Community Center: teleport to animal bundle room not found");
    if (!lookForObjectInMap(catalog, center, ObjectRole::MINE_BUNDLE))
        throw std::runtime_error("Community Center: teleport to mine bundle room not found");
    if (!lookForObjectInMap(catalog, center, ObjectRole::FARM_BUNDLE))
        throw std::runtime_error("Community Center: teleport to farm bundle room not found");
    if (!lookForObjectInMap(catalog, center, ObjectRole::GOLD_BUNDLE))
        throw std::runtime_error("Community Center: teleport to gold bundle room not found");
    if (!lookForObjectInMap(catalog, center, ObjectRole::ENEMY_BUNDLE))
        throw std::runtime_error("Community Center: teleport to enemy bundle room not found");
    if (!lookForObjectInMap(catalog, center, ObjectRole::TO_TOWN))
        throw std::runtime_error("Community Center: teleport to town not found");
}

void WorldValidator::validateBundleRoom(const Catalog& catalog, const Scenario& room) {
    if (!lookForObjectInMap(catalog, room, ObjectRole::TO_COMMUNITY_CENTER))
        throw std::runtime_error(room.getName() + ": teleoprt to community center not found");
}

bool WorldValidator::lookForObjectInMap(const Catalog& catalog, const Scenario& scenario,
                                        ObjectRole role) {
    const auto& objects = scenario.getObjects();
    return std::ranges::any_of(objects.begin(), objects.end(), [role, catalog](const auto& o) {
        return catalog.getObject(o.definition_id).role == role;
    });
}
