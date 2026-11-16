#ifndef EDITOR_CATALOG_DEFINITIONS_H
#define EDITOR_CATALOG_DEFINITIONS_H

#include "catalog.h"

namespace editor {
// Editar este archivo para agregar terrenos, variantes y sus recortes de imagen.

class CatalogDefinitions {
public:
    // TileType: id, nombre, sprite, transitable, cultivable.
    inline static const TileType tiles[] = {
            {"grass", "Grass", {"", 0, 0, 16, 16}, true, true},
            {"stone", "Stone", {"", 0, 0, 16, 16}, true, false},
            {"dirt", "Dirt", {"", 0, 0, 16, 16}, true, true},
            {"water", "Water", {"", 0, 0, 16, 16}, false, false},
            {"wall", "Wall", {"", 0, 0, 16, 16}, false, false},
            {"void", "Void", {"", 0, 0, 16, 16}, false, false},
            {"dirt_path", "Dirt path", {"", 0, 0, 16, 16}, true, false},
    };

    // ObjectDefinition: id, nombre, sprite, ancho/alto en celdas, sólido, rol.
    inline static const ObjectDefinition objects[] = {
            {"cabin_red", "Red cabin", {"", 0, 0, 80, 64}, 5, 4, true, ObjectRole::CABIN},
            {"cabin_blue", "Blue cabin", {"", 0, 0, 96, 64}, 6, 4, true, ObjectRole::CABIN},
            {"market", "market", {"", 0, 0, 112, 64}, 7, 4, true, ObjectRole::MARKET},
            {"community_center",
             "community center",
             {"", 0, 0, 96, 80},
             6,
             5,
             true,
             ObjectRole::COMMUNITY_CENTER},
            {"marnie", "Marnie", {"", 0, 0, 16, 16}, 1, 1, true, ObjectRole::MARNIE},
            {"clint", "Clint", {"", 0, 0, 16, 16}, 1, 1, true, ObjectRole::CLINT},
            {"pierre", "Pierre", {"", 0, 0, 16, 16}, 1, 1, true, ObjectRole::PIERRE},
            {"robin", "Robin", {"", 0, 0, 16, 16}, 1, 1, true, ObjectRole::ROBIN},
            {"player_spawn",
             "Player Spawn",
             {"", 0, 0, 16, 16},
             1,
             1,
             false,
             ObjectRole::PLAYER_SPAWN},
            {"to_town", "To town", {"", 0, 0, 16, 16}, 1, 1, false, ObjectRole::TO_TOWN},
            {"to_farm", "To farm", {"", 0, 0, 16, 16}, 1, 1, false, ObjectRole::TO_FARM},
            {"dungeon_entrance",
             "Dungeon entrance",
             {"", 0, 0, 32, 32},
             2,
             2,
             false,
             ObjectRole::DUNGEON_ENTRANCE},
            {"level_entrance",
             "Level entrance",
             {"", 0, 0, 16, 16},
             1,
             1,
             false,
             ObjectRole::LEVEL_ENTRANCE},
            {"level_descent",
             "Descent",
             {"", 0, 0, 16, 16},
             1,
             1,
             false,
             ObjectRole::LEVEL_DESCENT},
            {"tree_oak", "Oak", {"", 0, 0, 32, 32}, 2, 2, true, ObjectRole::DECORATION},
            {"flowers", "Flowers", {"", 0, 0, 16, 16}, 1, 1, false, ObjectRole::DECORATION},
    };
    // Compatibilidad con los usos anteriores; el constructor ya carga las definiciones.
    static Catalog create() { return Catalog(); }
};
}  // namespace editor
#endif
