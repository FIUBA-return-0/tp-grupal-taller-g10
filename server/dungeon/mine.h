#ifndef MINE_H
#define MINE_H

#include <cstdint>
#include <optional>
#include <random>
#include <unordered_map>
#include <utility>
#include <vector>

#include "mineral.h"

// resultado de un golpe: si el mineral se termino de picar sin romperse, reward trae lo que
// hay que dropear y summon_orcs dice si corresponde disparar el evento de orcos
struct MiningResult {
    std::optional<item_t> reward;
    bool summon_orcs = false;
};

class Mine {
public:
    Mine();

    // El generador de salas decide dónde aparece cada mineral.
    // La sala debe ser >= 5 para poder colocar oro.
    void placeMineral(ItemType type, const position_t& position, unsigned room,
                      const MineralConfig& config);
    // un golpe de pico al mineral; si se termina de picar (roto o recolectado) desaparece
    MiningResult hit(const position_t& player_position, const position_t& mineral_position);
    std::vector<std::pair<position_t, ItemType>> info() const;
    bool contains(const position_t& position) const;

private:
    std::unordered_map<position_t, Mineral> minerals;
    std::mt19937 generator;
};

#endif
