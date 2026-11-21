#ifndef ENEMY_TYPE_H
#define ENEMY_TYPE_H

#include <cstdint>

enum class EnemyType : uint8_t { skeleton = 0, orc = 1, vampire = 2, skull = 3 };

enum class EnemyActionType : uint8_t { NONE = 0, MOVE = 1, ATTACK = 2 };

#endif
