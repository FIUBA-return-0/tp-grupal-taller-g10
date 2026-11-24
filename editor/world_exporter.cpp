#include "world_exporter.h"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <utility>

#include <nlohmann/json.hpp>

#include "world_validator.h"

nlohmann::json editor::WorldExporter::serializeScenario(const Scenario& scenario) {
    auto terrain = nlohmann::json::array();

    for (int y = 0; y < scenario.getHeight(); ++y) {
        auto row = nlohmann::json::array();
        for (int x = 0; x < scenario.getWidth(); ++x) {
            row.push_back(scenario.getTerrain(x, y));
        }
        terrain.push_back(std::move(row));
    }

    auto objects = nlohmann::json::array();
    std::ranges::transform(
            scenario.getObjects(), std::back_inserter(objects), [](const PlacedObject& object) {
                return nlohmann::json{
                        {"definition_id", object.definition_id}, {"x", object.x}, {"y", object.y}};
            });

    return {{"width", scenario.getWidth()},
            {"height", scenario.getHeight()},
            {"terrain", std::move(terrain)},
            {"objects", std::move(objects)}};
}

void editor::WorldExporter::save(const std::string& path, const std::vector<Scenario>& scenarios) {
    auto document = nlohmann::json::object();
    fillDocument(document, scenarios);
    const auto contents = document.dump(2);
    writeToJson(contents, path);
}

void editor::WorldExporter::exportTo(const std::string& path,
                                     const std::vector<Scenario>& scenarios) {
    try {
        WorldValidator::validate(scenarios, Catalog());
    } catch (const std::exception& e) {
        throw std::runtime_error("Errror validating scene format. " + std::string(e.what()));
    }
    save(path, scenarios);
}

void editor::WorldExporter::fillDocument(nlohmann::json& document,
                                         const std::vector<Scenario>& scenarios) {
    for (const auto& scenario: scenarios) {
        if (scenario.getName().empty() || document.contains(scenario.getName())) {
            throw std::invalid_argument("Empty or duplicate scenario name: " + scenario.getName());
        }
        document[scenario.getName()] = serializeScenario(scenario);
    }
}

void editor::WorldExporter::writeToJson(const std::string& contents, const std::string& path) {
    std::ofstream file(path);
    if (!file)
        throw std::runtime_error("Could not open file: " + path);

    file << contents << '\n';
    file.close();
    if (!file) {
        throw std::runtime_error("Could not write file: " + path);
    }
}
