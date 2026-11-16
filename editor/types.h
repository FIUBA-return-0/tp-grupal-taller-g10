#ifndef TYPES_H
#define TYPES_H
#include <string>

namespace editor {
enum class EditorTool { NONE, TILE_BRUSH, OBJECT_BRUSH, ERASER };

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
    LEVEL_DESCENT
};

struct ObjectDefinition {
    ObjectDefinitionId id;
    std::string name;
    SpriteType sprite;
    int width;
    int height;
    bool solid;
    ObjectRole role;
};
struct PlacedObject {
    std::string instance_id;
    ObjectDefinitionId definition_id;
    int x;
    int y;
};
}  // namespace editor


#endif
