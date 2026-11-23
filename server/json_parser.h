#ifndef JSON_PARSER_H
#define JSON_PARSER_H
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

#include "common/types_temp.h"
#include "common/world/catalog.h"
using json = nlohmann::json;

class JsonParser {
    editor::Catalog catalog;

public:
    explicit JsonParser(const editor::Catalog& catalog);
    world parseWorld(const std::string& path) const;
    map_t parseMapFile(const std::string& path, const std::string& name) const;

private:
    static json parseFile(const std::string& path);
    map_t parseScenario(const std::string& name, const json& dict) const;
};

#endif
