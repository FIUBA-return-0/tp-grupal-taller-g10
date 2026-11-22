#ifndef TIME_OF_DAY_H
#define TIME_OF_DAY_H
#define LIMIT 1400
#include <cstdint>
#include <tuple>
#include <unordered_map>

#include "common/configuration_structs.h"
#include "common/day_cicle.h"
#include "common/types_temp.h"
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

    uint8_t hour = DayCycle::START_HOUR;
    uint8_t minute = 0;
    uint16_t day = 1;
    uint8_t speed;

public:
    explicit TimeOfDay(uint8_t day_speed);
    // ticks de juego que avanza el reloj por frame; medio = 14 minutos reales por dia
    static uint8_t speedFor(DayVelocity velocity);
    bool updateTick();
    void nextDay();
    void recalculate();
    daytime_t getCurrentTime() const;
    DayPhase getDayPhase() const;
    void restoreDay(uint16_t target_day);
};

#endif
