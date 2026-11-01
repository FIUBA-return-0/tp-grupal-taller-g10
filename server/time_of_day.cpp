#include "time_of_day.h"
#define HOURS_IN_DAY 24
#define MINUTES_IN_HOUR 60
#define STARTING_HOUR 6
#include <tuple>

void TimeOfDay::updateTick(uint8_t speed) {
    total_ticks += speed;  // suma siempre el valor que le mande ( que va a depender del toml )
    auto total_time = total_ticks / TICKS_PER_GAME_MIN;    // ticks / ticks perminute
    auto minutes_in_cycle = total_time % CYCLE_LIMIT_MIN;  // le tomo el modulo para overflow.
                                                           // si llega a 1200 vuelve a 0
    // aca abajo actualizamos todos atributos;
    hour = STARTING_HOUR + (minutes_in_cycle / MINUTES_IN_HOUR);

    if (hour >= HOURS_IN_DAY) {
        hour -= HOURS_IN_DAY;
    }
    minute = minutes_in_cycle % MINUTES_IN_HOUR;
}
std::tuple<uint8_t, uint8_t> TimeOfDay::getCurrentTime() { return std::make_tuple(hour, minute); }
