#ifndef JSON_PARSER_H
#define JSON_PARSER_H
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include "common/types_temp.h"
using json = nlohmann::json;

class JsonParser {
public:
    static world parseWorld(const std::string& path);
    static TileId parseTerrainId(const std::string& id_str);

private:
    static json parseFile(const std::string& path);
    static map_t parseScenario(const json& dict);
};

#endif
