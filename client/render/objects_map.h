#ifndef OBJECTS_MAP_H
#define OBJECTS_MAP_H

#include <optional>

#include "../../common/world/catalog.h"

#include "sprite_ref.h"

namespace ObjectsMap {

inline bool isHidden(ObjectRole role) {
    switch (role) {
        case ObjectRole::PLAYER_SPAWN:
        case ObjectRole::MARNIE:
        case ObjectRole::CLINT:
        case ObjectRole::PIERRE:
        case ObjectRole::ROBIN:
            return true;
        default:
            return false;
    }
}

inline std::optional<SpriteRef> toSprite(const editor::Catalog& catalog,
                                         const ObjectDefinitionId& id) {
    if (!catalog.hasObject(id))
        return std::nullopt;

    const ObjectDefinition& definition = catalog.getObject(id);
    if (isHidden(definition.role))
        return std::nullopt;

    const SpriteType& sprite = definition.sprite;
    return SpriteRef::region(TextureID::OBJECTS,
                             SDL2pp::Rect(sprite.source_x, sprite.source_y, sprite.source_width,
                                          sprite.source_height));
}

}  // namespace ObjectsMap

#endif
