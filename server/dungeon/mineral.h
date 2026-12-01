#ifndef MINERAL_H
#define MINERAL_H

#include <cstdint>
#include <random>

#include "../../common/configuration_structs.h"
#include "../../common/types_temp.h"

// DAMAGED: todavia aguanta golpes;
// COLLECTED: se termino de picar y da el mineral;
// BROKEN: se termino de picar pero se rompio y no da nada
enum class HitOutcome { DAMAGED, COLLECTED, BROKEN };

class Mineral {
public:
    Mineral(ItemType type, MineralConfig config);

    HitOutcome hit(std::mt19937& generator);

    [[nodiscard]] ItemType getType() const;
    [[nodiscard]] uint8_t getOrcPercent() const;
    [[nodiscard]] item_t reward() const;

private:
    ItemType type;
    MineralConfig config;
    uint8_t hits_remaining;
};

#endif
