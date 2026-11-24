#include "scenario.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

using namespace editor;  // NOLINT(build/namespaces)

bool Scenario::coversCell(const PlacedObject& object, const ObjectDefinition& definition, int x,
                          int y) {
    return x >= object.x && x < object.x + definition.width && y >= object.y &&
           y < object.y + definition.height;
}

bool Scenario::isDoorCell(const PlacedObject& object, const ObjectDefinition& definition, int x,
                          int y) {
    return definition.door_offset && x == object.x + definition.door_offset->x &&
           y == object.y + definition.door_offset->y;
}

Scenario::Scenario(const std::string& name, int width, int height, const Catalog& catalog,
                   const TileId& initial_terrain):
        name(name), width(width), height(height), catalog(catalog) {
    if (name.empty()) {
        throw std::invalid_argument("Scenario name must not be empty");
    }
    if (width < MinSize || width > MaxSize || height < MinSize || height > MaxSize) {
        throw std::invalid_argument("Invalid dimensions");
    }
    terrain.assign(width * height, initial_terrain);
}

const std::string& Scenario::getName() const { return name; }

int Scenario::getHeight() const { return height; }

int Scenario::getWidth() const { return width; }

bool Scenario::resize(int new_width, int new_height) {
    if (new_width < MinSize || new_width > MaxSize || new_height < MinSize ||
        new_height > MaxSize) {
        throw std::invalid_argument("Invalid dimensions");
    }
    if (new_width == width && new_height == height) {
        return false;
    }

    for (const auto& object: objects) {
        const auto& definition = catalog.getObject(object.definition_id);
        if (object.x + definition.width > new_width || object.y + definition.height > new_height) {
            throw std::invalid_argument(
                    "There are objects outside the new size. Move or delete them before resizing");
        }
    }

    std::vector<TileId> resized_terrain(new_width * new_height, "grass_1");
    const int preserved_width = std::min(width, new_width);
    const int preserved_height = std::min(height, new_height);
    for (int y = 0; y < preserved_height; ++y) {
        std::copy_n(terrain.begin() + y * width, preserved_width,
                    resized_terrain.begin() + y * new_width);
    }

    terrain.swap(resized_terrain);
    width = new_width;
    height = new_height;
    return true;
}


const TileId& Scenario::getTerrain(int x, int y) const {
    if (!is_cell_valid(x, y)) {
        throw std::out_of_range("Coordinates not valid");
    }
    int idx = y * width + x;

    return terrain[idx];
}
const std::vector<PlacedObject>& Scenario::getObjects() const { return objects; }

bool Scenario::setTerrain(int x, int y, const TileId& new_terrain) {
    if (!is_cell_valid(x, y)) {
        throw std::out_of_range("Coordinates not valid");
    }
    auto idx = y * width + x;
    if (terrain[idx] == new_terrain) {
        return false;
    }
    // Mantener transitables el terreno bajo los objetos y sus accesos.
    if (!catalog.getTile(new_terrain).walkable) {
        // cppcheck-suppress useStlAlgorithm
        for (const auto& object: objects) {
            const auto& definition = catalog.getObject(object.definition_id);
            if (coversCell(object, definition, x, y) || isDoorCell(object, definition, x, y)) {
                return false;
            }
        }
    }
    terrain[idx] = new_terrain;
    return true;
}
bool Scenario::placeObject(const int x, const int y, const ObjectDefinitionId& new_object) {
    if (!catalog.hasObject(new_object)) {
        throw std::invalid_argument("Unknown object: " + new_object);
    }
    const auto& definition = catalog.getObject(new_object);
    if (!is_cell_valid(x, y) || definition.width > width - x || definition.height > height - y) {
        return false;
    }
    const PlacedObject candidate{"", new_object, x, y};

    const auto& door = definition.door_offset;
    // si el obj nuevo tinee una puerta y esta es intransitable
    if (door && (!is_cell_valid(x + door->x, y + door->y) ||
                 !catalog.getTile(getTerrain(x + door->x, y + door->y)).walkable)) {
        return false;
    }
    // cppcheck-suppress useStlAlgorithm
    for (const auto& object: objects) {
        const auto& placed_definition = catalog.getObject(object.definition_id);
        bool overlaps_x = x < object.x + placed_definition.width && object.x < x + definition.width;
        bool overlaps_y =
                y < object.y + placed_definition.height && object.y < y + definition.height;

        if (overlaps_x && overlaps_y) {
            return false;
        }
        // el obj tiene una puerta y esa puerta me choca con mi objeto nuevo
        if (const auto& placed_door = placed_definition.door_offset;
            placed_door && coversCell(candidate, definition, object.x + placed_door->x,
                                      object.y + placed_door->y)) {
            return false;
        }
        // si la puerta del objeto nuevo cae sobre algun obj
        if (door && (coversCell(object, placed_definition, x + door->x, y + door->y) ||
                     isDoorCell(object, placed_definition, x + door->x, y + door->y))) {
            return false;
        }
    }

    // no poner un objeto sobre tile intransitable
    for (int row = y; row < y + definition.height; ++row) {
        for (int col = x; col < x + definition.width; ++col) {
            if (!catalog.getTile(getTerrain(col, row)).walkable) {
                return false;
            }
        }
    }

    if (unique_roles.contains(definition.role)) {
        const auto already_in = std::ranges::any_of(
                objects.begin(), objects.end(), [&definition, this](const auto& o) {
                    return catalog.getObject(o.definition_id).role == definition.role;
                });
        if (already_in)
            return false;
    }

    objects.push_back(candidate);
    if (door) {
        std::clog << "[Editor] " << name << '/' << new_object << " puerta en (" << x + door->x
                  << ", " << y + door->y << ')' << std::endl;
    }
    return true;
}

bool Scenario::removeObject(const int x, const int y) {
    if (!is_cell_valid(x, y))
        throw std::out_of_range("Coordinates not valid");

    for (auto it = objects.begin(); it != objects.end(); ++it) {
        const auto& definition = catalog.getObject(it->definition_id);

        // que tan lejos estoy del borde
        const bool inside_x = x >= it->x && x - it->x < definition.width;
        const bool inside_y = y >= it->y && y - it->y < definition.height;

        if (inside_x && inside_y) {
            objects.erase(it);
            return true;
        }
    }

    return false;
}

bool Scenario::is_cell_valid(int x, int y) const {
    bool is_x_valid = x >= 0 && x < width;
    bool is_y_valid = y >= 0 && y < height;

    return is_x_valid && is_y_valid;
}
