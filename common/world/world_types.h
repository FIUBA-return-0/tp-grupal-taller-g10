#ifndef COMMON_WORLD_TYPES_H
#define COMMON_WORLD_TYPES_H
#include <optional>
#include <string>
#include <unordered_map>

using TileId = std::string;

using ObjectDefinitionId = std::string;

// esto es lo que se ve
struct SpriteType {
    std::string path;                 // ruta RELATIVA a la imagen
    int source_x, source_y;           // posiicon relativa a la imagen donde empieza el recorte
    int source_width, source_height;  // tamaño de recorte
};

struct TileType {
    TileId id;
    std::string name;
    SpriteType sprite;
    bool walkable;
    bool farmeable;
};

enum class ObjectRole {
    DECORATION,
    CABIN,
    MARKET,
    COMMUNITY_CENTER,
    MARNIE,
    CLINT,
    PIERRE,
    ROBIN,
    PLAYER_SPAWN,
    TO_TOWN,
    TO_FARM,
    DUNGEON_ENTRANCE,
    LEVEL_ENTRANCE,
    LEVEL_DESCENT,
    FARM_BUNDLE,
    ANIMALS_BUNDLE,
    GOLD_BUNDLE,
    ENEMY_BUNDLE,
    MINE_BUNDLE,
    TO_COMMUNITY_CENTER

};

const std::unordered_map<std::string, ObjectRole> role_names = {
        {"enemy_bundle", ObjectRole::ENEMY_BUNDLE},
        {"farm_bundle", ObjectRole::FARM_BUNDLE},
        {"gold_bundle", ObjectRole::GOLD_BUNDLE},
        {"mine_bundle", ObjectRole::MINE_BUNDLE},
        {"animals_bundle", ObjectRole::ANIMALS_BUNDLE}};

struct DoorOffset {
    int x;
    int y;
};

enum class EditorObjectCategory {
    BUILDINGS,
    TELEPORTS_AND_ENTRANCES,
    SPAWN_POINTS,
    BUNDLES,
    DECORATIONS
};

struct ObjectDefinition {
    ObjectDefinitionId id;
    std::string name;
    SpriteType sprite;
    int width;
    int height;
    bool solid;
    ObjectRole role;
    EditorObjectCategory editor_category;
    // Desplazamiento en celdas desde el origen del objeto hasta el acceso.
    std::optional<DoorOffset> door_offset = std::nullopt;
};
struct PlacedObject {
    std::string instance_id;
    ObjectDefinitionId definition_id;
    int x;
    int y;
};


#endif
