#include "world_validator.h"

#include <algorithm>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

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
    static const std::pair<ObjectRole, std::string> required_objects[] = {
            {ObjectRole::MARNIE, "Town: missing Marnie's shop"},
            {ObjectRole::CLINT, "Town: missing Clint's shop"},
            {ObjectRole::PIERRE, "Town: missing Pierre's shop"},
            {ObjectRole::ROBIN, "Town: missing Robin's shop"},
            {ObjectRole::COMMUNITY_CENTER, "Town: missing community center"},
            {ObjectRole::TO_FARM, "Town: missing to_farm teleport"},
    };

    for (const auto& [role, error]: required_objects) {
        if (!lookForObjectInMap(catalog, town, role))
            throw std::runtime_error(error);
    }
}

void WorldValidator::validateFarm(const Catalog& catalog, const Scenario& farm) {
    static const std::pair<ObjectRole, std::string> required_objects[] = {
            {ObjectRole::TO_TOWN, "Farm: missing to_town teleport"},
            {ObjectRole::DUNGEON_ENTRANCE, "Farm: missing dungeon_entrance teleport"},
            {ObjectRole::CABIN, "Farm: missing at least one cabin"},
            {ObjectRole::PLAYER_SPAWN, "Farm: missing player spawn"},
    };

    for (const auto& [role, error]: required_objects) {
        if (!lookForObjectInMap(catalog, farm, role))
            throw std::runtime_error(error);
    }
}

void WorldValidator::validateDungeon(const Catalog& catalog, const Scenario& dungeon) {
    static const std::pair<ObjectRole, std::string> required_teleports[] = {
            {ObjectRole::LEVEL_ENTRANCE, "level_entrance"},
            {ObjectRole::LEVEL_DESCENT, "level_descent"},
            {ObjectRole::TO_FARM, "to_farm"},
    };

    const auto level = std::string_view(dungeon.getName()).substr(7);
    for (const auto& [role, destination]: required_teleports) {
        if (role == ObjectRole::LEVEL_DESCENT && level == "10")
            continue;
        if (!lookForObjectInMap(catalog, dungeon, role))
            throw std::runtime_error("Dungeon at level " + std::string(level) + ": missing " +
                                     destination + " teleport");
    }
}

void WorldValidator::validateCommunityCenter(const Catalog& catalog, const Scenario& center) {
    static const std::pair<ObjectRole, std::string> required_teleports[] = {
            {ObjectRole::ANIMALS_BUNDLE, "animal bundle room"},
            {ObjectRole::MINE_BUNDLE, "mine bundle room"},
            {ObjectRole::FARM_BUNDLE, "farm bundle room"},
            {ObjectRole::GOLD_BUNDLE, "gold bundle room"},
            {ObjectRole::ENEMY_BUNDLE, "enemy bundle room"},
            {ObjectRole::TO_TOWN, "town"},
    };

    for (const auto& [role, destination]: required_teleports) {
        if (!lookForObjectInMap(catalog, center, role))
            throw std::runtime_error(std::string("Community Center: teleport to ") + destination +
                                     " not found");
    }
}

void WorldValidator::validateBundleRoom(const Catalog& catalog, const Scenario& room) {
    if (!lookForObjectInMap(catalog, room, ObjectRole::TO_COMMUNITY_CENTER))
        throw std::runtime_error(room.getName() + ": teleoprt to community center not found");
}

bool WorldValidator::lookForObjectInMap(const Catalog& catalog, const Scenario& scenario,
                                        ObjectRole role) {
    const auto& objects = scenario.getObjects();
    return std::ranges::any_of(objects.begin(), objects.end(), [role, &catalog](const auto& o) {
        return catalog.getObject(o.definition_id).role == role;
    });
}
