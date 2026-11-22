#include "time_of_day.h"

#include <algorithm>
#include <tuple>

#include "common/types_temp.h"

TimeOfDay::TimeOfDay(const uint8_t day_speed): speed(day_speed) {}

uint8_t TimeOfDay::speedFor(const DayVelocity velocity) {
    switch (velocity) {
        case DayVelocity::slow:
            return 1;
        case DayVelocity::medium:
            return 2;
        case DayVelocity::fast:
            return 6;
    }
    return 2;
}

bool TimeOfDay::updateTick() {
    const auto previous_day = day;

    total_ticks += speed;  // suma siempre el valor que le mande ( que va a depender del toml )
    recalculate();

    return day != previous_day;
}

void TimeOfDay::nextDay() {
    total_ticks =
            static_cast<decltype(total_ticks)>(day) * DayCycle::LENGTH_MINUTES * TICKS_PER_GAME_MIN;
    recalculate();
}

// private
void TimeOfDay::recalculate() {
    // minutos totales desde el principio del juego
    const auto total_time = total_ticks / TICKS_PER_GAME_MIN;

    // minutos dentro de este ciclo
    const auto minutes_in_cycle = total_time % DayCycle::LENGTH_MINUTES;

    hour = DayCycle::START_HOUR + (minutes_in_cycle / DayCycle::MINUTES_IN_HOUR);

    day = static_cast<uint16_t>(total_time / DayCycle::LENGTH_MINUTES) + 1;

    if (hour >= DayCycle::HOURS_IN_DAY) {
        hour -= DayCycle::HOURS_IN_DAY;
    }
    minute = minutes_in_cycle % DayCycle::MINUTES_IN_HOUR;
}

daytime_t TimeOfDay::getCurrentTime() const { return daytime_t{day, hour, minute}; }

DayPhase TimeOfDay::getDayPhase() const {
    if (hour >= 6 && hour < 18) {
        return DayPhase::DAY;
    }
    if (hour >= 18 && hour < 20) {
        return DayPhase::EVENING;
    }
    return DayPhase::NIGHT;
}

void TimeOfDay::restoreDay(const uint16_t target_day) {
    total_ticks = 0;
    day = 1;
    recalculate();
    while (day < target_day) {
        nextDay();
    }
}
