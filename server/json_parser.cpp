#include "json_parser.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <utility>

#include "common/types_temp.h"
#include "server/messages.h"

namespace {
constexpr int MIN_MAP_SIDE = 1;
constexpr int MAX_MAP_SIDE = 255;
}  // namespace

JsonParser::JsonParser(const editor::Catalog& catalog): catalog(catalog) {}

world JsonParser::parseWorld(const std::string& path) const {
    const json data = parseFile(path);
    if (!data.is_object())
        throw std::invalid_argument(WORLD_NOT_OBJECT);

    const auto& scenarios = catalog.getAvailableScenarios();
    for (const auto& [name, value]: data.items()) {
        (void)value;
        if (std::ranges::find(scenarios, name) == scenarios.end())
            throw std::invalid_argument(UNKNOWN_MAP + name);
    }

    world w;
    for (const auto& sc: scenarios) {
        try {
            w.scenarios.emplace_back(parseScenario(sc, data.at(sc)));
        } catch (const std::exception& error) {
            throw std::invalid_argument(SCENARIO_ERROR_PREFIX + sc + "': " + error.what());
        }
    }
    return w;
}

json JsonParser::parseFile(const std::string& path) {
    std::ifstream f(path);
    if (!f)
        throw std::runtime_error(COULD_NOT_OPEN_FILE + path);
    return json::parse(f);
}

map_t JsonParser::parseMapFile(const std::string& path, const std::string& name) const {
    return parseScenario(name, parseFile(path));
}

map_t JsonParser::parseScenario(const std::string& name, const json& dict) const {
    const auto& width = dict.at("width");
    const auto& height = dict.at("height");

    if (!width.is_number_integer() || !height.is_number_integer() || width < MIN_MAP_SIDE ||
        width > MAX_MAP_SIDE || height < MIN_MAP_SIDE || height > MAX_MAP_SIDE) {
        throw std::invalid_argument(INVALID_MAP_DIMENSIONS);
    }

    map_t res;
    res.name = name;
    res.width = width.get<uint8_t>();
    res.height = height.get<uint8_t>();

    const auto& rows = dict.at("terrain");
    if (!rows.is_array() || rows.size() != res.height) {
        throw std::invalid_argument(TERRAIN_HEIGHT_MISMATCH);
    }

    res.tiles.reserve(res.height);
    for (const json& row: rows) {
        if (!row.is_array() || row.size() != res.width) {
            throw std::invalid_argument(TERRAIN_WIDTH_MISMATCH);
        }
        std::vector<TileCell> aux(row.size());
        std::ranges::transform(row, aux.begin(), [this](const json& cell) {
            const auto cell_str = cell.get<std::string>();
            if (!catalog.hasTile(cell_str))
                throw std::invalid_argument(INVALID_TILE + cell_str);
            return TileCell{cell_str};
        });
        res.tiles.push_back(std::move(aux));
    }

    // objetos
    const auto& objects = dict.at("objects");
    if (!objects.is_array())
        throw std::invalid_argument(OBJECTS_NOT_ARRAY);

    for (const auto& d: objects) {
        ObjectDefinitionId id = d.at("definition_id");
        if (!catalog.hasObject(id))
            throw std::invalid_argument(INVALID_OBJECT + id);
        const auto& obj = catalog.getObject(id);
        const auto& x = d.at("x");
        const auto& y = d.at("y");
        if (!x.is_number_integer() || !y.is_number_integer() || x < 0 || y < 0 || x >= res.width ||
            y >= res.height) {
            throw std::invalid_argument(INVALID_OBJECT_COORDINATES + id);
        }

        const int pos_x = x.get<int>();
        const int pos_y = y.get<int>();
        if (obj.width > res.width - pos_x || obj.height > res.height - pos_y) {
            throw std::invalid_argument(OBJECT_FOOTPRINT_OUTSIDE_MAP + id);
        }
        res.objects.push_back({"", id, pos_x, pos_y});
    }
    return res;
}
