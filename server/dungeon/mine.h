#ifndef MINE_H
#define MINE_H

#include <cstdint>
#include <optional>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "mineral.h"

struct MiningReady {
    position_t position;
    std::string username;
};

class Mine {
public:
    Mine();

    // El generador de salas decide dónde aparece cada mineral.
    // La sala debe ser >= 5 para poder colocar oro.
    void placeMineral(ItemType type, const position_t& position, unsigned room,
                      const MineralConfig& config);
    void startMining(const std::string& username, const position_t& player_position,
                     const position_t& mineral_position);
    std::vector<MiningReady> update(
            const std::unordered_map<std::string, position_t>& player_positions);
    item_t rewardAt(const position_t& position, const std::string& username) const;
    std::vector<std::pair<position_t, ItemType>> info() const;

    // Se llama SOLO después de que Player::receive() tuvo éxito.
    // Devuelve true si corresponde disparar el evento de orcos.
    bool collect(const position_t& position, const std::string& username);
    bool contains(const position_t& position) const;

private:
    std::unordered_map<position_t, Mineral> minerals;
    std::mt19937 generator;
};

#endif
