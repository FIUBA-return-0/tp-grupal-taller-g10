#include "json_parser.h"

#include <algorithm>
#include <fstream>

#include "common/types_temp.h"

world JsonParser::parseWorld(const std::string& path) {
    const json data = parseFile(path);
    world w;
    for (const auto& [name, code]: scenarioType) {  // tu diccionario
        w.scenarios.push_back({code, parseScenario(data.at(name))});
    }
    return w;
}

TileId JsonParser::parseTerrainId(const std::string& id_str) {
    if (id_str == "grass")
        return GRASS;
    if (id_str == "stone")
        return STONE;
    if (id_str == "dirt")
        return DIRT;
    if (id_str == "water")
        return WATER;
    if (id_str == "wall")
        return WALL;
    if (id_str == "void_str")
        return VOID;
    if (id_str == "dirt_path")
        return DIRT_PATH;

    throw std::invalid_argument("Unknown terrain ID: " + id_str);
}

json JsonParser::parseFile(const std::string& path) {
    std::ifstream f(path);
    if (!f)
        throw std::runtime_error("could not open file:  " + path);
    return json::parse(f);
}

map_t JsonParser::parseScenario(const json& dict) {
    const auto& width = dict.at("width");
    const auto& height = dict.at("height");

    if (!width.is_number_integer() || !height.is_number_integer() || width < 1 || width > 255 ||
        height < 1 || height > 255) {
        throw std::invalid_argument("Map dimensions must be integers between 1 and 255");
    }

    map_t res;
    res.width = width.get<uint8_t>();
    res.height = height.get<uint8_t>();

    const auto& rows = dict.at("terrain");
    if (!rows.is_array() || rows.size() != res.height) {
        throw std::invalid_argument("Terrain height does not match map height");
    }

    res.tiles.reserve(res.height);
    for (const json& row: rows) {
        if (!row.is_array() || row.size() != res.width) {
            throw std::invalid_argument("Terrain row width does not match map width");
        }

        std::vector<TileCell> aux(row.size());
        std::ranges::transform(row, aux.begin(), [](const json& cell) {
            return TileCell{parseTerrainId(cell.get<std::string>())};
        });
        res.tiles.push_back(std::move(aux));
    }
    return res;
}
