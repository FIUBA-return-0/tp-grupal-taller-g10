#include "scenario.h"

#include <stdexcept>

using namespace editor;  // NOLINT(build/namespaces)

Scenario::Scenario(int width, int height, const TileId& initial_terrain):
        width(width), height(height) {
    if (width < 16 || width > 255 || height < 16 || height > 255) {
        throw std::invalid_argument("Invalid dimmensions");
    }
    terrain.assign(width * height, initial_terrain);
}

int Scenario::getHeight() const { return height; }

int Scenario::getWidth() const { return width; }


const TileId& Scenario::getTerrain(int x, int y) const {
    if (!is_cell_valid(x, y)) {
        throw std::out_of_range("Coordinates not valid");
    }
    int idx = y * width + x;

    return terrain[idx];
}

bool Scenario::setTerrain(int x, int y, const TileId& new_terrain) {
    if (!is_cell_valid(x, y)) {
        throw std::out_of_range("Coordinates not valid");
    }
    auto idx = y * width + x;
    if (terrain[idx] == new_terrain) {
        return false;
    }
    terrain[idx] = new_terrain;
    return true;
}

bool Scenario::is_cell_valid(int x, int y) const {
    bool is_x_valid = x >= 0 && x < width;
    bool is_y_valid = y >= 0 && y < height;

    return is_x_valid && is_y_valid;
}
