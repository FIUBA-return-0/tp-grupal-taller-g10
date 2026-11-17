#ifndef WORLD_IMPORTER_H
#define WORLD_IMPORTER_H
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "scenario.h"

class WorldImporter {

    static editor::Scenario parseScenario(const std::string& scenario, const nlohmann::json& data,
                                          const editor::Catalog& catalog);

public:
    static std::vector<editor::Scenario> importFrom(const std::string& path,
                                                    const editor::Catalog& catalog);
};

#endif
