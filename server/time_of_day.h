#ifndef TIME_OF_DAY_H
#define TIME_OF_DAY_H
#define LIMIT 1400
#include <cstdint>
#include <tuple>
#include <unordered_map>
/*
* std::unordered_map<std::string, uint16_t> numerators = {
            {"slow", 1},  // 1/84
            {"mid", 2},   // 1/42 => 1200 minutos en un dia / 54000 ticks en un dia
            {"fast", 6}   // 3/42
    };
 */
class TimeOfDay {
private:                                     // contamos minutos 86400 en el dia
    uint64_t total_ticks = 0;
    const uint64_t TICKS_PER_GAME_MIN = 84;  // mirar arriba pq
    const uint64_t CYCLE_LIMIT_MIN = 1200;   // 20 horas * 60 minutos;

    uint8_t hour = 6;
    uint8_t minute = 0;

public:
    void updateTick(uint8_t speed);
    std::tuple<uint8_t, uint8_t> getCurrentTime();
};

#endif
