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
            {ItemType::CHEST, {ItemType::CHEST, 1, 1, true}},
            {ItemType::BED, {ItemType::BED, 2, 2, true}},
            {ItemType::CHAIR, {ItemType::CHAIR, 1, 1, true}},
            {ItemType::TABLE, {ItemType::TABLE, 2, 2, true}},
            {ItemType::RUG, {ItemType::RUG, 4, 3, false}},  // se camina encima
            {ItemType::PLANT, {ItemType::PLANT, 1, 1, true}},
            {ItemType::TV, {ItemType::TV, 2, 1, true}},
            {ItemType::BOOKSHELF, {ItemType::BOOKSHELF, 2, 1, true}},
            {ItemType::POOL_TABLE, {ItemType::POOL_TABLE, 5, 2, true}},
            {ItemType::STATUE, {ItemType::STATUE, 2, 1, true}},
            {ItemType::TEDDY_BEAR, {ItemType::TEDDY_BEAR, 2, 1, true}},
            {ItemType::TELESCOPE, {ItemType::TELESCOPE, 1, 1, true}},
    };
    return furniture;
}

inline bool isFurniture(const ItemType type) { return all().contains(type); }

}  // namespace Furniture

#endif
