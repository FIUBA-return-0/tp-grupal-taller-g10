#ifndef COMBAT_EVENTS_H
#define COMBAT_EVENTS_H

#include <cstdint>

enum class OwnPlayerEvent {
    HURT,
};

enum class EnemyEventType {
    ATTACKED,
    HURT,
    DIED,
    REVIVED,
};

struct EnemyEvent {
    uint32_t enemy_id;
    EnemyEventType type;
};

#endif
