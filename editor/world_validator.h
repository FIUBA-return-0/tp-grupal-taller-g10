#ifndef WORLD_VALIDATOR_H
#define WORLD_VALIDATOR_H
#include <string>
#include <vector>

#include "scenario.h"
class WorldValidator {
private:
    static void validateFarm(const editor::Catalog& catalog, const editor::Scenario& farm);
    static void validateDungeon(const editor::Catalog& catalog, const editor::Scenario& dungeon);
    static void validateCommunityCenter(const editor::Catalog& catalog,
                                        const editor::Scenario& center);
    static void validateBundleRoom(const editor::Catalog& catalog, const editor::Scenario& room);
    static bool lookForObjectInMap(const editor::Catalog& catalog, const editor::Scenario& scenario,
                                   ObjectRole role);
    static void validateTown(const editor::Catalog& catalog, const editor::Scenario& town);

public:
    static void validate(const std::vector<editor::Scenario>&, const editor::Catalog& catalog);
};

#endif
