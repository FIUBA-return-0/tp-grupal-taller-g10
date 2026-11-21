#ifndef FURNITURE_H
#define FURNITURE_H

#include <map>

#include "common/configuration_structs.h"
#include "common/item_type.h"

// muebles que el jugador puede colocar en la partida. Lo comparten cliente y servidor:
// width x height son las celdas que ocupa (desde la celda de origen, hacia la derecha y abajo)
// y solid indica si bloquea el paso
namespace Furniture {

inline const std::map<ItemType, DecorationConfig>& all() {
    static const std::map<ItemType, DecorationConfig> furniture{
            {ItemType::BED, {ItemType::BED, 1, 2, true}},
            {ItemType::CHEST, {ItemType::CHEST, 1, 1, true}},
    };
    return furniture;
}

inline bool isFurniture(const ItemType type) { return all().contains(type); }

}  // namespace Furniture

#endif
