#ifndef EDITOR_CONTROLLER_H
#define EDITOR_CONTROLLER_H

#include <string>
#include <vector>

#include "../common/world/catalog.h"
#include "../common/world/world_types.h"

#include "scenario.h"
#include "types.h"
using namespace editor;  // NOLINT(build/namespaces)

class EditorController {
    editor::Catalog catalog;
    std::vector<Scenario> scenarios;
    size_t current_scenario = 0;

    EditorTool tool = EditorTool::NONE;
    TileId selected_tile;
    ObjectDefinitionId selected_object;

public:
    EditorController();
    void selectTile(const TileId& id);
    void selectObject(const ObjectDefinitionId& id);
    void selectEraser();
    void selectScenario(std::size_t index);
    bool resizeCurrentScenario(int width, int height);

    bool applyTo(int x, int y);

    const std::vector<Scenario>& getScenarios() const;
    const Scenario& getCurrentScenario() const;
    const editor::Catalog& getCatalog() const;
    void exportTo(const std::string& path) const;
    void importFrom(const std::string& path);
    void save(const std::string& path) const;
};

#endif
