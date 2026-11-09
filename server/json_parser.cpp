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

json JsonParser::parseFile(const std::string& path) {
    std::ifstream f(path);
    if (!f)
        throw std::runtime_error("could not open file:  " + path);
    return json::parse(f);
}

map_t JsonParser::parseScenario(const json& dict) {
    const json& rows = dict.at("tiles");

    map_t res;
    res.height = static_cast<uint16_t>(rows.size());
    res.width = static_cast<uint16_t>(rows.at(0).size());

    for (const json& row: rows) {
        std::vector<TileCell> aux(row.size());

        std::ranges::transform(row, aux.begin(), [](const json& cell) {
            return TileCell{static_cast<TileId>(cell)};
        });

        res.tiles.push_back(std::move(aux));
    }
    return res;
}
