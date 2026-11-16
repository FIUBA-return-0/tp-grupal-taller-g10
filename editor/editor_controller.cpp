#include "editor_controller.h"

#include <stdexcept>

EditorController::EditorController() { scenarios.emplace_back(32, 32, catalog); }

void EditorController::selectTile(const editor::TileId& id) {
    if (!catalog.hasTile(id))
        throw std::invalid_argument("Unknown tile: " + id);

    selected_tile = id;
    tool = EditorTool::TILE_BRUSH;
}
void EditorController::selectObject(const ObjectDefinitionId& id) {
    if (!catalog.hasObject(id))
        throw std::invalid_argument("Unknown object: " + id);
    selected_object = id;
    tool = EditorTool::OBJECT_BRUSH;
}
void EditorController::selectEraser() { tool = EditorTool::ERASER; }

void EditorController::selectScenario(size_t index) {
    if (index >= scenarios.size()) {
        throw std::out_of_range("Invalid scenario index");
    }
    current_scenario = index;
}
bool EditorController::applyTo(const int x, const int y) {
    auto& curr = scenarios[current_scenario];
    switch (tool) {
        case EditorTool::TILE_BRUSH:
            return curr.setTerrain(x, y, selected_tile);
        case EditorTool::OBJECT_BRUSH:
            return curr.placeObject(x, y, selected_object);
        case EditorTool::ERASER:
            return curr.removeObject(x, y);
        case EditorTool::NONE:
            return false;
        default:
            return false;
    }
}

const Scenario& EditorController::getCurrentScenario() const { return scenarios[current_scenario]; }

const editor::Catalog& EditorController::getCatalog() const { return catalog; }
