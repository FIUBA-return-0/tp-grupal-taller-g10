#ifndef ANIMATION_H
#define ANIMATION_H

#include <cstdint>

enum class PlayerAction : uint8_t { WALK = 0, MINE, WATER, SHOVEL, ATTACK, HURT, FAINT };

enum class EnemyAction : uint8_t { IDLE = 0, WALK, ATTACK, HURT, DEATH };

enum class Facing : uint8_t { UP = 0, LEFT = 1, RIGHT = 2, DOWN = 3 };


#endif
