#ifndef EDITOR_WORLD_EXPORTER_H
#define EDITOR_WORLD_EXPORTER_H

#include <algorithm>
#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

#include "scenario.h"

namespace editor {

class WorldExporter {
    static nlohmann::json serializeScenario(const Scenario& scenario);
    static void writeToJson(const std::string& contents, const std::string& path);
    static void fillDocument(nlohmann::json& document, const std::vector<Scenario>& scenarios);

public:
    static void save(const std::string& path, const std::vector<Scenario>& scenarios);
    static void exportTo(const std::string& path, const std::vector<Scenario>& scenarios);
};

}  // namespace editor
#endif
