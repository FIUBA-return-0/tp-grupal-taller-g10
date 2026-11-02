#include "time_of_day.h"

#include <tuple>

#include "common/types_temp.h"

TimeOfDay::TimeOfDay(const uint8_t day_speed): speed(day_speed) {}

void TimeOfDay::updateTick() {
    total_ticks += speed;  // suma siempre el valor que le mande ( que va a depender del toml )

    // minutos totales desde el principio del juego
    const auto total_time = total_ticks / TICKS_PER_GAME_MIN;

    // minutos dentro de este ciclo
    const auto minutes_in_cycle = total_time % CYCLE_LIMIT_MIN;

    hour = STARTING_HOUR + (minutes_in_cycle / MINUTES_IN_HOUR);

    day = static_cast<uint16_t>(total_time / CYCLE_LIMIT_MIN) + 1;

    if (hour >= HOURS_IN_DAY) {
        hour -= HOURS_IN_DAY;
    }
    minute = minutes_in_cycle % MINUTES_IN_HOUR;
}

daytime_t TimeOfDay::getCurrentTime() const { return daytime_t{day, hour, minute}; }
