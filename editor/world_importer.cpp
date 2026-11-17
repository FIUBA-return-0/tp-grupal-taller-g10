#include "world_importer.h"

#include <fstream>
#include <stdexcept>

#include <nlohmann/json.hpp>


std::vector<editor::Scenario> WorldImporter::importFrom(const std::string& path,
                                                        const editor::Catalog& catalog) {
    std::ifstream file(path);
    if (!file)
        throw std::runtime_error("Could not open file: " + path);
    const auto document = nlohmann::json::parse(file);
    std::vector<editor::Scenario> scenarios;

    for (const auto& [name, data]: document.items()) {
        scenarios.push_back(parseScenario(name, data, catalog));
    }

    return scenarios;
}

editor::Scenario WorldImporter::parseScenario(const std::string& scenario,
                                              const nlohmann::json& data,
                                              const editor::Catalog& catalog) {
    const int width = data.at("width").get<int>();
    const int height = data.at("height").get<int>();

    auto res = editor::Scenario(scenario, width, height, catalog);

    const auto terrain = data.at("terrain").get<std::vector<std::vector<editor::TileId>>>();
    for (size_t y = 0; y < terrain.size(); ++y) {
        for (size_t x = 0; x < terrain[y].size(); ++x) {
            res.setTerrain(static_cast<int>(x), static_cast<int>(y), terrain[y][x]);
        }
    }

    for (const auto& object: data.at("objects")) {
        auto id = object.at("definition_id").get<std::string>();
        int x = object.at("x").get<int>();
        int y = object.at("y").get<int>();
        if (!res.placeObject(x, y, id))
            throw std::invalid_argument("Invalid object placement");
    }

    return res;
}
