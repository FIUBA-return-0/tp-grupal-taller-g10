#ifndef DECORATIONS_H
#define DECORATIONS_H

#include <cstdint>
#include <vector>

#include "../common/configuration_structs.h"
#include "../common/types_temp.h"

#include "map.h"

struct PlacedDecoration {
    uint32_t id;
    DecorationConfig config;
    position_t origin;  // esquina superior izquierda

    bool covers(const position_t& pos) const;
};

class Decorations {
    std::vector<PlacedDecoration> placed;

    std::vector<PlacedDecoration>::const_iterator findAt(const position_t& pos) const;

public:
    void place(Map& map, const DecorationConfig& config, const position_t& origin, uint32_t id,
               const std::vector<position_t>& occupied);
    ItemType remove(Map& map, const position_t& pos);

    bool hasAt(const position_t& pos) const;
    ItemType typeAt(const position_t& pos) const;
    void getState(FullState& full_state) const;
};

#endif
