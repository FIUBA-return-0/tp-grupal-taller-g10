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

public:
    static void exportTo(const std::string& path, const std::vector<Scenario>& scenarios);
};

}  // namespace editor
#endif
