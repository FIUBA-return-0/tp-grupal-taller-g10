#include "orc.h"

Orc::Orc(const EnemyStats& stats, const EnemyBehavior& behavior, const position_t& spawn,
         uint32_t id):
        Enemy(EnemyType::orc, stats, behavior, spawn, id) {}

void Orc::onDeath() {
    if ((std::rand() % 100) < 20) {
        // todo hacer que droppee algo. no se muy bien como
    }
}
