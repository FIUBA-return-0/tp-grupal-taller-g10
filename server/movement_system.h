#ifndef MOVEMENT_SYSTEM_H
#define MOVEMENT_SYSTEM_H

#include <cstdint>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include "common/types_temp.h"

class GameState;

// un jugador que paso a otro mapa al dar un paso; Party avisa lo que corresponda
struct MapChange {
    std::string username;
    std::string previous_map;
};

/*
 * Movimiento continuo de los jugadores: el cliente manda la direccion en la que quiere caminar y
 * el server da un paso cada STEP_INTERVAL_US mientras la direccion no sea {0, 0}. No manda
 * mensajes: devuelve los cambios de mapa y Party se encarga de avisar.
 */
class MovementSystem {
public:
    explicit MovementSystem(GameState& game_state);

    // cambia la direccion de username (-1, 0 o 1 en cada eje; si no, se ignora) y da el paso si ya
    // le toca
    std::optional<MapChange> setDirection(const std::string& username, const position_t& direction,
                                          int64_t now);
    // da el paso de todos a los que ya les toca
    std::vector<MapChange> update(int64_t now);
    // username salio de la partida
    void remove(const std::string& username);

private:
    struct Movement {
        position_t direction{0, 0};
        int64_t next_step_at = 0;
    };
    static constexpr int64_t STEP_INTERVAL_US = 150'000;

    GameState& game_state;
    std::unordered_map<std::string, Movement> movements;

    std::optional<MapChange> step(const std::string& username, Movement& movement, int64_t now);
};

#endif
