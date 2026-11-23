#include "json_parser.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "common/types_temp.h"

JsonParser::JsonParser(const editor::Catalog& catalog): catalog(catalog) {}

world JsonParser::parseWorld(const std::string& path) const {
    const json data = parseFile(path);
    if (!data.is_object())
        throw std::invalid_argument("World must be an object containing named maps");

    const auto& scenarios = catalog.getAvailableScenarios();
    for (const auto& [name, value]: data.items()) {
        (void)value;
        if (std::ranges::find(scenarios, name) == scenarios.end())
            throw std::invalid_argument("Unknown map: " + name);
    }

    world w;
    for (const auto& sc: scenarios) {
        try {
            w.scenarios.emplace_back(parseScenario(sc, data.at(sc)));
        } catch (const std::exception& error) {
            throw std::invalid_argument("Scenario '" + sc + "': " + error.what());
        }
    }
    return w;
}

json JsonParser::parseFile(const std::string& path) {
    std::ifstream f(path);
    if (!f)
        throw std::runtime_error("could not open file:  " + path);
    return json::parse(f);
}

map_t JsonParser::parseMapFile(const std::string& path, const std::string& name) const {
    return parseScenario(name, parseFile(path));
}

map_t JsonParser::parseScenario(const std::string& name, const json& dict) const {
    const auto& width = dict.at("width");
    const auto& height = dict.at("height");

    if (!width.is_number_integer() || !height.is_number_integer() || width < 1 || width > 255 ||
        height < 1 || height > 255) {
        throw std::invalid_argument("map dimensions must be integers between 1 and 255");
    }

    map_t res;
    res.name = name;
    res.width = width.get<uint8_t>();
    res.height = height.get<uint8_t>();

    const auto& rows = dict.at("terrain");
    if (!rows.is_array() || rows.size() != res.height) {
        throw std::invalid_argument("terrain height does not match map height");
    }

    res.tiles.reserve(res.height);
    for (const json& row: rows) {
        if (!row.is_array() || row.size() != res.width) {
            throw std::invalid_argument("terrain row width does not match map width");
        }
        std::vector<TileCell> aux(row.size());
        std::ranges::transform(row, aux.begin(), [this](const json& cell) {
            const auto cell_str = cell.get<std::string>();
            if (!catalog.hasTile(cell_str))
                throw std::invalid_argument("not a valid tile/terrain: " + cell_str);
            return TileCell{cell_str};
        });
        res.tiles.push_back(std::move(aux));
    }

    // objetos
    const auto& objects = dict.at("objects");
    if (!objects.is_array())
        throw std::invalid_argument("objects must be an array");

    for (const auto& d: objects) {
        ObjectDefinitionId id = d.at("definition_id");
        if (!catalog.hasObject(id))
            throw std::invalid_argument("not a valid object: " + id);
        const auto& obj = catalog.getObject(id);
        const auto& x = d.at("x");
        const auto& y = d.at("y");
        if (!x.is_number_integer() || !y.is_number_integer() || x < 0 || y < 0 || x >= res.width ||
            y >= res.height) {
            throw std::invalid_argument("object coordinates must be integers inside the map: " +
                                        id);
        }

        const int pos_x = x.get<int>();
        const int pos_y = y.get<int>();
        if (obj.width > res.width - pos_x || obj.height > res.height - pos_y) {
            throw std::invalid_argument("object footprint extends outside the map: " + id);
        }
        res.objects.push_back({"", id, pos_x, pos_y});
    }
    return res;
}
