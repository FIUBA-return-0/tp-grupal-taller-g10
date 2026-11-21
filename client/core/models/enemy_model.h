#ifndef ENEMY_MODEL_H
#define ENEMY_MODEL_H

#include <cstdint>

#include "../../../common/enemy_type.h"
#include "../positions.h"

class EnemyModel {
public:
    uint32_t id;
    EnemyType type;
    WorldPosition position;
    uint16_t hp;
    uint16_t max_hp;
    uint32_t attack_count = 0;

    EnemyModel(uint32_t id, EnemyType type, WorldPosition position, uint16_t hp, uint16_t max_hp):
            id(id), type(type), position(position), hp(hp), max_hp(max_hp) {}
};

#endif
