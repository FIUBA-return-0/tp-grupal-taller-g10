#ifndef ENEMY_MODEL_H
#define ENEMY_MODEL_H

#include "../../../common/enemy_type.h"
#include "../positions.h"

class EnemyModel {
public:
    uint16_t id;
    EnemyType type;
    WorldPosition position;
    uint16_t hp;
    uint16_t max_hp;

    EnemyModel(uint16_t id, EnemyType type, WorldPosition position, uint16_t hp, uint16_t max_hp):
            id(id), type(type), position(position), hp(hp), max_hp(max_hp) {}
};

#endif
