#ifndef GAME_H
#define GAME_H

#include <cstdint>
#include <map>
#include <memory>
#include <tuple>

#include "../common/command.h"
#include "../common/libs/queue.h"

class Game {
private:
    uint16_t game_id;
    uint16_t player_id = 1;

    std::shared_ptr<Queue<Command>> game_queue;                   // cola a la que se pushea
    std::map<uint16_t, std::shared_ptr<Queue<int>>> user_queues;  // mapa de colas que popean

public:
    Game();

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    uint16_t get_game_id() const;

    std::tuple<std::shared_ptr<Queue<Command>>, std::shared_ptr<Queue<int>>> get_queues();
};


#endif
