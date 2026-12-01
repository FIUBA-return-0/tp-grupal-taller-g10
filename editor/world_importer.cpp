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
    if (!document.is_object() || document.empty()) {
        throw std::invalid_argument("World must contain at least one named scenario");
    }
    std::vector<editor::Scenario> scenarios;

    for (const auto& [name, data]: document.items()) {
        scenarios.push_back(parseScenario(name, data, catalog));
    }

    return scenarios;
}

editor::Scenario WorldImporter::parseScenario(const std::string& scenario,
                                              const nlohmann::json& data,
                                              const editor::Catalog& catalog) {
    const auto& width_field = data.at("width");
    const auto& height_field = data.at("height");
    if (!width_field.is_number_integer() || !height_field.is_number_integer() || width_field < 16 ||
        width_field > 255 || height_field < 16 || height_field > 255) {
        throw std::invalid_argument("Scenario '" + scenario +
                                    "': dimensions must be integers between 16 and 255");
    }
    const int width = width_field.get<int>();
    const int height = height_field.get<int>();

    auto res = editor::Scenario(scenario, width, height, catalog);

    const auto terrain = data.at("terrain").get<std::vector<std::vector<TileId>>>();
    if (terrain.size() != static_cast<size_t>(height)) {
        throw std::invalid_argument("Scenario '" + scenario +
                                    "': terrain height does not match map height");
    }
    for (size_t y = 0; y < terrain.size(); ++y) {
        if (terrain[y].size() != static_cast<size_t>(width)) {
            throw std::invalid_argument("Scenario '" + scenario + "': terrain row " +
                                        std::to_string(y + 1) + " does not match map width");
        }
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
