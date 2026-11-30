#ifndef TIME_OF_DAY_H
#define TIME_OF_DAY_H
#define LIMIT 1400
#include <cstdint>
#include <tuple>
#include <unordered_map>

#include "common/configuration_structs.h"
#include "common/day_cicle.h"
#include "common/types_temp.h"

class TimeOfDay {
private:  // contamos minutos 86400 en el dia
    uint64_t total_ticks = 0;
    const uint64_t TICKS_PER_GAME_MIN = 84;

    uint8_t hour = DayCycle::START_HOUR;
    uint8_t minute = 0;
    uint16_t day = 1;
    uint8_t speed;

public:
    explicit TimeOfDay(uint8_t day_speed);

    static uint8_t speedFor(DayVelocity velocity);
    bool updateTick();
    void nextDay();
    void recalculate();
    [[nodiscard]] daytime_t getCurrentTime() const;
    [[nodiscard]] DayPhase getDayPhase() const;
    void restoreDay(uint16_t target_day);
};

#endif
